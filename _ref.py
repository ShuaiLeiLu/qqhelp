import struct,re
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
# Find all references to the import DLL name strings (0x569150..0x569226) in CODE
names={0x569150:'user32.dll',0x56915b:'advapi32.dll',0x569168:'oleaut32.dll',0x569175:'advapi32.dll',0x569182:'version.dll',0x56918e:'gdi32.dll',0x569198:'user32.dll',0x5691a3:'shell32.dll',0x5691af:'oleaut32.dll',0x5691bc:'ole32.dll',0x5691c6:'oleaut32.dll',0x5691d3:'comctl32.dll',0x5691e0:'winspool.drv',0x5691ed:'wininet.dll',0x5691f9:'shell32.dll',0x569205:'wsock32.dll',0x569211:'wininet.dll',0x56921d:'kernel32',0x569226:'winmm.dll'}
# search CODE for LEA with these VAs: pattern 8D ?? ?? ?? ?? ?? (lea reg, [addr]) or push
code_start=0x400; code_end=0x121600
found=[]
for va,nm in names.items():
    target=struct.pack('<I',va)
    for m in re.finditer(re.escape(target), d[code_start:code_end]):
        off=code_start+m.start()
        found.append((off,va,nm))
print('refs to dll names in CODE:',len(found))
for off,va,nm in sorted(found)[:60]:
    print(hex(off+0x1000), 'VA', hex(va), nm)
# Also search for refs to the function name strings (0x568F7B etc)
fns={0x568f7b:'GetProcAddress',0x568f8c:'GetModuleHandleA',0x568f9f:'LoadLibraryA',0x5692ca:'GetKeyboardType',0x5692dc:'RegQueryValueExA',0x5692ef:'SysFreeString',0x569312:'VerQueryValueA',0x569323:'UnrealizeObject',0x569335:'CreateWindowExA',0x569347:'Shell_NotifyIconA',0x56935b:'SafeArrayPtrOfIndex',0x569371:'CreateStreamOnHGlobal',0x569389:'GetErrorInfo',0x569398:'_TrackMouseEvent',0x5693ab:'OpenPrinterA',0x5693ba:'HttpSendRequestExA',0x5693cf:'SHGetSpecialFolderLocation',0x5693ec:'WSACleanup',0x5693f9:'InternetCrackUrlA',0x56940d:'GetCPInfoExA',0x56941c:'timeGetTime'}
found2=[]
for va,nm in fns.items():
    target=struct.pack('<I',va)
    for m in re.finditer(re.escape(target), d[code_start:code_end]):
        off=code_start+m.start()
        found2.append((off,va,nm))
print('refs to fn names in CODE:',len(found2))
for off,va,nm in sorted(found2)[:60]:
    print(hex(off+0x1000), 'VA', hex(va), nm)
