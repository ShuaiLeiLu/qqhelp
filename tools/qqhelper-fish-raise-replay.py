"""Replay both desktop fish stocking loops through the next purchase calculation."""

import sys
from pathlib import Path
from struct import pack, unpack

root = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(root / "_pylibs"))

from unicorn import Uc, UC_ARCH_X86, UC_MODE_32, UC_HOOK_CODE
from unicorn.x86_const import (
    UC_X86_REG_EAX, UC_X86_REG_EBP, UC_X86_REG_EBX, UC_X86_REG_EDI,
    UC_X86_REG_EDX, UC_X86_REG_EIP, UC_X86_REG_ESI, UC_X86_REG_ESP,
)

code = (root / "_unpacked2/code.bin").read_bytes()
ram = 0x8310000
owner, bag, fish, selected, frame, stack = (
    ram + offset for offset in (0x100, 0x900, 0xa00, 0xc00, 0x2800, 0x2200)
)


def put(cpu, addr, value):
    cpu.mem_write(addr, pack("<I", value))


def get(cpu, addr):
    return unpack("<I", cpu.mem_read(addr, 4))[0]


def replay(selected_first, outcomes):
    cpu = Uc(UC_ARCH_X86, UC_MODE_32)
    cpu.mem_map(0x400000, 0x400000)
    cpu.mem_write(0x401000, code)
    cpu.mem_map(ram, 0x4000)
    cpu.reg_write(UC_X86_REG_EBP, frame)
    cpu.reg_write(UC_X86_REG_ESP, stack)
    cpu.reg_write(UC_X86_REG_EBX, 0)
    rows = [(4, 2, 2)] if selected_first else [(2, 1, 1), (108, 1, 1), (51, 2, 1)]
    for index, (fid, capacity, quantity) in enumerate(rows):
        entry = fish + index * 0x80
        put(cpu, entry, fid)
        put(cpu, entry + 0x38, capacity)
        put(cpu, bag + index * 12, entry)
        put(cpu, bag + index * 12 + 8, quantity)
    for addr, value in (
        (frame - 4, owner), (owner + 0x640, bag), (frame - 0x24, selected),
        (selected + 0x38, 2), (frame - 0x14, 6), (frame - 8, 6), (frame - 0x10, 4),
    ):
        put(cpu, addr, value)
    cpu.reg_write(UC_X86_REG_EDI, len(rows))
    cpu.reg_write(UC_X86_REG_ESI, 0)
    planned = iter(outcomes)
    raises = []

    def hook(machine, addr, _size, _data):
        if addr == 0x703a69:
            machine.reg_write(UC_X86_REG_EIP, 0x703aa1)  # Skip the log message construction.
        elif addr in (0x7041f4, 0x703368):
            if addr == 0x7041f4:
                raises.append(machine.reg_read(UC_X86_REG_EDX))
                result = next(planned)
            else:
                result = int(machine.reg_read(UC_X86_REG_EAX) == 108)
            machine.reg_write(UC_X86_REG_EAX, result)
            esp = machine.reg_read(UC_X86_REG_ESP)
            machine.reg_write(UC_X86_REG_ESP, esp + 4)
            machine.reg_write(UC_X86_REG_EIP, get(machine, esp))

    cpu.hook_add(UC_HOOK_CODE, hook)
    cpu.emu_start(0x7039af if selected_first else 0x703af5, 0x703b4c, count=1000)
    assert cpu.reg_read(UC_X86_REG_EIP) == 0x703b4c
    assert raises == ([4, 4] if selected_first else [2, 51]), raises
    assert cpu.reg_read(UC_X86_REG_EAX) == 1
    assert get(cpu, frame - 0x14) == get(cpu, frame - 8) == (2 if selected_first else 3)
    assert [get(cpu, bag + index * 12 + 8) for index in range(len(rows))] == ([0] if selected_first else [0, 1, 0])


if __name__ == "__main__":
    for first in (False, True):
        for results in ((0, 0), (0, 1), (1, 0), (1, 1)):
            replay(first, results)
    print("Eight native stock-loop cases passed for both bag branches and purchase quantity.")
