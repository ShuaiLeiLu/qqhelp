"""Run both native house quote checks through the point where they submit or skip an upgrade."""
from contextlib import redirect_stdout
from io import StringIO
import json
from pathlib import Path
from runpy import run_path
from struct import pack

with redirect_stdout(StringIO()):
    runtime = run_path(str(Path(__file__).with_name("qqhelper-farm-json-level-replay.py")))
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_EBP, UC_X86_REG_ESI

cpu, write, read, call, buf, obj = (runtime[key] for key in ("cpu", "write", "read", "call", "buf", "obj"))
owner, frame = 0x930000, 0x980000
balance = 9007199254740995
cpu.mem_write(owner + 0x30, pack("<q", balance))
cpu.mem_write(owner + 0x58, pack("<q", 40))

for start, submit, skip in ((0x6a70a6, 0x6a711d, 0x6a714d), (0x6a71c2, 0x6a7239, 0x6a7269)):
    for target in (submit, skip):
        cpu.hook_add(UC_HOOK_CODE, lambda machine, *_: machine.emu_stop(), begin=target, end=target)
    for quote, expected in (
        ({"level": 40, "money": balance}, True),
        ({"level": 41, "money": balance}, False),
        ({"level": 40, "money": balance + 1}, False),
        ({"level": 40, "money": 0}, False),
        ({"level": 40, "money": -1}, False),
        ({"level": "+$28", "money": balance, "iscdtime": ""}, True),
        ({"level": 40, "money": balance, "iscdtime": "0"}, False),
        ({"level": 40, "money": balance, "iscdtime": False}, True),
        ({"level": 40, "money": balance, "iscdtime": 0.1}, False),
        ({"level": 40, "money": balance, "ecode": -7}, True),
    ):
        body = json.dumps(quote).encode("utf-16le")
        write(buf - 4, len(body))
        cpu.mem_write(buf, body + b"\0\0")
        write(obj, 0)
        call(0x5e5b04, buf, obj)
        write(frame - 8, read(obj))
        cpu.reg_write(UC_X86_REG_EBP, frame)
        cpu.reg_write(UC_X86_REG_ESI, owner)
        cpu.reg_write(runtime["SP"], 0x9ff000)
        cpu.emu_start(start, 0, count=500000)
        assert cpu.reg_read(runtime["IP"]) == (submit if expected else skip), (hex(start), quote)
print("20 native den and shed quote checks passed at the submit or skip branch.")

# The common OpenWoPe reply handler precedes the den/shed-specific log message.
write(read(0x786c48), owner)
for target in (0x6e3c84, 0x6e4087):
    cpu.hook_add(UC_HOOK_CODE, lambda machine, *_: machine.emu_stop(), begin=target, end=target)
for code, confirmed in ((1, True), ("+$1", True), (0, False), (4294967297, False)):
    body = json.dumps({"code": code, "ecode": -7, "2": {"lv": 7}, "3": {"lv": 4}}).encode("utf-16le")
    write(buf - 4, len(body))
    cpu.mem_write(buf, body + b"\0\0")
    write(obj, 0)
    call(0x5e5b04, buf, obj)
    write(frame + 8, read(obj))
    write(owner + 0xb4, 3)
    write(owner + 0xb8, 6)
    cpu.reg_write(UC_X86_REG_EBP, frame)
    cpu.reg_write(runtime["SP"], 0x9ff000)
    cpu.emu_start(0x6e3c1c, 0, count=500000)
    assert cpu.reg_read(runtime["IP"]) == (0x6e3c84 if confirmed else 0x6e4087)
    assert (read(owner + 0xb4), read(owner + 0xb8)) == ((4, 7) if confirmed else (3, 6))
print("Four native upgrade receipts verified full-width confirmation and both building writes.")
