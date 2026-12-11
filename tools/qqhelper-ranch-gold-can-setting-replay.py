"""Check the native hall settings, feed purchases and acceleration gates."""
import json
from contextlib import redirect_stdout
from io import StringIO
from pathlib import Path
from runpy import run_path

with redirect_stdout(StringIO()):
    runtime = run_path(str(Path(__file__).with_name("qqhelper-farm-json-level-replay.py")))

from unicorn.x86_const import UC_X86_REG_EAX, UC_X86_REG_EBX, UC_X86_REG_EDX, UC_X86_REG_EIP, UC_X86_REG_ESI, UC_X86_REG_ESP

cpu, read, write, buf, obj = (runtime[key] for key in ("cpu", "read", "write", "buf", "obj"))
settings, form, checkbox = 0x950100, 0x940000, 0x941000
write(0x950000, settings)
write(form + 0x578, checkbox)
write(form + 0x518, checkbox + 0x10)
write(form + 0x530, checkbox + 0x20)
write(checkbox, 0x942000)
write(checkbox + 0x10, 0x942000)
write(checkbox + 0x20, 0x942000)
cases = [({}, False)] + [({"JZBuyTools": value}, expected) for value, expected in (
    (False, False), (True, True), (None, False), (0, False), (-1, True), (0.4, True),
    ("", False), ("0", True), ("false", True), ([], True), ({}, True),
)]
for index, (document, expected) in enumerate(cases):
    sale_document, sale_expected = cases[(index + 3) % len(cases)]
    saved = {**document, **{"AutoSaleHigh": value for value in sale_document.values()}}
    speed_document, speed_expected = cases[(index + 6) % len(cases)]
    if speed_document:
        saved["AutoHighTool"] = speed_document["JZBuyTools"]
    raw = json.dumps(saved).encode("utf-16le")
    write(buf - 4, len(raw))
    cpu.mem_write(buf, raw + b"\0\0")
    write(obj, 0)
    runtime["call"](0x5e5b04, buf, obj)
    parsed = read(obj)
    write(settings + 4, parsed)
    cpu.reg_write(UC_X86_REG_ESI, 0x950000)
    cpu.reg_write(UC_X86_REG_EBX, form)
    cpu.reg_write(UC_X86_REG_ESP, 0x9ff000)
    for start, setter, control, checked in ((0x68cc83, 0x68cc9c, checkbox, expected),
                                            (0x68cc45, 0x68cc5e, checkbox + 0x10, sale_expected),
                                            (0x68cc64, 0x68cc7d, checkbox + 0x20, speed_expected)):
        cpu.emu_start(start, setter, count=50000)
        assert cpu.reg_read(UC_X86_REG_EIP) == setter
        assert cpu.reg_read(UC_X86_REG_EAX) == control
        assert (cpu.reg_read(UC_X86_REG_EDX) & 255) == checked, saved
    for start, enabled, skip, checked in ((0x76741b, 0x767429, 0x767451, expected),
                                         (0x6b9d57, 0x6b9d65, 0x6b9d83, expected),
                                         (0x69f7fe, 0x69f810, 0x69f8db, sale_expected),
                                         (0x6af45b, 0x6af46d, 0x6af5c6, speed_expected),
                                         (0x6af4de, 0x6af4f0, 0x6af5c6, speed_expected)):
        cpu.reg_write(UC_X86_REG_EAX, parsed)
        cpu.reg_write(UC_X86_REG_ESP, 0x9ff000)
        pc = start
        for _ in range(50000):
            cpu.emu_start(pc, 0, count=1)
            pc = cpu.reg_read(UC_X86_REG_EIP)
            if pc in (enabled, skip):
                break
        assert cpu.reg_read(UC_X86_REG_EIP) == (enabled if checked else skip), saved
print(f"{len(cases)} native setting representations matched the purchase, sale and acceleration settings and gates.")

# Start with a hungry hall slot and intercept only the purchase call.
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_EBP, UC_X86_REG_ECX

owner, slot, species = 0x960000, 0x961000, 0x962000
write(0x786530, 0x950000)
write(owner + 0x10, slot)
write(slot + 4, species)
write(species + 0x1c, 17)
cpu.mem_write(0x69fd68, b"\xc2\x04\x00")

def buy(machine, _address, _size, _data):
    currency = machine.reg_read(UC_X86_REG_ECX)
    assert machine.reg_read(UC_X86_REG_EDX) == 17
    assert read(machine.reg_read(UC_X86_REG_ESP) + 4) == 1
    requests.append(currency)
    machine.reg_write(UC_X86_REG_EAX, int(currency == 1 or coins_succeed))

cpu.hook_add(UC_HOOK_CODE, buy, begin=0x69fd68, end=0x69fd68)
for enabled, coins, coupons, coins_succeed, initial_stock, expected in (
    (True, True, True, True, 0, [5]), (True, True, True, False, 0, [5, 1]),
    ("0", "false", [], False, 0, [5, 1]), (1, "", "0", False, 0, [1]),
    (True, None, 0, False, 0, []), (False, True, True, True, 0, []),
    (True, True, True, False, 1, []),
    (True, True, True, True, -1, [5, 1]), (True, True, True, True, -2, [5, 1]),
):
    raw = json.dumps(dict(AutoFeedHigh=enabled, CoinsBuyFeed=coins, DQBuyFeed=coupons)).encode("utf-16le")
    write(buf - 4, len(raw))
    cpu.mem_write(buf, raw + b"\0\0")
    write(obj, 0)
    runtime["call"](0x5e5b04, buf, obj)
    write(settings + 4, read(obj))
    write(slot + 0x18, initial_stock)
    cpu.reg_write(UC_X86_REG_EBP, 0x980000)
    cpu.reg_write(UC_X86_REG_EBX, owner)
    cpu.reg_write(UC_X86_REG_ESI, 0)
    cpu.reg_write(UC_X86_REG_ESP, 0x9ff000)
    requests = []
    pc = 0x6af2cb
    for _ in range(50000):
        cpu.emu_start(pc, 0, count=1)
        pc = cpu.reg_read(UC_X86_REG_EIP)
        if pc in (0x6af396, 0x6af4bb):
            break
    assert pc in (0x6af396, 0x6af4bb) and requests == expected
    if pc == 0x6af396:
        cpu.emu_start(pc, 0, count=4)
        final_stock = initial_stock + sum(currency == 1 or coins_succeed for currency in expected)
        assert cpu.reg_read(UC_X86_REG_EIP) == (0x6af3a7 if final_stock > 0 else 0x6af5c6)
print("9 native hall purchase cases matched the enabled currencies, order and stock gates.")

# All three callers use the native whole-second difference and ceil routines.
from struct import pack
from unicorn.x86_const import UC_X86_REG_EDI, UC_X86_REG_FPCW

clock = 0x990000
cpu.reg_write(UC_X86_REG_FPCW, 0x1332)  # fldcw [0x775024] at 0x403478
cpu.mem_write(0x6dd1dc, b"\xdd\x05" + pack("<I", clock) + b"\xc3")
write(species + 0x18, 60)

def pasture_date(seconds):
    day, remainder = divmod(seconds + 8 * 3600, 86400)
    return pack("<d", 25569 + day + remainder / 86400)

# The recorded stamp follows the Unix-to-local conversion used by both FeedHigh and the hall home.
store_date = 0x990100
cpu.mem_write(store_date, b"\xdd\x1d" + pack("<I", slot + 0x10))  # fstp qword [slot.stamp]
def load_stamp(stamp):
    stack = 0x9ff000
    cpu.mem_write(stack, pack("<Iq", store_date, stamp))
    cpu.reg_write(UC_X86_REG_ESP, stack)
    cpu.emu_start(0x6cdb5c, store_date + 6, count=200)
    assert cpu.reg_read(UC_X86_REG_EIP) == store_date + 6

for now, offset, expected in ((1800000000.5, 1, 0), (1800000000.5, 60, 1),
                              (1800000000.5, 61, 1), (1800000000.5, 62, 2),
                              (1935770700, 61, 2), (1935770700, 121, 2)):
    cpu.mem_write(clock, pasture_date(now))
    load_stamp(int(now) + offset)
    for start, finish in ((0x6af3c8, 0x6af411), (0x6af4f0, 0x6af559), (0x6b3ec0, 0x6b3f0c)):
        write(slot + 0x1c, 0xffffffff)
        cpu.reg_write(UC_X86_REG_EBP, 0x980000)
        cpu.reg_write(UC_X86_REG_ESP, 0x9ff000)
        cpu.reg_write(UC_X86_REG_EBX, owner)
        cpu.reg_write(UC_X86_REG_ESI, 0)
        cpu.reg_write(UC_X86_REG_EDI, 0)
        cpu.emu_start(start, finish, count=10000)
        assert cpu.reg_read(UC_X86_REG_EIP) == finish
        assert read(slot + 0x1c) == expected, (now, offset, hex(start), read(slot + 0x1c))
print("18 native first-slot acceleration counts matched across timer, feeding and growing paths.")

# On a confirmed feed, the original enters the calculation without a future-date check.
# Stop before the speedup call and read the actual count passed on the stack.
for offset, expected in ((-90, 2), (-1, 1), (0, 0)):
    now = 1800000000.5
    cpu.mem_write(clock, pasture_date(now))
    load_stamp(int(now) + offset)
    write(owner + 0x110, 1)  # one available VIP use
    cpu.reg_write(UC_X86_REG_EBP, 0x980000)
    cpu.reg_write(UC_X86_REG_ESP, 0x9ff000)
    cpu.reg_write(UC_X86_REG_EBX, owner)
    cpu.reg_write(UC_X86_REG_ESI, 0)
    cpu.reg_write(UC_X86_REG_EDI, 0)
    cpu.emu_start(0x6af3c8, 0x6af447, count=10000)
    assert cpu.reg_read(UC_X86_REG_EIP) == 0x6af447
    assert read(cpu.reg_read(UC_X86_REG_ESP) + 4) == expected
print("3 native post-feed past timestamps matched the counts passed to the speedup routine.")
