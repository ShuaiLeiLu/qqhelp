"""Compare the four native warehouse and cub sale log decisions for the same JSON."""
from contextlib import redirect_stdout
from io import StringIO
from pathlib import Path
from runpy import run_path
import json

with redirect_stdout(StringIO()):
    runtime = run_path(str(Path(__file__).with_name("qqhelper-farm-json-level-replay.py")))
cpu, call, read, write = (runtime[k] for k in ("cpu", "call", "read", "write"))
buf, obj = runtime["buf"], runtime["obj"]
from unicorn.x86_const import UC_X86_REG_EBP, UC_X86_REG_EIP, UC_X86_REG_ESP

frame = 0x980000
def run(start, end):
    cpu.reg_write(UC_X86_REG_EBP, frame)
    cpu.reg_write(UC_X86_REG_ESP, 0x9ff000)
    cpu.emu_start(start, end, count=250000)
    assert cpu.reg_read(UC_X86_REG_EIP) == end, (hex(start), hex(end))

cases = json.loads((Path(__file__).resolve().parents[1] / "web/backend/test/support/ranch-sale-receipts.json").read_text())
for case in cases:
    body, product, all_products, cub, all_cubs = (case[key] for key in ("body", "product", "allProducts", "cub", "allCubs"))
    raw = body.encode("utf-16le")
    write(buf - 4, len(raw))
    cpu.mem_write(buf, raw + b"\0\0")
    write(obj, 0)
    call(0x5e5b04, buf, obj)
    cpu.mem_write(frame - 0x240, bytes(0x240))
    write(frame + 8, read(obj))
    # Skip string assembly between the native getter/store and the log branch.
    run(0x6e36fc, 0x6e3728)
    run(0x6e37a1, 0x6e37a7 if product else 0x6e37be)
    run(0x6e380f, 0x6e381f)
    run(0x6e3840, 0x6e3846 if all_products else 0x6e385d)
    run(0x6e3f86, 0x6e3faf if cub else 0x6e4087)
    run(0x6e3898, 0x6e38a8)
    run(0x6e38c9, 0x6e38cf if all_cubs else 0x6e38e6)
print(f"{4 * len(cases)} native sale receipt decisions passed.")
