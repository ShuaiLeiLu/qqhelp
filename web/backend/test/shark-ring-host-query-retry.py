"""Exercise only the request options parser and retry controller of the pinned host PE."""
import runpy
import struct
import sys
from pathlib import Path

load_image = runpy.run_path(str(Path(__file__).with_name("shark-family-tech-host-replay.py")))["load_image"]
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import (
    UC_X86_REG_RAX, UC_X86_REG_RBP, UC_X86_REG_RCX,
    UC_X86_REG_RDX, UC_X86_REG_RIP, UC_X86_REG_RSP, UC_X86_REG_R8, UC_X86_REG_R13,
    UC_X86_REG_R14, UC_X86_REG_XMM0,
)

STACK, FRAME, STATE, ARG, NODE, RESPONSE, REPLY_NODE = (
    0x110008, 0x104000, 0x106000, 0x108000, 0x108100, 0x10a000, 0x10a100)
STOP = 0x111000


def word(machine, address):
    return int.from_bytes(machine.mem_read(address, 8), "little")


def put(machine, address, value):
    machine.mem_write(address, struct.pack("<Q", value))


def object_value(machine, node, values):
    """One serde_json object, a leaf containing sorted string keys and 32-byte Values."""
    for i, (key, value) in enumerate(sorted(values.items())):
        key_address = node + 0x400 + i * 0x40
        machine.mem_write(key_address, key.encode())
        machine.mem_write(node + 0x168 + i * 24, struct.pack("<QQQ", len(key), key_address, len(key)))
        machine.mem_write(node + i * 32, value.ljust(32, b"\0"))
    machine.mem_write(node + 0x272, struct.pack("<H", len(values)))
    return struct.pack("<4Q", 5, node, 0, len(values))


def number(n):
    return struct.pack("<QQq", 2, int(n < 0), n)


def replay(machine, budget, codes):
    machine.mem_write(0x100000, bytes(0x20000))
    url = b"{!nc}query"
    machine.mem_write(0x109900, url)
    machine.mem_write(0x109950, b"2245001")
    data = object_value(machine, 0x109000, {"act": struct.pack("<4Q", 3, 7, 0x109950, 7)})
    keys = {"data": data, "url": struct.pack("<4Q", 3, len(url), 0x109900, len(url))}
    if budget is not None:
        keys["retryCount"] = number(budget)
    machine.mem_write(ARG, object_value(machine, NODE, keys))
    put(machine, STACK, STOP)
    reg = machine.reg_write
    reg(UC_X86_REG_RSP, STACK)
    reg(UC_X86_REG_RCX, FRAME + 0x5a0)
    reg(UC_X86_REG_RDX, ARG + 8)
    reg(UC_X86_REG_R8, 0)

    def parser_stub(u, address, _size, _data):
        if address == 0x1421e06c0:  # memcmp on two field names
            n = u.reg_read(UC_X86_REG_R8)
            left = bytes(u.mem_read(u.reg_read(UC_X86_REG_RCX), n))
            right = bytes(u.mem_read(u.reg_read(UC_X86_REG_RDX), n))
            result = (left > right) - (left < right)
        elif address == 0x140001080:  # space for the default success-code vector
            assert u.reg_read(UC_X86_REG_RCX) == 8
            result = 0x109a00
        elif address == 0x1421dfb67:  # imported ceil; all fixture inputs here are integers
            bits = u.reg_read(UC_X86_REG_XMM0) & ((1 << 64) - 1)
            assert struct.unpack("<d", struct.pack("<Q", bits))[0].is_integer()
            result = 0
        else:  # allocator preamble; no OS or runtime initialization
            result = 0
        rsp = u.reg_read(UC_X86_REG_RSP)
        reg(UC_X86_REG_RAX, result & ((1 << 64) - 1))
        reg(UC_X86_REG_RIP, word(u, rsp))
        reg(UC_X86_REG_RSP, rsp + 8)

    hooks = [machine.hook_add(UC_HOOK_CODE, parser_stub, begin=a, end=a)
             for a in (0x140001080, 0x1400010c0, 0x1421e06c0, 0x1421dfb67)]
    try:
        machine.emu_start(0x141578470, STOP, count=10000)
        assert machine.reg_read(UC_X86_REG_RIP) == STOP
        # Resume the caller immediately after parsing; let it copy the result into its frame.
        reg(UC_X86_REG_RBP, FRAME)
        put(machine, FRAME + 0x9f0, STATE)
        machine.emu_start(0x1415c8b6d, 0x1415c8c7f, count=100)
        assert machine.reg_read(UC_X86_REG_RIP) == 0x1415c8c7f
        limit = word(machine, STATE + 0x160)
        assert limit == (budget or 0)
        reg(UC_X86_REG_R13, STATE)
        attempts = []
        # Each attempt yields a synthetic normalized HTTP 200 response. The host
        # evaluates __status__, ecode, and its default success-code list itself.
        def intercept(u, address, _size, _data):
            if address == 0x1415ca5f5:
                attempts.append(word(u, STATE + 0x1d8))
                assert len(attempts) <= len(codes), attempts
                v = object_value(u, REPLY_NODE, {"__status__": number(200), "ecode": number(codes[len(attempts) - 1])})
                u.mem_write(RESPONSE, v)
                put(u, FRAME + 0x9e8, RESPONSE)
                put(u, FRAME + 0x990, 0xfffffffffffffff8)
                reg(UC_X86_REG_R14, RESPONSE)
                reg(UC_X86_REG_RIP, 0x1415cacdf)
            elif address == 0x1415cb1dc:  # complete the retry delay immediately
                reg(UC_X86_REG_RIP, 0x1415cb407)
            else:
                u.emu_stop()
        for a in (0x1415ca5f5, 0x1415cb1dc, 0x1415cb98c, 0x1415cb994):
            hooks.append(machine.hook_add(UC_HOOK_CODE, intercept, begin=a, end=a))
        machine.emu_start(0x1415c8245, STOP, count=10000)
        assert machine.reg_read(UC_X86_REG_RIP) in (0x1415cb98c, 0x1415cb994)
        return attempts
    finally:
        for hook in hooks:
            machine.hook_del(hook)


if __name__ == "__main__":
    machine = load_image(sys.argv[1])
    for budget, replies in [(None, [-10000]), (0, [-10000]), (1, [-10000, 0]),
                            (3, [0]), (3, [-10000, 0]), (3, [-10000] * 3 + [0]),
                            (3, [-10000] * 4)]:
        attempts = replay(machine, budget, replies)
        assert attempts == list(range(len(replies))), (budget, replies, attempts)
        print(f"retryCount={budget}, ecode={replies}: attempts={attempts}")
