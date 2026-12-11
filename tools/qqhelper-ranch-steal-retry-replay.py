"""Check friend product retry and wait decisions using the original JSON getter and branches."""
from contextlib import redirect_stdout
from io import StringIO
from pathlib import Path
from runpy import run_path

with redirect_stdout(StringIO()):
    runtime = run_path(str(Path(__file__).with_name("qqhelper-farm-json-level-replay.py")))
cpu, call, read, write = (runtime[key] for key in ("cpu", "call", "read", "write"))
buf, obj = runtime["buf"], runtime["obj"]
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_EBP, UC_X86_REG_EBX, UC_X86_REG_EIP, UC_X86_REG_ESP

frame = 0x981000
retry, wait, done = 0x69cf53, 0x69cfe3, 0x69cff1
for target in (retry, wait, done):
    cpu.hook_add(UC_HOOK_CODE, lambda machine, *_: machine.emu_stop(), begin=target, end=target)

cases = [
    ('{}', 1, done),
    ('{"ecode":0}', 1, done),
    ('{"ecode":"+$100000000"}', 1, retry),
    ('{"ecode":"+$100000000"}', 2, done),
    ('{"ecode":"-$4e20"}', 1, retry),
    ('{"ecode":"-$4e20"}', 2, wait),
    ('{"ecode":4294947296}', 2, done),
    ('{"ecode":-10000}', 2, done),
    ('{"errorCode":-20000}', 1, done),
    ('{"errorCode":-10000}', 1, wait),
    ('{"errorCode":"-$2afe"}', 1, wait),
    ('{"errorCode":4294956290}', 1, done),
]
for body, attempt, expected in cases:
    raw = body.encode("utf-16le")
    write(buf - 4, len(raw))
    cpu.mem_write(buf, raw + b"\0\0")
    write(obj, 0)
    call(0x5e5b04, buf, obj)
    write(frame - 8, read(obj))
    cpu.reg_write(UC_X86_REG_EBP, frame)
    cpu.reg_write(UC_X86_REG_ESP, 0x9ff000)
    cpu.reg_write(UC_X86_REG_EBX, attempt)
    cpu.emu_start(0x69cf7c, 0x400000, count=250000)
    assert cpu.reg_read(UC_X86_REG_EIP) == expected, (body, attempt)
print(f"{len(cases)} native friend product retry and wait decisions passed.")
