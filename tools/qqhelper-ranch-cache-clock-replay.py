"""Replay the first-sId branch and the absolute minute calculation used for Animals revisits."""

import sys
from pathlib import Path
from struct import pack, unpack

root = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(root / "_pylibs"))
from unicorn import Uc, UC_ARCH_X86, UC_MODE_32, UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_EAX, UC_X86_REG_EBP, UC_X86_REG_EBX, UC_X86_REG_EDX, UC_X86_REG_EIP, UC_X86_REG_ESP, UC_X86_REG_FPCW
from unicorn.x86_const import UC_X86_REG_EDI, UC_X86_REG_ESI

cpu = Uc(UC_ARCH_X86, UC_MODE_32)
cpu.mem_map(0x400000, 0x400000)
cpu.mem_write(0x401000, (root / "_unpacked2/code.bin").read_bytes())
assert bytes(cpu.mem_read(0x69c7f0, 4)) == b"sId\0"
cpu.mem_map(0x8300000, 0x2000)
stack = 0x8301000
cpu.reg_write(UC_X86_REG_FPCW, 0x1332)  # fldcw [0x775024] at 0x403478 in the reconstructed PE.

for length in (1, 7, 8, 9):
    cpu.reg_write(UC_X86_REG_EAX, length)
    cpu.emu_start(0x69c6aa, 0, count=2)
    assert cpu.reg_read(UC_X86_REG_EIP) == (0x69c705 if length < 8 else 0x69c6af)


def desktop_day(seconds):
    days, remainder = divmod(seconds + 8 * 3600, 86400)
    return 25569 + days + remainder / 86400


now = 1800000000
for difference, expected in ((-7200.25, 2), (-7199.75, 1), (7199.75, 1), (7200.25, 2)):
    cpu.reg_write(UC_X86_REG_ESP, stack)
    cpu.mem_write(stack, pack("<Idd", 0x400000, desktop_day(now), desktop_day(now + difference)))
    cpu.emu_start(0x4ad508, 0x400000, count=250)
    assert cpu.reg_read(UC_X86_REG_EIP) == 0x400000
    assert (cpu.reg_read(UC_X86_REG_EDX), cpu.reg_read(UC_X86_REG_EAX)) == (0, expected)

for difference, expected in ((3601, 60), (3600, 60), (3599, 59), (-3599, 59), (-3600, 59), (-3600.5, 60)):
    cpu.reg_write(UC_X86_REG_ESP, stack)
    cpu.mem_write(stack, pack("<Idd", 0x400000, desktop_day(now), desktop_day(now + difference)))
    cpu.emu_start(0x4ad538, 0x400000, count=250)
    assert cpu.reg_read(UC_X86_REG_EIP) == 0x400000
    assert (cpu.reg_read(UC_X86_REG_EDX), cpu.reg_read(UC_X86_REG_EAX)) == (0, expected)

animal, clock = 0x8300100, 0x8300200
cpu.mem_write(0x6dd1dc, b"\xdd\x05" + pack("<I", clock) + b"\xc3")
cpu.mem_write(animal + 0x20, pack("<d", desktop_day(now + 22.75)))
cpu.reg_write(UC_X86_REG_EBX, animal)
for seconds, next_instruction in ((22, 0x69eecc), (22.749, 0x69eecc), (22.75, 0x69ee02), (23, 0x69ee02)):
    cpu.mem_write(clock, pack("<d", desktop_day(now + seconds)))
    cpu.reg_write(UC_X86_REG_ESP, stack)
    cpu.emu_start(0x69edec, 0, count=8)
    assert cpu.reg_read(UC_X86_REG_EIP) == next_instruction

# Isolate the loader loop after RecordCount (ebx = RecordCount - 1).
# Substitute only the row parser and Jet's Next. Record the actual array index passed to the parser.
frame = 0x8300800
indices = []
cpu.mem_write(0x69c280, b"\xc3")
cpu.mem_write(0x641d64, b"\xc3")
cpu.reg_write(UC_X86_REG_EBP, frame)
cpu.hook_add(UC_HOOK_CODE, lambda machine, *_: indices.append(int.from_bytes(machine.mem_read(frame - 12, 4), "little")),
             begin=0x69c280, end=0x69c280)
for rows in (1, 2, 3):
    indices.clear()
    cpu.reg_write(UC_X86_REG_EBX, rows - 1)
    cpu.reg_write(UC_X86_REG_ESP, stack)
    cpu.emu_start(0x69c6e8, 0x69be68, count=100)
    assert cpu.reg_read(UC_X86_REG_EIP) == 0x69be68 and indices == list(range(rows))

# Exercise the actual candidate-index loop. Jet stores each date independently;
# the live reader calls IncSecond on a clock value before storing the deadline.
owner, order = 0x8300300, 0x8300500
cpu.mem_write(owner + 0x68, pack("<I", animal))
cpu.mem_write(order, pack("<II", 0, 1))
cpu.mem_write(frame - 12, pack("<III", order, owner, 2))
cpu.mem_write(clock, pack("<d", desktop_day(1796723999)))
def live_day(offset):
    store, result = 0x8300600, 0x8300680
    cpu.mem_write(store, b"\xdd\x1d" + pack("<I", result))
    cpu.mem_write(stack, pack("<Iqd", store, offset, desktop_day(now)))
    cpu.reg_write(UC_X86_REG_ESP, stack)
    cpu.emu_start(0x4ad774, store + 6, count=100)
    assert cpu.reg_read(UC_X86_REG_EIP) == store + 6
    return unpack("<d", cpu.mem_read(result, 8))[0]

for first, second, expected in [
    (desktop_day(1796724000), desktop_day(1796724015), 1),
    (desktop_day(1796724000.25), desktop_day(1796724015.25), 0),
    (live_day(1), live_day(16), 1), (live_day(2), live_day(17), 0),
]:
    cpu.mem_write(animal + 0x20, pack("<d", first))
    cpu.mem_write(animal + 0x48 + 0x20, pack("<d", second))
    cpu.reg_write(UC_X86_REG_EDI, 0)
    cpu.reg_write(UC_X86_REG_ESP, stack)
    cpu.emu_start(0x69c126, 0x69c1a1, count=400)
    assert cpu.reg_read(UC_X86_REG_EIP) == 0x69c1a1 and cpu.reg_read(UC_X86_REG_EDI) == expected

# The feed handler reaches this loop after processing the reply, before reading Enter again.
for rows in (0, 1, 3):
    before = bytearray([0x55] * (3 * 0x48))
    expected = before.copy()
    for index in range(rows):
        expected[index * 0x48 + 0x10] = 0
    cpu.mem_write(animal, bytes(before))
    cpu.mem_write(owner + 0x70, pack("<i", 9))
    cpu.mem_write(animal - 4, pack("<I", rows))
    cpu.reg_write(UC_X86_REG_ESI, owner)
    cpu.reg_write(UC_X86_REG_ESP, stack)
    cpu.emu_start(0x69bc96, 0x69bcb5, count=160)
    assert cpu.reg_read(UC_X86_REG_EIP) == 0x69bcb5
    assert cpu.mem_read(animal, len(before)) == expected
    assert cpu.mem_read(owner + 0x70, 4) == pack("<i", 9)

print("4 cache admission branches, 6 minute differences, 4 fractional boundaries, 3 row traversals, 4 stage selections and 3 hunger resets passed.")

# Run the full TMCUser level calculator with the signed low dword supplied by the JSON getter.
cpu.mem_map(0, 0x1000)
for experience, level in ((-1000, 0), (199, 0), (200, 1), (375, 1), (599, 1), (600, 2),
                          (1200, 3), (2147483622, 4633), (2147483623, 1), (2147483647, 1)):
    cpu.mem_write(owner + 0x40, pack("<i", experience))
    cpu.mem_write(stack, pack("<I", 0x400000))
    cpu.reg_write(UC_X86_REG_ESP, stack)
    cpu.reg_write(UC_X86_REG_EAX, owner)
    cpu.emu_start(0x69e650, 0x400000, count=60000)
    assert cpu.reg_read(UC_X86_REG_EIP) == 0x400000
    assert unpack("<q", cpu.mem_read(owner + 0x58, 8))[0] == level, experience
print("10 native friend roster level calculations passed.")

# Enter branches on both halves of the JSON time before storing the last-read date.
for value in (0, 1, 1 << 32, -1):
    cpu.reg_write(UC_X86_REG_EAX, value & 0xffffffff)
    cpu.reg_write(UC_X86_REG_EDX, (value >> 32) & 0xffffffff)
    target = 0x69c9a9 if value else 0x69c997
    cpu.emu_start(0x69c98d, target, count=4)
    assert cpu.reg_read(UC_X86_REG_EIP) == target, value
print("4 friend Enter clock admission cases passed.")

# The Jet row reader tests the stored AnimalID before passing the species to catalog lookup.
parent = 0x8300b00
cpu.mem_write(frame + 8, pack("<I", parent))
cpu.mem_write(parent - 12, pack("<I", 1))
cpu.mem_write(order, pack("<I", owner))
cpu.mem_write(owner + 0x68, pack("<I", animal))
cpu.reg_write(UC_X86_REG_EBP, frame)
cpu.reg_write(UC_X86_REG_ESI, order)
for encoded, species, hungry in [(99999, 99999, 0), (100000, 100000, 0), (100001, 1, 1), (200001, 100001, 1)]:
    cpu.mem_write(animal + 0x10, b"\x55")
    cpu.mem_write(animal + 0x48 + 0x10, b"\0")
    cpu.mem_write(owner + 0xcc, b"\0")
    cpu.reg_write(UC_X86_REG_EAX, encoded)
    cpu.emu_start(0x69c385, 0x69c3b1, count=24)
    assert cpu.reg_read(UC_X86_REG_EIP) == 0x69c3b1 and cpu.reg_read(UC_X86_REG_EBX) == species
    assert cpu.mem_read(animal + 0x48 + 0x10, 1)[0] == cpu.mem_read(owner + 0xcc, 1)[0] == hungry
    assert cpu.mem_read(animal + 0x10, 1)[0] == 0x55
    for pending in (0, 1):
        cpu.mem_write(owner + 0x80, bytes([pending]))
        cpu.mem_write(frame - 8, pack("<I", owner))
        cpu.reg_write(UC_X86_REG_EAX, owner)
        cpu.emu_start(0x69c734, 0x69c751, count=12)
        assert cpu.reg_read(UC_X86_REG_EIP) == 0x69c751
        assert cpu.mem_read(owner + 0x80, 1)[0] == (pending and not hungry)
print("4 native Jet AnimalID hunger boundary cases passed.")

# Enter the activity predicate with its current Delphi date already on the stack.
# A null animal candidate isolates the independent TMCUser date test.
cpu.mem_write(owner + 0x84, pack("<I", 0))
for delta, active in [(0, True), (30.5, True), (-30.5, True), (31, False), (-31, False)]:
    cpu.reg_write(UC_X86_REG_EBP, frame)
    cpu.reg_write(UC_X86_REG_EBX, owner)
    cpu.reg_write(UC_X86_REG_ESP, stack)
    cpu.mem_write(stack, pack("<d", 45000))
    cpu.mem_write(owner + 0xa0, pack("<d", 45000 + delta))
    cpu.mem_write(frame - 1, b"\0")
    cpu.emu_start(0x69f134, 0x69f19a, count=500)
    assert cpu.reg_read(UC_X86_REG_EIP) == 0x69f19a
    assert cpu.mem_read(frame - 1, 1)[0] == active, delta
print("5 native friend activity-date cases passed with no animal candidate.")

# Self Enter stores the low dword of animalFood before setting its grass gate.
assert bytes(cpu.mem_read(0x6a597c, 22)).decode("utf-16le") == "animalFood\0"
cpu.mem_write(frame - 4, pack("<I", owner))
for grass, blocked in [(0, True), (4, True), (5, False), (8, False), (0xffffffff, True)]:
    cpu.reg_write(UC_X86_REG_EAX, grass)
    cpu.mem_write(owner + 0x1d0, b"\xff")
    cpu.emu_start(0x6a54ca, 0x6a54ed, count=12)
    assert cpu.reg_read(UC_X86_REG_EIP) == 0x6a54ed
    assert cpu.mem_read(owner + 0x70, 4) == pack("<I", grass)
    assert cpu.mem_read(owner + 0x1d0, 1)[0] == blocked
print("5 native self-pasture grass gate cases passed.")

# The friend timer compares *whole Delphi minutes* with five.
for offset, elapsed, allowed in [(0, 359.999, False), (0, 360, False), (0, 360.001, True),
                                 (5, 360, True), (5, 359.999, False), (0, -361, True)]:
    cpu.mem_write(frame - 4, pack("<I", owner))
    cpu.mem_write(owner + 8, pack("<d", desktop_day(now + offset)))
    cpu.mem_write(clock, pack("<d", desktop_day(now + offset + elapsed)))
    cpu.reg_write(UC_X86_REG_ESP, stack)
    end = 0x69eb0e if allowed else 0x69eafc
    cpu.emu_start(0x69eacf, end, count=300)
    assert cpu.reg_read(UC_X86_REG_EIP) == end, (offset, elapsed)
print("6 native restricted-friend timer boundary cases passed.")

# Both branches compare TMCUser's last read as a Delphi date.
for read_day in (0, 0.25 / 86400, 25568.5, desktop_day(0)):
    cpu.mem_write(owner + 0x98, pack("<d", read_day))
    cpu.mem_write(owner + 0xce, b"\0")
    cpu.mem_write(owner + 0x80, b"\0")
    cpu.emu_start(0x69efe5, 0x69f00f, count=18)
    assert cpu.mem_read(owner + 0x80, 1)[0] == (read_day == 0)
    cpu.reg_write(UC_X86_REG_EAX, owner)
    end = 0x6a446a if read_day == 0 else 0x6a44b6
    cpu.emu_start(0x6a4448, end, count=8)
    assert cpu.reg_read(UC_X86_REG_EIP) == end
print("4 native last-read dates passed for the timer and future small-hand branch.")

for read_day, expected in [(0, 0), (desktop_day(0), 0), (desktop_day(now + .25), now),
                           (desktop_day(now + .75), now + 1), (desktop_day(-72000), -72000)]:
    cpu.reg_write(UC_X86_REG_ESP, stack)
    cpu.mem_write(stack, pack("<Id", 0x400000, read_day))
    cpu.emu_start(0x6cc9f0, 0x400000, count=150)
    assert cpu.reg_read(UC_X86_REG_EIP) == 0x400000
    assert cpu.reg_read(UC_X86_REG_EAX) == expected & 0xffffffff
    assert cpu.reg_read(UC_X86_REG_EDX) == (expected >> 32) & 0xffffffff
print("5 native small-hand read timestamps converted to Unix seconds.")

cpu.mem_write(owner + 0xa0, pack("<d", 0))
cpu.mem_write(owner + 0x84, pack("<I", animal))
cpu.mem_write(clock, pack("<d", 45000))
cpu.mem_write(animal + 0x20, pack("<d", 45001))
for read_day in (0, 0.25 / 86400, desktop_day(0)):
    cpu.mem_write(owner + 0x98, pack("<d", read_day))
    cpu.reg_write(UC_X86_REG_EBP, frame)
    cpu.reg_write(UC_X86_REG_EBX, owner)
    cpu.reg_write(UC_X86_REG_ESP, stack)
    cpu.mem_write(stack, pack("<d", 45000))
    cpu.mem_write(frame - 1, b"\0")
    cpu.emu_start(0x69f134, 0x69f19a, count=500)
    assert cpu.reg_read(UC_X86_REG_EIP) == 0x69f19a
    assert cpu.mem_read(frame - 1, 1)[0] == 1
print("3 native future-stage activity checks passed independently of last-read date.")
