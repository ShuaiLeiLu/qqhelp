"""Replay Shark Next 6.2.7's timer calculation in Unicorn without starting the host."""
import hashlib
from pathlib import Path
import struct
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "_pylibs"))
from unicorn import Uc, UC_ARCH_X86, UC_MODE_64
from unicorn.x86_const import (UC_X86_REG_RCX, UC_X86_REG_RDX, UC_X86_REG_R8,
                               UC_X86_REG_R9, UC_X86_REG_RAX, UC_X86_REG_RSP,
                               UC_X86_REG_RIP, UC_X86_REG_RBP, UC_X86_REG_RDI, UC_X86_REG_RBX, UC_X86_REG_RSI, UC_X86_REG_R12)


def load_image(path):
    image = Path(path).read_bytes()
    digest = hashlib.sha256(image).hexdigest()
    if digest != "3da34062e7509f5d3889ee3c6c6f81f9c08fa5ee5943a4fb5f01b916f57ce632":
        raise ValueError("Expected the x64 Shark Next 6.2.7 shark-app.exe")
    machine = Uc(UC_ARCH_X86, UC_MODE_64)
    base = 0x140000000
    # Pinned PE32+ section map. The PE loader, imports, entry point and OS are absent.
    for rva, offset, size in [(0x1000, 0x400, 0x222a600),
                              (0x222c000, 0x222aa00, 0xda3e00),
                              (0x2fd0000, 0x2fce800, 0x1e00)]:
        machine.mem_map(base + rva, (size + 4095) & ~4095)
        machine.mem_write(base + rva, image[offset:offset + size])
    machine.mem_map(0x100000, 0x20000)
    return machine


def replay(machine, a, b, mode, stamp, reference):
    stack = 0x110008
    stop = 0x111000
    for ptr, value in [(0x112000, a), (0x113000, b), (0x114000, mode)]:
        machine.mem_write(ptr, value)
    for reg, value in [(UC_X86_REG_RSP, stack), (UC_X86_REG_RCX, 0x112000),
                       (UC_X86_REG_RDX, len(a)), (UC_X86_REG_R8, 0x113000),
                       (UC_X86_REG_R9, len(b))]:
        machine.reg_write(reg, value)
    machine.mem_write(stack, struct.pack("<Q", stop))
    machine.mem_write(stack + 0x28, struct.pack("<QQqq", 0x114000, len(mode), stamp, reference))
    machine.emu_start(0x141564d00, stop, count=100000)
    assert machine.reg_read(UC_X86_REG_RIP) == stop
    if machine.reg_read(UC_X86_REG_RAX):
        return machine.reg_read(UC_X86_REG_RDX)
    return None


def prepare_clock(machine, clock, time_delta):
    # Ordinary runtime manager: normal config branch, validated delta + host clock.
    frame = 0x105000
    machine.reg_write(UC_X86_REG_RBP, frame)
    machine.reg_write(UC_X86_REG_RDI, time_delta & ((1 << 64) - 1))
    machine.mem_write(frame + 0x9b0, struct.pack("<Q", clock))
    machine.emu_start(0x141697e23, 0x141697e81, count=64)
    assert machine.reg_read(UC_X86_REG_RIP) == 0x141697e81
    result = 0x106000
    machine.reg_write(UC_X86_REG_RSI, result)
    machine.emu_start(0x1416982eb, 0x141698300, count=8)
    assert machine.reg_read(UC_X86_REG_RIP) == 0x141698300
    return struct.unpack("<qq", machine.mem_read(result + 0x108, 16))


def timed_reload(machine, account, identifier, mode, stamp, correction):
    # 0x1416fe056: a synthetic context and plugin record, including the name match.
    frame, context, record = 0x105000, 0x106000, 0x107000
    a, b, policy = 0x112000, 0x113000, 0x114000
    for ptr, value in [(a, account), (b, identifier), (policy, mode)]:
        machine.mem_write(ptr, value)
    plugin_key = struct.pack("<QQ", b, len(identifier))
    machine.mem_write(frame + 0xb00, struct.pack("<Q", context))
    machine.mem_write(context + 0x110, plugin_key)
    machine.mem_write(context + 0x278, struct.pack("<QQqq", a, len(account), stamp, correction))
    machine.mem_write(record + 0x18, plugin_key)
    machine.mem_write(record + 0x90, struct.pack("<QQ", policy, len(mode)))
    machine.reg_write(UC_X86_REG_RBP, frame)
    machine.reg_write(UC_X86_REG_RSP, 0x110000)
    machine.reg_write(UC_X86_REG_RSI, record)
    machine.reg_write(UC_X86_REG_R12, 0x110)
    machine.emu_start(0x1416fe056, 0x1416fe0d4, count=100000)
    assert machine.reg_read(UC_X86_REG_RIP) == 0x1416fe0d4
    assert machine.reg_read(UC_X86_REG_RAX) == 1
    return machine.reg_read(UC_X86_REG_RDX)

def expected_random(a, b, stamp, reference):
    digest = hashlib.md5(a + bytes(1) + b + bytes(1) + struct.pack("<q", stamp)).digest()
    return stamp - reference + 21600000 + int.from_bytes(digest[:8], "little") % 3600000


if __name__ == "__main__":
    machine = load_image(sys.argv[1])
    stamp = 1733716800000
    for a, b, change, delta in [(b"A", b"BC", 0, 0), (b"AB", b"C", 0, 0),
                                 (b"A", b"BC", 1, 0), (b"A", b"BC", 0, 12345),
                                 (b"A" * 63, b"B" * 65, 0, 0)]:
        t = stamp + change
        expected = expected_random(a, b, t, t - delta)
        actual = replay(machine, a, b, b"random", t, t - delta)
        assert actual == expected, (actual, expected)
        print(f"random: {a[:4]!r}, {b[:4]!r}, T={t}, T-R={delta}: {actual} ms")
    assert replay(machine, b"A", b"BC", b"random", stamp, stamp) == 23508624
    assert replay(machine, b"A", b"B", b"random", stamp, stamp + 1) is None
    assert replay(machine, b"A", b"B", b"none", stamp, stamp) is None
    # 20:00 UTC+8. The newday candidate is 00:00:01 the following day.
    stamp += 8 * 3600000
    for mode in [b"newday", b"newday&random", b"random&newday"]:
        assert replay(machine, b"A", b"B", mode, stamp, stamp) == 4 * 3600000 + 1000
    print("Passed negative delta, none, newday and earliest combined deadline.")
    # A plugin loaded in today's first second still targets the following date.
    for stamp, delay in [(1796745600000, 86401000), (1796745600999, 86400001),
                         (1796745601000, 86400000), (1796788800532, 43200468),
                         (1796831999999, 1001)]:
        assert replay(machine, b"A", b"B", b"newday", stamp, stamp) == delay
    # Regular SPZ loader: use the on-disk leaf name, including its extension.
    for account, plugin, mode, timestamp, expected in [
        ("1234", "农场仓库作物果实锁定、解锁[朝暮夕阳]@5.0", "random&newday", 1796882399000, 25140450),
        ("101", "农场助手[毛巴马]@0.7.5", "random", 1733716800000, 25044314),
        ("qq", "家族科技升级[佚名]@1.0.0", "random", 1733716800000, 24971561),
        ("910007", "守卫装备管理[佚名]@1.0.0", "random", 1733716800000, 23486445),
        ("800007", "守卫装备管理[佚名]@1.0.0", "random", 1733716800000, 24352225),
        ("ring-owner", "活动[戒]@2.7.1", "random", 1893672000000, 23208153),
        ("owner", "潜艇自动化[柠檬]@1.0.8", "random", 1893513599000, 21736967),
        ("lingbao-owner", "灵宝自动处理[王叔]@1.6.1", "random", 1733716800000, 24185000),
        ("lingbao-owner", "灵宝自动处理[王叔]@1.6.1", "random", 1733740985000, 24784909),
    ]:
        assert replay(machine, account.encode(), (plugin + ".spz").encode(), mode.encode(), timestamp, 0) == timestamp + expected
        print(f"{plugin}: {expected} ms")
    # Actual clock preparation instructions, followed by the production candidate.
    for mode, clock, correction, due in [
        (b"random", 1733716800000, -5000, 1733740386047),
        (b"random", 1733716800000, 0, 1733741771561),
        (b"random", 1733716800000, 5000, 1733739421924),
        (b"newday", 1796831999999, 0, 1796832001000),
        (b"newday", 1796831999999, 5000, 1796918396000),
        (b"newday", 1796832000001, -5000, 1796832006000),
    ]:
        stamp, delta = prepare_clock(machine, clock, correction)
        assert (stamp, delta) == (clock + correction, correction)
        assert timed_reload(machine, b"qq", "家族科技升级[佚名]@1.0.0.spz".encode(),
                      mode, stamp, delta) == due
    print("Passed runtime-manager input preparation, SPZ filename and both midnight crossings.")
