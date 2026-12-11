"""Replay QQHelper's friend-land parser, empty-array marker and small-hand branch."""

from pathlib import Path
from struct import pack, unpack
import sys

root = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(root / "_pylibs"))

from unicorn import Uc, UC_ARCH_X86, UC_MODE_32, UC_HOOK_CODE
from unicorn.x86_const import (
    UC_X86_REG_EAX, UC_X86_REG_EBP, UC_X86_REG_ECX, UC_X86_REG_EDX,
    UC_X86_REG_EIP, UC_X86_REG_ESP,
)

code = (root / "_unpacked2/code.bin").read_bytes()
data = (root / "_unpacked2/data.bin").read_bytes()
ram = 0x8310000
owner, self_row, prior, value, array, land_reader, virtual = (
    ram + offset for offset in (0x100, 0x400, 0x800, 0x1000, 0x1100, 0x1200, 0x1240)
)
frame, stack, done = ram + 0x2800, ram + 0x2200, ram + 0x1300
roster, clock = ram + 0x1400, ram + 0x1500


def get(cpu, addr):
    return unpack("<I", cpu.mem_read(addr, 4))[0]


def put(cpu, addr, val):
    cpu.mem_write(addr, pack("<I", val))


def leave(cpu, stack_args=0):
    esp = cpu.reg_read(UC_X86_REG_ESP)
    cpu.reg_write(UC_X86_REG_ESP, esp + 4 + stack_args)
    cpu.reg_write(UC_X86_REG_EIP, get(cpu, esp))


def replay(reply):
    cpu = Uc(UC_ARCH_X86, UC_MODE_32)
    cpu.mem_map(0, 0x1000)
    cpu.mem_map(0x400000, 0x400000)
    cpu.mem_write(0x401000, code)
    cpu.mem_write(0x775000, data)
    cpu.mem_map(ram, 0x4000)
    cpu.mem_write(done, b"\xf4")
    cpu.mem_write(land_reader, b"\xc3")
    # The live game clock is the boundary of this isolated replay.
    clock_value = pack("<d", 45_000)
    cpu.mem_write(clock, clock_value)
    cpu.mem_write(0x6cee98, b"\xdd\x05" + pack("<I", clock) + b"\xc3")
    for addr, val in (
        (0x78dc08, self_row), (owner, virtual), (virtual, land_reader),
        (self_row + 0x134, roster), (self_row + 0x65c, 3), (roster - 4, 1), (roster, owner),
        (owner + 0xa0, prior), (owner + 0xa8, prior), (prior - 8, 2),
        (prior - 4, 3), (value, 0x5e578c), (value + 0x1c, 0x5e5641),
        (value + 0x10, array),
    ):
        put(cpu, addr, val)
    cpu.mem_write(value + 9, b"\x06" if reply == "empty" else b"\x05")
    trace = []

    def hook(machine, addr, _size, _data):
        if addr in (0x407374, 0x407300, 0x6f1f20):
            leave(machine)
        elif addr == 0x582f0c:
            trace.append(("save", get(machine, machine.reg_read(UC_X86_REG_ESP) + 12)))
            leave(machine, 16)
        elif addr == 0x6ccbd0:
            trace.append(("wait", machine.reg_read(UC_X86_REG_EDX)))
            leave(machine)
        elif addr == land_reader:
            trace.append("read")
        elif addr in (0x6f021d, 0x6f0225) and machine.reg_read(UC_X86_REG_EAX) == 0:
            trace.append(addr)
            machine.emu_stop()
        elif addr in (0x6fecc3, 0x6fecda):
            trace.append(addr)
            machine.emu_stop()

    cpu.hook_add(UC_HOOK_CODE, hook)

    def enter(addr, **registers):
        put(cpu, stack, done)
        cpu.reg_write(UC_X86_REG_ESP, stack)
        cpu.reg_write(UC_X86_REG_EBP, frame)
        cpu.reg_write(UC_X86_REG_EAX, registers.get("eax", 0))
        cpu.reg_write(UC_X86_REG_EDX, registers.get("edx", 0))
        cpu.reg_write(UC_X86_REG_ECX, 0)
        cpu.emu_start(addr, done, count=1000)

    enter(0x6f0198, eax=owner, edx=0 if reply == "missing" else value + 0x1c)
    if reply != "empty":
        assert trace == [{"missing": 0x6f021d, "wrong type": 0x6f0225}[reply]], trace
        assert get(cpu, owner + 0xa0) == get(cpu, owner + 0xa8) == prior
        return
    assert get(cpu, owner + 0xa0) == get(cpu, owner + 0xa8) == 0
    assert trace == [("save", 0x6f5320)], trace

    put(cpu, frame - 4, owner)
    cpu.mem_write(owner + 0xb0, b"\x01\x00\x01")
    cpu.mem_write(owner + 0x11f, b"\x01")
    enter(0x6eea56)
    assert cpu.mem_read(owner + 0xb0, 3) == b"\x00\x00\x00"
    assert cpu.mem_read(owner + 0x11f, 1) == b"\x00"
    assert cpu.mem_read(owner + 0xb8, 8) == clock_value

    for initialized, pending, want in ((0, 0, 0), (1, 0, 1), (1, 1, 1)):
        cpu.mem_write(self_row + 0x668, bytes([initialized]))
        cpu.mem_write(owner + 0x11f, bytes([pending]))
        enter(0x6f2e74, eax=owner)
        assert cpu.mem_read(owner + 0x11f, 1) == bytes([want])

    trace.clear()
    enter(0x7155e8, eax=self_row)
    assert trace == ["read", ("wait", 1000)], trace

    put(cpu, frame - 0x14, owner)
    trace.clear()
    enter(0x6fec99)
    assert trace == [("wait", 1000), "read", 0x6fecc3], trace
    put(cpu, owner + 0xa0, prior)
    trace.clear()
    enter(0x6fec99)
    assert trace == [0x6fecda], trace

    # The thread-pool comparator keys on the callback address, independent of its context argument.
    put(cpu, owner + 0x18, 0x7155e8)
    put(cpu, owner + 0x1c, owner)
    put(cpu, self_row + 0x1c, self_row)
    for callback, duplicate in ((0x7155e8, 1), (0x6ff0a4, 0)):
        put(cpu, self_row + 0x18, callback)
        enter(0x582f98, eax=owner, edx=self_row)
        assert cpu.reg_read(UC_X86_REG_EAX) & 0xff == duplicate


if __name__ == "__main__":
    for kind in ("empty", "missing", "wrong type"):
        replay(kind)
    print("Native land replies, timer and small-hand branches, and job comparison passed.")
