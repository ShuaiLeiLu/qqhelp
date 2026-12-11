"""Inventory direct calls to the pasture dispatcher in the 1.5.4.603 code image."""
from pathlib import Path
from struct import pack, unpack_from
import re
import sys

root = Path(__file__).resolve().parents[1]
code = (root / "_unpacked2" / "code.bin").read_bytes()
base, dispatcher = 0x401000, 0x69A0C4
# mov dl, imm8 or xor edx, edx, optionally followed by loading Self into eax.
argument = re.compile(rb"(?:\xb2(.)|\x33\xd2)(?:\x8b(?:[\xc3\xc6\xc7]|\x45[\xf8\xfc]))?\Z", re.DOTALL)
calls = {}
for candidate in re.finditer(b"\xe8", code):
    offset = candidate.start()
    if offset + 5 > len(code) or base + offset + 5 + unpack_from("<i", code, offset + 1)[0] != dispatcher:
        continue
    tail = code[max(0, offset - 5):offset]
    match = argument.search(tail)
    if not match:
        raise ValueError(f"unresolved action at {base + offset:#x}: {tail.hex()}")
    action = match[1][0] if match[1] else 0
    calls.setdefault(action, []).append(base + offset)

missing = sorted(set(range(95)) - calls.keys())
for action, addresses in sorted(calls.items()):
    print(f"{action:2}: " + ", ".join(f"{address:#x}" for address in addresses))
print(f"{sum(map(len, calls.values()))} direct calls / {len(calls)} distinct action IDs; absent: {missing}")
assert sum(map(len, calls.values())) == 108 and missing == [12, 13, 14, 41, 58, 88, 89, 90]

# A near tail jump or a stored absolute dispatcher address would warrant a separate call-site audit.
tail_jumps = [
    base + match.start() for match in re.finditer(b"\xe9", code)
    if match.start() + 5 <= len(code)
    and base + match.start() + 5 + unpack_from("<i", code, match.start() + 1)[0] == dispatcher
]
assert not tail_jumps, tail_jumps
for section in ("code", "data", "idata", "rsrc"):
    payload = (root / "_unpacked2" / (section + ".bin")).read_bytes()
    assert pack("<I", dispatcher) not in payload, section
print("No E9 tail jump to the dispatcher or literal dispatcher VA in CODE/DATA/IDATA/RSRC.")

# A dispatcher reference alone cannot show whether the containing path executes.
sys.path.insert(0, str(root / "_pylibs"))
from unicorn import Uc, UC_ARCH_X86, UC_HOOK_CODE, UC_MODE_32
from unicorn.x86_const import UC_X86_REG_EAX, UC_X86_REG_EDX, UC_X86_REG_EIP, UC_X86_REG_ESP

cpu = Uc(UC_ARCH_X86, UC_MODE_32)
cpu.mem_map(0, 0x1000)
cpu.mem_map(0x400000, 0x400000)
cpu.mem_write(base, code)
cpu.mem_write(0x775000, (root / "_unpacked2" / "data.bin").read_bytes())
cpu.mem_map(0x900000, 0x10000)
visited = set()
cpu.hook_add(UC_HOOK_CODE, lambda _, address, *args: visited.add(address))
uid = b"80000000000000002"
cpu.mem_write(0x902000, pack("<iI", -1, len(uid)) + uid + b"\0")
for entry, branch, cleanup in [(0x6aad58, 0x6aad91, 0x6aaf58), (0x6ab390, 0x6ab3d5, 0x6ab6fc)]:
    for string_arg in (0, 0x902008):
        visited.clear()
        cpu.reg_write(UC_X86_REG_EAX, 0x901000)
        cpu.reg_write(UC_X86_REG_EDX, string_arg)
        cpu.reg_write(UC_X86_REG_ESP, 0x90f000)
        cpu.mem_write(0x90f000, pack("<I", 0x400000))
        cpu.emu_start(entry, 0x400000, count=2000)
        assert cpu.reg_read(UC_X86_REG_EIP) == 0x400000
        assert {branch, cleanup} <= visited and visited.isdisjoint({dispatcher, 0x6ab094, *calls[59], *calls[61]})
print("Both gift routines returned through their cleanup paths without sending, in all four replays.")
