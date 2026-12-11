"""Replay sparse guard-wash replies through the desktop property getter and update branches."""

import sys
from pathlib import Path
from struct import pack, unpack

root = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(root / "_pylibs"))

from unicorn import Uc, UC_ARCH_X86, UC_MODE_32, UC_HOOK_CODE
from unicorn.x86_const import (
    UC_X86_REG_EAX, UC_X86_REG_EBP, UC_X86_REG_EBX, UC_X86_REG_ECX, UC_X86_REG_EDI, UC_X86_REG_EDX,
    UC_X86_REG_EIP, UC_X86_REG_ESI, UC_X86_REG_ESP,
)

code = (root / "_unpacked2/code.bin").read_bytes()
ram = 0x8310000
owner, guard, reply, child, frame, stack = (
    ram + offset for offset in (0x100, 0x600, 0x700, 0x800, 0x2800, 0x2200)
)
keys = {0x725828: "attack", 0x725840: "defend", 0x72580c: "physical"}


def put(cpu, addr, value):
    cpu.mem_write(addr, pack("<i", value))


def get(cpu, addr):
    return unpack("<i", cpu.mem_read(addr, 4))[0]


def replay(values, expect_refresh):
    cpu = Uc(UC_ARCH_X86, UC_MODE_32)
    cpu.mem_map(0, 0x1000)
    cpu.mem_map(0x400000, 0x400000)
    cpu.mem_write(0x401000, code)
    cpu.mem_map(ram, 0x4000)
    cpu.reg_write(UC_X86_REG_EBP, frame)
    cpu.reg_write(UC_X86_REG_EBX, owner)
    cpu.reg_write(UC_X86_REG_ESP, stack)
    cpu.reg_write(UC_X86_REG_ESI, 0)
    cpu.mem_write(frame - 1, b"\x01")
    for addr, value in (
        (frame - 0x10, reply + 0x1c), (owner + 0x330, guard),
        (reply + 0x1c, 0x5e5641), (child, 0x5e578c), (child + 0x1c, 0x5e5641),
        (guard + 0x20, 100), (guard + 0x24, 5), (guard + 0x28, 200),
        (guard + 0x2c, 10), (guard + 0x18, 300), (guard + 0x1c, 12),
    ):
        put(cpu, addr, value)

    def hook(machine, addr, _size, _data):
        if addr == 0x5e9c60:
            # Supply the property lookup result. The original +0x34 getter handles its type.
            key = keys[machine.reg_read(UC_X86_REG_EDX)]
            result = 0
            if key in values:
                value = values[key]
                machine.mem_write(child + 9, b"\x00" if value is None else b"\x04")
                machine.mem_write(child + 0x10, pack("<q", value or 0))
                result = child + 0x1c
            put(machine, machine.reg_read(UC_X86_REG_ECX), result)
        elif addr not in (0x407300, 0x4052dc):
            return
        esp = machine.reg_read(UC_X86_REG_ESP)
        machine.reg_write(UC_X86_REG_ESP, esp + 4)
        machine.reg_write(UC_X86_REG_EIP, get(machine, esp))

    cpu.hook_add(UC_HOOK_CODE, hook)
    cpu.emu_start(0x725197, 0x725252, count=2000)
    assert cpu.reg_read(UC_X86_REG_EIP) == 0x725252
    for key, offset, current, available in (("attack", 0x20, 100, 5), ("defend", 0x28, 200, 10), ("physical", 0x18, 300, 12)):
        delta = values.get(key) or 0
        assert get(cpu, guard + offset) == current + delta
        assert get(cpu, guard + offset + 4) == available - delta
    assert get(cpu, frame - 0x14) == 5

    cpu.emu_start(0x72548e, 0x725560, count=2000)
    assert cpu.reg_read(UC_X86_REG_EIP) == 0x725560
    assert cpu.mem_read(owner + 0x305, 1) == bytes([expect_refresh])
    assert cpu.mem_read(frame - 1, 1) == bytes([not expect_refresh])


def replay_menu(mode, repeats):
    cpu = Uc(UC_ARCH_X86, UC_MODE_32)
    cpu.mem_map(0x400000, 0x400000)
    cpu.mem_write(0x401000, code)
    cpu.mem_map(ram, 0x4000)
    pointer = ram + 0xb00
    put(cpu, pointer, owner)
    cpu.reg_write(UC_X86_REG_EDI, pointer)
    cpu.reg_write(UC_X86_REG_EBX, 2)
    cpu.reg_write(UC_X86_REG_ESI, 17)
    cpu.reg_write(UC_X86_REG_ESP, stack)
    cpu.mem_write(owner + 0x305, b"\x01")
    pending = repeats
    trace = []

    def hook(machine, addr, _size, _data):
        nonlocal pending
        if addr not in (0x72bd54, 0x726050):
            return
        assert machine.reg_read(UC_X86_REG_EAX) == owner
        esp = machine.reg_read(UC_X86_REG_ESP)
        flag = machine.mem_read(owner + 0x305, 1)[0]
        if addr == 0x72bd54:
            assert (machine.reg_read(UC_X86_REG_EDX), machine.reg_read(UC_X86_REG_ECX)) == (17, 2)
            trace.append(("wash", get(machine, esp + 4), flag))
            machine.mem_write(owner + 0x305, bytes([pending > 0]))
            pending -= 1
            machine.reg_write(UC_X86_REG_ESP, esp + 8)
        else:
            trace.append(("refresh", flag))
            machine.reg_write(UC_X86_REG_ESP, esp + 4)
        machine.reg_write(UC_X86_REG_EIP, get(machine, esp))

    cpu.hook_add(UC_HOOK_CODE, hook)
    first, last = (0x76f117, 0x76f13f) if mode == 0 else (0x76f259, 0x76f281)
    cpu.emu_start(first, last, count=1000)
    assert cpu.reg_read(UC_X86_REG_EIP) == last
    assert trace == [("wash", mode, 0), ("refresh", 1)] * repeats + [("wash", mode, 0), ("refresh", 0)]


if __name__ == "__main__":
    for fields, refresh in (
        ({"attack": 5}, False),
        ({"defend": 3, "physical": None}, True),
        ({}, True),
        ({"attack": -1, "defend": 3, "physical": 0}, False),
    ):
        replay(fields, refresh)
    for menu in (0, 1):
        for count in (0, 1, 2):
            replay_menu(menu, count)
    print("Four native guard-wash reply cases and six native menu loop cases passed.")
