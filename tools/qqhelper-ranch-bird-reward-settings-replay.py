"""Replay the contiguous bird tree, sprite, atlas and ordinary stocking controls."""
import json
from contextlib import redirect_stdout
from io import StringIO
from pathlib import Path
from runpy import run_path

keys = [group + reward for group in ("Bird", "LevelUp") for reward in ("JZ", "JB", "JY", "JL", "DQ", "QYB")]
keys = ["AutoCallFlyHelp", "AutoSaleFly", *keys, "SpritePlayGame", "AutoBuyToyJZ", "AutoBuyToyJB"]
keys.extend(("MCBookAnimal", "MCHBookAnimal", "LightAllAnimals", "AutoGoldAnimal"))
for house in ("Wo", "Pe"):
    keys.extend((house + "Animal", "TopLevel" + house + "Animal", "TopMoney" + house + "Animal",
                 "TopExp" + house + "Animal", house + "Bag", house + "BagFirst"))
keys.extend(("WoResearch", "PeResearch", "UpWoKY", "UpPeKY"))
keys.extend(("AutoBuyFood", "AutoBuyFeed"))
keys.extend(("NOMCFullBag", "AutoXunBao"))
keys.extend(("MCUseTool", "NOHarvest", "AutoMCFreshExp", "AutoMCFreshExpOnly"))
keys.append("MCLoginSign")
keys.extend(("MyMCHelp", "MyPost"))
keys.extend(("MCFriendHelp", "FriendPost", "FullPost", "AutoFeed"))
keys.extend(("MCNoScrounge", "MCWhiteNoScrounge", "MCWhiteNoHelp", "MCWhiteGift"))
keys.extend(("MCLowLevel", "MCHelpScan"))
keys.extend(("UpWo", "UpPe"))
keys.extend(("MCAutoSale", "MCCubAutoSale"))
keys.extend(("MCWorkRest", "MCCheckTime"))
keys.extend(("MCScanFriendRest", "MCScroungeDelay"))
keys.extend(("RefreshMyPasture", "isHunter"))
keys.append("CloseIsMin")
keys.extend(("WorkUntil", "OnlyOneTime"))
offsets = (0x520, 0x524, 0x544, 0x548, 0x54c, 0x550, 0x584, 0x588, 0x558, 0x55c, 0x560, 0x564, 0x58c, 0x590,
           0x53c, 0x56c, 0x570, 0x434, 0x580, 0x4f4, 0x534,
           0x35c, 0x444, 0x454, 0x458, 0x43c, 0x47c, 0x368, 0x448, 0x44c, 0x450, 0x440, 0x480,
           0x420, 0x42c, 0x4fc, 0x500, 0x3d8, 0x3f8, 0x574, 0x57c, 0x410, 0x504, 0x468, 0x478, 0x484,
           0x310, 0x3bc, 0x330, 0x3c0, 0x3f0, 0x3f4, 0x3fc, 0x460, 0x45c, 0x470, 0x334, 0x34c, 0x314, 0x318,
           0x4b8, 0x4e8, 0x3c4, 0x3a8, 0x390, 0x33c, 0x308, 0x348, 0x46c, 0x400, 0x464)


def replay(indices):
    with redirect_stdout(StringIO()):
        runtime = run_path(str(Path(__file__).with_name("qqhelper-farm-json-level-replay.py")))

    from unicorn import UC_HOOK_CODE
    from unicorn.x86_const import UC_X86_REG_EAX, UC_X86_REG_EBX, UC_X86_REG_EDX, UC_X86_REG_EIP, UC_X86_REG_ESI, UC_X86_REG_ESP

    cpu, read, write, buf, obj = (runtime[key] for key in ("cpu", "read", "write", "buf", "obj"))
    form, settings, vtable, setter = 0x940000, 0x950100, 0x942000, 0x943000
    controls = {}
    for index, offset in enumerate(offsets):
        control = 0x941000 + index * 16
        controls[control] = keys[index]
        write(form + offset, control)
        write(control, vtable)
    write(vtable + 0xcc, setter)
    cpu.mem_write(setter, b"\xc3")
    write(0x950000, settings)

    def capture(machine, _address, _size, _data):
        key = controls[machine.reg_read(UC_X86_REG_EAX)]
        checks[key] = machine.reg_read(UC_X86_REG_EDX) & 255

    cpu.hook_add(UC_HOOK_CODE, capture, begin=setter, end=setter)
    for index in indices:
        selected = keys[index]
        document = {keys[(index + offset) % len(keys)]: value for offset, value in enumerate((False, 0, "", None), 1)}
        document[selected] = ("false", "0", True, 1, [], {})[index % 6]
        if selected == "OnlyOneTime":
            document["WorkUntil"] = True  # the form clears this checkbox on load
        raw = json.dumps(document).encode("utf-16le")
        write(buf - 4, len(raw))
        cpu.mem_write(buf, raw + b"\0\0")
        write(obj, 0)
        runtime["call"](0x5e5b04, buf, obj)
        write(settings + 4, read(obj))
        cpu.reg_write(UC_X86_REG_ESI, 0x950000)
        cpu.reg_write(UC_X86_REG_EBX, form)
        cpu.reg_write(UC_X86_REG_ESP, 0x9ff000)
        checks = {}
        for start, end in ((0x68c868, 0x68c887), (0x68c8a3, 0x68c93e), (0x68c95a, 0x68c9b7), (0x68c9d3, 0x68ca8d),
                           (0x68cab8, 0x68cb15), (0x68cb31, 0x68cb6f), (0x68cb8b, 0x68cbe8), (0x68cca2, 0x68d11d),
                           (0x68d178, 0x68d197), (0x68d1f2, 0x68d28d), (0x68d2ff, 0x68d31e), (0x68d365, 0x68d384),
                           (0x68d3cb, 0x68d42e), (0x68d475, 0x68d494)):
            cpu.emu_start(start, end, count=4000000)
            assert cpu.reg_read(UC_X86_REG_EIP) == end
        assert checks == {key: int(key == selected) for key in keys}, (selected, checks)

    if 0 in indices:
        from unicorn.x86_const import UC_X86_REG_FPCW
        cpu.reg_write(UC_X86_REG_FPCW, 0x1332)
        raw = b'{"MCWorkTime":30.75,"MCRestTime":2.5,"MCCheckServerTimeNum":9.75}'.decode().encode("utf-16le")
        write(buf - 4, len(raw))
        cpu.mem_write(buf, raw + b"\0\0")
        write(obj, 0)
        runtime["call"](0x5e5b04, buf, obj)
        interface = read(obj)
        out = runtime["output"]
        for key, text in ((0x68de58, "30"), (0x68de74, "2"), (0x68df4c, "9")):
            write(out, 0)
            cpu.reg_write(runtime["CX"], out)
            runtime["call"](read(read(interface) + 0x4c), interface, key)
            value = read(out)
            assert bytes(cpu.mem_read(value, read(value - 4))).decode("utf-16le") == text
        for key, minutes in ((0x761e10, 31), (0x761e5c, 2)):
            runtime["call"](read(read(interface) + 0x34), interface, key)
            assert cpu.reg_read(UC_X86_REG_EAX) == minutes
        print("Three timer edit texts and two independent work/rest integer reads passed.")
        from unicorn.x86_const import UC_X86_REG_EBP
        frame = 0x972000
        saved_bp = cpu.reg_read(UC_X86_REG_EBP)
        edit_text = {}
        def read_edit(machine, address, size, data):
            write(machine.reg_read(UC_X86_REG_EDX), edit_text[machine.reg_read(UC_X86_REG_EAX)])
            sp = machine.reg_read(UC_X86_REG_ESP)
            machine.reg_write(UC_X86_REG_EIP, read(sp))
            machine.reg_write(UC_X86_REG_ESP, sp + 4)
        getter = cpu.hook_add(UC_HOOK_CODE, read_edit, begin=0x45a1b0, end=0x45a1b0)
        write(read(0x786530), settings)
        write(settings + 4, interface)
        for work, rest in (("17", "2"), ("30", "7")):
            cpu.mem_write(frame - 0x20, bytes(0x20))
            write(frame - 4, form)
            for offset, text in ((0x3c8, work), (0x3d0, rest)):
                widget = form + offset + 0x10000
                write(form + offset, widget)
                ptr = runtime["allocate"](len(text) + 12) + 8
                write(ptr - 8, -1)
                write(ptr - 4, len(text))
                cpu.mem_write(ptr, text.encode("ascii") + b"\0")
                edit_text[widget] = ptr
            cpu.reg_write(UC_X86_REG_EBP, frame)
            cpu.reg_write(UC_X86_REG_ESP, 0x9ff000)
            cpu.emu_start(0x68b35b, 0x68b3c1, count=500000)
            assert cpu.reg_read(UC_X86_REG_EIP) == 0x68b3c1
            for key, expected in ((0x761e10, int(work)), (0x761e5c, int(rest))):
                runtime["call"](read(read(interface) + 0x34), interface, key)
                assert cpu.reg_read(UC_X86_REG_EAX) == expected
        # Run the real checkbox and minute setters together. Supply just the
        # checkbox state and the text returned by the two Windows controls.
        checkbox, clock_edit, check_method = form + 0x103a8, form + 0x103ac, setter + 0x100
        write(form + 0x3a8, checkbox)
        write(checkbox, vtable)
        write(vtable + 0xc8, check_method)
        write(form + 0x3ac, clock_edit)
        ptr = runtime["allocate"](16) + 8
        write(ptr - 8, -1)
        write(ptr - 4, 2)
        cpu.mem_write(ptr, b"47\0")
        edit_text[clock_edit] = ptr
        cpu.mem_write(check_method, b"\xa1" + (check_method + 16).to_bytes(4, "little") + b"\xc3")
        for enabled in (0, 1):
            write(check_method + 16, enabled)
            cpu.mem_write(frame - 0x30, bytes(0x30))
            write(frame - 4, form)
            cpu.reg_write(UC_X86_REG_EBP, frame)
            cpu.reg_write(UC_X86_REG_ESP, 0x9ff000)
            cpu.emu_start(0x68b465, 0x68b4bf, count=500000)
            assert cpu.reg_read(UC_X86_REG_EIP) == 0x68b4bf
            runtime["call"](read(read(interface) + 0x2c), interface, 0x68c578)
            assert cpu.reg_read(UC_X86_REG_EAX) & 255 == enabled
            write(out, 0)
            cpu.reg_write(runtime["CX"], out)
            runtime["call"](read(read(interface) + 0x4c), interface, 0x68c594)
            value = read(out)
            assert bytes(cpu.mem_read(value, read(value - 4))).decode("utf-16le") == "47"
        print("Clock minutes persisted with the native checkbox switched off and on.")
        cpu.hook_del(getter)
        cpu.reg_write(UC_X86_REG_EBP, saved_bp)
        print("Two native saves wrote both timer edits for subsequent scheduler reads.")
        combo = 0x946000
        write(form + 0x40c, combo)
        write(form + 0x3b0, combo + 16)
        for token, expected in (('"00"', 0), ('"01"', 1), ('"+$1"', 1), ("0.5", 0),
                                ("true", 1), ("9007199254740993", 1), ("2", 2)):
            raw = ('{"DoTypeApp":' + token + ',"MCOneKeySet":' + token + '}').encode("utf-16le")
            write(buf - 4, len(raw))
            cpu.mem_write(buf, raw + b"\0\0")
            write(obj, 0)
            runtime["call"](0x5e5b04, buf, obj)
            write(settings + 4, read(obj))
            cpu.reg_write(UC_X86_REG_ESI, 0x950000)
            cpu.reg_write(UC_X86_REG_EBX, form)
            cpu.reg_write(UC_X86_REG_ESP, 0x9ff000)
            cpu.emu_start(0x68d459, 0x68d470, count=50000)
            assert cpu.reg_read(UC_X86_REG_EIP) == 0x68d470
            assert cpu.reg_read(UC_X86_REG_EAX) == combo and cpu.reg_read(UC_X86_REG_EDX) == expected, token
            cpu.emu_start(0x68d3af, 0x68d3c6, count=50000)
            assert cpu.reg_read(UC_X86_REG_EIP) == 0x68d3c6
            assert cpu.reg_read(UC_X86_REG_EAX) == combo + 16 and cpu.reg_read(UC_X86_REG_EDX) == expected, token
        print("7 native timed-action and 7 ranch preset combo indices matched.")


# Use fresh emulator heaps for independent batches of settings documents.
for first in range(0, len(keys), 8):
    replay(range(first, min(first + 8, len(keys))))
print(f"{len(keys)} native ranch selections matched all {len(keys)**2} control states.")
