"""Observe form setter arguments for farm actions with unresolved endpoints."""

import sys
from pathlib import Path
from struct import pack, unpack

root = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(root / "_pylibs"))
from unicorn import Uc, UC_ARCH_X86, UC_MODE_32
from unicorn.x86_const import UC_X86_REG_EAX, UC_X86_REG_EBP, UC_X86_REG_EBX, UC_X86_REG_ECX, UC_X86_REG_EDX, UC_X86_REG_EIP, UC_X86_REG_ESP

cpu = Uc(UC_ARCH_X86, UC_MODE_32)
cpu.mem_map(0x400000, 0x400000)
cpu.mem_write(0x401000, (root / "_unpacked2/code.bin").read_bytes())
cpu.mem_map(0x900000, 0x2000)


def dword(address):
    return unpack("<I", cpu.mem_read(address, 4))[0]


def ansi(address):
    return bytes(cpu.mem_read(address, dword(address - 4))).decode("ascii")


form_slot, form, stack = 0x900000, 0x900100, 0x901000
cpu.mem_write(form_slot, pack("<I", form))
cpu.reg_write(UC_X86_REG_EBX, form_slot)
frame = 0x900800
cpu.reg_write(UC_X86_REG_EBP, frame)
for offset, address, data in [(-0x30, 0x900200, b"17"), (-0x2c, 0x900300, b"12,34")]:
    cpu.mem_write(address - 4, pack("<I", len(data)) + data + b"\0")
    cpu.mem_write(frame + offset, pack("<I", address))

common_tail = 0x6d20e1
setter = 0x42afa4
for action, expected in {
    23: [], 51: [("params", ",".join(map(str, range(1, 21))))], 105: [],
    211: [("id", "17")], 212: [], 246: [], 263: [],
    264: [("place", None), ("ids", "12,34"), ("op", "1")],
    265: [("place", None), ("ids", "12,34"), ("op", "3")],
}.items():
    cpu.reg_write(UC_X86_REG_EAX, action)
    cpu.reg_write(UC_X86_REG_ESP, stack)
    cursor = 0x6d0231
    writes = []
    for _ in range(64):
        if cursor == common_tail:
            break
        if cursor == setter:
            assert cpu.reg_read(UC_X86_REG_EAX) == form
            key = ansi(cpu.reg_read(UC_X86_REG_EDX))
            value = cpu.reg_read(UC_X86_REG_ECX)
            writes.append((key, ansi(value) if value else None))
            sp = cpu.reg_read(UC_X86_REG_ESP)
            cursor = dword(sp)
            cpu.reg_write(UC_X86_REG_ESP, sp + 4)
        else:
            cpu.emu_start(cursor, common_tail, count=1)
            cursor = cpu.reg_read(UC_X86_REG_EIP)
    assert cursor == common_tail and writes == expected, (action, cursor, writes)
    print(action, writes)
