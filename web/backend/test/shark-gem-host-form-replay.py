"""Compare ordinary farm form fields using the pinned Shark Next 6.2.7 PE offline."""
from pathlib import Path
import runpy
import struct
import sys

# Reuse 09's SHA-256 check and PE section map. The host entry point is never run.
load_image = runpy.run_path(str(Path(__file__).with_name("shark-family-tech-host-replay.py")))["load_image"]
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import (UC_X86_REG_RAX, UC_X86_REG_RCX, UC_X86_REG_RDX,
                               UC_X86_REG_R8, UC_X86_REG_R9, UC_X86_REG_RIP, UC_X86_REG_RSP)


def encode(path, fields):
    m = load_image(path)
    stack, stop = 0x110008, 0x111000
    value, leaf, keys, normalized, result = 0x112000, 0x113000, 0x114000, 0x115000, 0x116000
    # serde_json Value::Object with a single BTree leaf. Rust String = cap, ptr, len.
    m.mem_write(value, struct.pack("<QQQQ", 5, leaf, 0, len(fields)))
    m.mem_write(leaf + 0x272, struct.pack("<H", len(fields)))
    for i, (key, number) in enumerate(sorted(fields.items())):
        addr = keys + i * 64
        m.mem_write(addr, key)
        m.mem_write(leaf + 0x168 + 24 * i, struct.pack("<QQQ", len(key), addr, len(key)))
        # serde_json Null (tag 0), or Number (tag 2), nonnegative integer.
        if number is not None:
            m.mem_write(leaf + 32 * i, struct.pack("<QQQ", 2, 0, number))

    heap = 0x200000
    m.mem_map(heap, 0x20000)

    def allocator(uc, address, size, _):
        nonlocal heap
        read = uc.reg_read
        if address == 0x140001080:
            length, alignment = read(UC_X86_REG_RCX), read(UC_X86_REG_RDX)
        elif address == 0x1400010a0:
            length, alignment = read(UC_X86_REG_R9), read(UC_X86_REG_R8)
        else:
            length, alignment = 0, 1  # free
        if length:
            heap = (heap + alignment - 1) & -alignment
            assert heap + length <= 0x220000
            if address == 0x1400010a0:
                data = uc.mem_read(read(UC_X86_REG_RCX), min(length, read(UC_X86_REG_RDX)))
                uc.mem_write(heap, bytes(data))
            uc.reg_write(UC_X86_REG_RAX, heap)
            heap += length
        sp = read(UC_X86_REG_RSP)
        uc.reg_write(UC_X86_REG_RSP, sp + 8)
        uc.reg_write(UC_X86_REG_RIP, struct.unpack("<Q", uc.mem_read(sp, 8))[0])

    for entry in [0x140001080, 0x140001090, 0x1400010a0]:
        m.hook_add(UC_HOOK_CODE, allocator, begin=entry, end=entry)

    def call(entry, out, arg):
        m.mem_write(stack, struct.pack("<Q", stop))
        for reg, val in [(UC_X86_REG_RSP, stack), (UC_X86_REG_RCX, out), (UC_X86_REG_RDX, arg)]:
            m.reg_write(reg, val)
        try:
            m.emu_start(entry, stop, count=100000)
        except Exception as error:
            raise RuntimeError(f"Stopped at {m.reg_read(UC_X86_REG_RIP):#x}") from error
        assert m.reg_read(UC_X86_REG_RIP) == stop

    call(0x1415891e0, normalized, value)
    assert bytes(m.mem_read(normalized, 1)) == bytes([255])
    call(0x141589430, result, normalized + 8)
    _, ptr, length = struct.unpack("<QQQ", m.mem_read(result, 24))
    return bytes(m.mem_read(ptr, length))


if __name__ == "__main__":
    for fields, expected in [
        ({b"keep": 1, b"heroindex": None}, b"heroindex=null&keep=1"),
        ({b"keep": 1}, b"keep=1"),
        ({b"keep": 1, b"heroindex": 17}, b"heroindex=17&keep=1"),
    ]:
        actual = encode(sys.argv[1], fields)
        assert actual == expected, (actual, expected)
        print(actual.decode("ascii"))
