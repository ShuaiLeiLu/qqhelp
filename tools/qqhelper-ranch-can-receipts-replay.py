"""Replay the feed handler's local stock, animal and refresh decisions."""
from contextlib import redirect_stdout
from io import StringIO
from pathlib import Path
from runpy import run_path
from struct import pack, unpack

with redirect_stdout(StringIO()):
    runtime = run_path(str(Path(__file__).with_name("qqhelper-farm-json-level-replay.py")))
cpu, call, read, write = (runtime[k] for k in ("cpu", "call", "read", "write"))
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_EBP, UC_X86_REG_EIP, UC_X86_REG_ESP

frame, owner, stock, animal, clock = 0x980000, 0x930000, 0x940000, 0x950000, 0x960000
buf, obj = runtime["buf"], runtime["obj"]
cpu.mem_write(clock, pack("<d", 46000.25))
cpu.mem_write(0x6dd1dc, b"\xdd\x05" + pack("<I", clock) + b"\xc3")
write(frame - 4, owner)
write(frame - 0x18, animal)
write(owner + 0x1c8, stock)
for body, success, handled, refresh in (
    ("{}", True, True, True), ("[]", True, True, True), ('{"code":1}', True, True, True),
    ('{"ecode":null}', True, True, True), ('{"ecode":0.5}', True, True, True),
    ('{"ecode":-0.5}', True, True, True), ('{"errorCode":-7}', True, True, True),
    ('{"ecode":-1.5}', False, False, True),
    ('{"ecode":"+$0"}', True, True, True), ('{"ecode":-50013}', False, True, False),
    ('{"ecode":4294917283}', False, False, True), ('{"ecode":-7}', False, False, True),
    ('{"errorType":"timeOut"}', True, True, True), ('{"ecode":-10000}', False, False, True),
    ('0', True, True, True), ('-1', True, True, True), ('1.5', True, True, True),
    ('true', True, True, True), ('false', True, True, True), ('null', True, True, True),
    ('"error"', True, True, True), ('""', True, True, True),
):
    raw = body.encode("utf-16le")
    write(buf - 4, len(raw))
    cpu.mem_write(buf, raw + b"\0\0")
    write(obj, 0)
    call(0x5e5b04, buf, obj)
    write(frame - 0x10, read(obj))
    write(stock + 4, 2)
    cpu.mem_write(animal + 0x38, b"\0")
    cpu.mem_write(animal + 0x20, pack("<d", 46001))
    cpu.reg_write(UC_X86_REG_EBP, frame)
    cpu.reg_write(UC_X86_REG_ESP, 0x9ff000)
    stop = 0x6a86d8 if success else 0x6a8751
    cpu.emu_start(0x6a8687, stop, count=50000)
    assert cpu.reg_read(UC_X86_REG_EIP) == stop, body
    assert read(stock + 4) == 2 - success, body
    assert unpack("<d", cpu.mem_read(animal + 0x20, 8))[0] == (46000.25 if success else 46001), body
    assert cpu.mem_read(animal + 0x38, 1)[0] == handled, body
    assert cpu.mem_read(frame - 5, 1)[0] == refresh, body
print("22 native can receipt stock, date, handled and refresh decisions passed.")

# The pasture dispatcher checks the timeout fields before delivering the receipt.
def stop_at_decision(machine, _address, _size, _data):
    machine.emu_stop()

decision_hooks = [cpu.hook_add(UC_HOOK_CODE, stop_at_decision, begin=branch, end=branch)
                  for branch in (0x69a904, 0x69a90e)]
for body, timeout in (
    ('{"errorType":"timeOut"}', True), ('{"errorType":"timeout"}', False),
    ('{"errorType":"TIMEOUT"}', False), ('{"errorCode":-10000}', False),
    ('{"ecode":"-$2710"}', True), ('{"ecode":-9999.5}', True),
    ('{"ecode":4294957296}', False), ('{"ecode":0}', False),
    ('0', False), ('-1', False), ('1.5', False), ('true', False), ('false', False),
    ('null', False), ('"error"', False), ('""', False),
):
    raw = body.encode("utf-16le")
    write(buf - 4, len(raw))
    cpu.mem_write(buf, raw + b"\0\0")
    write(obj, 0)
    call(0x5e5b04, buf, obj)
    write(frame - 0x18, read(obj))
    write(frame - 0x184, 0)
    cpu.reg_write(UC_X86_REG_EBP, frame)
    cpu.reg_write(UC_X86_REG_ESP, 0x9ff000)
    # Stop at the retry-count check or at the normal receipt branch.
    expected = 0x69a904 if timeout else 0x69a90e
    cpu.emu_start(0x69a8c0, 0, count=50000)
    assert cpu.reg_read(UC_X86_REG_EIP) == expected, body
print("16 native pasture timeout field comparisons passed.")
for hook in decision_hooks:
    cpu.hook_del(hook)
write(frame - 0x1c, 0)
for attempt in range(1, 5):
    cpu.emu_start(0x69a215, 0, count=3)
    assert read(frame - 0x1c) == attempt
    assert cpu.reg_read(UC_X86_REG_EIP) == (0x69a22d if attempt == 1 else 0x69a21e)
    if attempt > 1:
        cpu.emu_start(0x69a21e, 0x69a228, count=2)
        assert cpu.reg_read(runtime["DX"]) == 1000
    cpu.emu_start(0x69a904, 0, count=2)
    assert cpu.reg_read(UC_X86_REG_EIP) == (0x69a207 if attempt < 4 else 0x69a90e)
print("Native pasture dispatch verified four attempts and three 1000 ms waits.")

# After attempt four the dispatcher copies the last body back to the feed caller.
incoming, outgoing = 0x970810, 0x971000
for body in ('{"errorType":"timeOut"}', '{"ecode":-10000}'):
    raw = body.encode("utf-16le")
    write(buf - 4, len(raw))
    cpu.mem_write(buf, raw + b"\0\0")
    write(obj, 0)
    call(0x5e5b04, buf, obj)
    write(frame - 0x18, read(obj))
    write(frame - 0x188, 0)
    write(frame - 0x1c, 4)
    write(incoming - 8, -1)
    write(incoming - 4, len(body))
    cpu.mem_write(incoming, body.encode() + b"\0")
    write(frame - 0x14, incoming)
    write(outgoing, 0)
    write(frame + 8, outgoing)
    cpu.reg_write(UC_X86_REG_EBP, frame)
    cpu.reg_write(UC_X86_REG_ESP, 0x9ff000)
    cpu.emu_start(0x69a904, 0x69ab73, count=50000)
    assert cpu.reg_read(UC_X86_REG_EIP) == 0x69ab73
    assert bytes(cpu.mem_read(read(outgoing), len(body))) == body.encode()
print("Native exhausted timeout bodies returned intact for feed receipt handling.")

# Exercise the original signed conversion and intercept the two form setters
# in action 94. Supply the caller's serial string and selected tool dword.
from unicorn.x86_const import UC_X86_REG_ESI
fields = {}
def capture_field(machine, address, size, data):
    def ansi(ptr):
        return bytes(machine.mem_read(ptr, read(ptr - 4))).decode("ascii")
    fields[ansi(machine.reg_read(runtime["DX"]))] = ansi(machine.reg_read(runtime["CX"]))

cpu.mem_write(0x42afa4, b"\xc3")
cpu.hook_add(UC_HOOK_CODE, capture_field, begin=0x42afa4, end=0x42afa4)
serial = 0x970010
write(serial - 8, -1)
write(serial - 4, 2)
cpu.mem_write(serial, b"12\0")
for tool_id in (0, -1):
    cpu.mem_write(frame - 0x60, bytes(0x60))
    write(frame - 0x50, serial)
    write(frame - 0x4c, tool_id)
    cpu.reg_write(UC_X86_REG_ESI, owner)
    fields.clear()
    for start, end in ((0x6e0df2, 0x6e0e08), (0x6e1d78, 0x6e1d96)):
        cpu.reg_write(UC_X86_REG_ESP, 0x9ff000)
        cpu.emu_start(start, end, count=5000)
        assert cpu.reg_read(UC_X86_REG_EIP) == end
    assert fields == {"tid": str(tool_id), "serial": "12"}, fields
print("2 native signed can ID form encodings passed.")

# Two occupied rows share serial 4. The timer passed the byte from the second row.
write(owner + 0x68, animal)
write(animal - 4, 2)
for row in (animal, animal + 0x48):
    cpu.mem_write(row, b"\x04")
    cpu.mem_write(row + 0x20, pack("<d", 46001))
    cpu.mem_write(row + 0x38, b"\0")
call(0x69f1d8, owner, 4)
recipient = cpu.reg_read(runtime["AX"])
assert recipient == animal

# Select the first bag entry when preparing the request, the second before receipt.
cpu.reg_write(UC_X86_REG_EBP, frame)
write(frame - 4, owner)
write(frame - 0x18, recipient)
write(owner + 0x1c8, stock)
for index in (0, 1):
    tool = stock + 0x100 + index * 16
    write(stock + index * 8, tool)
    write(tool, index + 1)
    write(stock + index * 8 + 4, 3)
write(owner + 0x1cc, 0)
cpu.emu_start(0x6a861f, 0x6a8639, count=12)
assert read(frame - 0x3c) == 1
write(owner + 0x1cc, 1)
cpu.emu_start(0x6a86aa, 0x6a86d8, count=30)
assert cpu.reg_read(UC_X86_REG_EIP) == 0x6a86d8
assert [read(stock + offset) for offset in (4, 12)] == [3, 2]
assert unpack("<d", cpu.mem_read(animal + 0x20, 8))[0] == 46000.25
assert unpack("<d", cpu.mem_read(animal + 0x48 + 0x20, 8))[0] == 46001
assert [cpu.mem_read(row + 0x38, 1)[0] for row in (animal, animal + 0x48)] == [1, 0]
print("Native feed retained the first matching animal and used the updated bag selection on receipt.")
