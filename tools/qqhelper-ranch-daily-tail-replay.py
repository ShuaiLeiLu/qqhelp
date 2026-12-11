"""Replay the desktop pasture login and early reset task dispatch order."""

import sys
from pathlib import Path
from struct import pack, unpack

root = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(root / "_pylibs"))

from unicorn import Uc, UC_ARCH_X86, UC_MODE_32, UC_HOOK_CODE
from unicorn.x86_const import (
    UC_X86_REG_EAX, UC_X86_REG_EBX, UC_X86_REG_ECX, UC_X86_REG_EDX, UC_X86_REG_EIP, UC_X86_REG_ESP,
)

code = (root / "_unpacked2/code.bin").read_bytes()
ram = 0x8310000
owner, manager, options, virtual, option_getter, pool, yellow, stack = (
    ram + offset for offset in (0x100, 0x500, 0x600, 0x700, 0x800, 0x900, 0xa00, 0x2800)
)


def put(cpu, addr, value):
    cpu.mem_write(addr, pack("<I", value))


def get(cpu, addr):
    return unpack("<I", cpu.mem_read(addr, 4))[0]


def replay(early, gold_cans, gold_success, bags):
    cpu = Uc(UC_ARCH_X86, UC_MODE_32)
    cpu.mem_map(0x400000, 0x400000)
    cpu.mem_write(0x401000, code)
    cpu.mem_map(ram, 0x4000)
    for addr, value in (
        (0x78d9f8, owner), (0x786c48, 0x78d9f8), (0x787470, yellow), (yellow, 1),
        (0x786530, manager), (manager, manager + 0x20), (manager + 0x24, options), (options, virtual),
        (virtual + 0x2c, option_getter), (0x7874d8, pool),
    ):
        put(cpu, addr, value)
    cpu.reg_write(UC_X86_REG_EAX, owner)
    cpu.reg_write(UC_X86_REG_ESP, stack)
    cpu.reg_write(UC_X86_REG_EBX, 0x78d9f8)
    trace = []
    direct = {
        0x6ac644: "book", 0x6a6b88: "yellow", 0x6b3fdc: "vip", 0x6ae5a4: "mobile",
        0x6a7644: "signin", 0x6ba380: "month", 0x6bc744: "cans", 0x6bcad0: "free sprite",
        0x6a3384: "refresh bag", 0x6b7bd0: "toys", 0x6a6fa4: "buildings",
    }
    queued = {0x6b80e0: "lucky bags", 0x6ad6fc: "product sale", 0x6adae8: "cub sale"}
    gold_key, bag_key = (0x6b9e58, 0x6b9e74) if early else (0x7679b0, 0x7679cc)

    def hook(machine, addr, _size, _data):
        esp = machine.reg_read(UC_X86_REG_ESP)
        args = 0
        if addr in direct:
            assert machine.reg_read(UC_X86_REG_EAX) == owner, (hex(addr), hex(machine.reg_read(UC_X86_REG_EAX)), trace)
            trace.append(direct[addr])
        elif addr == option_getter:
            key = machine.reg_read(UC_X86_REG_EDX)
            machine.reg_write(UC_X86_REG_EAX, {gold_key: gold_cans, bag_key: not bags}[key])
        elif addr == 0x6b3fb0:
            machine.reg_write(UC_X86_REG_EAX, 1)
        elif addr == 0x69fd68:
            assert machine.reg_read(UC_X86_REG_EDX) == 1
            assert machine.reg_read(UC_X86_REG_ECX) == 6
            assert get(machine, esp + 4) == 1
            trace.append("gold cans")
            machine.reg_write(UC_X86_REG_EAX, gold_success)
            args = 4
        elif addr == 0x582f0c:
            assert get(machine, esp + 16) == owner
            trace.append(queued[get(machine, esp + 12)])
            args = 16
        else:
            return
        machine.reg_write(UC_X86_REG_ESP, esp + 4 + args)
        machine.reg_write(UC_X86_REG_EIP, get(machine, esp))

    cpu.hook_add(UC_HOOK_CODE, hook)
    start, end = (0x6b9d00, 0x6b9df7) if early else (0x767400, 0x767494)
    cpu.emu_start(start, end, count=500)
    assert cpu.reg_read(UC_X86_REG_EIP) == end
    expected = ["book", "yellow", "vip", "mobile", "signin", "month"] if early else []
    expected += ["cans", "free sprite"]
    if gold_cans:
        expected += ["gold cans"]
        if gold_success:
            expected += ["refresh bag"]
    if bags:
        expected += ["lucky bags"]
    expected += ["toys"]
    if early:
        expected += ["buildings", "product sale", "cub sale"]
    assert trace == expected, (trace, expected)


def replay_reward_gates(early, yellow_enabled, vip_enabled):
    cpu = Uc(UC_ARCH_X86, UC_MODE_32)
    cpu.mem_map(0x400000, 0x400000)
    cpu.mem_write(0x401000, code)
    cpu.mem_write(0x775000, (root / "_unpacked2/data.bin").read_bytes())
    cpu.mem_map(ram, 0x4000)
    put(cpu, get(cpu, 0x786c48), owner)
    cpu.mem_write(get(cpu, 0x787470), bytes([yellow_enabled]))
    cpu.reg_write(UC_X86_REG_EBX, get(cpu, 0x786c48))
    cpu.reg_write(UC_X86_REG_ESP, stack)
    calls = []

    def hook(machine, address, _size, _data):
        assert machine.reg_read(UC_X86_REG_EAX) == owner
        calls.append(address)
        if address == 0x6b3fb0:
            machine.reg_write(UC_X86_REG_EAX, int(vip_enabled))
        esp = machine.reg_read(UC_X86_REG_ESP)
        machine.reg_write(UC_X86_REG_EIP, get(machine, esp))
        machine.reg_write(UC_X86_REG_ESP, esp + 4)

    for address in (0x6a6b88, 0x6b3fb0, 0x6b3fdc):
        cpu.hook_add(UC_HOOK_CODE, hook, begin=address, end=address)
    start, end = (0x6b9d07, 0x6b9d2a) if early else (0x767314, 0x767346)
    cpu.emu_start(start, end, count=40)
    assert cpu.reg_read(UC_X86_REG_EIP) == end
    assert calls == ([0x6a6b88] if yellow_enabled else []) + [0x6b3fb0] + ([0x6b3fdc] if vip_enabled else [])


def replay_refresh_install(enabled, minutes):
    cpu = Uc(UC_ARCH_X86, UC_MODE_32)
    cpu.mem_map(0x400000, 0x400000)
    cpu.mem_write(0x401000, code)
    cpu.mem_map(ram, 0x4000)
    timer = ram + 0x1100
    minute_getter = option_getter + 8
    for addr, value in (
        (0x78dc64, owner), (owner + 0x46c, timer), (0x786530, manager), (manager, manager + 0x20),
        (manager + 0x24, options), (options, virtual), (virtual + 0x2c, option_getter), (virtual + 0x34, minute_getter),
    ):
        put(cpu, addr, value)
    cpu.reg_write(UC_X86_REG_ESP, stack)
    events = []

    def hook(machine, addr, _size, _data):
        edx = machine.reg_read(UC_X86_REG_EDX)
        if addr in (option_getter, minute_getter):
            assert machine.reg_read(UC_X86_REG_EAX) == options
            assert edx == (0x767a9c if addr == option_getter else 0x767ac4)
            events.append('enabled?' if addr == option_getter else 'minutes?')
            machine.reg_write(UC_X86_REG_EAX, int(enabled) if addr == option_getter else minutes)
        elif addr in (0x451b2c, 0x451b1c):
            assert machine.reg_read(UC_X86_REG_EAX) == timer
            events.append(('interval', edx) if addr == 0x451b2c else ('enabled', edx & 255))
        else:
            return
        esp = machine.reg_read(UC_X86_REG_ESP)
        machine.reg_write(UC_X86_REG_EIP, get(machine, esp))
        machine.reg_write(UC_X86_REG_ESP, esp + 4)

    cpu.hook_add(UC_HOOK_CODE, hook)
    end = 0x76763e if enabled else 0x76768c
    cpu.emu_start(0x7675e6, end, count=100)
    assert cpu.reg_read(UC_X86_REG_EIP) == end
    assert events == (['enabled?', 'minutes?', ('interval', minutes * 60000), ('enabled', 1)] if enabled else ['enabled?'])


def replay_roster_timer(before, after):
    cpu = Uc(UC_ARCH_X86, UC_MODE_32)
    cpu.mem_map(0, 0x1000)
    cpu.mem_map(0x400000, 0x400000)
    cpu.mem_write(0x401000, code)
    cpu.mem_write(0x775000, (root / "_unpacked2/data.bin").read_bytes())
    cpu.mem_map(ram, 0x4000)
    ranch_slot = get(cpu, 0x786c48)
    assert ranch_slot == 0x78d9f8
    put(cpu, ranch_slot, owner if before else 0)
    farm = manager
    cpu.reg_write(UC_X86_REG_EAX, farm)
    cpu.reg_write(UC_X86_REG_ESP, stack)
    put(cpu, stack, 0x400000)
    calls = []

    def hook(machine, addr, _size, _data):
        if addr not in (0x7400f4, 0x6d28f8, 0x6fd95c, 0x6a3d2c):
            return
        calls.append(addr)
        if addr in (0x7400f4, 0x6fd95c):
            assert machine.reg_read(UC_X86_REG_EAX) == farm
        if addr == 0x6fd95c:
            put(machine, ranch_slot, owner if after else 0)
        if addr == 0x6a3d2c:
            assert machine.reg_read(UC_X86_REG_EAX) == owner
        esp = machine.reg_read(UC_X86_REG_ESP)
        machine.reg_write(UC_X86_REG_EIP, get(machine, esp))
        machine.reg_write(UC_X86_REG_ESP, esp + 4)

    cpu.hook_add(UC_HOOK_CODE, hook)
    cpu.emu_start(0x740ee0, 0x400000, count=100)
    assert cpu.reg_read(UC_X86_REG_EIP) == 0x400000
    assert calls == [0x7400f4, 0x6d28f8, 0x6fd95c] + ([0x6a3d2c] if after else [])


def replay_today_rollover():
    """Follow the native day comparison and capture all four daily counter writes."""
    cpu = Uc(UC_ARCH_X86, UC_MODE_32)
    cpu.mem_map(0x400000, 0x400000)
    cpu.mem_write(0x401000, code)
    cpu.mem_write(0x775000, (root / "_unpacked2/data.bin").read_bytes())
    cpu.mem_map(ram, 0x4000)
    put(cpu, 0x786530, manager)
    put(cpu, manager, owner)
    put(cpu, owner + 0x10, options)
    put(cpu, options, virtual)
    current, saved, setter, date_setter = (ram + n for n in (0xb00, 0xb10, 0xb20, 0xb30))
    put(cpu, virtual + 0x3c, option_getter)
    put(cpu, virtual + 0x48, date_setter)
    put(cpu, virtual + 0x38, setter)
    for fun, clock in ((option_getter, saved), (0x6dd1dc, current)):
        cpu.mem_write(fun, b"\xdd\x05" + pack("<I", clock) + b"\xc3")
    for fun in (date_setter, setter):
        cpu.mem_write(fun, b"\xc2\x08\x00")
    cpu.mem_write(0x6e23a0, b"\xc3")  # Skip only the rollover log.
    writes = []

    def capture(machine, address, _size, _data):
        key = machine.reg_read(UC_X86_REG_EDX)
        name = bytes(machine.mem_read(key, 2 * get(machine, key - 4))).decode("utf-16le").split("\0")[0]
        value = bytes(machine.mem_read(machine.reg_read(UC_X86_REG_ESP) + 4, 8))
        if address == date_setter:
            machine.mem_write(saved, value)
        else:
            assert value == bytes(8)
        writes.append(name)

    for fun in (date_setter, setter):
        cpu.hook_add(UC_HOOK_CODE, capture, begin=fun, end=fun)
    # Capture both limit setters and the list object passed to Clear.
    # The two lists use the same virtual method.
    flags, cleared = [], []
    put(cpu, 0x786c48, manager)
    mosquito_list, poop_list, clear = ram + 0xc00, ram + 0xc20, ram + 0xc40
    put(cpu, owner + 0x1d8, mosquito_list)
    put(cpu, owner + 0x1dc, poop_list)
    for obj in (mosquito_list, poop_list):
        put(cpu, obj, virtual)
    put(cpu, virtual + 0x44, clear)
    def capture_reset(machine, address, _size, _data):
        if address == clear:
            cleared.append(machine.reg_read(UC_X86_REG_EAX))
        else:
            assert machine.reg_read(UC_X86_REG_EAX) == owner
            flags.append((address, machine.reg_read(UC_X86_REG_EDX)))
    for fun in (0x6ae114, 0x6ae064, clear):
        cpu.mem_write(fun, b"\xc3")
        cpu.hook_add(UC_HOOK_CODE, capture_reset, begin=fun, end=fun)
    cpu.mem_write(saved, pack("<d", 46000.75))
    for day, changed in ((46000.9, False), (46001, True), (46001.75, False), (46002, True)):
        writes.clear()
        cpu.mem_write(current, pack("<d", day))
        cpu.reg_write(UC_X86_REG_ESP, stack)
        end = 0x75b456 if changed else 0x75b517
        cpu.emu_start(0x75b384, end, count=800)
        assert cpu.reg_read(UC_X86_REG_EIP) == end
        assert writes == (["MCToday.Time", "MCToday.Exp", "MCToday.Money", "MCToday.HExp", "MCToday.HMoney"] if changed else [])
        if changed:
            flags.clear()
            cleared.clear()
            cpu.mem_write(owner + 0x1e0, b"\x01\x01")
            cpu.emu_start(0x75b49a, 0x75b4e4, count=64)
            assert cpu.reg_read(UC_X86_REG_EIP) == 0x75b4e4
            assert flags == [(0x6ae114, 0), (0x6ae064, 0)]
            assert cpu.mem_read(owner + 0x1e0, 2) == bytes(2)
            assert cleared == [mosquito_list]


if __name__ == "__main__":
    replay_today_rollover()
    print("Two consecutive native day changes overwrote the same five MCToday keys.")
    for early in (False, True):
        for gold_cans, gold_success in ((False, False), (True, False), (True, True)):
            for bags in (False, True):
                replay(early, gold_cans, gold_success, bags)
    print("Twelve native pasture dispatch cases passed for login, early reset and optional jobs.")
    for early in (False, True):
        for yellow_enabled in (False, True):
            for vip_enabled in (False, True):
                replay_reward_gates(early, yellow_enabled, vip_enabled)
    print("Eight native login and early reset Yellow Diamond/VIP dispatch combinations passed.")
    for enabled in (False, True):
        for minutes in (30, 37, 120):
            replay_refresh_install(enabled, minutes)
    print("Six native pasture refresh timer installation cases passed.")
    for before in (False, True):
        for after in (False, True):
            replay_roster_timer(before, after)
    print("Four native roster timer cases passed with the ranch object checked after the farm read.")
