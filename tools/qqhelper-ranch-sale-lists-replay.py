"""Replay the two AllRTLClick row-transfer loops with in-memory list controls."""
import sys
from pathlib import Path
from struct import pack, unpack

root = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(root / "_pylibs"))
from unicorn import Uc, UC_ARCH_X86, UC_MODE_32, UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_EAX, UC_X86_REG_EBX, UC_X86_REG_ECX, UC_X86_REG_EDX, UC_X86_REG_EBP, UC_X86_REG_ESP, UC_X86_REG_EIP

cpu = Uc(UC_ARCH_X86, UC_MODE_32)
cpu.mem_map(0x400000, 0x400000)
cpu.mem_write(0x401000, (root / "_unpacked2/code.bin").read_bytes())
form = 0x900000
cpu.mem_map(form, 0x10000)
def put(addr, value):
    cpu.mem_write(addr, pack("<I", value))

lists = {}
for i, offset in enumerate((0x498, 0x4a0, 0x4c8, 0x4d0)):
    control = form + 0x1000 + 0x400 * i
    items = form + 0x3000 + 0x100 * i
    put(form + offset, control)
    put(control + 0x218, items)
    put(items, form + 0x4000)
    lists[items] = []
    for method in (0xc, 0x14, 0x18, 0x3c, 0x44):
        put(form + 0x4000 + method, form + 0x5000 + method)

def control_method(machine, address, size, data):
    rows = lists[cpu.reg_read(UC_X86_REG_EAX)]
    method = address - (form + 0x5000)
    index = cpu.reg_read(UC_X86_REG_EDX)
    if method == 0x14:
        cpu.reg_write(UC_X86_REG_EAX, len(rows))
    elif method == 0xc:
        put(cpu.reg_read(UC_X86_REG_ECX), rows[index][0])
    elif method == 0x18:
        cpu.reg_write(UC_X86_REG_EAX, rows[index][1])
    elif method == 0x3c:
        rows.append((index, cpu.reg_read(UC_X86_REG_ECX)))
    elif method == 0x44:
        rows.clear()
    else:
        raise AssertionError(hex(address))
    stack = cpu.reg_read(UC_X86_REG_ESP)
    cpu.reg_write(UC_X86_REG_EIP, unpack("<I", cpu.mem_read(stack, 4))[0])
    cpu.reg_write(UC_X86_REG_ESP, stack + 4)

cpu.hook_add(UC_HOOK_CODE, control_method, begin=form + 0x5000, end=form + 0x5044)
for page, end in [(0, 0x690c83), (1, 0x690d0b)]:
    for length in (0, 1, 3):
        before = [[(10, 100)], [(j + 20, j + 200) for j in range(length)],
                  [(30, 300)], [(j + 40, j + 400) for j in range(length)]]
        for target, source in zip(lists.values(), before):
            target[:] = source
        cpu.reg_write(UC_X86_REG_EAX, page)
        cpu.reg_write(UC_X86_REG_EBX, form)
        cpu.reg_write(UC_X86_REG_EBP, form + 0x8000)
        cpu.reg_write(UC_X86_REG_ESP, form + 0x9000)
        cpu.emu_start(0x690bff, end, count=500)
        assert cpu.reg_read(UC_X86_REG_EIP) == end
        expected = [rows.copy() for rows in before]
        expected[page*2].extend(expected[page*2+1])
        expected[page*2+1].clear()
        assert list(lists.values()) == expected
print("6 native AllRTLClick cases passed: both pages, 0/1/3 visible sale rows.")

enabled = {}
def set_enabled(machine, address, size, data):
    enabled[cpu.reg_read(UC_X86_REG_EAX)] = cpu.reg_read(UC_X86_REG_EDX) & 0xff
    stack = cpu.reg_read(UC_X86_REG_ESP)
    cpu.reg_write(UC_X86_REG_EIP, unpack("<I", cpu.mem_read(stack, 4))[0])
    cpu.reg_write(UC_X86_REG_ESP, stack + 4)

setter = form + 0x5064
put(form + 0x4000 + 0x64, setter)
cpu.hook_add(UC_HOOK_CODE, set_enabled, begin=setter, end=setter)
for page, entry in enumerate((0x690e80, 0x691db0)):
    buttons = []
    for i in range(4):
        button = form + 0x6000 + i * 0x20
        put(form + 0x4a4 + page * 0x30 + i * 4, button)
        put(button, form + 0x4000)
        buttons.append(button)
    keep, sale = list(lists.values())[page * 2:page * 2 + 2]
    for left, right in ((0, 0), (0, 1), (2, 0), (2, 1)):
        keep[:] = [(10, 100)] * left
        sale[:] = [(20, 200)] * right
        enabled.clear()
        cpu.reg_write(UC_X86_REG_EAX, form)
        cpu.reg_write(UC_X86_REG_ESP, form + 0x9000)
        put(form + 0x9000, 0x400000)
        cpu.emu_start(entry, 0x400000, count=180)
        assert cpu.reg_read(UC_X86_REG_EIP) == 0x400000
        assert [enabled[b] for b in buttons] == [bool(left)] * 2 + [bool(right)] * 2
print("8 native sale button enablement cases passed for product and cub lists.")
