"""Inspect the original settings writer's key and value for filtered pasture sale lists."""
from contextlib import redirect_stdout
from io import StringIO
from pathlib import Path
from runpy import run_path
from struct import pack

with redirect_stdout(StringIO()):
    rt = run_path(str(Path(__file__).with_name("qqhelper-farm-json-level-replay.py")))
cpu, call, read, write, allocate = (rt[k] for k in ("cpu", "call", "read", "write", "allocate"))
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_EAX as AX, UC_X86_REG_EBX as BX, UC_X86_REG_ECX as CX, UC_X86_REG_EDX as DX, UC_X86_REG_EBP as BP, UC_X86_REG_EIP as IP, UC_X86_REG_ESP as SP

def segment(start, end):
    cpu.emu_start(start, end, count=250000)
    assert cpu.reg_read(IP) == end, hex(cpu.reg_read(IP))

form, frame, vtable = 0x950000, 0x960000, 0x970000
counts, objects = {}, {}
def compare_ascii(machine, address, size, data):
    # CompareStringA's ordering is ordinal for the decimal keys used here.
    stack = cpu.reg_read(SP)
    left = bytes(cpu.mem_read(read(stack + 12), read(stack + 16)))
    right = bytes(cpu.mem_read(read(stack + 20), read(stack + 24)))
    cpu.reg_write(AX, 2 + (left > right) - (left < right))
    cpu.reg_write(IP, read(stack))
    cpu.reg_write(SP, stack + 28)

cpu.hook_add(UC_HOOK_CODE, compare_ascii, begin=0x407de8, end=0x407de8)

# Keep the replay heap's original allocations when the Delphi string grows.
sizes = {}
def tracked_alloc(size):
    pointer = allocate(size)
    sizes[pointer] = size
    return pointer

rt["runtime"].__globals__["allocate"] = tracked_alloc
def reallocate(machine, address, size, data):
    old, length = cpu.reg_read(AX), cpu.reg_read(DX)
    pointer = tracked_alloc(length)
    cpu.mem_write(pointer, bytes(cpu.mem_read(old, min(length, sizes[old]))))
    stack = cpu.reg_read(SP)
    cpu.reg_write(AX, pointer)
    cpu.reg_write(IP, read(stack))
    cpu.reg_write(SP, stack + 4)

cpu.hook_add(UC_HOOK_CODE, reallocate, begin=read(0x77504c), end=read(0x77504c))
def control(machine, address, size, data):
    target = cpu.reg_read(AX)
    if address == vtable + 0x200:
        value = counts[target]
    else:
        value = objects[target][cpu.reg_read(DX)]
    cpu.reg_write(AX, value)
    stack = cpu.reg_read(SP)
    cpu.reg_write(IP, read(stack))
    cpu.reg_write(SP, stack + 4)

for offset, method in [(0xc8, 0x200), (0x18, 0x210)]:
    write(vtable + offset, vtable + method)
    cpu.hook_add(UC_HOOK_CODE, control, begin=vtable + method, end=vtable + method)

def save(page, sale_ids, keep_ids):
    cell, sold, kept, start, mid, cleanup, serialize, end = page
    call(0x40437c, read(0x426744), 1)
    table = cpu.reg_read(AX)
    write(cell, table)
    for key in (31, 32):
        ptr = allocate(16) + 8
        cpu.mem_write(ptr - 8, pack("<iI", -1, 2) + str(key).encode() + b"\0")
        cpu.reg_write(CX, 0x6918e8)  # sale flag "1"
        call(0x42afa4, table, ptr)
    for offset, ids in [(sold, sale_ids), (kept, keep_ids)]:
        widget, items = allocate(0x230), allocate(8)
        write(form + offset, widget)
        write(widget, vtable)
        write(widget + 0x218, items)
        write(items, vtable)
        counts[widget] = len(ids)
        objects[items] = []
        for species in ids:
            row = allocate(4)
            write(row, species)
            objects[items].append(row)
    cpu.mem_write(frame - 0x100, bytes(0x100))
    write(frame - 4, form)
    cpu.reg_write(BP, frame)
    cpu.reg_write(SP, 0x9ff000)
    segment(start, start + 0x51)
    segment(mid, cleanup)
    setting = allocate(12)
    write(read(0x786530), setting)
    write(setting + 4, setting)
    write(setting, vtable)
    segment(serialize, end)
    key, value = cpu.reg_read(DX), cpu.reg_read(CX)
    key = bytes(cpu.mem_read(key, read(key - 4))).decode("utf-16le")
    value = bytes(cpu.mem_read(value, read(value - 4))).decode("utf-16le") if value else ""
    return key, value

for page, expected_key, additions in [
    ((0x78d98c, 0x4a0, 0x498, 0x68b4f3, 0x68b566, 0x68b61b, 0x68b62f, 0x68b65b), "MC.Sale", [205, 7]),
    ((0x78d990, 0x4d0, 0x4c8, 0x68b6c6, 0x68b739, 0x68b7ee, 0x68b802, 0x68b82e), "MC.CubSale", [1605, 83]),
]:
    for visible in ([], additions):
        key, value = save(page, visible, [31])
        assert key == expected_key and value == ",".join(f"{i}=1" for i in [32, *visible]), (key, value)
        print(key, repr(value))
    key, value = save(page, [], [31, 32])
    assert (key, value) == (expected_key, "")
    print(key, repr(value))
