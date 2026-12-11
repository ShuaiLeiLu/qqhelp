"""Replay the desktop catalog lookup before and after its level sort, using managed-field-free records."""

from pathlib import Path
from struct import pack, unpack
import json
import sys

root = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(root / "_pylibs"))
from unicorn import Uc, UC_ARCH_X86, UC_MODE_32, UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_EAX, UC_X86_REG_EBP, UC_X86_REG_EDX, UC_X86_REG_EIP, UC_X86_REG_ESP

cpu = Uc(UC_ARCH_X86, UC_MODE_32)
cpu.mem_map(0, 4096)
cpu.mem_map(0x400000, 0x400000)
code = (root / "_unpacked2/code.bin").read_bytes()
evidence = json.loads((root / "docs/evidence/QQHelper_1547_Ranch_Catalog_Order.json").read_text(encoding="utf-8-sig"))
observed = evidence["data"]["normalized_result"]
offset = int(observed["address"], 16) - 0x401000
assert observed["complete"] and bytes.fromhex(observed["bytes_hex"]) == code[offset:offset + observed["returned_bytes"]]
cpu.mem_write(0x401000, code)
base = 0x8310000
cpu.mem_map(base, 0x5000)
owner, rows, parent, frame, stack = (base + n for n in (0x100, 0x500, 0x1800, 0x2200, 0x3000))
# The three 0x40616c calls copy a whole 0x90-byte record. No reference-counted fields are populated.
cpu.mem_write(0x40616c, bytes.fromhex("56 57 89 d6 89 c7 b9 24 00 00 00 f3 a5 5f 5e c3"))
cpu.mem_write(owner + 4, pack("<I", rows))
cpu.mem_write(frame + 8, pack("<I", parent))
cpu.mem_write(parent - 0x10, pack("<I", owner))


def lookup(species):
    cpu.reg_write(UC_X86_REG_EAX, owner)
    cpu.reg_write(UC_X86_REG_EDX, species)
    cpu.reg_write(UC_X86_REG_ESP, stack)
    cpu.mem_write(stack, pack("<I", 0x400000))
    cpu.emu_start(0x698d4c, 0x400000, count=200)
    assert cpu.reg_read(UC_X86_REG_EIP) == 0x400000
    return cpu.reg_read(UC_X86_REG_EAX)


def replay(entries, expected_order):
    size = len(entries)
    cpu.mem_write(parent - 0x14, pack("<I", size))
    cpu.mem_write(rows - 4, pack("<I", size))
    for index, (species, level) in enumerate(entries):
        row = rows + index * 0x90
        cpu.mem_write(row, bytes(0x90))
        cpu.mem_write(row, pack("<I", species))
        cpu.mem_write(row + 0x10, pack("<I", level))
        cpu.mem_write(row + 0x4c, pack("<I", index))  # Identifier carried by the record during exchanges.
    target = entries[0][0]
    cpu.mem_write(lookup(target) + 0x49, b"\x01")
    cpu.reg_write(UC_X86_REG_EBP, frame)
    cpu.reg_write(UC_X86_REG_ESP, stack)
    cpu.emu_start(0x697f27, 0x69801f, count=5000)
    assert cpu.reg_read(UC_X86_REG_EIP) == 0x69801f
    def tag(row):
        return unpack("<I", cpu.mem_read(row + 0x4c, 4))[0]
    assert [tag(rows + index * 0x90) for index in range(size)] == expected_order
    assert [cpu.mem_read(rows + index * 0x90 + 0x49, 1)[0] for index in range(size)] == [int(i == 0) for i in expected_order]
    assert tag(lookup(target)) == next(i for i in expected_order if entries[i][0] == target)


replay([(101, 1), (101, 12)], [1, 0])
replay([(101, 1), (101, 1)], [0, 1])
replay([(101, 1), (101, 1), (102, 12)], [2, 1, 0])
replay([(101, 1), (102, 1), (103, 9)], [2, 1, 0])
print("4 native catalog orders, with the quote flag and both ID lookups verified.")

# Execute the login guard and the real Delphi constructor. Substitute only heap allocation
# and the loader, which would otherwise need XML files, the game session and a window.
cpu.mem_write(0x775000, (root / "_unpacked2/data.bin").read_bytes())
def pointer(address):
    return unpack("<I", cpu.mem_read(address, 4))[0]

catalog_slot = pointer(0x7871f4)
assert catalog_slot == 0x78d9ec
loads = []
allocations = []

def catalog_dependency(machine, address, _size, _data):
    esp = machine.reg_read(UC_X86_REG_ESP)
    if address == 0x69804c:
        loads.append(machine.reg_read(UC_X86_REG_EAX))
    else:
        size = machine.reg_read(UC_X86_REG_EAX)
        assert 0 < size < 0x100
        allocated = base + 0x4000 + len(allocations) * 0x100
        allocations.append(allocated)
        machine.reg_write(UC_X86_REG_EAX, allocated)
    machine.reg_write(UC_X86_REG_EIP, pointer(esp))
    machine.reg_write(UC_X86_REG_ESP, esp + 4)

for address in (pointer(0x775044), 0x69804c):
    cpu.hook_add(UC_HOOK_CODE, catalog_dependency, begin=address, end=address)

def enter_catalog():
    cpu.reg_write(UC_X86_REG_ESP, stack)
    cpu.emu_start(0x76727a, 0x7672bb, count=1000)
    assert cpu.reg_read(UC_X86_REG_EIP) == 0x7672bb
    assert cpu.reg_read(UC_X86_REG_ESP) == stack
    return pointer(catalog_slot)

cpu.mem_write(catalog_slot, pack("<I", 0))
first = enter_catalog()
assert loads == allocations == [first]
cpu.mem_write(first + 4, pack("<I", rows))
assert enter_catalog() == first and pointer(first + 4) == rows
assert loads == allocations == [first]
# This last clear is supplied by the fixture, not an observed logout or account switch.
cpu.mem_write(catalog_slot, pack("<I", 0))
second = enter_catalog()
assert second != first and loads == allocations == [first, second]
print("Native login constructed once, retained the live catalog, and constructed again after an explicit clear.")

# After confirmation the MCLoginBtnClick logout path frees the account object.
# Use its shipped VMT and destructor, with empty account-owned lists and a heap-free observer.
account_slot = pointer(0x786c48)
account = base + 0x3200
cpu.mem_write(account, pack("<I", pointer(0x69a018)))
assert pointer(pointer(account) - 4) == 0x6a1694
cpu.mem_write(account_slot, pack("<I", account))
cpu.mem_write(second + 4, pack("<I", rows))
released = []

def observe_free(machine, _address, _size, _data):
    released.append(machine.reg_read(UC_X86_REG_EAX))
    esp = machine.reg_read(UC_X86_REG_ESP)
    machine.reg_write(UC_X86_REG_EAX, 0)
    machine.reg_write(UC_X86_REG_EIP, pointer(esp))
    machine.reg_write(UC_X86_REG_ESP, esp + 4)

free_address = pointer(0x775048)
cpu.hook_add(UC_HOOK_CODE, observe_free, begin=free_address, end=free_address)
cpu.reg_write(UC_X86_REG_ESP, stack)
cpu.emu_start(0x76152c, 0x761536, count=10000)
assert cpu.reg_read(UC_X86_REG_EIP) == 0x761536 and pointer(account_slot) == 0
assert released == [account] and pointer(catalog_slot) == second
assert enter_catalog() == second and pointer(second + 4) == rows and loads == [first, second]
print("The confirmed logout account destructor freed the empty pasture account; the next login guard reused the catalog.")

# Repeat with two friends whose animal rows reference the same species catalog.
account = base + 0x3400
friends = [base + 0x3700, base + 0x3800]
roster = base + 0x3a08
animals = [base + 0x3b08, base + 0x3c08]
cpu.mem_write(account, pack("<I", pointer(0x69a018)))
cpu.mem_write(account_slot, pack("<I", account))
cpu.mem_write(roster - 8, pack("<IIII", 1, len(friends), *friends))
cpu.mem_write(account + 0xf4, pack("<I", roster))
for friend, animal in zip(friends, animals):
    cpu.mem_write(friend, pack("<I", pointer(0x699f08)))
    cpu.mem_write(friend + 0x68, pack("<I", animal))
    cpu.mem_write(animal - 8, pack("<II", 1, 1))
    cpu.mem_write(animal + 4, pack("<I", rows))

label = "(★★★)".encode("gbk")
label_address = base + 0x3d08
cpu.mem_write(label_address - 8, pack("<II", 1, len(label)) + label + b"\0")
cpu.mem_write(rows + 0x80, pack("<Ii", label_address, 9))
row_before = bytes(cpu.mem_read(rows, 0x90))
released.clear()
cpu.reg_write(UC_X86_REG_ESP, stack)
cpu.emu_start(0x76152c, 0x761536, count=10000)
assert cpu.reg_read(UC_X86_REG_EIP) == 0x761536 and pointer(account_slot) == 0
expected = [account, roster - 8, *friends, *(animal - 8 for animal in animals)]
assert sorted(released) == sorted(expected), released
assert enter_catalog() == second and pointer(second + 4) == rows and loads == [first, second]
assert bytes(cpu.mem_read(rows, 0x90)) == row_before
assert pointer(label_address - 8) == 1
assert bytes(cpu.mem_read(pointer(rows + 0x80), len(label))) == label
print("Logout released two friends and both animal arrays; login retained the species label and star counter.")

# Resume MCMyHistory after its JSON accessors. For a supplied row the native reader
# has already located the species and written its Int64 harvest count. For an empty
# array the count in EAX is zero. Keep the catalog left by the logout/login above.
def resize_string(machine, _address, _size, _data):
    # Allocations in this fixture have 256 bytes of reserved space; no move is needed.
    assert machine.reg_read(UC_X86_REG_EAX) in allocations
    assert 0 < machine.reg_read(UC_X86_REG_EDX) < 0x100
    esp = machine.reg_read(UC_X86_REG_ESP)
    machine.reg_write(UC_X86_REG_EIP, pointer(esp))
    machine.reg_write(UC_X86_REG_ESP, esp + 4)

resize_address = pointer(0x77504c)
cpu.hook_add(UC_HOOK_CODE, resize_string, begin=resize_address, end=resize_address)

series_list, series_items, series = (base + offset for offset in (0x2800, 0x2900, 0x2a00))
cpu.mem_write(0x78da04, pack("<I", series_list))
cpu.mem_write(series_list + 4, pack("<II", series_items, 1))
cpu.mem_write(series_items, pack("<I", series))
cpu.mem_write(series, pack("<IIII", 7, 0, 0, 0))
cpu.mem_write(rows + 0x6c, pack("<I", 7))

def replay_history(harvest, expected_label, expected_count):
    previous_totals = unpack("<II", cpu.mem_read(series + 8, 8))
    cpu.reg_write(UC_X86_REG_EBP, frame)
    cpu.reg_write(UC_X86_REG_ESP, stack)
    if harvest is None:
        cpu.reg_write(UC_X86_REG_EAX, 0)
        start = 0x6ac1a9
    else:
        cpu.mem_write(frame - 0x18, pack("<I", rows))
        cpu.mem_write(frame - 0x20, pack("<I", 1))
        cpu.mem_write(frame - 0x10, pack("<I", 0))
        cpu.mem_write(rows + 0x70, pack("<q", harvest))
        start = 0x6ac289
    cpu.emu_start(start, 0x6ac485, count=10000)
    assert cpu.reg_read(UC_X86_REG_EIP) == 0x6ac485
    text_address = pointer(rows + 0x80)
    text = bytes(cpu.mem_read(text_address, pointer(text_address - 4))).decode("gbk")
    assert (text, pointer(rows + 0x84)) == (expected_label, expected_count)
    # Even an empty reply visits the retained species and counts it in its series.
    assert unpack("<II", cpu.mem_read(series + 8, 8)) == tuple(n + 1 for n in previous_totals)

replay_history(None, "(★★★)", 9)
replay_history(0, "(★★★)", 9)
replay_history(8, "(★★☆)", 11)  # This retained species is off sale.
print("Empty and zero history retained the old label; eight harvests replaced it and added two stars.")
