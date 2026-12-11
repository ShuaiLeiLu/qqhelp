"""Exercise the original JSON parser and integer getter on farm upgrade replies."""
import sys
from pathlib import Path
from struct import pack, unpack

root = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(root / "_pylibs"))
from unicorn import Uc, UC_ARCH_X86, UC_MODE_32, UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_EAX as AX, UC_X86_REG_ECX as CX, UC_X86_REG_EDX as DX, UC_X86_REG_ESP as SP, UC_X86_REG_EIP as IP

cpu = Uc(UC_ARCH_X86, UC_MODE_32)
for address, size in [(0, 0x1000), (0x400000, 0x400000), (0x900000, 0x200000)]:
    cpu.mem_map(address, size)
for address, section in [(0x401000, "code"), (0x775000, "data")]:
    cpu.mem_write(address, (root / "_unpacked2" / (section + ".bin")).read_bytes())

def read(address):
    return unpack("<I", cpu.mem_read(address, 4))[0]

def write(address, value):
    cpu.mem_write(address, pack("<I", value & 0xffffffff))

heap = 0xa00000
def allocate(size):
    global heap
    address = heap
    heap += max(16, (size + 15) & ~15)
    assert heap <= 0xb00000
    return address

def runtime(machine, address, size, context):
    stack = cpu.reg_read(SP)
    consumed = 4
    if address == alloc:
        result = allocate(cpu.reg_read(AX))
    elif address == free:
        result = 0
    elif address == 0x408508:  # CharNextA for the ASCII option keys
        source = read(stack + 4)
        byte = cpu.mem_read(source, 1)[0]
        assert byte < 128
        result = source + int(byte != 0)
        consumed += 4
    elif address == 0x40144c:  # MultiByteToWideChar, ASCII level values
        source, count, target, capacity = [read(stack + n) for n in (12, 16, 20, 24)]
        data = bytes(cpu.mem_read(source, count)).decode("ascii").encode("utf-16le")
        if target:
            assert capacity >= count
            cpu.mem_write(target, data)
        result = count
        consumed += 24
    elif address == 0x40146c:  # WideCharToMultiByte, ASCII JSON keys
        source, count, target, capacity = [read(stack + n) for n in (12, 16, 20, 24)]
        data = bytes(cpu.mem_read(source, 2 * count)).decode("utf-16le").encode("ascii")
        if target:
            assert capacity >= len(data)
            cpu.mem_write(target, data)
        result = len(data)
        consumed += 32
    elif address == 0x40147c:  # SysAllocStringLen
        source, length = read(stack + 4), read(stack + 8) * 2
        result = allocate(length + 6) + 4
        write(result - 4, length)
        if source and length:
            cpu.mem_write(result, bytes(cpu.mem_read(source, length)))
        consumed += 8
    elif address == 0x401484:  # SysReAllocStringLen
        dest, source, length = read(stack + 4), read(stack + 8), 2 * read(stack + 12)
        string = allocate(length + 6) + 4
        write(string - 4, length)
        if source and length:
            cpu.mem_write(string, bytes(cpu.mem_read(source, length)))
        write(dest, string)
        consumed += 12
        result = 1
    elif address == 0x40148c:  # SysFreeString
        consumed += 4
        result = 0
    elif address in (0x407ec0, 0x407ed0):
        cell = read(stack + 4)
        result = read(cell) + (1 if address == 0x407ed0 else -1)
        write(cell, result)
        consumed += 4
    elif address == 0x407ec8:
        cell = read(stack + 4)
        result = read(cell)
        write(cell, read(stack + 8))
        consumed += 8
    else:
        raise AssertionError(hex(address))
    cpu.reg_write(AX, result & 0xffffffff)
    cpu.reg_write(IP, read(stack))
    cpu.reg_write(SP, stack + consumed)

alloc, free = read(0x775044), read(0x775048)
for address in (alloc, free, 0x408508, 0x40144c, 0x40146c, 0x40147c, 0x401484, 0x40148c, 0x407ec0, 0x407ec8, 0x407ed0):
    cpu.hook_add(UC_HOOK_CODE, runtime, begin=address, end=address)

def call(address, arg, output):
    cpu.reg_write(AX, arg)
    cpu.reg_write(DX, output)
    cpu.reg_write(SP, 0x9ff000)
    write(0x9ff000, 0x400000)
    cpu.emu_start(address, 0x400000, count=250000)
    assert cpu.reg_read(IP) == 0x400000

cases = [
    ('{"ecode":0}', 0, ""),
    ('{"ecode":0,"level":0}', 0, "0"),
    ('{"ecode":0,"level":2}', 2, "2"),
    ('{"ecode":0,"level":3}', 3, "3"),
    ('{"ecode":0,"level":"02"}', 2, "02"),
]
for body, expected, expected_text in cases:
    buf, obj, output = 0x910010, 0x910900, 0x910a00
    raw = body.encode("utf-16le")
    write(buf - 4, len(raw))
    cpu.mem_write(buf, raw + b"\0\0")
    write(obj, 0)
    call(0x5e5b04, buf, obj)
    interface = read(obj)
    assert interface
    write(output, 0)
    cpu.reg_write(CX, output)
    call(read(read(interface) + 0x4c), interface, 0x72c62c)
    ptr = read(output)
    text = bytes(cpu.mem_read(ptr, read(ptr - 4))).decode("utf-16le") if ptr else ""
    assert text == expected_text, (body, text)
    call(read(read(interface) + 0x34), interface, 0x72c62c)
    assert (cpu.reg_read(DX), cpu.reg_read(AX)) == (0, expected), body
    print(body, repr(text), expected)

# The farm settings dialog reads AutoExchangeDQ via the boolean getter.
for token, expected in [('true', 1), ('false', 0), ('null', 0), ('0', 0), ('2', 1),
                        ('-0.5', 1), ('""', 0), ('"false"', 1), ('"0"', 1), ('" "', 1),
                        ('{}', 1), ('[]', 1)]:
    switches = {"AutoExchangeDQ": 0x673810, "ShangGong": 0x673778,
                "OnlyXianHuang": 0x673790, "OnlyTuDiGong": 0x6737b0,
                "AutoSale": 0x6753bc, "SeedsAutoSale": 0x675474, "AutoSaleFishes": 0x675430,
                "ExceptShop": 0x6753d4, "ExceptMill": 0x6753f0, "ExceptMillSeeds": 0x67540c}
    raw = ('{' + ','.join('"' + key + '":' + token for key in switches) + '}').encode("utf-16le")
    write(buf - 4, len(raw))
    cpu.mem_write(buf, raw + b"\0\0")
    write(obj, 0)
    call(0x5e5b04, buf, obj)
    interface = read(obj)
    for key, address in switches.items():
        call(read(read(interface) + 0x2c), interface, address)
        assert cpu.reg_read(AX) & 0xff == expected, (key, token)
print("120 native farm exchange, tribute and sale switch cases passed.")

for ordinary, seasonal, expected in [('false', 'true', (0, 1)), ('"false"', '1', (1, 1)),
                                     ('0', 'null', (0, 0)), ('""', '"0"', (0, 1))]:
    body = '{"NCToday.FreshExp":true,"NCToday":{"FreshExp":' + ordinary + ',"FreshTimeExp":' + seasonal + '}}'
    raw = body.encode("utf-16le")
    write(buf - 4, len(raw))
    cpu.mem_write(buf, raw + b"\0\0")
    write(obj, 0)
    call(0x5e5b04, buf, obj)
    interface = read(obj)
    for key, flag in zip((0x6ed548, 0x6ed570), expected):
        call(read(read(interface) + 0x2c), interface, key)
        assert cpu.reg_read(AX) & 0xff == flag, (body, key)
print("8 native farm experience-limit flag reads passed.")

for body, expected in [('{"NCToday.Money":70,"NCToday":{"Money":21}}', 21),
                       ('{"NCToday.Money":70,"NCToday":{"Money":null}}', 0),
                       ('{"NCToday.Money":70}', 0), ('{"NCToday":{"Money":"$10"}}', 16),
                       ('{"NCToday":{"Money":2.5}}', 2), ('{"NCToday":{"Money":"bad"}}', 0),
                       ('{"NCToday":{"Money":true}}', 1), ('{"NCToday":{"Money":"-$a"}}', -10)]:
    raw = body.encode("utf-16le")
    write(buf - 4, len(raw))
    cpu.mem_write(buf, raw + b"\0\0")
    write(obj, 0)
    call(0x5e5b04, buf, obj)
    interface = read(obj)
    call(read(read(interface) + 0x34), interface, 0x6d8ed8)
    assert (cpu.reg_read(DX) << 32 | cpu.reg_read(AX)) == expected % (1 << 64), body
print("8 native daily money field cases passed.")

# The book reward list reads each array element via slot +0x80 and passes EAX
# to the series lookup (0x708768).
raw = '{"list":["$15",4294967318,22.5,true]}'.encode("utf-16le")
write(buf - 4, len(raw))
cpu.mem_write(buf, raw + b"\0\0")
write(obj, 0)
call(0x5e5b04, buf, obj)
interface = read(obj)
write(output, 0)
cpu.reg_write(CX, output)
call(read(read(interface) + 0x24), interface, 0x7086cc)
listing = read(output)
call(read(read(listing) + 0x90), listing, 0)
array = cpu.reg_read(AX)
assert read(array + 8) == 4
for index, expected in enumerate((21, 22, 22, 1)):
    element_slot = output + 4
    write(element_slot, 0)
    cpu.reg_write(CX, element_slot)
    call(0x5ecadc, array, index)
    element = read(element_slot)
    call(read(read(element) + 0x80), element, 0)
    assert cpu.reg_read(AX) == expected, (index, cpu.reg_read(AX))
print("4 native claimed-series ID conversions passed.")

# 0x6fea85 appends the ANSI suffix before converting the full UID path to UTF-16.
uid = "80000000000000001"
suffix = bytes(cpu.mem_read(0x6ff00c, 5)).decode("ascii")
assert suffix == ".last"
path = 0x911010
path_bytes = (uid + suffix).encode("utf-16le")
write(path - 4, len(path_bytes))
cpu.mem_write(path, path_bytes + b"\0\0")
activity_cases = [
    ('{}', 0), ('{"last":0}', 0), ('{"last":1700000000}', 1700000000),
    ('{"last":null}', 0), ('{"last":false}', 0), ('{"last":true}', 1),
    ('{"last":{"a":1}}', 0), ('{"last":[3]}', 0), ('{"last":"bad"}', 0),
    ('{"last":"  -42"}', -42), ('{"last":"42 "}', 0), ('{"last":"+$a"}', 10),
    ('{"last":"-0x10"}', -16), ('{"last":"x10"}', 16), ('{"last":"1.5"}', 0),
    ('{"last":1.5}', 2), ('{"last":2.5}', 2), ('{"last":-1.5}', -2),
]
for fields, expected in activity_cases:
    body = '{"' + uid + '":' + fields + '}'
    raw = body.encode("utf-16le")
    write(buf - 4, len(raw))
    cpu.mem_write(buf, raw + b"\0\0")
    write(obj, 0)
    call(0x5e5b04, buf, obj)
    interface = read(obj)
    assert interface
    call(read(read(interface) + 0x34), interface, path)
    assert (cpu.reg_read(DX) << 32 | cpu.reg_read(AX)) == expected % (1 << 64), body
    print(body, expected)

# 0x7400f4 compares the full integer values of owner and status.
for body, expected in [
    ('{"owner":2}', True), ('{"owner":"$2","status":null}', True),
    ('{"owner":1.5,"status":false}', True), ('{"owner":2,"status":"bad"}', True),
    ('{"owner":2,"status":true}', False), ('{"owner":4294967298,"status":0}', False),
    ('{"owner":2,"status":4294967296}', False), ('{"status":0}', False),
]:
    raw = body.encode("utf-16le")
    write(buf - 4, len(raw))
    cpu.mem_write(buf, raw + b"\0\0")
    write(obj, 0)
    call(0x5e5b04, buf, obj)
    interface = read(obj)
    values = []
    for key in (0x740410, 0x740420):
        call(read(read(interface) + 0x34), interface, key)
        values.append(cpu.reg_read(DX) << 32 | cpu.reg_read(AX))
    assert (values == [2, 0]) == expected, (body, values)
    print(body, values)

# The invitation handler passes the signed Int64 t to the acceptance action.
for body, expected in [('{}', 0), ('{"t":null}', 0), ('{"t":"-$10"}', -16),
                       ('{"t":"9007199254740999"}', 9007199254740999)]:
    raw = body.encode("utf-16le")
    write(buf - 4, len(raw))
    cpu.mem_write(buf, raw + b"\0\0")
    write(obj, 0)
    call(0x5e5b04, buf, obj)
    interface = read(obj)
    call(read(read(interface) + 0x34), interface, 0x740440)
    assert (cpu.reg_read(DX) << 32 | cpu.reg_read(AX)) == expected % (1 << 64), body
    print(body, expected)

# The daily gift loop reads name and num as text, then appends both separators.
for body, expected in [('{"name":"seed"}', ('seed', '')), ('{"num":"02"}', ('', '02')),
                       ('{}', ('', '')), ('{"name":"","num":0}', ('', '0'))]:
    raw = body.encode("utf-16le")
    write(buf - 4, len(raw))
    cpu.mem_write(buf, raw + b"\0\0")
    write(obj, 0)
    call(0x5e5b04, buf, obj)
    interface = read(obj)
    fields = []
    for key in (0x724768, 0x724780):
        write(output, 0)
        cpu.reg_write(CX, output)
        call(read(read(interface) + 0x4c), interface, key)
        ptr = read(output)
        fields.append(bytes(cpu.mem_read(ptr, read(ptr - 4))).decode("utf-16le") if ptr else "")
    assert tuple(fields) == expected, (body, fields)
    print(body, fields)

# The mission page and VIP page both use the integer getter at vtable +0x34.
for body, expected in [('{}', [0, 0]), ('{"score_ex_flag":null,"drawday":null}', [0, 0]),
                       ('{"score_ex_flag":"010","drawday":1}', [10, 1])]:
    raw = body.encode("utf-16le")
    write(buf - 4, len(raw))
    cpu.mem_write(buf, raw + b"\0\0")
    write(obj, 0)
    call(0x5e5b04, buf, obj)
    interface = read(obj)
    values = []
    for key in (0x745a00, 0x72d68c):
        call(read(read(interface) + 0x34), interface, key)
        values.append(cpu.reg_read(DX) << 32 | cpu.reg_read(AX))
    assert values == expected, (body, values)
    print(body, values)

# Form the same array/item chain as the daily mission handler.
for token, expected in [('null', 0), ('0', 0), ('"01"', 1), ('false', 0), ('true', 1)]:
    raw = ('{"mission_ex_times_list":[' + token + ']}').encode('utf-16le')
    write(buf - 4, len(raw))
    cpu.mem_write(buf, raw + b'\0\0')
    write(obj, 0)
    call(0x5e5b04, buf, obj)
    interface = read(obj)
    call(read(read(interface) + 0x5c), interface, 0x7459c0)
    array = cpu.reg_read(AX)
    write(output, 0)
    cpu.reg_write(CX, output)
    call(0x5ecadc, array, 0)
    item = read(output)
    value = None
    if item:
        call(read(read(item) + 0x80), item, 0)
        value = cpu.reg_read(DX) << 32 | cpu.reg_read(AX)
    assert value == expected, (token, value)
    write(output, 0)
    cpu.reg_write(CX, output)
    call(0x5ecadc, array, 1)
    assert read(output) == 0, token
    print("mission array", token, value)

# Enter the box helper after its two decimal powers have been calculated.
from unicorn.x86_const import UC_X86_REG_EBP as BP, UC_X86_REG_EBX as BX, UC_X86_REG_EDI as DI
for flag, expected in [(101, [2]), (10, [1, 3]), (-1, [1, 2, 3]),
                       (4294967297, [2, 3]), (2147483648, [1, 2, 3])]:
    eligible = []
    for tier in (1, 2, 3):
        write(0x950000 - 4, flag)
        cpu.reg_write(BP, 0x950000)
        cpu.reg_write(SP, 0x9ff000)
        cpu.reg_write(DI, 10 ** tier)
        cpu.reg_write(BX, 10 ** (tier - 1))
        cpu.emu_start(0x745dd6, 0x745df8, count=256)
        assert cpu.reg_read(IP) == 0x745df8
        cpu.emu_start(0x745df8, 0x745e07, count=1)
        if cpu.reg_read(IP) == 0x745e07:
            eligible.append(tier)
    assert eligible == expected, (flag, eligible)
    print("mission boxes", flag, eligible)

# The fruit and seed auto-sale loops read their reserve through the Int64 getter.
for body, expected in [('{"KeepLow":"","SeedsKeepLow":null}', (0, 0)),
                       ('{"KeepLow":"  +12","SeedsKeepLow":"$10"}', (12, 16)),
                       ('{"KeepLow":100000,"SeedsKeepLow":-2}', (100000, -2))]:
    raw = body.encode('utf-16le')
    write(buf - 4, len(raw))
    cpu.mem_write(buf, raw + b'\0\0')
    write(obj, 0)
    call(0x5e5b04, buf, obj)
    interface = read(obj)
    for key, value in zip((0x7009b0, 0x708c64), expected):
        call(read(read(interface) + 0x34), interface, key)
        assert (cpu.reg_read(DX) << 32 | cpu.reg_read(AX)) == value % (1 << 64), body
    print(body, expected)

# For each mapped form control verify the exact Delphi wide string and the
# call through Boolean getter slot +0x2c at the settings-load site.
import re
source = (root / 'web/backend/src/desktopPlantingImport.ts').read_text(encoding='utf-8')
mapping = source.split('const farmBooleanControls = {', 1)[1].split('} as const;', 1)[0]
keys = re.findall(r"^  (\w+): '", mapping, re.MULTILINE)
pool = bytes(cpu.mem_read(0x673000, 0x675b00 - 0x673000))
loader = bytes(cpu.mem_read(0x670830, 0x673000 - 0x670830))
for key in keys:
    wide = key.encode('utf-16le')
    literal = pool.find(pack('<I', len(wide)) + wide + b'\0\0')
    assert literal >= 0, key
    operand = b'\xba' + pack('<I', 0x673000 + literal + 4)
    assert re.search(re.escape(operand) + rb'\x8b[\x08\x18\x38]\xff[\x51\x53\x57]\x2c', loader), key
assert len(keys) == 137
print(f'{len(keys)} farm settings Boolean getter call sites verified')

# Run the time-land loader, its dotted-path presence helper and the Boolean getter.
time_keys = ['OpenTimeLand', 'AutoTimeLimitedSeed', 'AutoFreshTimeExpOnly', 'TimeStopGift',
             'AutoTimeFriend', 'TimeOnlyInRoom', 'TimeAutoTool', 'TimeOnlyTopLand',
             'Open1Land', 'Open2Land', 'Open3Land', 'Open4Land']
import json
for values in [[], [None, False, True, 0, 3, -1, '', 'false', '0', ' ', [], {}],
               [True, 0, '0', None, False, 1, 'false', '', {}, [], -1, 0]]:
    document = dict(zip(time_keys, values))
    raw = json.dumps(document).encode('utf-16le')
    write(buf - 4, len(raw))
    cpu.mem_write(buf, raw + b'\0\0')
    write(obj, 0)
    call(0x5e5b04, buf, obj)
    target = 0x952000
    cpu.mem_write(target + 4, b'\xff' * 12)
    call(0x655150, target, read(obj))
    expected = bytes(1 if isinstance(v, (dict, list)) or v else 0 for v in values) if values else bytes(12)
    assert bytes(cpu.mem_read(target + 4, 12)) == expected
print('36 native time-land settings slots verified')

# Pin the literal evidence for the two legacy farm switches separately from
# dynamic lookup: each complete name currently has one direct pointer operand.
original = (root / '_unpacked2/code.bin').read_bytes()
for key, literal, site in [('NCMyBeatBeast', 0x6c008c, 0x6bf81b),
                           ('NCFriendBeatBeast', 0x6c02e0, 0x6bf97e)]:
    encoded = key.encode('utf-16le') + b'\0\0'
    assert original.count(encoded) == 1
    assert original[literal-0x401000:literal-0x401000+len(encoded)] == encoded
    assert original.count(pack('<I', literal)) == 1
    offset = site - 0x401000
    assert original[offset-2:offset+10] == b'\xb1\x01\xba' + pack('<I', literal) + b'\x8b\x18\xff\x53\x30'
print('2 direct beast-key default writes verified')

# Version migration reads version as Int64 and dispatches MPExchangeCmb on EAX.
for token, expected in [('"01538"', 1538), ('"$602"', 1538), ('"1537"', 1537),
                        ('9223372036854775807', (1 << 63) - 1), ('-9223372036854775808', -(1 << 63))]:
    raw = ('{"version":' + token + ',"MPExchangeCmb":"4294967297"}').encode('utf-16le')
    write(buf - 4, len(raw))
    cpu.mem_write(buf, raw + b'\0\0')
    write(obj, 0)
    call(0x5e5b04, buf, obj)
    interface = read(obj)
    call(read(read(interface) + 0x34), interface, 0x6bde88)
    assert (cpu.reg_read(DX) << 32 | cpu.reg_read(AX)) == expected % (1 << 64), token
    call(read(read(interface) + 0x34), interface, 0x6be2f0)
    assert cpu.reg_read(AX) == 1 and cpu.reg_read(DX) == 1
print('5 native version and exchange selector reads verified')

# 0x654b88 stores the low dword of the selector and seed getters.
for low in (9, 11, 13):
    raw = ('{"TimeLandSetCmb":9007199254740993,"TimeSeedID":%d}' % (2**53 + low)).encode('utf-16le')
    write(buf - 4, len(raw))
    cpu.mem_write(buf, raw + b'\0\0')
    write(obj, 0)
    call(0x5e5b04, buf, obj)
    interface = read(obj)
    for name, expected in [('TimeLandSetCmb', 1), ('TimeSeedID', low)]:
        encoded = name.encode('utf-16le')
        key = allocate(len(encoded) + 10) + 8
        write(key - 4, len(encoded))
        cpu.mem_write(key, encoded + b'\0\0')
        call(read(read(interface) + 0x34), interface, key)
        assert cpu.reg_read(DX) == 2**21 and cpu.reg_read(AX) == expected
print('6 native planting integer reads verified')

for body, expected in [('{}', 0), ('{"my":{"sign_ts":null}}', 0),
                       ('{"my":{"sign_ts":"$10"},"my_sign_ts":17}', 16), ('{"my_sign_ts":17}', 0)]:
    raw = body.encode('utf-16le')
    write(buf - 4, len(raw))
    cpu.mem_write(buf, raw + b'\0\0')
    write(obj, 0)
    call(0x5e5b04, buf, obj)
    interface = read(obj)
    call(read(read(interface) + 0x34), interface, 0x7377f0)
    assert cpu.reg_read(DX) == 0 and cpu.reg_read(AX) == expected, body
print('4 native family sign-in timestamp reads verified')

# A successful full-refresh dispatch reaches the family entry on either side
# of the optional call at +0x124. Stub sibling jobs, not the dispatch branches.
family_jobs = [0x746094, 0x7411b4, 0x7465ac, 0x74b488, 0x6f1634, 0x7132ac,
               0x73a8b0, 0x726050, 0x715b10, 0x6f568c, 0x70cbac, 0x70ffb8,
               0x71a284, 0x721adc, 0x737094, 0x6f4554]
observed_jobs = []
def record_family_job(machine, address, size, context):
    observed_jobs.append(address)
for job in family_jobs:
    cpu.mem_write(job, b'\xc3')
    cpu.hook_add(UC_HOOK_CODE, record_family_job, begin=job, end=job)
assert bytes(cpu.mem_read(0x6fd4d7, 5)) == b'\x68' + pack('<I', 0x72c010)
for enabled in [0, 1]:
    observed_jobs.clear()
    write(target + 0x124, enabled)
    call(0x72c010, target, 0)
    assert observed_jobs == [job for job in family_jobs if enabled or job != 0x6f1634]
print('2 native full-refresh family dispatch paths verified')

# Capture the real method argument at each post-upgrade call, then run the
# home response's dispatch guard using that byte. No server response is needed.
from unicorn.x86_const import UC_X86_REG_EBP
frame = 0x9fe000
write(0x78dc08, target)
write(target, 0x6ebbfc)
for site in (0x705058, 0x7071c2, 0x70befe, 0x7214d3, 0x7217e6):
    cpu.reg_write(DX, 1)
    cpu.reg_write(SP, frame - 0x100)
    cpu.emu_start(site, 0x6fcfe0, count=8)
    assert cpu.reg_read(IP) == 0x6fcfe0 and cpu.reg_read(AX) == target
    flag = cpu.reg_read(DX) & 255
    assert flag == 0
    cpu.reg_write(UC_X86_REG_EBP, frame)
    cpu.mem_write(frame - 5, bytes([flag]))
    cpu.emu_start(0x6fd4a5, 0x6fd4ee, count=2)
    assert cpu.reg_read(IP) == 0x6fd4ee
print('5 native post-upgrade refreshes skip the full-refresh queue')

# Follow the manual refresh receiver comparison up to its first virtual call.
# Stub only the owner's reset helper; retain the real flag and counter writes.
form, other, owner_slot = 0x960000, 0x963000, 0x965000
write(0x78692c, owner_slot)
write(owner_slot, target)
write(frame - 4, form)
cpu.mem_write(0x72bc60, b'\xc3')
for selected, call_site, expected_flag in [(target, 0x75fb1b, 1), (other, 0x75fb2f, 0)]:
    write(other, 0x6ebbfc)
    write(form + 0x7f8, selected)
    write(target + 0x5dc, 7)
    cpu.reg_write(UC_X86_REG_EBP, frame)
    cpu.reg_write(SP, frame - 0x100)
    cpu.emu_start(0x75fac4, call_site, count=60)
    assert cpu.reg_read(IP) == call_site and cpu.reg_read(AX) == selected
    assert cpu.reg_read(DX) & 255 == expected_flag
    assert read(target + 0x5dc) == (0 if expected_flag else 7)
print('2 native manual refresh receivers and family retry counters verified')
