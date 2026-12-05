import sys, os, struct
sys.path.insert(0, r'C:\workspace\qqhelper\_pylibs')
from unicorn import *
from unicorn.x86_const import *
import capstone

P = r'C:\workspace\qqhelper\QQHelper_1547.exe'
d = open(P, 'rb').read()

IMAGE_BASE = 0x400000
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
            return None
    return None

def cstr(va):
    r = va2raw(va)
    if r is None: return None
    e = d.index(b'\x00', r)
    return d[r:e].decode('latin1')

# ---------- parse import table ----------
IMP_DIR_RVA = 0x568FAC
imp_r = va2raw(IMAGE_BASE + IMP_DIR_RVA)
descs = []
i = 0
while True:
    o = imp_r + i*20
    ilt, ts, fc, name, ft = struct.unpack_from('<IIIII', d, o)
    if ilt == 0 and ts == 0 and fc == 0 and name == 0 and ft == 0:
        break
    descs.append((ilt, ts, fc, name, ft))
    i += 1
print('import descriptors:', len(descs))

api = {}          # name -> stub address
slot_api = {}     # iat VA -> api name
STUBBASE = 0x2000000
nstub = 0
def stub_for(name):
    global nstub
    if name not in api:
        api[name] = STUBBASE + nstub*8
        nstub += 1
    return api[name]

mu = Uc(UC_ARCH_X86, UC_MODE_32)
# image
mu.mem_map(IMAGE_BASE, 0x600000)
for name, va0, vs, rp, rs in SECS:
    if rs:
        mu.mem_write(va0, d[rp:rp+rs])
# stack
STACK_BASE = 0x0F000000
mu.mem_map(STACK_BASE, 0x100000)
mu.reg_write(UC_X86_REG_ESP, STACK_BASE + 0x80000)
mu.reg_write(UC_X86_REG_EBP, 0)
# stubs area
mu.mem_map(STUBBASE, 0x10000)
for des in descs:
    ilt, ts, fc, name, ft = des
    dll = cstr(IMAGE_BASE + name)
    # walk ILT
    t = ilt if ilt else ft
    j = 0
    while True:
        v = struct.unpack_from('<I', d, va2raw(IMAGE_BASE + t) + j*4)[0]
        if v == 0: break
        fname = cstr(IMAGE_BASE + (v & 0x7FFFFFFF))
        if ft:
            slot = IMAGE_BASE + ft + j*4
            sa = stub_for(dll + '!' + fname)
            mu.mem_write(slot, struct.pack('<I', sa))
            slot_api[slot] = dll + '!' + fname
        t_next = None
        j += 1
print('api stubs:', nstub, 'slots patched:', len(slot_api))
for nm, a in sorted(api.items(), key=lambda kv: kv[1]):
    print('  %08X %s' % (a, nm))

# write stub code: mov eax, <id>; ret
for nm, a in api.items():
    mu.mem_write(a, b'\xB8' + struct.pack('<I', a) + b'\xC3')

md = Cs(CS_ARCH_X86, CS_MODE_32)
md.detail = True

trace = open(r'C:\workspace\qqhelper\_trace.txt', 'w', encoding='utf-8')
calls = []
state = {'n': 0, 'stop': None}

BUMP = {'base': 0x10000000, 'ptr': 0x10000000}
mu.mem_map(BUMP['base'], 0x4000000)  # 64MB bump allocator region

def hook_code(mu, address, size, user):
    state['n'] += 1
    if state['n'] > 4000000:
        state['stop'] = 'insn-limit'
        mu.emu_stop()
        return
    # stub region?
    if STUBBASE <= address < STUBBASE + 0x10000:
        # find which stub
        for nm, a in api.items():
            if a == address:
                calls.append(nm)
                trace.write('%08X  CALL %s\n' % (mu.reg_read(UC_X86_REG_EIP) - 5 if False else 0, nm))
                break
        return
    if 0x401000 <= address < 0x775000:
        state['stop'] = 'in-CODE@%08X' % address
        trace.write('--- entered CODE section at %08X (insn %d) ---\n' % (address, state['n']))
        mu.emu_stop()
        return
    try:
        code = mu.mem_read(address, 16)
        for ins in md.disasm(bytes(code), address):
            trace.write('%08X  %-22s %s %s\n' % (ins.address, ins.bytes.hex(), ins.mnemonic, ins.op_str))
            break
    except Exception:
        trace.write('%08X  ??\n' % address)

def hook_intr(mu, num, user):
    pass

mu.hook_add(UC_HOOK_CODE, hook_code)

# VirtualAlloc etc. resolved via GetProcAddress stubs: our generic stub returns the stub address itself.
# But VirtualAlloc must actually allocate. Give named stubs special behavior via call log:
# We intercept by checking EIP right after a call to a stub whose name is VirtualAlloc.
# Simpler: patch behavior — re-create stubs for the dynamic names when GetProcAddress is called.
# GetProcAddress stub receives (hModule, lpszProc) in stdcall; our generic stub just returns eax=addr.
# The loader then calls the returned addr. To special-case, make GetProcAddress return
# addresses from a second region with trampolines that set eax appropriately.

# We'll do post-processing instead: run, and if we hit problems, iterate.

try:
    mu.emu_start(0x968001, 0, count=4000000)
except UcError as e:
    print('UcError:', e, 'at', hex(mu.reg_read(UC_X86_REG_EIP)), 'insn', state['n'])

trace.close()
print('stopped:', state['stop'], 'insns:', state['n'])
print('calls:', len(calls))
from collections import Counter
for nm, c in Counter(calls).most_common(40):
    print('  %6d  %s' % (c, nm))
print('EIP =', hex(mu.reg_read(UC_X86_REG_EIP)))
print('EAX =', hex(mu.reg_read(UC_X86_REG_EAX)))
print('ESP =', hex(mu.reg_read(UC_X86_REG_ESP)))