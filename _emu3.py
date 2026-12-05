import sys, struct, re
sys.path.insert(0, r'C:\workspace\qqhelper\_pylibs')
from unicorn import *
from unicorn.x86_const import *
from collections import Counter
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

STUBBASE = 0x02000000
STUBCAP = 0x200000
DYNSTART = STUBBASE + 0x40000
STACK_BASE = 0x0F000000
HEAP_BASE = 0x10000000
HEAP_SIZE = 0x4000000
SENTINEL = 0xF000F000

# stdcall arg counts (bytes to clean) for known APIs; default 16
ARGCLEAN = {
    'GetModuleHandleA':4,'LoadLibraryA':4,'LoadLibraryExA':8,'GetProcAddress':8,
    'VirtualAlloc':16,'VirtualAllocEx':20,'VirtualFree':12,'VirtualFreeEx':16,'VirtualProtect':16,'VirtualQuery':12,
    'ExitProcess':4,'ExitThread':4,'MessageBoxA':16,'wsprintfA':16,
    'GetLastError':0,'GetTickCount':0,'GetCommandLineA':0,'GetCurrentProcess':0,'GetCurrentThreadId':0,
    'GetCurrentProcessId':0,'GetACP':0,'GetVersion':0,'GetThreadLocale':0,'GetUserDefaultLCID':0,
    'GetSystemDefaultLangID':0,'GetFileType':0,'GetStdHandle':4,'GetEnvironmentStrings':0,
    'Sleep':4,'MulDiv':12,'timeGetTime':0,'WSACleanup':0,'WSAGetLastError':0,
    'CloseHandle':4,'FindClose':4,'RegCloseKey':4,'FreeLibrary':4,'FreeResource':4,
    'GlobalUnlock':4,'GlobalSize':4,'GlobalHandle':4,'GlobalLock':4,'GlobalFree':4,'GlobalDeleteAtom':2,
    'GlobalFindAtomA':2,'GlobalAddAtomA':2,'LocalFree':4,'SysFreeString':4,
    'InitializeCriticalSection':4,'DeleteCriticalSection':4,'EnterCriticalSection':4,'LeaveCriticalSection':4,
    'TryEnterCriticalSection':4,'SetEvent':4,'ResetEvent':4,'PulseEvent':4,
    'CreateEventA':12,'CreateEventW':12,'CreateSemaphoreA':16,'CreateWaitableTimerA':16,
    'CreateThread':24,'CreateFileMappingA':24,'CreateFileA':28,'OpenProcess':12,'OpenProcessToken':12,
    'CloseHandle':4,'ReadFile':24,'WriteFile':24,'SetFilePointer':16,'SetEndOfFile':4,'GetFileSize':8,
    'GetFileTime':16,'SetFileTime':16,'GetFileAttributesA':4,'SetFileAttributesA':4,'DeleteFileA':4,
    'MoveFileA':8,'CopyFileA':12,'CreateDirectoryA':8,'GetTempPathA':8,'GetTempFileNameA':12,
    'GetFullPathNameA':12,'GetModuleFileNameA':8,'GetComputerNameA':8,'GetDiskFreeSpaceA':20,
    'FindFirstFileA':8,'FindNextFileA':8,'SystemTimeToFileTime':8,'FileTimeToSystemTime':8,
    'FileTimeToLocalFileTime':8,'FileTimeToDosDateTime':8,'DosDateTimeToFileTime':12,'GetLocalTime':4,
    'GetTimeZoneInformation':4,'SetLocalTime':4,'GetDateFormatA':24,'GetLocaleInfoA':20,
    'EnumCalendarInfoA':20,'GetStringTypeExA':16,'CompareStringA':24,'lstrcmpA':8,'lstrcmpiA':8,
    'lstrlenA':4,'lstrcpynA':12,'lstrcpyA':4,'lstrcatA':4,
    'WideCharToMultiByte':28,'MultiByteToWideChar':24,'GetCPInfo':8,'GetCPInfoExA':16,
    'RegOpenKeyA':16,'RegOpenKeyExA':20,'RegCreateKeyExA':36,'RegQueryValueExA':28,'RegSetValueExA':24,
    'RegQueryInfoKeyA':36,'RegEnumKeyExA':28,'RegFlushKey':4,'WritePrivateProfileStringA':16,
    'GetPrivateProfileStringA':24,'GetProfileStringA':16,'WinExec':8,
    'WaitForSingleObject':8,'WaitForMultipleObjects':12,'TerminateThread':8,'SuspendThread':4,
    'ResumeThread':4,'GetExitCodeThread':8,'SetThreadPriority':8,'GetThreadPriority':4,
    'GetSystemInfo':4,'InterlockedIncrement':4,'InterlockedDecrement':4,'InterlockedExchange':8,
    'InterlockedCompareExchange':12,'FlushInstructionCache':12,'UnhandledExceptionFilter':4,
    'RaiseException':0,'RaiseException':16,'RtlUnwind':16,'SetErrorMode':4,'SetCurrentDirectoryA':4,
    'MapViewOfFile':20,'UnmapViewOfFile':4,'CreateFileMappingA':24,'OpenFileMappingA':12,
    'LoadResource':8,'SizeofResource':8,'LockResource':0,'FindResourceA':12,
    'LookupPrivilegeValueA':12,'AdjustTokenPrivileges':20,
    'FormatMessageA':28,'GetVersionExA':4,'SetLastError':4,
    'SetWaitableTimer':24,'ReleaseSemaphore':12,'CreateThread':24,
    'TlsGetValue':4,'TlsSetValue':8,'TlsAlloc':0,
    'VerQueryValueA':16,'GetFileVersionInfoSizeA':8,'GetFileVersionInfoA':16,
    'Shell_NotifyIconA':12,'SHGetSpecialFolderLocation':12,'SHGetPathFromIDListA':8,'SHGetMalloc':4,
    'SHGetDesktopFolder':4,'OpenPrinterA':16,'StartDocA':12,'StartPage':4,'EndPage':4,'EndDoc':4,
    'AbortDoc':4,'WritePrinter':16,'GetPrinter':16,'ResetErrDC':4,'DocumentPropertiesA':28,
    'DeviceCapabilitiesA':24,'Escape':24,'ExtTextOutA':24,'TextOutA':16,'DrawTextA':20,
    'DrawIcon':12,'FillRect':8,'FrameRect':8,'InflateRect':8,'IntersectClipRect':8,'OffsetClipRgn':8,
    'SelectClipRgn':8,'SelectObject':8,'CreateDCIndirectA':0,'CreateDCa':0,'CreateDC':16,
    'GetDeviceCaps':8,'GetTextMetricsA':8,'GetTextExtentPointA':12,'GetTextExtentPoint32A':12,
    'GetObjectA':8,'GetObjectType':4,'GetStockObject':4,'SaveDC':4,'RestoreDC':8,'RealizePalette':4,
    'SelectPalette':8,'GetPaletteEntries':12,'SetPaletteEntries':12,'SysAllocStringLen':8,
    'SysReAllocStringLen':8,'SafeArrayPtrOfIndex':12,'SafeArrayGetElement':12,'SafeArrayPutElement':12,
    'CreateStreamOnHGlobal':12,'GetErrorInfo':8,'VariantInit':4,'VariantClear':4,'SysAllocString':4,
    'OleInitialize':4,'CoInitialize':4,'CoUninitialize':0,'StringFromGUID2':12,'CLSIDFromProgID':8,
    'TrackMouseEvent':4,'_TrackMouseEvent':4,
    'socket':4,'connect':12,'bind':12,'listen':8,'accept':12,'closesocket':4,'shutdown':8,
    'send':16,'recv':16,'sendto':20,'recvfrom':20,'ioctlsocket':12,'select':20,
    'htons':2,'ntohs':2,'htonl':4,'ntohl':4,'inet_addr':4,'inet_ntoa':4,
    'gethostname':8,'getservbyname':8,'gethostbyname':4,'getprotobyname':4,
    'WSAStartup':8,'WSAAsyncSelect':16,'WSAAsyncGetHostByName':16,'WSAAsyncGetServByName':16,
    'WSACancelAsyncRequest':4,'WSAStringToAddress':16,'WSAAddressToString':16,
    'InternetOpenA':16,'InternetConnectA':24,'HttpOpenRequestA':24,'HttpSendRequestA':16,
    'HttpSendRequestExA':28,'HttpQueryInfoA':16,'InternetReadFile':12,'InternetCloseHandle':4,
    'InternetCrackUrlA':32,'InternetWriteFile':12,'HttpAddRequestHeadersA':12,
    'URLDownloadToFileA':20,'PathFileExistsA':4,'SHGetFolderPathA':20,
    'GetKeyboardType':4,'LoadStringA':16,'LoadAcceleratorsA':8,'LoadIconA':8,'LoadCursorA':8,
    'CreateWindowExA':48,'CreateWindowA':44,'DestroyWindow':4,'ShowWindow':8,'UpdateWindow':4,
    'GetMessageA':16,'PeekMessageA':20,'TranslateMessage':4,'DispatchMessageA':4,'PostMessageA':16,
    'SendMessageA':16,'PostQuitMessage':4,'DefWindowProcA':16,'RegisterClassExA':4,
    'UnregisterClassA':8,'GetActiveWindow':0,'GetForegroundWindow':0,'SetForegroundWindow':4,
    'IsWindow':4,'IsWindowVisible':4,'SetWindowTextA':8,'GetWindowTextA':12,'GetWindowTextLengthA':4,
    'EnableMenuItem':12,'AppendMenuA':20,'InsertMenuItemA':16,'CreateMenu':0,'CreatePopupMenu':0,
    'TrackPopupMenu':24,'SetMenu':8,'GetMenu':4,'DrawMenuBar':4,'CheckMenuItem':12,
    'GetWindowRect':8,'MoveWindow':24,'SetWindowPos':32,'GetClientRect':8,'GetWindowLongA':8,
    'SetWindowLongA':12,'GetWindowDC':4,'ReleaseDC':8,'GetDC':4,'BeginPaint':8,'EndPaint':8,
    'InvalidateRect':12,'ValidateRect':8,'FillRect':8,'DrawIcon':12,'DrawTextA':20,
    'SetTimer':16,'KillTimer':8,'SetWindowsHookExA':16,'CallNextHookEx':16,
    'GetMessagePos':0,'GetAsyncKeyState':4,'GetKeyState':4,'MapWindowPoints':12,
    'ScreenToClient':8,'ClientToScreen':8,'WindowFromPoint':8,'ChildWindowFromPoint':8,
    'SetCapture':4,'ReleaseCapture':0,'GetCapture':0,'SetFocus':4,'GetFocus':0,
    'EnableWindow':8,'SetCursor':4,'LoadCursorA':8,'ShowCursor':4,'BringWindowToTop':4,
    'AdjustWindowRectEx':16,'GetWindowThreadProcessId':8,'GetWindow':8,'SetWindowRgn':8,
    'CreateDialogParamA':16,'DialogBoxParamA':16,'EndDialog':8,'GetDlgItem':8,
    'SetDlgItemTextA':12,'GetDlgItemTextA':16,'CheckDlgButton':12,'GetCheckedRadioButton':8,
    'SendDlgItemMessageA':20,'MapDialogRect':8,'MessageBoxA':16,
    'StretchDIBits':44,'StretchBlt':36,'SetDIBColorTable':12,'SetStretchBltMode':8,
    'SetBitmapBits':12,'GetBitmapBits':12,'CreateCompatibleDC':4,'CreateCompatibleBitmap':12,
    'CreateFontIndirectA':4,'CreateFontA':48,'DeleteObject':4,'DeleteDC':4,
    'BitBlt':32,'PatBlt':20,'MaskBlt':40,'PlgBlt':44,'Rectangle':12,'Polyline':12,'Polygon':12,
    'PolyBezier':12,'RoundRect':16,'MoveToEx':16,'LineTo':8,'AngleArc':20,'SetROP2':8,
    'SetBkMode':8,'SetBkColor':8,'SetTextColor':8,'SetMapMode':8,'SetViewportOrgEx':12,
    'SetWindowOrgEx':12,'GetWindowOrgEx':8,'GetViewportOrgEx':8,'LPtoDP':8,'DPtoLP':8,
    'RectVisible':8,'PtInRect':12,'EqualRect':8,'SetRect':20,'OffsetRect':12,'InflateRect':12,
    'SetPixelV':12,'SetPixel':12,'GetPixel':8,'PlayEnhMetaFile':8,'SetEnhMetaFileBits':8,
    'GetEnhMetaFilePaletteEntries':12,'SetWinMetaFileBits':12,'GetWinMetaFileBits':12,
    'AbortProc':0,'SetAbortProc':8,
}

mu = Uc(UC_ARCH_X86, UC_MODE_32)
mu.mem_map(IMAGE_BASE, 0x600000)
for name, va0, vs, rp, rs in SECS:
    if rs:
        mu.mem_write(va0, d[rp:rp+rs])
mu.mem_map(STACK_BASE, 0x100000)
mu.reg_write(UC_X86_REG_ESP, STACK_BASE + 0x80000)
mu.mem_write(STACK_BASE + 0x80000, struct.pack('<I', SENTINEL))
mu.mem_map(STUBBASE, STUBCAP)
mu.mem_map(HEAP_BASE, HEAP_SIZE)
mu.mem_map(SENTINEL, 0x1000)
mu.mem_write(SENTINEL, b'\xF4\xEB\xFE')  # hlt; jmp $
mu.mem_map(0, 0x1000)                    # zero page at 0 for FS:[0] TLS access

static = {}
slot_info = []   # (slot_va, dll, func)
addr = STUBBASE
def alloc_stub(name):
    global addr
    a = addr
    addr += 16
    return a

imp_r = va2raw(IMAGE_BASE + 0x568FAC)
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
        continue
    t = ilt if ilt else ft
    j = 0
    while True:
        rr = va2raw(IMAGE_BASE + t)
        if rr is None: break
        v = struct.unpack_from('<I', d, rr)[0]
        if v == 0: break
        fname = cstr(IMAGE_BASE + (v & 0x7FFFFFFF) + 2)
        if fname is None:
            t += 4; j += 1; continue
        full = dll + '!' + fname
        a = alloc_stub(full)
        static.setdefault(full, a)
        if ft:
            slot = IMAGE_BASE + ft + j*4
            mu.mem_write(slot, struct.pack('<I', a))
            slot_info.append((slot, dll, fname))
        t += 4
        j += 1

dyn = {}
stub_names = {}
dynnext = [DYNSTART]
def dyn_stub(name):
    if name in dyn:
        return dyn[name]
    a = dynnext[0]
    dynnext[0] += 16
    dyn[name] = a
    stub_names[a] = name
    return a

def stub_code(nm):
    base = nm.split('!')[-1]
    clean = ARGCLEAN.get(base, 16)
    return b'\xB8' + struct.pack('<I', 0) + b'\xC2' + struct.pack('<H', clean)

for nm, a in static.items():
    stub_names[a] = nm
    mu.mem_write(a, stub_code(nm))

SPECIAL = {'GetModuleHandleA','LoadLibraryA','GetProcAddress','VirtualAlloc','VirtualFree',
           'ExitProcess','ExitThread','MessageBoxA','wsprintfA','GetLastError','GetTickCount',
           'GetCommandLineA','GetStdHandle','Sleep','GetModuleFileNameA','TlsGetValue','TlsSetValue',
           'GetVersion','GetACP','GetThreadLocale'}
spec_addr = {}
for nm, a in static.items():
    base = nm.split('!')[-1]
    if base in SPECIAL:
        clean = ARGCLEAN.get(base, 16)
        spec_addr[base] = (a, clean)
        mu.mem_write(a, b'\xC2' + struct.pack('<H', clean))  # ret clean
for nm in dyn:
    base = nm.split('!')[-1]
    clean = ARGCLEAN.get(base, 16)
    mu.mem_write(dyn[nm], b'\xC2' + struct.pack('<H', clean))

log = open(r'C:\workspace\qqhelper\_emu3_log.txt', 'w', encoding='utf-8')
calls = Counter()
state = {'n': 0, 'stop': None, 'modbase': 0xC0000000, 'libs': {}, 'nextlib': 0xC1000000,
         'bump': 0, 'code_trace': [], 'in_code': False, 'transitions': []}

def read_arg(mu, k):
    esp = mu.reg_read(UC_X86_REG_ESP)
    return struct.unpack('<I', bytes(mu.mem_read(esp + 4 + 4*k, 4)))[0]

def read_cstr_at(mu, va):
    try:
        b = bytes(mu.mem_read(va, 160))
    except UcError:
        r = va2raw(va)
        return cstr(va) if r is not None else None
    e = b.find(b'\x00')
    if e < 0: return None
    return b[:e].decode('latin1', 'replace')

def name_of(address):
    nm = stub_names.get(address)
    if nm:
        return nm
    for full, a in static.items():
        if a == address: return full
    for full, a in dyn.items():
        if a == address: return full
    return '?%08X' % address

def hook_code(mu, address, size, user):
    st = state
    st['n'] += 1
    CAP = int(sys.argv[1]) if len(sys.argv) > 1 else 400000000
    if st['n'] > CAP:
        st['stop'] = 'insn-limit'; mu.emu_stop(); return
    if STUBBASE <= address < STUBBASE + STUBCAP:
        nm = name_of(address)
        calls[nm] += 1
        base = nm.split('!')[-1]
        clean = ARGCLEAN.get(base, 16)
        if clean not in (0, 4, 8, 12, 16, 20, 24, 28, 32, 36, 40, 44, 48):
            pass
        if base == 'GetModuleHandleA':
            argn = read_cstr_at(mu, read_arg(mu, 0))
            if argn is None:
                # ordinal/HMODULE: return a per-value handle
                v = read_arg(mu, 0)
                st['modbase'] = st['modbase']
                mu.reg_write(UC_X86_REG_EAX, 0xC0000000)
            else:
                if argn not in st['libs']:
                    st['libs'][argn] = st['nextlib']; st['nextlib'] += 0x10000
                mu.reg_write(UC_X86_REG_EAX, st['libs'][argn])
            log.write('GMH(%r)\n' % (argn,))
        elif base == 'LoadLibraryA' or base == 'LoadLibraryExA':
            argn = read_cstr_at(mu, read_arg(mu, 0))
            if argn not in st['libs']:
                st['libs'][argn] = st['nextlib']; st['nextlib'] += 0x10000
            mu.reg_write(UC_X86_REG_EAX, st['libs'].get(argn, 0xC0000000))
        elif base == 'GetProcAddress':
            hm = read_arg(mu, 0); nv = read_arg(mu, 1)
            pname = read_cstr_at(mu, nv)
            if pname is None:
                pname = 'ord%d' % (nv & 0xFFFF)
            a = dyn_stub(pname)
            clean = ARGCLEAN.get(pname, 16)
            mu.mem_write(a, b'\xC2' + struct.pack('<H', clean))
            mu.reg_write(UC_X86_REG_EAX, a)
        elif base == 'VirtualAlloc':
            lp = read_arg(mu, 0); sz = read_arg(mu, 1)
            sz2 = (sz + 0xFFF) & ~0xFFF
            if lp == 0:
                ret = HEAP_BASE + st['bump']
                st['bump'] += sz2 + 0x1000
            else:
                ret = lp
            mu.reg_write(UC_X86_REG_EAX, ret)
        elif base == 'VirtualFree':
            mu.reg_write(UC_X86_REG_EAX, 1)
        elif base == 'ExitProcess':
            st['stop'] = 'ExitProcess(%d)' % read_arg(mu, 0); mu.emu_stop()
        elif base == 'ExitThread':
            st['stop'] = 'ExitThread'; mu.emu_stop()
        elif base == 'MessageBoxA':
            t = read_cstr_at(mu, read_arg(mu, 1)); c = read_cstr_at(mu, read_arg(mu, 2))
            log.write('MSGBOX(text=%r cap=%r type=%X)\n' % (t, c, read_arg(mu, 3)))
            mu.reg_write(UC_X86_REG_EAX, 1)
        elif base == 'GetLastError':
            mu.reg_write(UC_X86_REG_EAX, 0)
        elif base == 'GetTickCount' or base == 'timeGetTime':
            mu.reg_write(UC_X86_REG_EAX, (st['n'] >> 8) & 0xFFFFFFFF)
        elif base == 'GetStdHandle':
            mu.reg_write(UC_X86_REG_EAX, 0xFFFFFFF0 + read_arg(mu, 0))
        elif base == 'GetCommandLineA':
            mu.reg_write(UC_X86_REG_EAX, 0x969A00)
        elif base == 'GetModuleFileNameA':
            mu.reg_write(UC_X86_REG_EAX, read_arg(mu, 2) or 260)
        elif base in ('TlsGetValue',):
            mu.reg_write(UC_X86_REG_EAX, 0)
        elif base in ('TlsSetValue',):
            mu.reg_write(UC_X86_REG_EAX, 1)
        elif base == 'GetVersion':
            mu.reg_write(UC_X86_REG_EAX, 0x00050002)  # Win2k-ish
        elif base == 'GetACP':
            mu.reg_write(UC_X86_REG_EAX, 936)  # GBK
        elif base == 'GetThreadLocale' or base == 'GetUserDefaultLCID' or base == 'GetSystemDefaultLangID':
            mu.reg_write(UC_X86_REG_EAX, 0x0804)
        elif base == 'Sleep':
            pass
        return
    if SENTINEL <= address < SENTINEL + 0x1000:
        st['stop'] = 'RETURNED-TO-OS'
        mu.emu_stop(); return
    if address == 0x9681CE and not st.get('pre_dumped'):
        # Island B entry: dump pristine unpacked sections before import resolution
        import os as _os
        OUT2 = r'C:\workspace\qqhelper\_unpacked2'
        _os.makedirs(OUT2, exist_ok=True)
        for va, sz, fn in ((0x401000, 0x374000, 'code.bin'), (0x775000, 0x13000, 'data.bin'),
                           (0x788000, 0x6000, 'bss.bin'), (0x78E000, 0x4000, 'idata.bin'),
                           (0x7C7000, 0x1A1000, 'rsrc.bin')):
            open(_os.path.join(OUT2, fn), 'wb').write(bytes(mu.mem_read(va, sz)))
        st['pre_dumped'] = True
        log.write('PRE-DUMP at Island B (insn %d)\n' % st['n'])
    in_code = 0x401000 <= address < 0x775000
    if in_code and not st['in_code']:
        st['transitions'].append((st['n'], address))
        log.write('-> CODE %08X (insn %d)\n' % (address, st['n']))
    st['in_code'] = in_code
    if in_code and len(st['code_trace']) < 300000:
        st['code_trace'].append(address)

def hook_unmapped(mu, access, address, size, value, user):
    # lazy-map a 64KB zero page
    a = address & ~0xFFFF
    if a == 0 or a >= 0x80000000:
        return UC_ERR_READ_UNMAPPED if access in (UC_MEM_READ, UC_MEM_FETCH) else UC_ERR_WRITE_UNMAPPED
    try:
        mu.mem_map(a, 0x10000)
    except UcError:
        pass
    return UC_ERR_OK

mu.hook_add(UC_HOOK_CODE, hook_code)
mu.hook_add(UC_HOOK_MEM_READ_UNMAPPED | UC_HOOK_MEM_WRITE_UNMAPPED | UC_HOOK_MEM_FETCH_UNMAPPED, hook_unmapped)

try:
    CAP = int(sys.argv[1]) if len(sys.argv) > 1 else 400000000
    mu.emu_start(0x968001, 0, count=CAP)
except UcError as e:
    eip = mu.reg_read(UC_X86_REG_EIP)
    print('UcError:', e, 'at', hex(eip), 'insn', state['n'])

log.close()
print('stopped:', state['stop'], '| insns:', state['n'])
print('EIP =', hex(mu.reg_read(UC_X86_REG_EIP)))
print('code transitions:', state['transitions'][:10])
print('calls:', len(calls), 'unique; top:')
for nm, c in calls.most_common(30):
    print('  %8d  %s' % (c, nm))

# ---- dump unpacked image ----
import os
OUT = r'C:\workspace\qqhelper\_unpacked'
os.makedirs(OUT, exist_ok=True)
def dump_region(va, size, fname):
    b = bytes(mu.mem_read(va, size))
    open(os.path.join(OUT, fname), 'wb').write(b)
    nz = sum(1 for x in b if x)
    print('dumped %s: %d bytes (%.1f%% nonzero)' % (fname, size, 100.0*nz/size))
dump_region(0x401000, 0x374000, 'code.bin')
dump_region(0x775000, 0x13000, 'data.bin')
dump_region(0x788000, 0x6000, 'bss.bin')
dump_region(0x78E000, 0x4000, 'idata.bin')
dump_region(0x7C7000, 0x1A1000, 'rsrc.bin')
dump_region(0x980000, 0x1000, 'adata.bin')
# flat image
flat = bytes(mu.mem_read(IMAGE_BASE, 0x581000))
open(os.path.join(OUT, 'image_flat.bin'), 'wb').write(flat)
print('flat image dumped: 0x581000 bytes')

# code trace file
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
with open(os.path.join(OUT, 'code_trace.txt'), 'w', encoding='utf-8') as f:
    for pc in state['code_trace'][:50000]:
        r = va2raw(pc)
        f.write('%08X  ' % pc)
        if r is not None:
            try:
                b = bytes(mu.mem_read(pc, 16))
            except UcError:
                b = d[r:r+16]
            for ins in md.disasm(b, pc):
                f.write('%s %s\n' % (ins.mnemonic, ins.op_str))
                break
        else:
            f.write('??\n')
print('code trace written:', len(state['code_trace']))