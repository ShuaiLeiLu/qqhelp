"""Replay QQHelper wish-pool requests using synthetic inputs and no networking."""

import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "_pylibs"))

from unicorn import UC_ARCH_X86, UC_HOOK_CODE, UC_MODE_32, Uc
from unicorn.x86_const import (
    UC_X86_REG_EAX, UC_X86_REG_EBP, UC_X86_REG_ECX, UC_X86_REG_EDI,
    UC_X86_REG_EDX, UC_X86_REG_EIP, UC_X86_REG_ESP,
)


CODE_BASE = 0x401000
DATA_BASE = 0x775000
STACK_BASE = 0x2000000
STACK_TOP = STACK_BASE + 0x8000
STATE = 0x3000000
RESULT = STATE + 0x1000
RECORD_ID = 0x20
DRAW_ID = 220


def new_machine():
    machine = Uc(UC_ARCH_X86, UC_MODE_32)
    machine.mem_map(0, 0x1000)  # Deliberately local stand-in for the x86 SEH chain.
    machine.mem_map(0x400000, 0x38E000)
    machine.mem_map(STACK_BASE, 0x10000)
    machine.mem_map(STATE, 0x2000)
    machine.mem_write(CODE_BASE, (ROOT / "_unpacked2/code.bin").read_bytes())
    machine.mem_write(DATA_BASE, (ROOT / "_unpacked2/data.bin").read_bytes())
    return machine


def replay_draw(caller, preexisting_id):
    machine = new_machine()

    def put32(address, value):
        machine.mem_write(address, struct.pack("<I", value))

    def read32(address):
        return struct.unpack("<I", machine.mem_read(address, 4))[0]

    def read_id(record_address):
        return struct.unpack("<q", machine.mem_read(record_address + RECORD_ID, 8))[0]

    # The two call sites push a return address and the draw routine pushes EBP.
    # Its request record starts at EBP-0x60.
    record = STACK_TOP - 8 - 0x60
    machine.mem_write(record + RECORD_ID, struct.pack("<q", preexisting_id))
    for offset in (0, 0x18, 0x40):
        put32(record + offset, 0xA5A5A5A5)
    machine.reg_write(UC_X86_REG_ESP, STACK_TOP)
    put32(0x78DC08, STATE)
    put32(0x7876F0, STATE)
    put32(STATE + 0x108, 10)
    put32(STATE + 0x18C, 30)

    observed = {}

    def trace(uc, address, _size, _context):
        if address == 0x61CF28:  # URL registration is independent of the request record.
            sp = uc.reg_read(UC_X86_REG_ESP)
            uc.reg_write(UC_X86_REG_ESP, sp + 4)
            uc.reg_write(UC_X86_REG_EIP, read32(sp))
        elif address == 0x6EBDA4:
            observed["action"] = uc.reg_read(UC_X86_REG_EDX) & 0xFFFF
            record = uc.reg_read(UC_X86_REG_ECX)
            observed["draw"] = read_id(record)
            observed["managed"] = [read32(record + offset) for offset in (0, 0x18, 0x40)]
        elif address == 0x6EBDE2:
            observed["dispatch"] = read_id(uc.reg_read(UC_X86_REG_EBP) - 0x88)
            uc.reg_write(UC_X86_REG_EIP, 0x6EBF19)  # Resume at the dispatcher's real serializer call.
        elif address == 0x6D0043:
            observed["serialize"] = read_id(uc.reg_read(UC_X86_REG_EBP) - 0x90)
            uc.reg_write(UC_X86_REG_EIP, 0x6D00F4)  # Other form fields do not supply the id.
        elif address == 0x4053CC:
            sp = uc.reg_read(UC_X86_REG_ESP)
            text_address = uc.reg_read(UC_X86_REG_EDX)
            length = uc.reg_read(UC_X86_REG_ECX)
            digits = bytes(uc.mem_read(text_address, length)).decode("ascii")
            # Adapt the original decimal output to a synthetic UTF-16 string pointer.
            uc.mem_write(RESULT, (digits + "\0").encode("utf-16-le"))
            put32(uc.reg_read(UC_X86_REG_EAX), RESULT)
            uc.reg_write(UC_X86_REG_ESP, sp + 4)
            uc.reg_write(UC_X86_REG_EIP, read32(sp))
        elif address == 0x6D0102:
            uc.reg_write(UC_X86_REG_EIP, 0x6D022E)  # Run the original action switch.
        elif address == 0x42AFA4:
            key = uc.reg_read(UC_X86_REG_EDX)
            value = uc.reg_read(UC_X86_REG_ECX)
            assert key == 0x6D23F0 and value == RESULT
            observed["field"] = bytes(uc.mem_read(key, 2)).decode("ascii")
            observed["value"] = bytes(uc.mem_read(value, 42)).decode("utf-16-le").split("\0", 1)[0]
            uc.emu_stop()

    machine.hook_add(UC_HOOK_CODE, trace)
    machine.emu_start(caller, 0, count=50_000)
    assert observed == {
        "action": DRAW_ID,
        "draw": preexisting_id,
        "managed": [0, 0, 0],
        "dispatch": preexisting_id,
        "serialize": preexisting_id,
        "field": "id",
        "value": str(preexisting_id),
    }, observed
    return observed["value"]


def replay_outer_advance(success, target, previous_exp, available):
    machine = new_machine()
    mock_home = STATE + 0x400
    mock_lookup = STATE + 0x800
    caller_frame = STACK_TOP + 0x100
    machine.reg_write(UC_X86_REG_EBP, caller_frame)
    machine.reg_write(UC_X86_REG_ESP, STACK_TOP)
    machine.reg_write(UC_X86_REG_EDI, target)
    machine.reg_write(UC_X86_REG_EAX, int(success))

    def put32(address, value):
        machine.mem_write(address, struct.pack("<I", value))

    put32(caller_frame - 0xC, mock_home)
    put32(mock_home, mock_home + 0x80)
    put32(mock_home + 0x80 + 0x34, mock_lookup)
    put32(0x78DC08, STATE)
    put32(0x7876F0, STATE)
    put32(STATE + 0x18C, available)
    requests = []

    def trace(uc, address, _size, _context):
        if address == mock_lookup:
            key = uc.reg_read(UC_X86_REG_EDX)
            assert bytes(uc.mem_read(key, 16)).decode("utf-16-le") == "star_exp"
            uc.reg_write(UC_X86_REG_EAX, previous_exp)
            uc.reg_write(UC_X86_REG_EDX, 0)
        if address in (mock_lookup, 0x61CF28):
            sp = uc.reg_read(UC_X86_REG_ESP)
            uc.reg_write(UC_X86_REG_ESP, sp + 4)
            uc.reg_write(UC_X86_REG_EIP, struct.unpack("<I", uc.mem_read(sp, 4))[0])
        elif address == 0x6EBDA4:
            action = uc.reg_read(UC_X86_REG_EDX) & 0xFFFF
            record = uc.reg_read(UC_X86_REG_ECX)
            count = struct.unpack("<q", uc.mem_read(record + 0x38, 8))[0]
            assert action == 221
            requests.append(count)
            uc.emu_stop()
        elif address in (0x6F5CA0, 0x6F7917):
            uc.emu_stop()

    machine.hook_add(UC_HOOK_CODE, trace)
    machine.emu_start(0x6F5BC3, 0, count=50_000)
    return requests


if __name__ == "__main__":
    for site in (0x6F5BB9, 0x6F5C58):
        for value in (0, 1, 0x100000007, -17):
            result = replay_draw(site, value)
            print(f"{site:#08x} with pre-existing Int64 {value} -> action 220 id={result}")
    for success, target, exp, stars, expected in (
        (True, 300, 240, 230, [60]),
        (True, 300, 210, 170, [90]),
        (True, 500, 210, 200, [99]),
        (True, 300, 200, 8, [8]),
        (False, 300, 200, 110, []),
    ):
        advances = replay_outer_advance(success, target, exp, stars)
        assert advances == expected, (success, target, exp, stars, advances)
        print(f"0x6f5bc3 after draw result {int(success)}, target {target}, exp {exp}, stars {stars} -> action 221 counts {advances}")
