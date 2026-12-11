"""Replay the desktop farm and pasture post-response wait blocks without networking."""

import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "_pylibs"))

from unicorn import UC_ARCH_X86, UC_HOOK_CODE, UC_MODE_32, Uc
from unicorn.x86_const import UC_X86_REG_EAX, UC_X86_REG_EBP, UC_X86_REG_EDX, UC_X86_REG_EIP, UC_X86_REG_ESP


BRANCHES = {
    "farm": (0x6EC811, 0x6EC898, 0x6EC839, 0x786DC0, 0x78774C, 6, "<H", 1000),
    "ranch": (0x69A82A, 0x69A8AC, 0x69A84F, 0x786B80, 0x78752C, 5, "<B", 5000),
}
STACK = 0x2000000
STATE = 0x3000000
RANDOM_SEED = 0x12345678


def replay(domain, action, previous, age_ms, interleave=False):
    entry, end, comparison, slot_ptr, time_ptr, action_offset, action_format, _ = BRANCHES[domain]
    machine = Uc(UC_ARCH_X86, UC_MODE_32)
    machine.mem_map(0, 0x1000)
    machine.mem_map(0x400000, 0x38E000)
    machine.mem_map(STACK, 0x10000)
    machine.mem_map(STATE, 0x1000)
    machine.mem_write(0x401000, (ROOT / "_unpacked2/code.bin").read_bytes())
    machine.mem_write(0x775000, (ROOT / "_unpacked2/data.bin").read_bytes())

    def write_int(address, value, word="<I"):
        machine.mem_write(address, struct.pack(word, value))

    frame = STACK + 0x9000
    machine.reg_write(UC_X86_REG_EBP, frame)
    machine.reg_write(UC_X86_REG_ESP, frame - 0x400)
    write_int(frame - action_offset, action, action_format)
    write_int(slot_ptr, STATE)
    write_int(STATE, previous, action_format)
    write_int(time_ptr, STATE + 4)
    write_int(STATE + 4, 100_000)
    write_int(0x775008, RANDOM_SEED)

    waits = []
    random_calls = 0

    def trace(uc, address, _size, _context):
        nonlocal random_calls
        if address == comparison and interleave:
            write_int(STATE, action + 1, action_format)
        if address == 0x403ACC:
            random_calls += 1
        if address == 0x407FD8:
            uc.reg_write(UC_X86_REG_EAX, 100_000 + age_ms + sum(waits))
        elif address == 0x6CCBD0:
            waits.append(uc.reg_read(UC_X86_REG_EDX))
        else:
            return
        stack = uc.reg_read(UC_X86_REG_ESP)
        return_address = struct.unpack("<I", uc.mem_read(stack, 4))[0]
        uc.reg_write(UC_X86_REG_ESP, stack + 4)
        uc.reg_write(UC_X86_REG_EIP, return_address)

    machine.hook_add(UC_HOOK_CODE, trace)
    machine.emu_start(entry, end, count=10_000)
    assert machine.reg_read(UC_X86_REG_EIP) == end
    assert all(wait == 100 for wait in waits)
    return sum(waits), random_calls


if __name__ == "__main__":
    for domain, branch in BRANCHES.items():
        gap = branch[-1]
        for action, previous, age, expected in ((0, 31, 0, gap), (24, 31, 0, gap), (31, 31, gap - 1, 100), (31, 9, gap, 0)):
            result = replay(domain, action, previous, age)
            assert result == (expected, 0), result
            print(f"{domain} action={action}, previous={previous}, reply age={age}ms: wait={result[0]}ms, random=0")
        seed = (RANDOM_SEED * 0x8088405 + 1) & 0xFFFF_FFFF
        random_gap = gap + (seed * gap >> 32)
        expected = (random_gap + 99) // 100 * 100
        result = replay(domain, 24, 31, 0, interleave=True)
        assert result == (expected, 1), result
        print(f"{domain} simulated action-slot overwrite: wait={result[0]}ms, random=1")
