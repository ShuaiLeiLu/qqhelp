"""Replay the 1.5.4.603 pasture timer's per-animal time check with an isolated clock and feed callback."""

import json
import sys
from pathlib import Path
from struct import pack

root = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(root / "_pylibs"))
from unicorn import Uc, UC_ARCH_X86, UC_MODE_32, UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_EAX, UC_X86_REG_EBP, UC_X86_REG_EBX, UC_X86_REG_EDX, UC_X86_REG_EIP, UC_X86_REG_ESI, UC_X86_REG_ESP

code = (root / "_unpacked2/code.bin").read_bytes()
evidence = json.loads((root / "docs/evidence/QQHelper_1547_Ranch_Can_Clock.json").read_text(encoding="utf-8-sig"))
observed = evidence["data"]["normalized_result"]
start = int(observed["address"], 16) - 0x401000
assert observed["complete"] and bytes.fromhex(observed["bytes_hex"]) == code[start:start + observed["returned_bytes"]]


def replay(seconds, effect=5, handled=False, selected=0, feed_result=True, read_second=0, elapsed=0):
    cpu = Uc(UC_ARCH_X86, UC_MODE_32)
    cpu.mem_map(0x400000, 0x400000)
    cpu.mem_write(0x401000, code)
    ram = 0x8310000
    cpu.mem_map(ram, 0x4000)
    owner, animal, stock, tool, clock, frame = (ram + n for n in (0x100, 0x400, 0x600, 0x700, 0x800, 0x2000))
    for addr, value in [(0x786c48, ram), (ram, owner), (owner + 0x1cc, selected), (owner + 0x1c8, stock),
                        (stock, tool), (tool + 8, effect)]:
        cpu.mem_write(addr, pack("<i", value))
    cpu.mem_write(animal, bytes([13]))
    cpu.mem_write(animal + 0x38, bytes([handled]))
    read_day = 45000.0 + read_second / 86400
    cpu.mem_write(animal + 0x20, pack("<d", read_day + seconds / 86400))
    cpu.mem_write(clock, pack("<d", 45000.0 + (read_second + elapsed) / 86400))
    cpu.mem_write(0x6dd1dc, b"\xdd\x05" + pack("<I", clock) + b"\xc3")  # fld [clock]; ret
    cpu.mem_write(0x6a8474, b"\xc3")  # no action leaves the emulator
    cpu.reg_write(UC_X86_REG_ESP, frame - 0x100)
    cpu.reg_write(UC_X86_REG_EBP, frame)
    cpu.reg_write(UC_X86_REG_EBX, animal)
    slots = []

    def feed(machine, _address, _size, _data):
        assert machine.reg_read(UC_X86_REG_EAX) == owner
        slots.append(machine.reg_read(UC_X86_REG_EDX))
        machine.reg_write(UC_X86_REG_EAX, int(feed_result))

    cpu.hook_add(UC_HOOK_CODE, feed, begin=0x6a8474, end=0x6a8474)
    cpu.emu_start(0x769e49, 0x769edc, count=300)
    assert cpu.reg_read(UC_X86_REG_EIP) == 0x769edc
    return slots, bool(cpu.mem_read(frame - 5, 1)[0])


def replay_inventory():
    cpu = Uc(UC_ARCH_X86, UC_MODE_32)
    cpu.mem_map(0x400000, 0x400000)
    cpu.mem_write(0x401000, code)
    frame, owner, stock = 0x900100, 0x900400, 0x900800
    cpu.mem_map(0x900000, 0x1000)
    cpu.reg_write(UC_X86_REG_EBP, frame)
    for addr, value in ((frame - 8, owner), (frame - 4, owner), (frame - 0x1c, 0),
                        (owner + 0x1c8, stock), (owner + 0x1cc, 0)):
        cpu.mem_write(addr, pack("<I", value))

    def branch(value, start, accepted, rejected):
        cpu.reg_write(UC_X86_REG_EAX, value & 0xffffffff)
        cpu.reg_write(UC_X86_REG_EDX, (value >> 32) & 0xffffffff)
        pc = start
        for _ in range(48):
            cpu.emu_start(pc, 0, count=1)
            pc = cpu.reg_read(UC_X86_REG_EIP)
            if pc in (accepted, rejected):
                return pc == accepted
        raise AssertionError(hex(pc))

    for kind in (7, 8, 0x100000007, -1):
        assert branch(kind, 0x6a8212, 0x6a821b, 0x6a8326) == ((kind & 0xffffffff) == 7)
        assert branch(kind, 0x6a38e3, 0x6a38f5, 0x6a3a96) == (kind == 7)
    for amount in (-1, 0, 1, 0x7fffffff, 0xffffffff, 0x100000000, 0x100000002):
        assert branch(amount, 0x6a391e, 0x6a3934, 0x6a3a96) == (amount > 0)
        if amount > 0:
            cpu.emu_start(0x6a39ef, 0x6a39ff, count=8)
            low = amount & 0xffffffff
            assert bytes(cpu.mem_read(stock + 4, 4)) == pack("<I", low)
            assert branch(0, 0x6a854d, 0x6a85b8, 0x6a8566) == (0 < low < 0x80000000)

    # A row with nonpositive effect cannot establish the initial selection.
    # Once selected stock is exhausted, the feed routine tests quantity only.
    cpu.reg_write(UC_X86_REG_ESP, 0x900f00)
    for first_effect in (0, -1):
        cpu.mem_write(owner + 0x1cc, pack("<i", -1))
        cpu.mem_write(stock - 4, pack("<I", 2))
        for index, effect in enumerate((first_effect, 5)):
            tool = 0x900a00 + 16 * index
            cpu.mem_write(stock + index * 8, pack("<Ii", tool, 1))
            cpu.mem_write(tool + 8, pack("<i", effect))
            cpu.mem_write(frame - 0x1c, pack("<I", index))
            assert branch(0, 0x6a39ff, 0x6a3a7e, 0x6a3a33) == (index == 1)
            assert cpu.mem_read(owner + 0x1cc, 4) == pack("<i", index if index else -1)
        cpu.mem_write(stock + 12, pack("<I", 0))
        assert branch(0, 0x6a854d, 0x6a85b8, 0x6a85ab)
        assert cpu.mem_read(owner + 0x1cc, 4) == pack("<i", 0)
    assert replay(0, effect=0) == ([13], True)
    assert replay(0, effect=-1) == ([], False)


def replay_training_guard():
    from unicorn.x86_const import UC_X86_REG_ESI

    cpu = Uc(UC_ARCH_X86, UC_MODE_32)
    cpu.mem_map(0x400000, 0x400000)
    cpu.mem_write(0x401000, code)
    ram = 0x900000
    cpu.mem_map(ram, 0x4000)
    form, settings, document, vtable, getter = (ram + n for n in (0x100, 0x1000, 0x1100, 0x1200, 0x1300))
    for addr, value in ((0x786710, ram), (ram, form), (0x786530, ram + 4), (ram + 4, settings),
                        (settings + 0x10, document), (document, vtable), (vtable + 0x2c, getter),
                        (form + 0x830, 13)):
        cpu.mem_write(addr, pack("<I", value))
    cpu.mem_write(getter, b"\xa1" + pack("<I", ram + 8) + b"\xc3")
    for training in (False, True):
        cpu.mem_write(form + 0x826, bytes([training]))
        for daily_full in (False, True):
            # Stub the JSON getter only; execute the original jumps and slot comparison.
            cpu.mem_write(ram + 8, pack("<I", daily_full))
            for serial in (13, 14):
                cpu.reg_write(UC_X86_REG_ESI, serial)
                cpu.reg_write(UC_X86_REG_ESP, ram + 0x3000)
                pc = 0x6a84c4
                for _ in range(32):
                    cpu.emu_start(pc, 0, count=1)
                    pc = cpu.reg_read(UC_X86_REG_EIP)
                    if pc in (0x6a84fb, 0x6a8508):
                        break
                assert pc == (0x6a84fb if training and not daily_full and serial == 13 else 0x6a8508)


def replay_training_submission():
    from unicorn.x86_const import UC_X86_REG_ECX, UC_X86_REG_EDI, UC_X86_REG_ESI

    cpu = Uc(UC_ARCH_X86, UC_MODE_32)
    cpu.mem_map(0x400000, 0x400000)
    cpu.mem_write(0x401000, code)
    cpu.mem_write(0x775000, (root / "_unpacked2/data.bin").read_bytes())
    frame, job, manager, pool = 0x901000, 0x902000, 0x903000, 0x904000
    cpu.mem_map(0x900000, 0x5000)

    def word(address):
        return int.from_bytes(cpu.mem_read(address, 4), "little")

    def run(start, end):
        cpu.emu_start(start, end, count=64)
        assert cpu.reg_read(UC_X86_REG_EIP) == end

    # The maintenance timer gets its manager through the image's pointer table.
    assert word(0x7874d8) == 0x78ce8c
    cpu.mem_write(0x78ce8c, pack("<I", manager))
    cpu.mem_write(manager + 8, pack("<I", pool))
    cpu.reg_write(UC_X86_REG_ESP, frame)
    run(0x76a4d2, 0x76a4e5)
    assert cpu.reg_read(UC_X86_REG_EAX) == manager and cpu.reg_read(UC_X86_REG_EDX) == 0
    assert word(cpu.reg_read(UC_X86_REG_ESP) + 8) == 0x769d48

    # On continuation the donation callback supplies delay zero and CL=1.
    cpu.reg_write(UC_X86_REG_ESP, frame)
    run(0x764ae4, 0x764af4)
    assert word(cpu.reg_read(UC_X86_REG_ESP) + 8) == 0x764918
    assert cpu.reg_read(UC_X86_REG_ECX) & 0xff == 1
    assert cpu.reg_read(UC_X86_REG_EAX) == cpu.reg_read(UC_X86_REG_EDX) == 0
    # Recreate the callee frame after its allocation, then use the actual field stores.
    saved_frame = cpu.reg_read(UC_X86_REG_ESP) - 8
    cpu.reg_write(UC_X86_REG_EBP, saved_frame)
    cpu.mem_write(saved_frame - 1, bytes([1]))
    cpu.reg_write(UC_X86_REG_EDI, job)
    cpu.reg_write(UC_X86_REG_ESI, 0)
    cpu.reg_write(UC_X86_REG_EBX, 0)
    run(0x5828a9, 0x5828cd)
    assert word(job + 0x30) == 0x764918 and word(job + 0x40) == 0
    assert bytes(cpu.mem_read(job + 0x44, 2)) == bytes([0, 1])
    cpu.mem_write(saved_frame - 0xc, pack("<I", job))
    run(0x58335b, 0x583363)
    assert cpu.reg_read(UC_X86_REG_EAX) == manager and cpu.reg_read(UC_X86_REG_EDX) == job
    run(0x582f5c, 0x582f7c)
    assert word(job + 0x18) == 0x58345c and word(job + 0x30) == 0x764918
    assert cpu.reg_read(UC_X86_REG_EAX) == pool and cpu.reg_read(UC_X86_REG_ECX) & 0xff == 0


def replay_purchase_continuation():
    """Run each empty-stock branch up to registration or cancellation of the next round."""
    from unicorn.x86_const import UC_X86_REG_ECX

    for stock_test, cub_id in ((0x7649eb, 1040), (0x764a61, 1501)):
        for full in (False, True):
            cpu = Uc(UC_ARCH_X86, UC_MODE_32)
            cpu.mem_map(0, 0x1000)  # SEH frame unlink
            cpu.mem_map(0x400000, 0x400000)
            cpu.mem_write(0x401000, code)
            ram = 0x900000
            cpu.mem_map(ram, 0x4000)
            owner, settings, document, vtable, getter, form, frame = (ram + n for n in
                (0x100, 0x200, 0x300, 0x400, 0x500, 0x600, 0x2000))
            for addr, value in ((0x786c48, ram), (ram, owner), (0x786530, ram + 4), (ram + 4, settings),
                                (settings + 0x10, document), (document, vtable), (vtable + 0x2c, getter),
                                (frame - 4, form), (form + 0x830, 13)):
                cpu.mem_write(addr, pack("<I", value))
            calls = []

            def observe(machine, address, _size, _data):
                calls.append(address)
                if address == 0x6a0e04:
                    assert machine.reg_read(UC_X86_REG_EAX) == owner
                    assert machine.reg_read(UC_X86_REG_EDX) == cub_id
                    assert machine.reg_read(UC_X86_REG_ECX) == 30
                elif address == getter:
                    key = machine.reg_read(UC_X86_REG_EDX)
                    assert bytes(machine.mem_read(key, 32)).decode("utf-16le") == "MCToday.FreshExp"
                    machine.reg_write(UC_X86_REG_EAX, int(full))

            for callback in (0x6a0e04, 0x6a3384, getter):
                cpu.mem_write(callback, b"\xc3")
                cpu.hook_add(UC_HOOK_CODE, observe, begin=callback, end=callback)
            cpu.reg_write(UC_X86_REG_EBP, frame)
            cpu.reg_write(UC_X86_REG_ESP, frame - 0x100)
            end = 0x764afe if full else 0x764af4
            cpu.emu_start(stock_test, end, count=100)
            assert cpu.reg_read(UC_X86_REG_EIP) == end
            assert calls == [0x6a0e04, 0x6a3384, getter]
            assert bytes(cpu.mem_read(form + 0x830, 4)) == pack("<I", 13)


def replay_catalog_lookup():
    cpu = Uc(UC_ARCH_X86, UC_MODE_32)
    cpu.mem_map(0x400000, 0x400000)
    cpu.mem_write(0x401000, code)
    ram = 0x900000
    cpu.mem_map(ram, 0x4000)
    catalog, slots, vtable, callback = (ram + n for n in (0x100, 0x200, 0x300, 0x400))
    cpu.mem_write(0x775000, (root / "_unpacked2/data.bin").read_bytes())
    catalog_slot = int.from_bytes(cpu.mem_read(0x7864e8, 4), "little")
    assert catalog_slot == 0x78daf8
    assert bytes(cpu.mem_read(catalog_slot, 4)) == bytes(4)
    # The cold path reaches the list constructor. Supply only its return value.
    cpu.emu_start(0x6a8171, 0x6a8182, count=8)
    assert cpu.reg_read(UC_X86_REG_EIP) == 0x6a8182
    cpu.reg_write(UC_X86_REG_EAX, catalog)
    cpu.emu_start(0x6a8187, 0x6a818f, count=2)
    assert int.from_bytes(cpu.mem_read(catalog_slot, 4), "little") == catalog
    # With a live list the branch bypasses construction and preserves its address.
    cpu.emu_start(0x6a8171, 0x6a818f, count=3)
    assert cpu.reg_read(UC_X86_REG_EIP) == 0x6a818f
    assert int.from_bytes(cpu.mem_read(catalog_slot, 4), "little") == catalog
    cpu.mem_write(catalog, pack("<IIII", vtable, slots, 0, 5))
    cpu.mem_write(vtable + 4, pack("<I", callback))
    cpu.mem_write(callback, b"\xc3")  # list notification; capacity already covers both replies

    def call(address, eax, edx=0):
        cpu.reg_write(UC_X86_REG_EAX, eax)
        cpu.reg_write(UC_X86_REG_EDX, edx)
        cpu.reg_write(UC_X86_REG_ESP, ram + 0x3000)
        cpu.mem_write(ram + 0x3000, pack("<I", 0x400000))
        cpu.emu_start(address, 0x400000, count=250)
        assert cpu.reg_read(UC_X86_REG_EIP) == 0x400000
        return cpu.reg_read(UC_X86_REG_EAX)

    frame, owner, bag_row = (ram + n for n in (0x1000, 0x1400, 0x1800))
    cpu.reg_write(UC_X86_REG_EBP, frame)
    cpu.mem_write(frame - 8, pack("<I", owner))
    cpu.mem_write(owner + 0x1c8, pack("<I", bag_row))
    def bind_second_tool():
        call(0x6a31ec, 2)
        cpu.emu_start(0x6a39b7, 0x6a39c6, count=8)
        assert cpu.reg_read(UC_X86_REG_EIP) == 0x6a39c6

    for index, (tool_id, effect) in enumerate(((1, 20), (1, 3), (2, 5))):
        tool = ram + 0x500 + 16 * index
        cpu.mem_write(tool, pack("<IIII", tool_id, 0, effect, 0))
        assert call(0x428b94, catalog, tool) == index
        if index == 0:
            cpu.mem_write(bag_row, pack("<I", tool))
            bind_second_tool()
            assert cpu.mem_read(bag_row, 4) == bytes(4)
    assert cpu.mem_read(bag_row, 4) == bytes(4)
    bind_second_tool()
    assert cpu.mem_read(bag_row, 4) == pack("<I", tool)
    for tool_id, expected in ((1, 20), (2, 5)):
        tool = call(0x6a31ec, tool_id)
        assert int.from_bytes(cpu.mem_read(tool + 8, 4), "little") == expected
    assert call(0x6a31ec, 3) == 0
    for index, raw_id in enumerate((1 << 32, (1 << 32) - 1), start=3):
        record = ram + 0x500 + 16 * index
        cpu.mem_write(frame - 0x10, pack("<I", record))
        cpu.reg_write(UC_X86_REG_EAX, raw_id & 0xffffffff)
        cpu.reg_write(UC_X86_REG_EDX, raw_id >> 32)
        cpu.emu_start(0x6a825f, 0x6a8264, count=2)
        assert call(0x428b94, catalog, record) == index
        assert call(0x6a31ec, raw_id & 0xffffffff) == record


def replay_training_shed_wait():
    cpu = Uc(UC_ARCH_X86, UC_MODE_32)
    cpu.mem_map(0, 0x1000)  # Original vacancy routine installs a Delphi exception frame.
    cpu.mem_map(0x400000, 0x400000)
    cpu.mem_write(0x401000, code)
    ram = 0x8310000
    cpu.mem_map(ram, 0x4000)
    owner, settings, doc, vtable, getter, frame = (ram + n for n in (0x100, 0x400, 0x500, 0x600, 0x700, 0x2000))
    for addr, value in ((ram, settings), (settings + 4, doc), (doc, vtable), (vtable + 0x2c, getter),
                        (frame - 4, owner), (owner + 0xb8, 1)):
        cpu.mem_write(addr, pack("<I", value))
    # Supply PeAnimal's boolean result; run the real shed vacancy and caller instructions.
    cpu.mem_write(getter, b"\xa1" + pack("<I", getter + 16) + b"\xc3")
    for occupied in (2, 3, 4):
        for enabled in (False, True):
            cpu.mem_write(owner + 0xc0, pack("<I", occupied))
            cpu.mem_write(getter + 16, pack("<I", enabled))
            cpu.reg_write(UC_X86_REG_EBP, frame)
            cpu.reg_write(UC_X86_REG_ESI, ram)
            cpu.reg_write(UC_X86_REG_ESP, frame + 0x800)
            stop = 0x6aaac7 if enabled and occupied != 3 else 0x6aab22
            cpu.emu_start(0x6aab03, stop, count=256)
            assert cpu.reg_read(UC_X86_REG_EIP) == stop, (occupied, enabled)


def replay_training_finish():
    from contextlib import redirect_stdout
    from io import StringIO
    from runpy import run_path
    with redirect_stdout(StringIO()):
        runtime = run_path(str(Path(__file__).with_name("qqhelper-farm-json-level-replay.py")))
    cpu, call, read, write, buf, obj = (runtime[k] for k in ("cpu", "call", "read", "write", "buf", "obj"))
    settings, owner, frame = 0x940000, 0x930000, 0x980000
    write(read(0x786530), settings)
    write(read(0x786c48), owner)
    # The local saved slot is the value loaded at 0x764b75.
    write(frame - 8, 12)
    for only, bag, animal_id, cleanup in ((False, False, 0, False), (True, False, 1040, True),
                                         (True, True, 1040, False), (True, True, 1501, True),
                                         (True, True, 4294968336, True)):
        body = json.dumps({"AutoMCFreshExpOnly": only, "WoBag": bag, "WoAnimalID": animal_id}).encode("utf-16le")
        write(buf - 4, len(body))
        cpu.mem_write(buf, body + b"\0\0")
        write(obj, 0)
        call(0x5e5b04, buf, obj)
        write(settings + 4, read(obj))
        cpu.reg_write(UC_X86_REG_EBP, frame)
        cpu.reg_write(UC_X86_REG_ESP, frame + 0x1000)
        stop = 0x764b78 if cleanup else 0x764b7d
        cpu.emu_start(0x764b1e, stop, count=500000)
        assert cpu.reg_read(UC_X86_REG_EIP) == stop
        if cleanup:
            assert cpu.reg_read(UC_X86_REG_EDX) == 12 and cpu.reg_read(UC_X86_REG_EAX) == owner


if __name__ == "__main__":
    replay_training_finish()
    print("Five native training finish cases verified the cleanup decision and saved slot before donation.")
    replay_training_shed_wait()
    print("Six native training wait decisions passed for a vacant, full and overfull level-one shed.")
    replay_catalog_lookup()
    print("Native tool catalog cold allocation, live-list reuse, append and first matching record lookup passed.")
    replay_training_submission()
    replay_purchase_continuation()
    print("4 native empty-stock training cases passed (buy, reread bag, test cap, continue or finish).")
    print("Native maintenance and training continuation submissions use the same worker pool.")
    replay_training_guard()
    print("8 native training-slot guard cases passed.")
    replay_inventory()
    print("Native catalog and bag type checks, quantity storage and feed availability passed.")
    for seconds in (-6.5, -5.5, 0, 5.5, 6.5):
        for confirmed in (False, True):
            in_window = abs(seconds) < 6
            assert replay(seconds, feed_result=confirmed) == ([13] if in_window else [], in_window and confirmed)
    assert replay(0, handled=True) == ([], False)
    assert replay(0, selected=-1) == ([], False)
    for direction in (-1, 1):
        for seconds, effect, expected in ((6, 5, False), (7, 6, True), (8, 6, False)):
            assert replay(direction * seconds, effect=effect) == ([13] if expected else [], expected)
    assert replay(7, effect=5, read_second=0, elapsed=1) == ([13], True)
    assert replay(7, effect=5, read_second=1, elapsed=1) == ([], False)
    print("8 native whole-second can-window boundaries passed.")
    for second, expected in ((-1, False), (0, False), (1, True)):
        offset = -45000 * 86400 + second
        assert replay(offset, elapsed=offset) == ([13] if expected else [], expected)
    print("3 native date admission cases passed at equal target and current time.")
    print("12 original pasture timer cases passed (time window, handled flag, selected index and refresh flag).")
