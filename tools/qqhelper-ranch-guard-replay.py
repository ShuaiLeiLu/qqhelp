"""Run consecutive guard lookups against the same native pasture object."""
from contextlib import redirect_stdout
from io import StringIO
from pathlib import Path
from runpy import run_path

with redirect_stdout(StringIO()):
    runtime = run_path(str(Path(__file__).with_name("qqhelper-farm-json-level-replay.py")))
cpu, call, read, write = (runtime[key] for key in ("cpu", "call", "read", "write"))
from unicorn.x86_const import UC_X86_REG_FPCW
cpu.reg_write(UC_X86_REG_FPCW, 0x1332)  # Delphi startup loads this control word at 0x403478.
buf, obj, output = (runtime[key] for key in ("buf", "obj", "output"))
owner = 0x980000
for body, present, name, strike in [
    ('{"guard":{"name":"first","striketime":7}}', True, b"first", 7),
    ('{}', False, b"first", 7),
    ('{"guard":null}', True, b"", 0),
    ('{"guard":{"name":"second","striketime":2}}', True, b"second", 2),
    ('{"guard":{}}', True, b"", 0),
    ('{"guard":"none"}', True, b"", 0),
    ('{"guard":{"name":9007199254740993}}', True, b"9007199254740993", 0),
    ('{"guard":{"name":-0.5}}', True, b"-0", 0),
    ('{"guard":{"name":0.000001}}', True, b"1E-6", 0),
]:
    raw = body.encode("utf-16le")
    write(buf - 4, len(raw))
    cpu.mem_write(buf, raw + b"\0\0")
    write(obj, 0)
    call(0x5e5b04, buf, obj)
    interface = read(obj)
    write(output, 0)
    cpu.reg_write(runtime["CX"], output)
    call(read(read(interface) + 0x24), interface, 0x6a59e8)
    guard = read(output)
    assert bool(guard) == present, body
    call(0x69e218, owner, guard)
    pointer = read(owner + 0x8c)
    actual = bytes(cpu.mem_read(pointer, read(pointer - 4))) if pointer else b""
    assert (actual, read(owner + 0x90)) == (name, strike), (body, actual, read(owner + 0x90))
print("9 consecutive native guard lookup and update cases passed.")
