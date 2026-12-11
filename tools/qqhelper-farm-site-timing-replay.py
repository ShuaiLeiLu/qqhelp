"""Replay the desktop startup probe arithmetic and host flag writes, offline."""

import sys
from pathlib import Path
from struct import pack

root = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(root / "_pylibs"))
from unicorn import Uc, UC_ARCH_X86, UC_HOOK_CODE, UC_MODE_32
from unicorn.x86_const import UC_X86_REG_EAX, UC_X86_REG_EBX, UC_X86_REG_EBP, UC_X86_REG_ECX, UC_X86_REG_EDX, UC_X86_REG_EIP, UC_X86_REG_ESP

cpu = Uc(UC_ARCH_X86, UC_MODE_32)
cpu.mem_map(0x400000, 0x400000)
cpu.mem_write(0x401000, (root / "_unpacked2/code.bin").read_bytes())
cpu.mem_map(0x900000, 0x4000)
frame, caller, main, probe, flag = 0x900100, 0x900300, 0x901000, 0x902000, 0x903000


def write(address, value):
    cpu.mem_write(address, pack("<I", value))


write(frame + 8, caller)
write(caller - 4, main)
write(main + 0x4e4, probe)
write(0x78757c, flag)
cpu.reg_write(UC_X86_REG_EBP, frame)


def average(total, count, begin, end):
    write(probe + 0xc, total)
    write(probe + 0x240, count)
    cpu.reg_write(UC_X86_REG_ECX, probe)
    cpu.emu_start(begin, end, count=12)
    assert cpu.reg_read(UC_X86_REG_EIP) == end


# Stop outside the comparison branches, before the next network probe or
# configuration lookup. Starting flag zero means the primary is selected.
for primary, backup, expected_probe, expected_flag in [
    ((100, 2), (1, 1), False, 0),
    ((101, 2), (1, 1), False, 0),
    ((102, 2), (100, 2), True, 1),
    ((102, 2), (103, 2), True, 0),
    ((102, 2), (104, 2), True, 0),
]:
    cpu.mem_write(flag, b"\0")
    average(*primary, 0x768080, 0x768093)
    cpu.emu_start(0x7680af, 0x7680c7, count=6)
    took_probe = cpu.reg_read(UC_X86_REG_EIP) == 0x7680c7
    assert took_probe == expected_probe
    if took_probe:
        cpu.emu_start(0x7680c7, 0x7680cd)
        average(*backup, 0x76813c, 0x76814f)
        cpu.emu_start(0x768163, 0x768189, count=16)
        assert cpu.reg_read(UC_X86_REG_EIP) == 0x768189
    assert cpu.mem_read(flag, 1)[0] == expected_flag
    print(primary, backup if took_probe else None, "backup" if expected_flag else "primary")

# Enter after Delphi exception dispatch. Check each handler's write without
# assuming that every failed probe reaches the same handler.
for begin, end, expected in [(0x7680a2, 0x7680aa, 1), (0x768198, 0x7681a0, 0)]:
    cpu.mem_write(flag, bytes([1 - expected]))
    cpu.emu_start(begin, end, count=4)
    assert cpu.reg_read(UC_X86_REG_EIP) == end
    assert cpu.mem_read(flag, 1)[0] == expected
print("2 exception-handler flag writes passed")

# Execute the pair checker end to end. Substitute only the configuration
# request, its NewURL lookup, and cleanup of the synthetic string pointers.
cpu.mem_map(0, 0x1000)
write(0x7876f0, main)
assert bytes(cpu.mem_read(0x767d98, 7)) == b"NewURL\0"
for address in (0x6e4f9c, 0x61ceac, 0x405300):
    cpu.mem_write(address, b"\xc3")


def check_pair(initial, responses):
    visits = []

    def observe(machine, address, size, context):
        if address == 0x6e4f9c:
            visits.append(machine.mem_read(flag, 1)[0])
        elif address == 0x61ceac:
            assert machine.reg_read(UC_X86_REG_EDX) == 0x767d98
            write(machine.reg_read(UC_X86_REG_ECX), probe if responses[len(visits) - 1] else 0)

    hooks = [cpu.hook_add(UC_HOOK_CODE, observe, begin=address, end=address)
             for address in (0x6e4f9c, 0x61ceac)]
    cpu.mem_write(flag, bytes([initial]))
    stack = 0x903f00
    write(stack, 0x400000)
    cpu.reg_write(UC_X86_REG_ESP, stack)
    try:
        cpu.emu_start(0x767ca4, 0x400000, count=160)
        assert cpu.reg_read(UC_X86_REG_EIP) == 0x400000
        assert visits == ([initial] if responses[0] else [initial, 1 - initial])
        assert cpu.mem_read(flag, 1)[0] == visits[-1]
        assert cpu.reg_read(UC_X86_REG_EAX) & 0xff == int(any(responses))
    finally:
        for hook in hooks:
            cpu.hook_del(hook)


for initial in (0, 1):
    for responses in ([True], [False, True], [False, False]):
        check_pair(initial, responses)
print("6 native NewURL selection cases passed")

# Enter after the response object was decoded. Keep the native field selection,
# string-conversion call site and destination-list dispatch. Substitute the
# object, conversion and list writer so the replay needs no external service.
decoded, table, getter = 0x901300, 0x901400, 0x901500
field_value, converted, destination = 0x901600, 0x901700, 0x901800
write(0x78dbfc, decoded)
write(decoded, table)
write(table + 0x4c, getter)
write(0x78da84, destination)
for address in (getter, 0x405564, 0x42b0d4):
    cpu.mem_write(address, b"\xc3")

def check_config_field(value):
    visits = []

    def observe(machine, address, size, context):
        eax = machine.reg_read(UC_X86_REG_EAX)
        edx = machine.reg_read(UC_X86_REG_EDX)
        if address == getter:
            assert eax == decoded
            assert bytes(machine.mem_read(edx, 4)) == b"p\0\0\0"
            write(machine.reg_read(UC_X86_REG_ECX), value)
        elif address == 0x405564:
            assert edx == value
            write(eax, converted if value else 0)
        elif address == 0x42b0d4:
            assert eax == destination and edx == (converted if value else 0)
        visits.append(address)

    hooks = [cpu.hook_add(UC_HOOK_CODE, observe, begin=a, end=a)
             for a in (getter, 0x405564, 0x42b0d4)]
    try:
        cpu.reg_write(UC_X86_REG_EBP, frame)
        cpu.reg_write(UC_X86_REG_ESP, 0x903f00)
        cpu.emu_start(0x6e5123, 0x6e514d, count=32)
        assert cpu.reg_read(UC_X86_REG_EIP) == 0x6e514d
        assert visits == [getter, 0x405564, 0x42b0d4]
    finally:
        for hook in hooks:
            cpu.hook_del(hook)

for value in (field_value, 0):
    check_config_field(value)
print("2 decoded p-field dispatch cases passed")
# The startup checker's pointer in the original data section aliases the list
# destination above. The earlier pair-check fixture replaced it with a mock.
data = (root / "_unpacked2/data.bin").read_bytes()
offset = 0x7876f0 - 0x775000
assert int.from_bytes(data[offset:offset + 4], "little") == 0x78da84
print("startup NewURL lookup uses the decoded configuration list")

# Read the shipped form's component settings and event bindings before
# replaying the callback instructions. No ICMP traffic is generated.
resource = (root / "_unpacked2/rsrc.bin").read_bytes()
component = resource.index(b"\x07TNMPing\x06NMPing")
settings = resource[component:resource.index(b"\0\0", component)]
for setting in (b"PacketSize\x02\x01", b"TimeOut\x03\xe8\x03", b"Pings\x02\x01",
                b"OnInvalidHost\x07\x11NMPingInvalidHost", b"OnHostUnreachable\x07\x15NMPingHostUnreachable",
                b"OnPing\x07\x0aNMPingPing", b"OnTimeOut\x07\x0dNMPingTimeOut"):
    assert setting in settings

for label, start, end, register, expected in [
    ("reply", 0x762aec, 0x762af8, "ebx", 57),
    ("unreachable", 0x762aa0, 0x762aad, "ebx", 0x7fffffff),
    ("invalid host", 0x762ac8, 0x762ad5, "eax", 0x7fffffff),
    ("timeout", 0x762b14, 0x762b21, "eax", 0x7fffffff),
]:
    write(probe + 0xc, 6)
    write(frame + 8, 51)
    cpu.reg_write(UC_X86_REG_EBP, frame)
    cpu.reg_write(UC_X86_REG_EBX if register == "ebx" else UC_X86_REG_EAX, main)
    cpu.emu_start(start, end, count=8)
    assert cpu.reg_read(UC_X86_REG_EIP) == end
    assert int.from_bytes(cpu.mem_read(probe + 0xc, 4), "little") == expected, label
print("form probe settings and 4 ping event handlers passed")

# The component switches on ICMP_ECHO_REPLY.Status. Verify exactly which
# dispatch block each status reaches, including a nonzero unhandled status.
reply = 0x903400
write(frame - 0x10, reply)
for status, target in [(0, 0x65755e), (11002, 0x6575a5), (11003, 0x6575a5),
                       (11010, 0x6575d9), (11001, 0x6575f8)]:
    write(reply + 4, status)
    cpu.emu_start(0x65753b, target, count=12)
    assert cpu.reg_read(UC_X86_REG_EIP) == target, status
print("5 ICMP status branches passed")
