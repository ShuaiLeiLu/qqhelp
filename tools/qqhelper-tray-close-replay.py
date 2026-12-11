"""Replay the main form's close command and tray decisions with no Windows UI."""

import sys
from pathlib import Path
from struct import pack

root = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(root / "_pylibs"))
from unicorn import Uc, UC_ARCH_X86, UC_HOOK_CODE, UC_MODE_32
from unicorn.x86_const import UC_X86_REG_EAX, UC_X86_REG_EDX, UC_X86_REG_EIP, UC_X86_REG_ESP

cpu = Uc(UC_ARCH_X86, UC_MODE_32)
cpu.mem_map(0x400000, 0x400000)
cpu.mem_write(0x401000, (root / "_unpacked2/code.bin").read_bytes())
cpu.mem_map(0x900000, 0x8000)
form, tray, message, slot, config, settings, vtable, stack = range(0x900000, 0x908000, 0x1000)
getter = vtable + 0x100


def pointer(address, value):
    cpu.mem_write(address, pack("<I", value))


pointer(form + 0x2f8, tray)
pointer(0x786530, slot)
pointer(config + 4, settings)
pointer(settings, vtable)
pointer(vtable + 0x2c, getter)
pointer(0x7870d0, slot + 4)
assert bytes(cpu.mem_read(0x764f90, 20)).decode("utf-16le") == "CloseIsMin"
events = []


def observe(cpu, address, size, label):
    events.append(label)
    if address == getter:
        assert cpu.reg_read(UC_X86_REG_EDX) == 0x764f90
        cpu.reg_write(UC_X86_REG_EAX, setting)


# Replace only the external decisions/effects. Run the two callers intact.
for address, label in [(getter, "read"), (0x4763a0, "default"), (0x47a20c, "minimize"),
                       (0x6596c4, "hide"), (0x4045b4, "dispatch")]:
    cpu.mem_write(address, b"\xc3")
    cpu.hook_add(UC_HOOK_CODE, observe, label, begin=address, end=address)

cases = [
    (0xf020, config, 1, 1, 1, ["default"]),
    (0xf061, config, 1, 1, 1, ["default"]),
    (0xf060, 0, 1, 1, 1, ["default"]),
    (0xf060, config, 0, 1, 1, ["read", "default"]),
]
for enabled, hide in [(0, 0), (0, 1), (1, 0), (1, 1)]:
    expected = ["read", "minimize"] + (["hide"] if enabled and hide else []) + ["dispatch"]
    cases.append((0xf060, config, 1, enabled, hide, expected))

for command, active_config, setting, enabled, hide, expected in cases:
    events.clear()
    pointer(message + 4, command)
    pointer(slot, active_config)
    cpu.mem_write(tray + 0x290, bytes([enabled]))
    cpu.mem_write(tray + 0x298, bytes([hide]))
    pointer(stack, 0x400000)
    cpu.reg_write(UC_X86_REG_ESP, stack)
    cpu.reg_write(UC_X86_REG_EAX, form)
    cpu.reg_write(UC_X86_REG_EDX, message)
    cpu.emu_start(0x764f40, 0x400000, count=100)
    assert cpu.reg_read(UC_X86_REG_EIP) == 0x400000
    assert events == expected, (command, active_config, setting, enabled, hide, events)
print(f"{len(cases)} native close-command and tray dispatch cases passed.")

# Enter via the real menu and tray click handlers. Stub the operating-system
# restore and icon effects while keeping the component dispatch intact.
cpu.mem_map(0, 0x1000)
for address, label in [(0x47a2bc, "restore"), (0x6596d8, "icon")]:
    cpu.mem_write(address, b"\xc3")
    cpu.hook_add(UC_HOOK_CODE, observe, label, begin=address, end=address)

resources = (root / "_unpacked2/rsrc.bin").read_bytes()
component = resources.index(b"\x0bTRzTrayIcon\x0aRzTrayIcon")
assert b"\x09RestoreOn\x07\x0cticLeftClick" in resources[component:component + 100]
code = (root / "_unpacked2/code.bin").read_bytes()
assert b"\x07ticNone\x0cticLeftClick\x0fticLeftDblClick\x0eticLeftClickUp" in code
for entry, receiver, enabled, expected in [
    (0x75d3a0, form, 1, ["restore", "icon", "dispatch"]),
    (0x75d3a0, form, 0, ["restore", "dispatch"]),
    (0x659a58, tray, 1, ["restore", "icon", "dispatch"]),
    (0x659a98, tray, 1, []),
    (0x659ad8, tray, 1, []),
]:
    events.clear()
    cpu.mem_write(tray + 0x290, bytes([enabled]))
    cpu.mem_write(tray + 0x29d, b"\x01")
    pointer(stack, 0x400000)
    cpu.reg_write(UC_X86_REG_ESP, stack)
    cpu.reg_write(UC_X86_REG_EAX, receiver)
    cpu.emu_start(entry, 0x400000, count=100)
    assert cpu.reg_read(UC_X86_REG_EIP) == 0x400000
    assert events == expected, (entry, events)
    assert cpu.mem_read(tray + 0x29c, 1) == b"\0"
print("5 native menu and tray restore dispatch cases passed.")
