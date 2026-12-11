"""Run the QQHelper catalog's original per-record rate calculation with synthetic quotes."""

import json
import math
import subprocess
import sys
from pathlib import Path
from struct import iter_unpack, pack, unpack

root = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(root / "_pylibs"))
from unicorn import Uc, UC_ARCH_X86, UC_MODE_32
from unicorn.x86_const import UC_X86_REG_EBP, UC_X86_REG_EBX, UC_X86_REG_EIP, UC_X86_REG_ESI, UC_X86_REG_ESP, UC_X86_REG_FPCW

cpu = Uc(UC_ARCH_X86, UC_MODE_32)
cpu.mem_map(0, 4096)
cpu.mem_map(0x400000, 0x400000)
code = (root / "_unpacked2/code.bin").read_bytes()
evidence = json.loads((root / "docs/evidence/QQHelper_1547_Ranch_Hourly_Rates.json").read_text(encoding="utf-8-sig"))
observed = evidence["data"]["normalized_result"]
offset = int(observed["address"], 16) - 0x401000
assert observed["complete"] and bytes.fromhex(observed["bytes_hex"]) == code[offset:offset + observed["returned_bytes"]]
cpu.mem_write(0x401000, code)
base = 0x8310000
cpu.mem_map(base, 0x4000)
owner, row, frame = base + 0x40, base + 0x100, base + 0x3000
cpu.mem_write(frame - 16, pack("<I", owner))
cpu.mem_write(owner + 4, pack("<I", row))
cpu.reg_write(UC_X86_REG_EBP, frame)
cpu.reg_write(UC_X86_REG_FPCW, 0x1332)


def rates(cost, adult, product, output, batches, adult_exp, product_exp, seconds, gold=False, on_sale=True):
    cpu.mem_write(row, bytes(0x90))
    for offset, value in ((0x14, cost), (0x1c, adult), (0x20, product), (0x44, output),
                          (0x40, batches), (0x24, adult_exp), (0x28, product_exp), (0x34, seconds)):
        cpu.mem_write(row + offset, pack("<i", value))
    cpu.mem_write(row + 0x49, bytes([on_sale]))
    cpu.mem_write(row + 0x88, bytes([gold]))
    cpu.reg_write(UC_X86_REG_ESP, frame - 0x200)
    cpu.emu_start(0x698915, 0x698a14, count=100)
    assert cpu.reg_read(UC_X86_REG_EIP) == 0x698a14
    return unpack("<dd", cpu.mem_read(row + 0x58, 16))


ordinary = (200, 400, 25, 3, 2, 20, 4, 28800)
assert rates(*ordinary) == (43.75, 4.75)
assert rates(*ordinary, gold=True) == (0, 0)
assert rates(*ordinary, on_sale=False) == (0, 0)
assert rates(300, 300, 2**30, 2, 1, 0, 2**31 - 5, 3600) == (-2**31, -2**31)
assert rates(300, 300, 2**30, 4, 1, 0, 5, 3600) == (0, 10)
assert rates(0, 1, 1, 1, 1, 0, 1, 7) == (7200 / 7, 21600 / 7)
for total, seconds in ((15, 30000), (18, 36000)):
    assert rates(200, 200 + total, 0, 0, 0, total, 0, seconds) == (1.8, 1.8)
assert rates(0, 101757798, 0, 0, 0, 101757798, 0, 4465783) == (82029.97610945269, 82029.97610945269)
print("9 native rate calculations passed, including an extended-precision rounding boundary.")

# Compare the stored double in each desktop ranking routine against its current best.
rank_frame, catalog_ptr = base + 0x2000, base + 0x60
cpu.mem_write(catalog_ptr, pack("<I", owner))
cpu.mem_write(rank_frame - 16, pack("<d", 1.8))
cpu.reg_write(UC_X86_REG_EBP, rank_frame)
cpu.reg_write(UC_X86_REG_EBX, 0)
cpu.reg_write(UC_X86_REG_ESI, catalog_ptr)
for start, consider, skip, offset in ((0x6a1a32, 0x6a1a4a, 0x6a1ac2, 0x58), (0x6a1bc6, 0x6a1bde, 0x6a1c56, 0x60)):
    for candidate in (math.nextafter(1.8, 0), 1.8, math.nextafter(1.8, math.inf)):
        cpu.mem_write(row + offset, pack("<d", candidate))
        end = consider if candidate > 1.8 else skip
        cpu.emu_start(start, end, count=14)
        assert cpu.reg_read(UC_X86_REG_EIP) == end
cpu.reg_write(UC_X86_REG_EBP, frame)
print("6 native comparisons passed for adjacent or equal binary64 rates.")

if "--compare-web" in sys.argv:
    # Return binary64 bytes directly so decimal formatting cannot hide a one-bit difference.
    generate = """
        import { ranchHourlyRates } from './src/workers/modules/ranchHourlyRates.ts';
        let seed = 574;
        const draw = () => seed = (Math.imul(seed, 1664525) + 1013904223) >>> 0;
        const count = 12000;
        const rows = Buffer.alloc(count * 24);
        for (let i = 0; i < count; i++) {
          const duration = draw() % 5000000 + 1;
          const total = draw() | 0;
          const rate = ranchHourlyRates({ nextTimes: [0, 0, 0, 1, 0, duration] }, {
            price: 0, productprice: total, byproductprice: 0, output: 0, harvestpExp: total, harvestbExp: 0,
          });
          rows.writeInt32LE(duration, i * 24);
          rows.writeInt32LE(total, i * 24 + 4);
          rows.writeDoubleLE(rate.moneyPerHour, i * 24 + 8);
          rows.writeDoubleLE(rate.expPerHour, i * 24 + 16);
        }
        process.stdout.write(rows);
    """
    result = subprocess.run(["node", "--import", "tsx", "--input-type=module", "-e", generate],
                            cwd=root / "web/backend", stdout=subprocess.PIPE, check=True)
    assert len(result.stdout) == 12000 * 24
    for duration, total, web_bytes in iter_unpack("<ii16s", result.stdout):
        native = rates(0, total, 0, 0, 0, total, 0, duration)
        assert pack("<dd", *native) == web_bytes, (duration, total, native)
    print("12000 signed totals and durations matched both web binary64 values.")
