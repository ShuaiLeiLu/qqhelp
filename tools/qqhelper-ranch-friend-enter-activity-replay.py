"""Watch the two adjacent native friend dates while processing an Enter reply."""
from contextlib import redirect_stdout
from io import StringIO
import json
from pathlib import Path
from runpy import run_path
from struct import pack, unpack

with redirect_stdout(StringIO()):
    runtime = run_path(str(Path(__file__).with_name("qqhelper-farm-json-level-replay.py")))
cpu, call, read, write = (runtime[key] for key in ("cpu", "call", "read", "write"))
from unicorn import UC_HOOK_CODE, UC_HOOK_MEM_WRITE
from unicorn.x86_const import UC_X86_REG_EBP, UC_X86_REG_EBX, UC_X86_REG_EDI, UC_X86_REG_EIP, UC_X86_REG_ESI, UC_X86_REG_ESP, UC_X86_REG_FPCW

owner, frame, clock = 0x930000, 0x980000, 0x940000
buf, obj = runtime["buf"], runtime["obj"]
# Supply a deterministic local ranch clock in ST(0). Keep the JSON getters,
# level calculation and Enter stores from the executable.
cpu.mem_write(clock, pack("<d", 46000.25))
cpu.mem_write(0x6dd1dc, b"\xdd\x05" + pack("<I", clock) + b"\xc3")
# The animal parser posts a separate cache task. Exercise the synchronous
# reply handler without running the desktop queue or accessing Jet.
cpu.mem_write(0x582f0c, b"\xc2\x10\x00")
queued = []
def capture_task(machine, address, size, data):
    sp = machine.reg_read(UC_X86_REG_ESP)
    queued.append((read(sp + 12), read(sp + 16)))
cpu.hook_add(UC_HOOK_CODE, capture_task, begin=0x582f0c, end=0x582f0c)
writes = []
def record(machine, access, address, size, value, data):
    writes.append((machine.reg_read(UC_X86_REG_EIP), address - owner, size))
cpu.hook_add(UC_HOOK_MEM_WRITE, record, begin=owner + 0x98, end=owner + 0xa7)

catalog, catalog_row = 0x955000, 0x956010
write(read(0x7871f4), catalog)
write(catalog + 4, catalog_row)
write(catalog_row - 4, 1)
write(catalog_row, 21)
cpu.reg_write(UC_X86_REG_FPCW, 0x1332)
fed_slots = []
def capture_feed(machine, address, size, data):
    fed_slots.append(machine.reg_read(runtime["DX"]))
cpu.mem_write(0x6a8474, b"\x31\xc0\xc3")
cpu.hook_add(UC_HOOK_CODE, capture_feed, begin=0x6a8474, end=0x6a8474)
animal_reply = {"buyTime": 1760000000, "serial": 3, "cId": 21, "status": 2,
                "statusNext": 3, "growTime": 10, "growTimeNext": 90}
settings = 0x958800
raw_settings = "{}".encode("utf-16le")
write(buf - 4, len(raw_settings))
cpu.mem_write(buf, raw_settings + b"\0\0")
call(0x5e5b04, buf, settings + 4)
write(read(0x786530), settings)
friend_vtable = read(0x699f08)
assert read(friend_vtable + 4) == 0x69b8b0
friend_actions = []
def note_action(machine, address, size, data):
    friend_actions.append(address)
for entry in (0x69b8b0, 0x69b2a0, 0x69cd64):
    cpu.hook_add(UC_HOOK_CODE, note_action, begin=entry, end=entry)
cpu.mem_write(0x69cd64, b"\x31\xc0\xc3")  # Simulate a dispatched post with no reward.
for timestamp, herd in ((None, []), (0, []), (1780000000, []),
                        (1780000000, [{"buyTime": 0}, animal_reply]),
                        (1780000000, [{k: v for k, v in animal_reply.items() if k != "growTimeNext"}]),
                        (1 << 32, [])):
    reply = {"serverTime": {"time": timestamp}, "user": {"exp": 600, "last": 1780000001},
             "last": 1780000002, "lastUpdate": 1780000003, "goldDiamond": 19,
             "animalFood": 7, "items": {"2": {"lv": 2}, "3": {"lv": 5}},
             "badinfo": [{}, {}], "animal": herd, "stealflag": {}, "guard": []}
    if timestamp == 1780000000 and not herd:
        reply.update(ecode=-7, code=0)
    if timestamp is None:
        del reply["serverTime"]
    raw = json.dumps(reply).encode("utf-16le")
    write(buf - 4, len(raw))
    cpu.mem_write(buf, raw + b"\0\0")
    write(obj, 0)
    call(0x5e5b04, buf, obj)
    cpu.mem_write(owner, bytes(0xd0))
    write(owner, friend_vtable)
    cpu.mem_write(owner + 0x98, pack("<dd", 43000.5, 44000.75))
    cpu.mem_write(frame - 0x90, bytes(0x90))
    write(frame - 4, owner)
    write(frame - 12, read(obj))
    writes.clear()
    queued.clear()
    cpu.reg_write(UC_X86_REG_EBP, frame)
    cpu.reg_write(UC_X86_REG_ESP, 0x9ff000)
    friend_actions.clear()
    stop = 0x69cab6 if timestamp else 0x69c997
    cpu.emu_start(0x69c980, stop, count=1000000)
    assert cpu.reg_read(UC_X86_REG_EIP) == stop
    assert friend_actions == ([0x69b8b0, 0x69b2a0] if timestamp else [])
    assert unpack("<dd", cpu.mem_read(owner + 0x98, 16)) == (46000.25 if timestamp else 43000.5, 44000.75)
    assert {pc for pc, _, _ in writes} == ({0x69c9b6} if timestamp else set())
    assert read(owner + 0x40) == (600 if timestamp else 0)
    assert read(owner + 0x70) == (7 if timestamp else 0)
    assert (read(owner + 0xb4), read(owner + 0xb8)) == ((2, 5) if timestamp else (0, 0))
    assert queued == ([(0x69d418, owner)] if timestamp else [])
    if herd:
        animal = read(owner + 0x68)
        assert read(animal - 4) == 1 and read(animal + 4) == catalog_row
        assert bytes(cpu.mem_read(animal, 1)) == b"\x03"
        assert bytes(cpu.mem_read(animal + 8, 2)) == b"\x01\x03"
        assert read(owner + 0x84) == animal
        expected_day = 46000.25 + herd[-1].get("growTimeNext", 0) / 86400
        assert unpack("<d", cpu.mem_read(animal + 0x20, 8))[0] == expected_day
        assert unpack("<d", cpu.mem_read(animal + 0x40, 8))[0] == 46000.25
        if "growTimeNext" in herd[-1]:
            previous_settings = read(settings + 4)
            post_settings = '{"FriendPost":true}'.encode("utf-16le")
            write(buf - 4, len(post_settings))
            cpu.mem_write(buf, post_settings + b"\0\0")
            call(0x5e5b04, buf, settings + 8)
            write(settings + 4, read(settings + 8))
            cpu.mem_write(animal + 8, b"\x03")
            friend_actions.clear()
            writes.clear()
            call(read(friend_vtable + 4), owner, 0)
            assert friend_actions == [0x69b8b0, 0x69cd64, 0x69b2a0]
            assert bytes(cpu.mem_read(animal + 8, 2)) == b"\x04\x03"
            assert unpack("<d", cpu.mem_read(animal + 0x20, 8))[0] == 46000.25 + 15 / 86400
            assert read(owner + 0x84) == animal
            assert not writes
            write(settings + 4, previous_settings)
        # Enter on the owner's pasture fetches the animal array at 0x6a5577.
        # Use its resulting record directly in the maintenance timer.
        home, stock, tool = 0x957000, 0x958000, 0x958100
        cpu.mem_write(home, bytes(0x200))
        cpu.mem_write(frame - 0x90, bytes(0x90))
        write(frame - 4, home)
        write(frame - 12, read(obj))
        cpu.reg_write(UC_X86_REG_EBP, frame)
        cpu.reg_write(UC_X86_REG_ESP, 0x9ff000)
        cpu.emu_start(0x6a5577, 0x6a5592, count=1000000)
        assert cpu.reg_read(UC_X86_REG_EIP) == 0x6a5592
        own_animal = read(home + 0x68)
        assert unpack("<d", cpu.mem_read(own_animal + 0x20, 8))[0] == expected_day
        write(read(0x786c48), home)
        write(home + 0x1c8, stock)
        write(stock, tool)
        write(tool + 8, 5)
        cpu.reg_write(UC_X86_REG_EBX, own_animal)
        fed_slots.clear()
        saved_seh = read(0)
        cpu.emu_start(0x769e27, 0x769edc, count=1000)
        assert cpu.reg_read(UC_X86_REG_EIP) == 0x769edc
        assert fed_slots == ([] if "growTimeNext" in herd[-1] else [3])
        write(0, saved_seh)  # The timer excerpt stops inside its SEH frame.
print("6 native friend Enter date-write traces passed, including an absent server clock and two live animal candidates.")

# Follow Enter's badinfo field lookup and each native counter write.
for fields, expected, stop in (
    ({}, (0, 0), 0x69ca57),
    ({"badinfo": None}, (3, 2), 0x5ecadc),
    ({"badinfo": {}}, (3, 2), 0x5ecadc),
    ({"badinfo": []}, (3, 2), 0x69e380),
    ({"badinfo": [{"num": 1}]}, (1, 2), 0x69e3a8),
    ({"badinfo": [None, {"num": 4}]}, (0, 4), 0x69ca57),
):
    raw = json.dumps(fields).encode("utf-16le")
    write(buf - 4, len(raw))
    cpu.mem_write(buf, raw + b"\0\0")
    write(obj, 0)
    call(0x5e5b04, buf, obj)
    cpu.mem_write(frame - 0x90, bytes(0x90))
    write(frame - 4, owner)
    write(frame - 12, read(obj))
    write(owner + 0x74, 3)
    write(owner + 0x78, 2)
    cpu.reg_write(UC_X86_REG_EBP, frame)
    cpu.reg_write(UC_X86_REG_ESP, 0x9ff000)
    saved_seh = read(0)
    cpu.emu_start(0x69ca3c, stop, count=1000000)
    assert cpu.reg_read(UC_X86_REG_EIP) == stop
    assert (read(owner + 0x74), read(owner + 0x78)) == expected
    if stop != 0x69ca57:
        assert cpu.reg_read(runtime["AX"]) == 0
    write(0, saved_seh)
print("6 native badinfo cases covered absent, non-array, empty and partially present rows.")

# Keep the same friend object across the two replies so stale rows are visible.
setting_text = '{"FriendPost":true}'.encode("utf-16le")
write(buf - 4, len(setting_text))
cpu.mem_write(buf, setting_text + b"\0\0")
write(settings + 8, 0)
call(0x5e5b04, buf, settings + 8)
for replacement in ({}, {"animal": []}):
    for animal_fields in ({"animal": [animal_reply]}, replacement):
        payload = {**reply, **animal_fields}
        if "animal" not in animal_fields:
            del payload["animal"]
            payload["stealflag"] = {"21": 3}
        raw = json.dumps(payload).encode("utf-16le")
        write(buf - 4, len(raw))
        cpu.mem_write(buf, raw + b"\0\0")
        write(obj, 0)
        call(0x5e5b04, buf, obj)
        cpu.mem_write(frame - 0x90, bytes(0x90))
        write(frame - 4, owner)
        write(frame - 12, read(obj))
        cpu.reg_write(UC_X86_REG_EBP, frame)
        cpu.reg_write(UC_X86_REG_ESP, 0x9ff000)
        queued.clear()
        saved_seh = read(0)
        stop = 0x69cab6 if animal_fields else 0x69d768
        breakpoint = cpu.hook_add(UC_HOOK_CODE, lambda machine, *_: machine.emu_stop(), begin=stop, end=stop)
        cpu.emu_start(0x69c980, stop, count=1000000)
        cpu.hook_del(breakpoint)
        assert cpu.reg_read(UC_X86_REG_EIP) == stop
        if not animal_fields:
            assert cpu.reg_read(runtime["AX"]) == 0 and not queued
            assert read(owner + 0x68) == read(owner + 0x84) == populated
            # Resume after Delphi's DoneExcept. Unicorn does not dispatch the Windows access violation.
            handler_record = read(0)
            assert handler_record == cpu.reg_read(UC_X86_REG_ESP) and read(handler_record + 4) == 0x69df91
            write(0, read(handler_record))
            cpu.reg_write(UC_X86_REG_ESP, handler_record + 12)
            prior_row_date = bytes(cpu.mem_read(populated + 0x40, 8))
            cpu.mem_write(owner + 8, pack("<d", 0))
            cpu.mem_write(populated + 8, b"\x03")
            write(populated + 0xc, 2)

            prior_settings = read(settings + 4)
            write(settings + 4, read(settings + 8))

            steal_entry = 0x69cee4
            original_steal = bytes(cpu.mem_read(steal_entry, 3))
            cpu.mem_write(steal_entry, b"\x31\xc0\xc3")
            steal_hook = cpu.hook_add(UC_HOOK_CODE, note_action, begin=steal_entry, end=steal_entry)
            friend_actions.clear()
            cpu.emu_start(0x69df9b, 0x69cab6, count=1000000)
            cpu.hook_del(steal_hook)
            cpu.mem_write(steal_entry, original_steal)
            write(settings + 4, prior_settings)
            assert cpu.reg_read(UC_X86_REG_EIP) == 0x69cab6
            assert friend_actions == [0x69b8b0, steal_entry, 0x69cd64, 0x69b2a0]
            assert not queued and read(owner + 0x84) == populated
            assert bytes(cpu.mem_read(populated + 8, 2)) == b"\x04\x03"
            assert bytes(cpu.mem_read(populated + 0x40, 8)) == prior_row_date
        elif animal_fields["animal"]:
            populated = read(owner + 0x68)
            assert populated and read(owner + 0x84) == populated
        else:
            assert not read(owner + 0x68) and not read(owner + 0x84)
            assert queued == [(0x69d418, owner)]
        write(0, saved_seh)
print("An explicit empty herd cleared rows; the missing-herd handler tail reused the old row for steal and post.")
print("2 own Enter records checked at the native can timer with a five-second tool.")

# Finish the synchronous tail with a fake window handle and message sink.
# Keep the original gift wrapper, disabled gift entry, and focus comparison.
form = 0x959000
write(read(0x786710), form)
cpu.mem_write(0x460b1c, b"\xb8" + pack("<I", 0x1234) + b"\xc3")
cpu.mem_write(0x408930, b"\xc2\x10\x00")
messages, gifts = [], []
def capture_message(machine, address, size, data):
    sp = machine.reg_read(UC_X86_REG_ESP)
    messages.append(unpack("<IIII", machine.mem_read(sp + 4, 16)))
def capture_gift(machine, address, size, data):
    gifts.append((machine.reg_read(runtime["AX"]), read(machine.reg_read(UC_X86_REG_ESP) + 4)))
cpu.hook_add(UC_HOOK_CODE, capture_message, begin=0x408930, end=0x408930)
cpu.hook_add(UC_HOOK_CODE, capture_gift, begin=0x6ab390, end=0x6ab390)
for enabled in (False, True):
    raw = json.dumps({"AutoSendMCGifts": enabled, "DefaultGiftMCID": 42}).encode("utf-16le")
    write(buf - 4, len(raw))
    cpu.mem_write(buf, raw + b"\0\0")
    write(settings + 4, 0)
    call(0x5e5b04, buf, settings + 4)
    for focused in (False, True):
        write(form + 0x7fc, owner if focused else 0x938000)
        write(frame - 4, owner)
        gifts.clear()
        messages.clear()
        writes.clear()
        cpu.reg_write(UC_X86_REG_EBP, frame)
        cpu.reg_write(UC_X86_REG_ESP, 0x9ff000)
        cpu.emu_start(0x69cab6, 0x69caf0, count=250000)
        assert cpu.reg_read(UC_X86_REG_EIP) == 0x69caf0
        assert gifts == ([(owner, 42)] if enabled else [])
        assert messages == ([(0x1234, 0x7ff, owner, 0)] if focused else [])
        assert not writes
print("4 native friend gift and focused-window notification combinations passed.")

# Dispatch the captured message after retaining, switching or clearing focus.
# Substitute the tab index and UI setters; stop at the animal-table call.
_, msg, sender, param = messages[0]
packet, other = 0x95a000, 0x938000
cpu.mem_write(packet, pack("<III", msg, sender, param))
cpu.mem_write(0x50a034, b"\xb8\x01\0\0\0\xc3")
for setter in (0x75d07c, 0x45a1e0, 0x49080c, 0x492b14, 0x492b24):
    cpu.mem_write(setter, b"\xc3")
sender_animals, other_animals = 0x95b000, 0x95c000
write(owner + 0x68, sender_animals)
write(other + 0x68, other_animals)
write(owner + 0xb4, 1)  # Nonzero nest level bypasses the Jet/Enter branch.
for friend, name in ((owner, b"Friend-A"), (other, b"Friend-B")):
    ptr = friend + 0xe0
    cpu.mem_write(ptr - 8, pack("<iI", -1, len(name)) + name + b"\0")
    write(friend + 0x18, ptr)
for focus, name in ((owner, b"Friend-A"), (other, b"Friend-B"), (0, None)):
    write(form + 0x7fc, focus)
    write(frame - 4, form)
    cpu.reg_write(UC_X86_REG_EBP, frame)
    cpu.reg_write(UC_X86_REG_ESP, 0x9ff000)
    cpu.reg_write(UC_X86_REG_EBX, packet)
    cpu.reg_write(runtime["AX"], msg)
    saved_seh = read(0)
    writes.clear()
    pc = 0x762b91
    for _ in range(16):
        cpu.emu_start(pc, 0, count=1)
        pc = cpu.reg_read(UC_X86_REG_EIP)
        if pc == 0x75fd38:
            break
    assert cpu.reg_read(UC_X86_REG_EIP) == 0x75fd38
    assert cpu.reg_read(runtime["DX"]) == sender and cpu.reg_read(runtime["AX"]) == form
    stop = 0x75fdc4 if focus else 0x760192
    cpu.emu_start(0x75fd38, stop, count=5000)
    assert cpu.reg_read(UC_X86_REG_EIP) == stop
    if name:
        title = cpu.reg_read(runtime["DX"])
        assert name in bytes(cpu.mem_read(title, read(title - 4)))
        cpu.emu_start(stop, 0x76003d, count=20000)
        assert cpu.reg_read(UC_X86_REG_EIP) == 0x76003d
        assert cpu.reg_read(runtime["DX"]) == sender_animals
    assert not writes
    write(0, saved_seh)
write(owner + 0x68, 0)
print("3 native 0x7ff dispatch, focused title and animal-table source cases passed.")

# Isolate the decision after displaying the friend's summary. Supply the
# post-Jet flag/date as inputs and capture both reads without contacting a game.
lookups = []
def capture_lookup(machine, address, size, data):
    assert machine.reg_read(runtime["AX"]) == owner
    lookups.append(address)
for method in (0x69c588, read(friend_vtable)):
    cpu.mem_write(method, b"\xc3")
    cpu.hook_add(UC_HOOK_CODE, capture_lookup, begin=method, end=method)
for level in (0, 2):
    for flagged in (0, 1):
        for last in (0.0, 46000.25):
            write(owner + 0xb4, level)
            cpu.mem_write(owner + 0x80, bytes([flagged]))
            cpu.mem_write(owner + 0x98, pack("<d", last))
            cpu.reg_write(UC_X86_REG_EDI, read(0x786c48))
            cpu.reg_write(UC_X86_REG_EBX, owner)
            cpu.reg_write(UC_X86_REG_ESP, 0x9ff000)
            lookups.clear()
            writes.clear()
            pc = 0x75ff59
            for _ in range(40):
                cpu.emu_start(pc, 0, count=1)
                pc = cpu.reg_read(UC_X86_REG_EIP)
                if pc == 0x75ff99:
                    break
            assert cpu.reg_read(UC_X86_REG_EIP) == 0x75ff99
            expected = [] if level else [0x69c588]
            if not level and (flagged or not last):
                expected.append(read(friend_vtable))
            assert lookups == expected
            assert not writes
print("8 native friend display cache/Enter admission combinations passed.")

# A farm wake sets +0xae. Displaying a populated Jet cache checks +0x80
# independently and leaves the wake available for the pasture timer.
write(owner + 0xb4, 0)
cpu.mem_write(owner + 0xae, b"\0")
cpu.mem_write(owner + 0x80, b"\0")
cpu.reg_write(UC_X86_REG_EBX, owner)
cpu.reg_write(runtime["AX"], 2)
cpu.emu_start(0x6f332d, 0x6f3345, count=8)
assert cpu.reg_read(UC_X86_REG_EIP) == 0x6f3345
assert cpu.mem_read(owner + 0xae, 1) == b"\x01"
lookups.clear()
cpu.reg_write(UC_X86_REG_EDI, read(0x786c48))
pc = 0x75ff59
for _ in range(40):
    cpu.emu_start(pc, 0, count=1)
    pc = cpu.reg_read(UC_X86_REG_EIP)
    if pc == 0x75ff99:
        break
assert pc == 0x75ff99 and lookups == [0x69c588]
assert cpu.mem_read(owner + 0xae, 1) == b"\x01"
print("Queued farm wake survived cache-only friend display.")

# Arming the next timer pass and marking a due Enter write different bytes.
write(frame - 4, owner)
for start, end, expected in ((0x69efad, 0x69efb7, (1, 0)),
                             (0x69ed37, 0x69ed45, (1, 1))):
    if start == 0x69efad:
        cpu.mem_write(owner + 0xac, b"\0")
        cpu.mem_write(owner + 0x80, b"\0")
    cpu.reg_write(UC_X86_REG_EBP, frame)
    cpu.emu_start(start, end, count=8)
    assert cpu.reg_read(UC_X86_REG_EIP) == end
    assert tuple(cpu.mem_read(owner + offset, 1)[0] for offset in (0xac, 0x80)) == expected

# A completed Enter clears the reread flag before returning to the timer.
# With zero nest level, follow the next display check using the same object.
write(owner + 0xb4, 0)
cpu.mem_write(owner + 0x80, b"\x01")
write(frame - 4, owner)
cpu.reg_write(UC_X86_REG_EBP, frame)
cpu.reg_write(UC_X86_REG_ESP, 0x9ff000)
cpu.emu_start(0x69cafd, 0x69cb18, count=10)
assert cpu.reg_read(UC_X86_REG_EIP) == 0x69cb18
assert cpu.mem_read(owner + 0x80, 1) == b"\0"
assert unpack("<d", cpu.mem_read(owner + 0x98, 8))[0] == 46000.25
lookups.clear()
cpu.reg_write(UC_X86_REG_EBX, owner)
cpu.reg_write(UC_X86_REG_EDI, read(0x786c48))
pc = 0x75ff59
for _ in range(40):
    cpu.emu_start(pc, 0, count=1)
    pc = cpu.reg_read(UC_X86_REG_EIP)
    if pc == 0x75ff99:
        break
assert pc == 0x75ff99 and lookups == [0x69c588]
print("Completed Enter followed by zero-level display used cache only.")

# Restore the same two Jet dates in opposite sId orders. The row parser
# receives ST(0) from VariantToDateTime twice for UpdateTime.
parent, date_slot, load_date = 0x964000, 0x964100, 0x964200
cpu.mem_write(load_date, b"\xdd\x05" + pack("<I", date_slot))
write(frame + 8, parent)
write(parent - 8, owner)
write(owner + 0x68, sender_animals)
for last_day in (0.0, 46000.25):
    for index, day in enumerate((46000.25 - last_day, last_day)):
        write(parent - 12, index)
        cpu.mem_write(date_slot, pack("<d", day))
        cpu.reg_write(UC_X86_REG_EBP, frame)
        cpu.reg_write(UC_X86_REG_ESI, parent - 8)
        writes.clear()
        for begin, end in ((0x69c47a, 0x69c48d), (0x69c4ae, 0x69c4b7)):
            cpu.emu_start(load_date, load_date + 6, count=1)
            cpu.emu_start(begin, end, count=16)
            assert cpu.reg_read(UC_X86_REG_EIP) == end
        assert unpack("<d", cpu.mem_read(sender_animals + index * 0x48 + 0x40, 8))[0] == day
        assert unpack("<d", cpu.mem_read(owner + 0x98, 8))[0] == day
        assert {pc for pc, _, _ in writes} == {0x69c4b0}
    lookups.clear()
    cpu.reg_write(UC_X86_REG_EBX, owner)
    cpu.reg_write(UC_X86_REG_EDI, read(0x786c48))
    pc = 0x75ff59
    for _ in range(40):
        cpu.emu_start(pc, 0, count=1)
        pc = cpu.reg_read(UC_X86_REG_EIP)
        if pc == 0x75ff99:
            break
    assert pc == 0x75ff99
    assert lookups == ([0x69c588] if last_day else [0x69c588, read(friend_vtable)])
write(owner + 0x68, 0)
print("2 Jet row orders verified for last-read date and friend display Enter.")

# Execute the table's array resize, record copy and row-count branch. This
# section starts after the list control is cleared, before individual cells.
rows = bytearray(2 * 0x48)
empty_species = 0x95d000
for index, serial in enumerate((7, 14)):
    offset = index * 0x48
    rows[offset] = serial
    rows[offset + 4:offset + 8] = pack("<I", catalog_row if index == 0 else empty_species)
    rows[offset + 0x28:offset + 0x2c] = pack("<i", 3)
    rows[offset + 0x20:offset + 0x28] = pack("<d", 46001.25 + index)
write(sender_animals - 4, 2)
cpu.mem_write(sender_animals, bytes(rows))
write(catalog_row + 8, read(owner + 0x18))
write(catalog_row + 0x10, -1)
write(catalog_row + 0x40, 6)
control, item, cells, methods, append = (0x95e000 + n for n in (0, 0x300, 0x340, 0x380, 0x400))
write(form + 0x50c, control)
write(item + 8, cells)
write(cells, methods)
write(methods + 0x38, append)
cpu.mem_write(0x4964f8, b"\xb8" + pack("<I", item) + b"\xc3")
for setter in (0x496048, 0x495f98, append):
    cpu.mem_write(setter, b"\xc3")
labels, bindings, captions = [], [], []
def capture_cell(machine, address, size, data):
    value = machine.reg_read(runtime["DX"])
    if address == 0x496048:
        bindings.append(value)
    else:
        string = bytes(machine.mem_read(value, read(value - 4))).decode("gbk") if value else ""
        (labels if address == append else captions).append(string)
for setter in (0x496048, 0x495f98, append):
    cpu.hook_add(UC_HOOK_CODE, capture_cell, begin=setter, end=setter)
for source in (sender_animals, 0):
    write(frame - 4, form)
    write(frame - 8, source)
    cpu.reg_write(UC_X86_REG_EBP, frame)
    cpu.reg_write(UC_X86_REG_ESP, 0x9ff000)
    stop = 0x760365 if source else 0x7604b2
    writes.clear()
    cpu.emu_start(0x7602f5, stop, count=2000)
    assert cpu.reg_read(UC_X86_REG_EIP) == stop
    view_rows = read(form + 0x7d8)
    if source:
        assert view_rows and view_rows != source and read(view_rows - 4) == 2
        assert bytes(cpu.mem_read(view_rows, len(rows))) == rows
        assert bytes(cpu.mem_read(source, len(rows))) == rows
        for slot in (0x10, 0x14, 0x18):
            write(frame - slot, 0)
        cpu.emu_start(stop, 0x7604b2, count=50000)
        assert cpu.reg_read(UC_X86_REG_EIP) == 0x7604b2
        assert bindings == [0, view_rows, 0]
        assert captions == ["1", "2"]
        assert labels == ["Friend-A", "未知", "3/6", "", "", "空位", "", "", ""]
        assert bytes(cpu.mem_read(source, len(rows))) == rows
    else:
        assert view_rows == 0
    assert not writes
print("2 native animal-table copy and empty-array replacement cases passed.")

# Run the callback with the very same friend object. Substitute the Windows
# initialization, connection pool and dataset methods, retaining SQL assembly,
# the count comparison, UID formatting and all native owner accesses.
dataset, vtable = 0x950000, 0x951000
write(dataset, vtable)
sizes = {}
def tracked_allocate(length):
    pointer = runtime["allocate"](length)
    sizes[pointer] = length
    return pointer
runtime["runtime"].__globals__["allocate"] = tracked_allocate
def resize(machine, address, size, data):
    old, length = machine.reg_read(runtime["AX"]), machine.reg_read(runtime["DX"])
    pointer = tracked_allocate(length)
    machine.mem_write(pointer, bytes(machine.mem_read(old, min(length, sizes[old]))))
    stack = machine.reg_read(UC_X86_REG_ESP)
    machine.reg_write(runtime["AX"], pointer)
    machine.reg_write(UC_X86_REG_EIP, read(stack))
    machine.reg_write(UC_X86_REG_ESP, stack + 4)
cpu.hook_add(UC_HOOK_CODE, resize, begin=read(0x77504c), end=read(0x77504c))
def return_constant(address, value):
    cpu.mem_write(address, b"\xb8" + pack("<I", value) + b"\xc3")
cpu.mem_write(0x4258bc, b"\xc2\x04\x00")
return_constant(0x4adc44, dataset)
return_constant(0x653d54, dataset)
for address in (0x63f524, 0x63f530, 0x653c7c, 0x64f848, 0x4ae074):
    cpu.mem_write(address, b"\xc3")
for slot in (0x38, 0x44, 0x14c):
    write(vtable + slot, vtable + 0x400 + slot)
    cpu.mem_write(vtable + 0x400 + slot, b"\xc3")
queries = []
def capture_sql(machine, address, size, data):
    ptr = machine.reg_read(runtime["DX"])
    queries.append(bytes(machine.mem_read(ptr, read(ptr - 4))).decode("ascii"))
sql_method = read(vtable + 0x38)
cpu.hook_add(UC_HOOK_CODE, capture_sql, begin=sql_method, end=sql_method)
uid = 800000001
cpu.mem_write(owner + 0x20, pack("<Q", uid))
select = f"SELECT * FROM Animals WHERE uId='{uid}' ORDER BY sId"
delete = f"DELETE * FROM Animals WHERE uId='{uid}'"
callback, context = queued[0]
row_count = 0x952000
cpu.mem_write(read(vtable + 0x14c), b"\xa1" + pack("<I", row_count) + b"\xc3")
for rows, expected in ((0, [select]), (2, [select, delete, select])):
    write(row_count, rows)
    queries.clear()
    writes.clear()
    call(callback, context, 0)
    assert queries == expected, queries
    assert not writes, writes
    assert unpack("<dd", cpu.mem_read(owner + 0x98, 16)) == (46000.25, 44000.75)
print("2 queued empty-ranch cache callback traces passed.")

# Give the same callback two native animal records. Jet has one existing row
# so the first record is edited and the second is appended at EOF.
animals, species = 0x953010, 0x954000
write(owner + 0x68, animals)
write(animals - 4, 2)
write(species, 21)
dates = [(46001.125, 46000.25), (46002.75, 46000.5)]
for index, (harvest, updated) in enumerate(dates):
    animal = animals + 0x48 * index
    cpu.mem_write(animal, bytes([index + 1]))
    species_row = species + index * 0x90
    write(species_row, 21 + index)
    label = ("金钻窝", "普通棚")[index].encode("gbk")
    text_ptr = species + 0x200 + index * 0x20
    cpu.mem_write(text_ptr - 8, pack("<iI", -1, len(label)) + label + b"\0")
    write(species_row + 0x2c, text_ptr)
    write(animal + 4, species_row)
    cpu.mem_write(animal + 0x18, pack("<dd", 45980.5, harvest))
    cpu.mem_write(animal + 0x40, pack("<d", updated))

row_modes, stored_dates, stored_houses = [], [], []
def dataset_operation(machine, address, size, data):
    if address == 0x641d64:
        machine.mem_write(dataset + 0xa1, b"\x01")
    elif address == 0x640570:
        name_ptr = machine.reg_read(runtime["DX"])
        field = bytes(machine.mem_read(name_ptr, read(name_ptr - 4))).decode("ascii")
        if field in ("HarvestTime", "UpdateTime"):
            variant = machine.reg_read(runtime["CX"])
            assert unpack("<H", machine.mem_read(variant, 2))[0] == 7
            stored_dates.append((field, unpack("<d", machine.mem_read(variant + 8, 8))[0]))
        if field == "HouseType":
            variant = machine.reg_read(runtime["CX"])
            assert unpack("<H", machine.mem_read(variant, 2))[0] == 11
            stored_houses.append(unpack("<h", machine.mem_read(variant + 8, 2))[0])
    else:
        row_modes.append("append" if address == 0x641f28 else "edit")

for method in (0x641d64, 0x640570, 0x641f28, 0x641dd8):
    cpu.mem_write(method, b"\xc3")
    cpu.hook_add(UC_HOOK_CODE, dataset_operation, begin=method, end=method)
post_row = vtable + 0x700
# The isolated runtime lacks the Delphi variant finalizer. All temporary row
# variants here are scalars. Skip only their two cleanup calls after the setters.
for cleanup in (0x69d355, 0x69d368):
    assert bytes(cpu.mem_read(cleanup, 1)) == b"\xe8"
    cpu.mem_write(cleanup, b"\x90" * 5)
write(vtable + 0x24c, post_row)
cpu.mem_write(post_row, b"\xc3")
write(row_count, 1)
queries.clear()
writes.clear()
call(callback, context, 0)
assert queries == [select]
assert row_modes == ["edit", "append"], row_modes
assert stored_houses == [-1, 0], stored_houses
assert stored_dates == [(field, value) for pair in dates for field, value in zip(("HarvestTime", "UpdateTime"), pair)]
assert not writes, writes
print("2 native animal rows retained separate harvest/update dates through edit and append.")

# With no animal candidate, isolate the friend-wide activity timestamp.
write(owner + 0x84, 0)
for enter_date in (43000.5, 46000.25):
    for days_away, active in ((-31, False), (-30.75, True), (0, True), (30.75, True), (31, False)):
        cpu.mem_write(owner + 0x98, pack("<dd", enter_date, 46000.25 + days_away))
        call(0x69f108, owner, 0)
        assert bool(cpu.reg_read(runtime["AX"]) & 0xff) == active, (enter_date, days_away)
print("10 native friend activity cases distinguished the independent date from the last Enter date.")

# Exercise the allocating constructor as called by 0x6a3d2c. Prefill the next
# allocation so a zero date cannot come from Unicorn's initially blank heap.
raw = json.dumps({"userName": "replay", "uId": "+$20000000000001", "uin": "004660",
                  "money": 123, "pastrueExp": 600}).encode("utf-16le")
write(buf - 4, len(raw))
cpu.mem_write(buf, raw + b"\0\0")
write(obj, 0)
call(0x5e5b04, buf, obj)
next_block = runtime["allocate"].__globals__["heap"]
cpu.mem_write(next_block, b"\x55" * 0xb0)
cpu.reg_write(runtime["CX"], read(obj))
call(0x69b1e4, friend_vtable, 1)
created = cpu.reg_read(runtime["AX"])
assert created == next_block and read(created) == friend_vtable
assert unpack("<qq", cpu.mem_read(created + 0x20, 16)) == (9007199254740993, 4660)
assert read(created + 0x30) == 123 and read(created + 0x40) == 600
assert bytes(cpu.mem_read(created + 0x98, 16)) == bytes(16)
call(0x69f108, created, 0)
assert cpu.reg_read(runtime["AX"]) & 0xff == 0
print("New friend construction on prefilled memory cleared both dates and yielded an inactive friend.")

dates_before = pack("<dd", 41000.5, 46000.25)
cpu.mem_write(created + 0x98, dates_before)
write(created + 0x30, 17)
call(0x69e504, created, read(obj))
assert read(created + 0x30) == 123
assert bytes(cpu.mem_read(created + 0x98, 16)) == dates_before
call(0x69f108, created, 0)
assert cpu.reg_read(runtime["AX"]) & 0xff == 1
print("Updating the same friend's profile replaced money and preserved both dates.")

# Stop before the fourth-failure log and UI notification. Use the actual
# JSON parser and the two text getters against prior failure counts of 2/3.
for body, prior, expected, stop in (
    ('{"errorType":"limit"}', 2, 3, 0x69c980),
    ('{"errorContent":"server busy"}', 3, 0, 0x69c980),
    ('0', 3, 0, 0x69c980),
    ('null', 3, 0, 0x69c980),
    ('[]', 3, 0, 0x69c980),
    ('{"errorType":"limit"}', 3, 4, 0x69c94a),
    ('{', 3, 3, None),
):
    raw = body.encode("utf-16le")
    write(buf - 4, len(raw))
    cpu.mem_write(buf, raw + b"\0\0")
    write(obj, 0)
    call(0x5e5b04, buf, obj)
    write(created + 0xa8, prior)
    if stop is None:
        assert read(obj) == 0
        continue
    cpu.mem_write(frame - 0x70, bytes(0x70))
    write(frame - 4, created)
    write(frame - 12, read(obj))
    cpu.reg_write(UC_X86_REG_EBP, frame)
    cpu.reg_write(UC_X86_REG_ESP, 0x9ff000)
    pc = 0x69c8f5
    for _ in range(50000):
        cpu.emu_start(pc, 0, count=1)
        pc = cpu.reg_read(UC_X86_REG_EIP)
        if pc in (0x69c94a, 0x69c980):
            break
    assert cpu.reg_read(UC_X86_REG_EIP) == stop and read(created + 0xa8) == expected, body
print("Friend Enter failure counter branches passed for object, scalar and array roots; malformed JSON had no interface.")

# Run both items lookups and the shared building reader on successive replies.
building_cases = (
    ({"items": None}, (2, 3)), ({"items": {"2": {"lv": 8}, "3": {"lv": 6}}}, (8, 6)),
    ({}, (8, 6)), ({"items": {"3": {"lv": 7}}}, (0, 7)), ({"items": {}}, (0, 0)),
    ({"items": None}, (2, 3)), ({"items": [None, None, {"lv": 7}]}, (2, 3)),
    ({"items": False}, (2, 3)), ({"items": "8"}, (2, 3)), ({"items": {"2": {"lv": 4}}}, (4, 0)),
)
for start, stop in ((0x6a5541, 0x6a555c), (0x69ca21, 0x69ca3c)):
    for fields, levels in building_cases:
        raw = json.dumps(fields).encode("utf-16le")
        write(buf - 4, len(raw))
        cpu.mem_write(buf, raw + b"\0\0")
        write(obj, 0)
        call(0x5e5b04, buf, obj)
        cpu.mem_write(frame - 0x80, bytes(0x80))
        write(frame - 4, owner)
        write(frame - 12, read(obj))
        cpu.reg_write(UC_X86_REG_EBP, frame)
        cpu.reg_write(UC_X86_REG_ESP, 0x9ff000)
        cpu.emu_start(start, stop, count=500000)
        assert cpu.reg_read(UC_X86_REG_EIP) == stop
        assert (read(owner + 0xb4), read(owner + 0xb8)) == levels, (hex(start), fields)
print("Twenty own and friend Enter building reads covered missing, partial, empty, scalar and array values.")
