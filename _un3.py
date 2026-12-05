import sys, struct
sys.path.insert(0, r'C:\workspace\qqhelper\_pylibs')
import capstone
from capstone.x86 import *

P = r'C:\workspace\qqhelper\QQHelper_1547.exe'
d = open(P, 'rb').read()
SECS = [
    ('CODE',   0x401000, 0x374000, 0x000400, 0x121200),
    ('DATA',   0x775000, 0x013000, 0x121600, 0x006600),
    ('BSS',    0x788000, 0x006000, 0x127C00, 0x000000),
    ('.idata', 0x78E000, 0x004000, 0x127C00, 0x001400),
    ('.tls',   0x792000, 0x001000, 0x129000, 0x000000),
    ('.rdata', 0x793000, 0x001000, 0x129000, 0x000200),
    ('.reloc', 0x794000, 0x033000, 0x129200, 0x000000),
    ('.rsrc',  0x7C7000, 0x1A1000, 0x129200, 0x09F400),
    ('.help',  0x968000, 0x018000, 0x1C8600, 0x017A00),
    ('.adata', 0x980000, 0x001000, 0x1E0000, 0x000000),
]
def va2raw(va):
    for name, va0, vs, rp, rs in SECS:
        if va0 <= va < va0 + vs:
            off = va - va0
            return rp + off if off < rs else None
    return None
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
md.detail = True

def dis(start, end, label=''):
    r = va2raw(start)
    code = d[r:r + (end - start)]
    print('=== %s %08X..%08X ===' % (label, start, end))
    for ins in md.disasm(code, start):
        ann = ''
        for op in ins.operands:
            if op.type == X86_OP_IMM and 0x400000 <= op.imm < 0x990000:
                rr = va2raw(op.imm)
                if rr is not None:
                    s = d[rr:rr+20]
                    txt = ''.join(chr(c) if 32 <= c < 127 else '.' for c in s)
                    ann += '  ; "%s"' % txt.rstrip('\x00')
        print('%08X  %-24s %s%s' % (ins.address, ins.mnemonic, ins.op_str, ann))
        if ins.address >= end - 2:
            break

dis(0x96808A, 0x9681CE, 'island A (loop driver)')
dis(0x9681CE, 0x96839A, 'island B (after entries done)')
dis(0x96839A, 0x968441, 'island C (alt branch)')