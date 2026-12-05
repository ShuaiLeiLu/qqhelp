import sys, struct
sys.path.insert(0, r'C:\workspace\qqhelper\_pylibs')
from capstone import *
from capstone.x86 import *

P = r'C:\workspace\qqhelper\QQHelper_1547.exe'
d = open(P, 'rb').read()
IMAGE_BASE = 0x400000
SECS = [
    ('CODE',   0x401000, 0x374000, 0x000400, 0x121200),
    ('DATA',   0x775000, 0x013000, 0x121600, 0x006600),
    ('.idata', 0x78E000, 0x004000, 0x127C00, 0x001400),
    ('.rdata', 0x793000, 0x001000, 0x129000, 0x000200),
    ('.rsrc',  0x7C7000, 0x1A1000, 0x129200, 0x09F400),
    ('.help',  0x968000, 0x018000, 0x1C8600, 0x017A00),
]
def va2raw(va):
    for name, va0, vs, rp, rs in SECS:
        if va0 <= va < va0 + vs:
            off = va - va0
            return rp + off if off < rs else None
    return None

md = Cs(CS_ARCH_X86, CS_MODE_32)
md.detail = True

# linear sweep .help from after the two EIP-getter dances to import descriptors
start, end = 0x96802F, 0x968FAC
r = va2raw(start)
code = d[r:r + (end - start)]
print('=== linear sweep .help code zone ===')
last = start
for ins in md.disasm(code, start):
    ann = ''
    for op in ins.operands:
        if op.type == X86_OP_IMM and 0x960000 <= op.imm < 0x990000:
            rr = va2raw(op.imm)
            if rr is not None:
                s = d[rr:rr+24]
                txt = ''.join(chr(c) if 32 <= c < 127 else '.' for c in s)
                ann += '   ; "%s"' % txt.rstrip()
        elif op.type == X86_OP_MEM and op.mem.disp and 0x960000 <= op.mem.disp < 0x990000:
            ann += '   ; [%08X]' % op.mem.disp
    print('%08X  %-7s %-30s%s' % (ins.address, ins.mnemonic, ins.op_str, ann))
    last = ins.address + ins.size
print('sweep ended at %08X' % last)