"""Replay species price writes, receipt valuation and the signed addition to today's coins."""

import json
import sys
from pathlib import Path
from struct import pack, unpack

root = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(root / "_pylibs"))
from unicorn import Uc, UC_ARCH_X86, UC_MODE_32
from unicorn.x86_const import UC_X86_REG_EAX, UC_X86_REG_EBP, UC_X86_REG_EDX, UC_X86_REG_EIP, UC_X86_REG_ESP

cpu = Uc(UC_ARCH_X86, UC_MODE_32)
cpu.mem_map(0x400000, 0x400000)
code = (root / "_unpacked2/code.bin").read_bytes()
evidence = json.loads((root / "docs/evidence/QQHelper_1547_Ranch_Storage_Price.json").read_text(encoding="utf-8-sig"))
observed = evidence["data"]["normalized_result"]
offset = int(observed["address"], 16) - 0x401000
assert observed["complete"] and bytes.fromhex(observed["bytes_hex"]) == code[offset:offset + observed["returned_bytes"]]
cpu.mem_write(0x401000, code)
base = 0x8310000
cpu.mem_map(base, 0x4000)
species = base + 0x100
frame = base + 0x2000
cpu.reg_write(UC_X86_REG_EBP, frame)
cpu.reg_write(UC_X86_REG_ESP, frame - 0x100)


def execute(start, end):
    cpu.emu_start(start, end, count=50)
    assert cpu.reg_read(UC_X86_REG_EIP) == end


def storage(adult, price):
    cpu.mem_write(frame - 0x1c, pack("<I", species))
    cpu.reg_write(UC_X86_REG_EAX, price & 0xffffffff)
    if adult:
        execute(0x6a4cf1, 0x6a4cf7)
    else:
        execute(0x6a4b4d, 0x6a4b53)


def receipt(total, counts, adult):
    cpu.mem_write(frame - 0x3c, pack("<I", species))
    cpu.mem_write(frame - 0x18, bytes(8))
    for count in counts:
        if adult:
            assert count == 1
            execute(0x6e2ee5, 0x6e2f0b)
        else:
            cpu.mem_write(frame - 0x10, pack("<i", count))
            execute(0x6e2afa, 0x6e2b27)
    cpu.reg_write(UC_X86_REG_EAX, total & 0xffffffff)
    cpu.reg_write(UC_X86_REG_EDX, (total >> 32) & 0xffffffff)
    execute(0x6e4296, 0x6e42a6)
    return unpack("<q", pack("<II", cpu.reg_read(UC_X86_REG_EAX), cpu.reg_read(UC_X86_REG_EDX)))[0]


storage(True, 90)
storage(False, 7)
storage(True, 63)
assert unpack("<ii", cpu.mem_read(species + 0x1c, 8)) == (63, 7)
assert receipt(0, [1], True) == 63
assert receipt(0, [2], False) == 14
storage(True, 0)
assert unpack("<ii", cpu.mem_read(species + 0x1c, 8)) == (0, 7)
storage(True, 2147483647)
total = receipt(0, [1], True)
total = receipt(total, [1], True)
assert total == 4294967294
total = receipt(total, [1, 1], True)
assert total == 4294967292
storage(True, 4294967294)
storage(False, 2147483648)
assert receipt(total, [1], True) == 4294967290
assert receipt(0, [2, 1], False) == -2147483648
print("Native warehouse writes and receipt totals matched for ordinary, zero and signed-boundary prices.")

# 0x69414b multiplies one checked row, then sign-extends its low dword for the 64-bit display total.
cpu.mem_write(frame - 8, bytes(8))
for price, quantity, expected in ((2147483647, 1, 2147483647), (2147483647, 1, 4294967294),
                                  (2147483647, 2, 4294967292), (17, 0, 4294967292)):
    cpu.reg_write(UC_X86_REG_EAX, price)
    cpu.reg_write(UC_X86_REG_EDX, species + 8)
    cpu.mem_write(species + 8, pack("<i", quantity))
    execute(0x69414b, 0x69415a)
    assert unpack("<q", cpu.mem_read(frame - 8, 8))[0] == expected
print("4 checked-row valuation steps matched the native signed total.")
