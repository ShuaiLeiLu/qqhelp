import struct,re
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
# The import name VAs (0x568F7B etc) are in .help. Search entire file for LEA/push refs to them
targets=[(0x568f7b,'GetProcAddress'),(0x568f8c,'GetModuleHandleA'),(0x568f9f,'LoadLibraryA'),(0x5692ca,'GetKeyboardType'),(0x5692dc,'RegQueryValueExA'),(0x5692ef,'SysFreeString'),(0x569312,'VerQueryValueA'),(0x569323,'UnrealizeObject'),(0x569335,'CreateWindowExA'),(0x569347,'Shell_NotifyIconA'),(0x56935b,'SafeArrayPtrOfIndex'),(0x569371,'CreateStreamOnHGlobal'),(0x569389,'GetErrorInfo'),(0x569398,'_TrackMouseEvent'),(0x5693ab,'OpenPrinterA'),(0x5693ba,'HttpSendRequestExA'),(0x5693cf,'SHGetSpecialFolderLocation'),(0x5693ec,'WSACleanup'),(0x5693f9,'InternetCrackUrlA'),(0x56940d,'GetCPInfoExA'),(0x56941c,'timeGetTime')]
# also dll names
dlls=[(0x569150,'user32.dll'),(0x56915b,'advapi32.dll'),(0x569168,'oleaut32.dll'),(0x569182,'version.dll'),(0x56918e,'gdi32.dll'),(0x5691a3,'shell32.dll'),(0x5691bc,'ole32.dll'),(0x5691d3,'comctl32.dll'),(0x5691e0,'winspool.drv'),(0x5691ed,'wininet.dll'),(0x569205,'wsock32.dll'),(0x56921d,'kernel32'),(0x569226,'winmm.dll')]
allt=targets+dlls
for va,nm in allt:
    tb=struct.pack('<I',va)
    hits=[m.start() for m in re.finditer(re.escape(tb),d)]
    print(nm, hex(va), 'hits', [hex(h) for h in hits[:8]])
