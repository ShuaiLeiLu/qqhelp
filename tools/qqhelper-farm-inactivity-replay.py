"""Replay the desktop inactivity-age calculation on constructed friend and land records."""

import sys
from pathlib import Path
from math import isclose
from struct import pack, unpack

root = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(root / "_pylibs"))
from unicorn import Uc, UC_ARCH_X86, UC_MODE_32
from unicorn.x86_const import UC_X86_REG_EAX, UC_X86_REG_EBP, UC_X86_REG_EDX, UC_X86_REG_EIP, UC_X86_REG_ESP, UC_X86_REG_FPCW

cpu = Uc(UC_ARCH_X86, UC_MODE_32)
cpu.mem_map(0, 0x1000)
cpu.mem_map(0x400000, 0x400000)
cpu.mem_write(0x401000, (root / "_unpacked2/code.bin").read_bytes())
cpu.mem_write(0x775000, (root / "_unpacked2/data.bin").read_bytes())
cpu.mem_map(0x900000, 0x4000)
friend, land, clock, stack = 0x900000, 0x901000, 0x902000, 0x903000
now = 46000.5  # Delphi floating-point date, expressed in days.
cpu.mem_write(clock, pack("<d", now))
cpu.mem_write(0x6cee98, b"\xdd\x05" + pack("<I", clock) + b"\xc3")  # fld clock; ret
cpu.reg_write(UC_X86_REG_FPCW, 0x1332)

cases = [
    (now, None, 0), (now - 30.75, None, 30), (now + 31, None, 31),
    (now - 4000, None, 4000), (0.0, None, 46000),
    (0.0, now - 31, 31), (now + 90, now + 29.5, 29), (now - 31, 0.0, 31),
]
for activity, maturity, expected in cases:
    cpu.mem_write(friend + 8, pack("<d", activity))
    cpu.mem_write(friend + 0xa8, pack("<I", land if maturity is not None else 0))
    if maturity is not None:
        cpu.mem_write(land + 0x50, pack("<d", maturity))
    cpu.mem_write(stack, pack("<I", 0x400000))
    cpu.reg_write(UC_X86_REG_ESP, stack)
    cpu.reg_write(UC_X86_REG_EAX, friend)
    cpu.emu_start(0x6f872c, 0x400000, count=1000)
    assert cpu.reg_read(UC_X86_REG_EIP) == 0x400000
    actual = cpu.reg_read(UC_X86_REG_EAX)
    assert actual == expected, (activity, maturity, expected, actual)
print(f"{len(cases)} native inactivity-age cases passed.")

# Start at the return from the JSON integer getter, before the application converts and stores last.
frame = stack + 0x200
cpu.mem_write(frame - 0x14, pack("<I", friend))
for last in (0, -1, 1700000000, 1800000000, 2147483648, 4294967297):
    cpu.reg_write(UC_X86_REG_ESP, stack)
    cpu.reg_write(UC_X86_REG_EBP, frame)
    cpu.reg_write(UC_X86_REG_EAX, last & 0xffffffff)
    cpu.reg_write(UC_X86_REG_EDX, (last >> 32) & 0xffffffff)
    cpu.emu_start(0x6feaa3, 0x6feab6, count=1000)
    assert cpu.reg_read(UC_X86_REG_EIP) == 0x6feab6
    stored, = unpack("<d", cpu.mem_read(friend + 8, 8))
    expected = 25569 + (last + 8 * 3600) / 86400
    assert isclose(stored, expected, rel_tol=0, abs_tol=1e-10), (last, stored, expected)
print("6 native last-to-cache conversions passed.")

# Resolve the +0x34 interface slot used at 0x6feaa0 from the shipped interface table.
def read_pointer(address):
    return unpack("<I", cpu.mem_read(address, 4))[0]


interface_table = read_pointer(0x5e5740 + 4)
method_table = read_pointer(interface_table + 20)
getter = read_pointer(method_table + 0x34)
assert getter == 0x5e5481
# Isolate the getter's null-result branch. The path resolver receives an empty
# output slot; this stub leaves it empty. This does not execute the path parser.
cpu.mem_write(0x5e9c60, b"\xc3")
cpu.mem_write(stack, pack("<I", 0x400000))
cpu.reg_write(UC_X86_REG_ESP, stack)
cpu.reg_write(UC_X86_REG_EAX, friend + 0x1c)
cpu.reg_write(UC_X86_REG_EDX, 0x6ff00c)
cpu.emu_start(getter, 0x400000, count=500)
assert cpu.reg_read(UC_X86_REG_EIP) == 0x400000
assert (cpu.reg_read(UC_X86_REG_EDX), cpu.reg_read(UC_X86_REG_EAX)) == (0, 0)
print("Native integer getter returned 64-bit zero for an unresolved path.")

# The VIP upgrade caller uses the same integer slot. Exercise its decision
# after lookup, stopping before another request or the next slot is visited.
from unicorn.x86_const import UC_X86_REG_EBX

assert bytes(cpu.mem_read(0x72c4c1, 3)) == bytes.fromhex("ff5134")
for level, attempt, next_address in (
    (0, 2, 0x72c3ab), (0, 3, 0x72c4e8), (2, 2, 0x72c3ab),
    (3, 2, 0x72c4e8), (-1, 2, 0x72c3ab), (2**32, 2, 0x72c4e8),
):
    cpu.reg_write(UC_X86_REG_EAX, level & 0xffffffff)
    cpu.reg_write(UC_X86_REG_EDX, (level >> 32) & 0xffffffff)
    cpu.reg_write(UC_X86_REG_EBX, attempt)
    cpu.emu_start(0x72c4c4, next_address, count=12)
    assert cpu.reg_read(UC_X86_REG_EIP) == next_address, (level, attempt)
print("6 native VIP upgrade decisions passed for supplied integer getter results.")
