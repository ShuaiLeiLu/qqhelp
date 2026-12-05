import sys, struct
sys.path.insert(0, r'C:\workspace\qqhelper\_pylibs')
from unicorn import *
from unicorn.x86_const import *
from collections import Counter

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
            return rp + off if off < rs else None
    return None
def cstr(va):
    r = va2raw(va)
    if r is None: return None
    try:
        e = d.index(b'\x00', r)
    except ValueError:
        return None
    return d[r:e].decode('latin1')

def sec_of(va):
    for name, va0, vs, rp, rs in SECS:
        if va0 <= va < va0 + vs:
            return name
    return '?'

STUBBASE = 0x2000000
STUBCAP = 0x100000          # 1MB stub region (256K stubs * 4B min)
DYNSTART = STUBBASE + 0x20000  # dynamic stubs start after static zone
STACK_BASE = 0x0F000000
HEAP_BASE = 0x10000000
HEAP_SIZE = 0x4000000       # 64MB bump

mu = Uc(UC_ARCH_X86, UC_MODE_32)
mu.mem_map(IMAGE_BASE, 0x600000)
for name, va0, vs, rp, rs in SECS:
    if rs:
        mu.mem_write(va0, d[rp:rp+rs])
mu.mem_map(STACK_BASE, 0x100000)
mu.reg_write(UC_X86_REG_ESP, STACK_BASE + 0x80000)
mu.mem_map(STUBBASE, STUBCAP)
mu.mem_map(HEAP_BASE, HEAP_SIZE)
mu.mem_map(0xF000F000, 0x1000)   # return sentinel page
# initial stack top: return address = sentinel
mu.mem_write(STACK_BASE + 0x80000, struct.pack('<I', 0xF000F000))

# ---- parse import table, patch IAT slots with static stubs ----
imp_r = va2raw(IMAGE_BASE + 0x568FAC)
static = {}    # name -> addr
slot_name = {} # slot va -> name
addr = STUBBASE
def alloc_stub(name):
    global addr
    a = addr
    addr += 16
    return a
descs = []
i = 0
while True:
    o = imp_r + i*20
    ilt, ts, fc, name, ft = struct.unpack_from('<IIIII', d, o)
    if (ilt, ts, fc, name, ft) == (0,0,0,0,0):
        break
    descs.append((ilt, ts, fc, name, ft))
    i += 1
for ilt, ts, fc, name, ft in descs:
    dll = cstr(IMAGE_BASE + name)
    if dll is None:
        print('  skip desc: name rva %X -> None' % name)
        continue
    t = ilt if ilt else ft
    j = 0
    while True:
        rr = va2raw(IMAGE_BASE + t)
        if rr is None: break
        v = struct.unpack_from('<I', d, rr)[0]
        if v == 0: break
        fname = cstr(IMAGE_BASE + (v & 0x7FFFFFFF) + 2)  # skip 2-byte hint
        if fname is None:
            print('  skip thunk %X in %s' % (v, dll))
            t += 4
            j += 1
            continue
        full = dll + '!' + fname
        a = alloc_stub(full)
        static[full] = a
        if ft:
            slot = IMAGE_BASE + ft + j*4
            mu.mem_write(slot, struct.pack('<I', a))
            slot_name[slot] = full
        t += 4
        j += 1
print('descriptors:', len(descs), 'static stubs:', len(static))

# dynamic stub table (for GetProcAddress results)
dyn = {}       # name -> addr
dynnext = [DYNSTART]
def dyn_stub(name):
    if name in dyn:
        return dyn[name]
    a = dynnext[0]
    dynnext[0] += 16
    dyn[name] = a
    return a

# write static stub code: mov eax, self; ret
for nm, a in static.items():
    mu.mem_write(a, b'\xB8' + struct.pack('<I', a) + b'\xC3')

SPECIAL = {'GetModuleHandleA','LoadLibraryA','GetProcAddress','VirtualAlloc','VirtualFree',
           'ExitProcess','MessageBoxA','wsprintfA','VirtualProtect','GetStdHandle',
           'InitializeCriticalSection','EnterCriticalSection','LeaveCriticalSection'}
special_addr = {}
for nm in SPECIAL:
    # find static stub with this name (kernel32!GetProcAddress etc.)
    for full, a in static.items():
        if full.split('!')[1] == nm:
            special_addr[nm] = a
            mu.mem_write(a, b'\xC3')   # single ret; hook does the work
# GetProcAddress/VirtualAlloc may be resolved dynamically too -> ensure dyn stubs are C3
def ensure_c3(a):
    b = bytes(mu.mem_read(a, 1))
    if b != b'\xC3':
        mu.mem_write(a, b'\xC3')

log = open(r'C:\workspace\qqhelper\_emu_log.txt', 'w', encoding='utf-8')
calls = Counter()
loader_pcs = []
writes = []
state = {'n': 0, 'stop': None, 'modbase': 0xC0000000, 'libs': {}, 'nextlib': 0xC1000000}

def read_arg(mu, k):
    esp = mu.reg_read(UC_X86_REG_ESP)
    return struct.unpack('<I', bytes(mu.mem_read(esp + 4 + 4*k, 4)))[0]

def read_cstr_at(mu, va):
    try:
        b = bytes(mu.mem_read(va, 128))
    except UcError:
        r = va2raw(va)
        if r is None: return None
        return cstr(va)
    e = b.find(b'\x00')
    return b[:e].decode('latin1', 'replace')

def hook_code(mu, address, size, user):
    st = state
    st['n'] += 1
    CAP = int(sys.argv[1]) if len(sys.argv) > 1 else 6000000
    if st['n'] > CAP:
        st['stop'] = 'insn-limit'; mu.emu_stop(); return
    # stub region
    if STUBBASE <= address < STUBBASE + STUBCAP:
        # identify: search static, then dyn
        nm = None
        for full, a in static.items():
            if a == address: nm = full; break
        if nm is None:
            for full, a in dyn.items():
                if a == address: nm = full; break
        if nm is None:
            nm = '?%08X' % address
        calls[nm] += 1
        if calls[nm] <= 3 or sum(calls.values()) < 400:
            esp = mu.reg_read(UC_X86_REG_ESP)
            try:
                ret = struct.unpack('<I', bytes(mu.mem_read(esp, 4)))[0]
            except UcError:
                ret = 0
            log.write('STUB CALL %s (ret=%08X) n=%d\n' % (nm, ret, st['n']))
        base = nm.split('!')[1] if '!' in nm else nm
        if base == 'GetModuleHandleA':
            argn = read_cstr_at(mu, read_arg(mu, 0))
            log.write('CALL GetModuleHandleA(%r)\n' % argn)
            mu.reg_write(UC_X86_REG_EAX, st['modbase'])
        elif base == 'LoadLibraryA':
            argn = read_cstr_at(mu, read_arg(mu, 0))
            if argn not in st['libs']:
                st['libs'][argn] = st['nextlib']; st['nextlib'] += 0x10000
            log.write('CALL LoadLibraryA(%r) -> %08X\n' % (argn, st['libs'][argn]))
            mu.reg_write(UC_X86_REG_EAX, st['libs'][argn])
        elif base == 'GetProcAddress':
            hm = read_arg(mu, 0); nv = read_arg(mu, 1)
            pname = read_cstr_at(mu, nv)
            if pname is None and (nv & 3) == 0:
                pname = 'ord%d' % (nv & 0xFFFF)
            a = dyn_stub(pname)
            ensure_c3(a)
            log.write('CALL GetProcAddress(%08X, %r) -> %08X\n' % (hm, pname, a))
            mu.reg_write(UC_X86_REG_EAX, a)
        elif base == 'VirtualAlloc':
            lp = read_arg(mu, 0); sz = read_arg(mu, 1); at = read_arg(mu, 2); prot = read_arg(mu, 3)
            sz2 = (sz + 0xFFF) & ~0xFFF
            if lp == 0:
                ret = HEAP_BASE + (st.get('bump', 0))
                st['bump'] = st.get('bump', 0) + sz2 + 0x1000
                if st['bump'] > HEAP_SIZE - 0x10000:
                    st['stop'] = 'heap-exhausted'; mu.emu_stop()
            else:
                ret = lp
            log.write('CALL VirtualAlloc(lp=%08X, sz=%08X, at=%X, prot=%X) -> %08X\n' % (lp, sz, at, prot, ret))
            mu.reg_write(UC_X86_REG_EAX, ret)
        elif base == 'VirtualFree':
            log.write('CALL VirtualFree(%08X, %08X, %X)\n' % (read_arg(mu,0), read_arg(mu,1), read_arg(mu,2)))
            mu.reg_write(UC_X86_REG_EAX, 1)
        elif base == 'ExitProcess':
            log.write('CALL ExitProcess(%08X)\n' % read_arg(mu, 0))
            st['stop'] = 'ExitProcess'; mu.emu_stop()
        elif base == 'MessageBoxA':
            t = read_cstr_at(mu, read_arg(mu, 1)); c = read_cstr_at(mu, read_arg(mu, 2))
            log.write('CALL MessageBoxA(h=%08X, text=%r, cap=%r, type=%X)\n' % (read_arg(mu,0), t, c, read_arg(mu,3)))
            mu.reg_write(UC_X86_REG_EAX, 1)
        elif base == 'wsprintfA':
            log.write('CALL wsprintfA(...)\n')
            mu.reg_write(UC_X86_REG_EAX, 0)
        return
    if 0x401000 <= address < 0x775000:
        # CODE entry can be hit by the loader's own C3-trick call; only treat
        # it as program entry once the loader is done (detect later by sentinel).
        if address == 0x401000 and len(state.get('code_hits', [])) < 4:
            state.setdefault('code_hits', []).append(st['n'])
            log.write('--- PC entered CODE at %08X (insn %d) ---\n' % (address, st['n']))
        return
    if address == 0xF000F000:
        st['stop'] = 'LOADER-RETURNED-TO-OS'
        log.write('--- loader returned to OS sentinel (insn %d) ---\n' % st['n'])
        mu.emu_stop()
        return
    if 0x968000 <= address < 0x96A000 and len(loader_pcs) < 120000:
        loader_pcs.append(address)

def hook_write(mu, access, address, size, value, user):
    if len(writes) < 4000:
        s = sec_of(address)
        if s in ('CODE', 'DATA', '.rsrc', '.adata', 'BSS'):
            writes.append((address, size, value, s))

mu.hook_add(UC_HOOK_CODE, hook_code)
mu.hook_add(UC_HOOK_MEM_WRITE, hook_write)

try:
    CAP = int(sys.argv[1]) if len(sys.argv) > 1 else 6000000
    mu.emu_start(0x968001, 0, count=CAP)
except UcError as e:
    print('UcError:', e, 'at', hex(mu.reg_read(UC_X86_REG_EIP)), 'insn', state['n'])

log.close()
print('stopped:', state['stop'], '| insns:', state['n'])
print('libs:', state['libs'])
print('--- calls ---')
for nm, c in calls.most_common(60):
    print('  %8d  %s' % (c, nm))
print('--- loader pc count:', len(loader_pcs))
print('--- writes into payload sections:', len(writes))
wc = Counter(w[3] for w in writes)
print('   by section:', dict(wc))
for w in writes[:20]:
    print('   %08X sz=%d val=%08X [%s]' % w)
print('EIP =', hex(mu.reg_read(UC_X86_REG_EIP)))

import capstone
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
with open(r'C:\workspace\qqhelper\_loader_trace.txt', 'w', encoding='utf-8') as f:
    for pc in loader_pcs:
        r = va2raw(pc)
        f.write('%08X  ' % pc)
        if r is not None:
            for ins in md.disasm(d[r:r+16], pc):
                f.write('%s %s\n' % (ins.mnemonic, ins.op_str))
                break
        else:
            f.write('??\n')
print('loader trace written:', len(loader_pcs))

# ---- post-run memory inspection ----
def rd(va, n):
    return bytes(mu.mem_read(va, n))
print('--- IAT slot region after run (0x968F5C..0x969060) ---')
b = rd(0x968F5C, 0x104)
for i in range(0, len(b), 4):
    v = struct.unpack_from('<I', b, i)[0]
    print('  %08X: %08X' % (0x968F5C + i, v))
print('--- user32+ thunk region (0x969230..0x9692C0) ---')
b = rd(0x969230, 0x90)
for i in range(0, len(b), 4):
    v = struct.unpack_from('<I', b, i)[0]
    print('  %08X: %08X' % (0x969230 + i, v))
print('--- at 0x401000 (CODE entry) ---')
print(' ', rd(0x401000, 32).hex(' '))
print('--- heap head 0x10000000 ---')
print(' ', rd(HEAP_BASE, 64).hex(' '))
print('--- bump used:', hex(state.get('bump', 0)))
print('--- [0x968435] =', hex(struct.unpack('<I', rd(0x968435, 4))[0]))
print('--- [0x968426]/[0x968560]/[0x968564] =',
      hex(struct.unpack('<I', rd(0x968426, 4))[0]),
      hex(struct.unpack('<I', rd(0x968560, 4))[0]),
      hex(struct.unpack('<I', rd(0x968564, 4))[0]))
# heap diff: which heap ranges were written non-zero?
hb = rd(HEAP_BASE, min(HEAP_SIZE, 0x1000000))
nz = 0
first_nz = None
for i in range(0, len(hb), 16):
    if any(hb[i:i+16]):
        nz += 1
        if first_nz is None:
            first_nz = i
print('--- heap nonzero 16B blocks (first 16MB):', nz, 'first at +0x%X' % first_nz if first_nz is not None else '')