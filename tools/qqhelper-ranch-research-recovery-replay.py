"""Replay research receipt comparisons and the two successive native recovery calls offline."""

from pathlib import Path
from struct import pack, unpack
import sys

root = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(root / "_pylibs"))
from unicorn import Uc, UC_ARCH_X86, UC_MODE_32, UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_EAX, UC_X86_REG_EDX, UC_X86_REG_EIP, UC_X86_REG_ESP

cpu = Uc(UC_ARCH_X86, UC_MODE_32)
cpu.mem_map(0x400000, 0x400000)
cpu.mem_write(0x401000, (root / "_unpacked2/code.bin").read_bytes())
cpu.mem_write(0x775000, (root / "_unpacked2/data.bin").read_bytes())

for start, accepted, success in ((0x6a97a1, -11007, 0x6a97b5), (0x6a980b, 0, 0x6a9815)):
    for value in (-11007, -11006, 0, 2**32 - 11007, 2**32):
        cpu.reg_write(UC_X86_REG_EAX, value & 0xffffffff)
        cpu.reg_write(UC_X86_REG_EDX, value >> 32 & 0xffffffff)
        end = success if value == accepted else 0x6a9846
        cpu.emu_start(start, end, count=4)
        assert cpu.reg_read(UC_X86_REG_EIP) == end

base = 0x8310000
cpu.mem_map(base, 0x4000)
stack, farm = base + 0x3000, base + 0x2000
cpu.mem_write(0x78d9f8, pack("<I", base))
farm_pointer = unpack("<I", cpu.mem_read(0x78692c, 4))[0]
sales = []
messages = []


def capture(machine, address, _size, _data):
    sp = machine.reg_read(UC_X86_REG_ESP)
    if address == 0x582f0c:
        sales.append(unpack("<I", machine.mem_read(sp + 12, 4))[0])
    else:
        messages.append(unpack("<III", machine.mem_read(sp + 8, 12)))


# Replace task posting and window dispatch only. No queued sales or UI calls are executed.
for address in (0x582f0c, 0x408930):
    cpu.mem_write(address, b"\xc2\x10\x00")
    cpu.hook_add(UC_HOOK_CODE, capture, begin=address, end=address)
cpu.mem_write(0x460b1c, b"\xc3")

for farm_owner in (0, farm):
    cpu.mem_write(farm_pointer, pack("<I", farm_owner))
    cpu.mem_write(base, bytes(0x200))
    sales.clear()
    messages.clear()
    expected = [0x6ad6fc, 0x6adae8] + ([0x70049c, 0x708870, 0x70f9c0] if farm_owner else [])
    for attempt in (1, 2):
        cpu.reg_write(UC_X86_REG_ESP, stack)
        cpu.emu_start(0x6a97f0, 0x6a97fc, count=128)
        assert cpu.reg_read(UC_X86_REG_EIP) == 0x6a97fc
        assert sales == expected and cpu.mem_read(base + 0xe0, 1) == b"\x01"
        assert cpu.mem_read(base + 0x108, 1)[0] == (attempt == 2)
        assert messages == ([(0x80a, 1, 1)] if attempt == 2 else [])

print("10 signed receipt comparisons and 4 native recovery calls passed.")
