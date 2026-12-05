import sys, os, struct
sys.path.insert(0, r'C:\workspace\qqhelper\_pylibs')
from capstone import *
from capstone.x86 import *

P = r'C:\workspace\qqhelper\QQHelper_1547.exe'
d = open(P, 'rb').read()

IMAGE_BASE = 0x400000
# sections: (name, va, vsize, rawoff, rawsize)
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
            if off < rs:
                return rp + off
            return None  # bss-like gap
    return None

md = Cs(CS_ARCH_X86, CS_MODE_32)
md.detail = True

def disasm_at(va, maxlen=40):
    r = va2raw(va)
    if r is None:
        return []
    code = d[r:r+maxlen*8]
    out = []
    for ins in md.disasm(code, va):
        out.append(ins)
        if len(out) >= maxlen:
            break
    return out

# ---- recursive traversal from entry ----
ENTRY = 0x968001
visited = set()
worklist = [ENTRY]
lines = []
# known data anchors (VA) where strings live — stop traversal there
DATA_STOPS = set()
for a in [0x968071, 0x96807e, 0x968441, 0x96844e, 0x96845a, 0x968465, 0x968471,
          0x96847b, 0x968488, 0x968f6c, 0x969150, 0x9692ca]:
    DATA_STOPS.add(a)

def is_data_area(va):
    # .help region after the code: strings zone
    return va >= 0x968071 and va < 0x969800 and va not in (0x968FAC,)

count = 0
while worklist and count < 3000:
    va = worklist.pop(0)
    if va in visited:
        continue
    visited.add(va)
    insns = disasm_at(va, 200)
    if not insns:
        lines.append('%08X  ??' % va)
        continue
    count += len(insns)
    # linear decode from va, follow flow
    for ins in insns:
        if ins.address in visited and ins.address != va:
            break
        txt = '%08X  %-8s %s' % (ins.address, ins.mnemonic, ins.op_str)
        # annotate immediates that look like VAs
        lines.append(txt)
        m = ins.mnemonic
        ops = ins.operands
        stop = False
        if m in ('jmp',) and len(ops) == 1 and ops[0].type == X86_OP_IMM:
            worklist.append(ops[0].imm)
            stop = True
        elif m in ('call',) and len(ops) == 1 and ops[0].type == X86_OP_IMM:
            worklist.append(ops[0].imm)
        elif m.startswith('j') and m != 'jmp' and len(ops) == 1 and ops[0].type == X86_OP_IMM:
            worklist.append(ops[0].imm)
        if stop:
            break
        if m == 'ret' or m == 'retf' or m == 'iret' or m == 'hlt':
            break
        if ins.address >= 0x968071:  # ran into data zone
            lines.append('  --- entered data zone at %08X ---' % ins.address)
            break

print('\n'.join(lines))
print('total insns decoded:', count)