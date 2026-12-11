"""Replay the desktop history counter and all four gold-book chapter accumulators."""

import json
from pathlib import Path
from struct import pack, unpack
import sys

root = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(root / "_pylibs"))
from unicorn import Uc, UC_ARCH_X86, UC_MODE_32
from unicorn.x86_const import UC_X86_REG_EAX, UC_X86_REG_EBP, UC_X86_REG_EBX, UC_X86_REG_EDX, UC_X86_REG_EIP, UC_X86_REG_ESI, UC_X86_REG_ESP

code = (root / "_unpacked2/code.bin").read_bytes()
evidence = json.loads((root / "docs/evidence/QQHelper_1547_Ranch_Gold_Book_Stars.json").read_text(encoding="utf-8-sig"))
observed = evidence["data"]["normalized_result"]
offset = int(observed["address"], 16) - 0x401000
assert observed["complete"] and bytes.fromhex(observed["bytes_hex"]) == code[offset:offset + observed["returned_bytes"]]
cpu = Uc(UC_ARCH_X86, UC_MODE_32)
cpu.mem_map(0x400000, 0x400000)
cpu.mem_write(0x401000, code)
base = 0x8310000
cpu.mem_map(base, 0x4000)
record, frame = base + 0x100, base + 0x2000
cpu.reg_write(UC_X86_REG_EBP, frame)
cpu.mem_write(frame - 0x44, pack("<I", record))


def execute(start, end):
    cpu.reg_write(UC_X86_REG_EAX, record)
    cpu.reg_write(UC_X86_REG_EBX, 0)
    cpu.emu_start(start, end, count=16)
    assert cpu.reg_read(UC_X86_REG_EIP) == end


def counters(count):
    assert unpack("<i", cpu.mem_read(record + 0x84, 4))[0] == count
    for start in (0x6bb4ea, 0x6bb729, 0x6bb95c, 0x6bbb8f):
        cpu.mem_write(frame - 0x40, pack("<ii", 8, 2))
        execute(start, start + 20)
        stars, lit = unpack("<ii", cpu.mem_read(frame - 0x40, 8))
        assert (stars, lit) == ((8, 2) if count == -1 else (8 + count, 3))


if __name__ == "__main__":
    counters(0)
    execute(0x6ac40c, 0x6ac417)  # The ordinary label matched the unlit string.
    counters(-1)
    for count in range(11):
        execute(0x6ac340, 0x6ac346)  # Each filled star on each parsed history row.
        counters(count)
    print("52 native chapter sums passed across C/B/A/S, including -1, zero, and repeated star increments.")
    # HTTP transport status gate, followed independently by the outer history decode loop.
    for status in (200, 204, 206, 404, 503):
        cpu.mem_write(frame - 0x18, pack("<I", status))
        target = 0x6cd682 if status == 200 else 0x6cd53a
        cpu.emu_start(0x6cd52d, target, count=2)
        assert cpu.reg_read(UC_X86_REG_EIP) == target
    for attempt in range(1, 5):
        for decoded in (0, record):
            cpu.mem_write(frame - 12, pack("<I", decoded))
            cpu.reg_write(UC_X86_REG_EBX, attempt)
            target = 0x6ac166 if not decoded and attempt < 4 else 0x6ac19b
            cpu.emu_start(0x6ac190, target, count=4)
            assert cpu.reg_read(UC_X86_REG_EIP) == target
    print("5 transport status gates and 8 outer history retry decisions passed.")

    # Start with the Int64 returned by the code getter. Stop at the chosen
    # logging branch and resume after logging to inspect the XP call argument.
    for act, log_pc in ((1, 0x6ade4c), (2, 0x6ade62), (3, 0x6ade78)):
        for value in (1, 0, 4294967297, -1):
            cpu.reg_write(UC_X86_REG_EAX, value & 0xffffffff)
            cpu.reg_write(UC_X86_REG_EDX, (value >> 32) & 0xffffffff)
            cpu.reg_write(UC_X86_REG_ESI, act)
            stop = log_pc if value == 1 else 0x6adeb5
            cpu.emu_start(0x6ade35, stop, count=16)
            assert cpu.reg_read(UC_X86_REG_EIP) == stop
            if value == 1:
                xp_stop = 0x6adeb5 if act == 2 else 0x6ade98
                cpu.emu_start(0x6ade8c, xp_stop, count=5)
                assert cpu.reg_read(UC_X86_REG_EIP) == xp_stop
                if act != 2:
                    assert cpu.reg_read(UC_X86_REG_EDX) == 20
    print("12 native atlas share confirmation and reward branch cases passed.")

    # A single fully lit series. Replay the flag write after directory lookup,
    # the pass computing eligibility, and the decision before issuing a claim.
    directory, slots = base + 0x400, base + 0x500
    cpu.mem_write(0x78da04, pack("<I", directory))
    cpu.mem_write(directory + 4, pack("<II", slots, 1))
    cpu.mem_write(slots, pack("<I", record))
    cpu.mem_write(record + 8, pack("<iiBB", 2, 2, 0, 0))
    cpu.reg_write(UC_X86_REG_ESP, frame + 0x800)
    for occurrences, eligible in ((0, True), (0, True), (3, False), (0, False)):
        for _ in range(occurrences):
            execute(0x6ac729, 0x6ac72d)
        cpu.emu_start(0x6ac731, 0x6ac799, count=256)
        assert cpu.reg_read(UC_X86_REG_EIP) == 0x6ac799
        assert bytes(cpu.mem_read(record + 0x10, 2)) == bytes((not eligible, eligible))
        stop = 0x6ac7d9 if eligible else 0x6ac8b7
        cpu.emu_start(0x6ac7af, stop, count=64)
        assert cpu.reg_read(UC_X86_REG_EIP) == stop
    print("Four consecutive native series-list passes verified eligibility before and after list confirmation.")
