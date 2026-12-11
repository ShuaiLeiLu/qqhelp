"""Replay the pasture cub order's balance and receipt branches, without issuing an order."""

import json
import sys
from pathlib import Path
from struct import pack, unpack

root = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(root / "_pylibs"))
from unicorn import Uc, UC_ARCH_X86, UC_MODE_32, UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_EAX, UC_X86_REG_EBX, UC_X86_REG_ECX, UC_X86_REG_EDX, UC_X86_REG_EBP, UC_X86_REG_EIP, UC_X86_REG_ESP

code = (root / "_unpacked2/code.bin").read_bytes()
record = json.loads((root / "docs/evidence/QQHelper_1547_Ranch_Cub_Recovery.json").read_text(encoding="utf-8-sig"))
observed = record["data"]["normalized_result"]
offset = int(observed["address"], 16) - 0x401000
assert observed["complete"] and bytes.fromhex(observed["bytes_hex"]) == code[offset:offset + observed["returned_bytes"]]


def replay(retried, currency, coins, gold, message):
    cpu = Uc(UC_ARCH_X86, UC_MODE_32)
    cpu.mem_map(0x400000, 0x400000)
    cpu.mem_write(0x401000, code)
    base = 0x8310000
    cpu.mem_map(base, 0x4000)
    owner, species, wallet, raw, frame = (base + off for off in (0x100, 0x500, 0x900, 0xc00, 0x2000))
    for address, value in [(0x786598, wallet), (frame - 0x24, currency), (frame - 0xc, species),
                           (species + 0x14, 200), (species + 0x18, 10), (frame - 4, raw)]:
        cpu.mem_write(address, pack("<I", value))
    cpu.mem_write(wallet, pack("<q", coins))
    cpu.mem_write(owner + 0x38, pack("<q", gold))
    data = message.encode("gbk")
    cpu.mem_write(raw - 4, pack("<I", len(data)) + data + b"\0")
    cpu.reg_write(UC_X86_REG_EBX, owner)
    cpu.reg_write(UC_X86_REG_EBP, frame)
    cpu.reg_write(UC_X86_REG_ESP, frame - 0x100)
    events = []

    def hook(machine, address, _size, _data):
        if address not in (0x6b7c94, 0x6e2554):
            return
        esp = machine.reg_read(UC_X86_REG_ESP)
        ret = unpack("<I", machine.mem_read(esp, 4))[0]
        if address == 0x6b7c94:
            assert machine.reg_read(UC_X86_REG_EAX) == owner and machine.reg_read(UC_X86_REG_EDX) & 255 == 1
            events.append({0x6a1048: "coins", 0x6a1075: "gold", 0x6a10c4: "text"}[ret])
        machine.reg_write(UC_X86_REG_ESP, esp + (8 if address == 0x6e2554 else 4))
        machine.reg_write(UC_X86_REG_EIP, ret)

    cpu.hook_add(UC_HOOK_CODE, hook)
    cpu.emu_start(0x6a100e if retried else 0x6a1088, 0x6a10d9, count=2000)
    assert cpu.reg_read(UC_X86_REG_EIP) == 0x6a10d9
    return events


def replay_wallet_sources():
    cpu = Uc(UC_ARCH_X86, UC_MODE_32)
    cpu.mem_map(0x400000, 0x400000)
    cpu.mem_write(0x401000, code)
    cpu.mem_write(0x775000, (root / "_unpacked2/data.bin").read_bytes())
    base = 0x8310000
    cpu.mem_map(base, 0x4000)
    pasture, farm, frame = base + 0x100, base + 0x500, base + 0x2000
    shared = unpack("<I", cpu.mem_read(0x786598, 4))[0]
    assert shared == 0x78dc88
    cpu.reg_write(UC_X86_REG_EBP, frame)
    cpu.reg_write(UC_X86_REG_ESP, frame - 0x100)

    def execute(start, end, owner, amount):
        cpu.mem_write(frame - 4, pack("<I", owner))
        cpu.reg_write(UC_X86_REG_ECX, owner)
        cpu.reg_write(UC_X86_REG_EAX, amount & 0xffffffff)
        cpu.reg_write(UC_X86_REG_EDX, amount >> 32)
        cpu.emu_start(start, end, count=32)
        assert cpu.reg_read(UC_X86_REG_EIP) == end
        return [unpack("<q", cpu.mem_read(addr, 8))[0] for addr in (shared, pasture + 0x30, farm + 0x30)]

    assert execute(0x6a5356, 0x6a536f, pasture, 2000) == [2000, 2000, 0]
    assert execute(0x6ac8ae, 0x6ac8b7, pasture, 700) == [2000, 2700, 0]
    assert execute(0x6fd30d, 0x6fd326, farm, 2**32 - 1) == [2**32 - 1, 2700, 2**32 - 1]
    assert execute(0x7085bd, 0x7085c3, farm, 700) == [2**32 - 1, 2700, 2**32 + 699]
    assert execute(0x70a4d0, 0x70a4df, farm, 0) == [2**32 + 999, 2700, 2**32 + 699]
    assert execute(0x6a5356, 0x6a536f, pasture, 0) == [0, 0, 2**32 + 699]

    yellow = unpack("<I", cpu.mem_read(0x787470, 4))[0]
    assert yellow == 0x78db88
    for start, end, value in [(0x6fd1de, 0x6fd1f1, 2**32), (0x6a5392, 0x6a53a5, 0),
                              (0x6a5392, 0x6a53a5, 1), (0x6fd1de, 0x6fd1f1, 0)]:
        cpu.reg_write(UC_X86_REG_EAX, value & 0xffffffff)
        cpu.reg_write(UC_X86_REG_EDX, value >> 32)
        cpu.emu_start(start, end, count=16)
        assert cpu.reg_read(UC_X86_REG_EIP) == end
        assert cpu.mem_read(yellow, 1)[0] == int(value != 0)


if __name__ == "__main__":
    for retried in (False, True):
        for currency, coins, gold, low in [(1, 199, 0, "coins"), (1, 200, 0, None), (2, 0, 9, "gold"),
                                           (2, 0, 10, None), (1, 2**32, 0, None), (4, 0, 0, None)]:
            for message in ("请求被拒", "金币", "等级限制", "库存不足"):
                expected = [low] if retried and low else []
                if message != "请求被拒":
                    expected.append("text")
                assert replay(retried, currency, coins, gold, message) == expected
    print("48 native cub purchase balance and receipt cases passed.")
    replay_wallet_sources()
    print("Six interleaved wallet writes passed, including farm and ranch book rewards, pack coins and qword carry.")
    print("Four interleaved farm and ranch Yellow Diamond flag writes passed.")
