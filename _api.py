import struct,re
p=r'C:\workspace\qqhelper\QQHelper_1547.exe'
d=open(p,'rb').read()
# search for known Win32 API names in both encodings
names=['CreateWindowEx','ShowWindow','MessageBox','RegOpenKey','RegQueryValue','InternetOpen','HttpOpenRequest','HttpSendRequest','Shell_NotifyIcon','SetTimer','PostMessage','GetMessage','DispatchMessage','CreateThread','VirtualAlloc','LoadLibrary','GetProcAddress','WSAStartup','send','recv','inet_addr','socket','htons','CreateFile','ReadFile','WriteFile','GetStdHandle','timeGetTime','KillTimer','SetWindowText','CreateDialog','DialogBox','CreateWindow','DefWindowProc','RegisterClass','UpdateWindow','BeginPaint','EndPaint','DrawText','TextOut','BitBlt','SelectObject','CreateFont','GetClientRect','MoveWindow','EnableMenuItem','AppendMenu','TrackPopupMenu','GetDC','ReleaseDC','FillRect','InvalidateRect','TranslateMessage','WaitMessage','PeekMessage','PostQuitMessage','TerminateProcess','GetStartupInfo','InitializeCriticalSection','EnterCriticalSection','CreateEvent','SetEvent','ResetEvent','Sleep','QueryPerformanceCounter','GetLocalTime','GetSystemTime','lstrlen','lstrcpy','StrToInt','Format','LoadString','BeginUpdateResource','EndUpdateResource','CreateFileMapping','MapViewOfFile','UnmapViewOfFile','VirtualProtect','IsWindow','SetWindowLong','GetWindowLong','CallWindowProc','SendMessage','PostThreadMessage','CreateSemaphore','ReleaseSemaphore','OpenProcess','ReadProcessMemory','WriteProcessMemory','GetWindowText','SetForegroundWindow','FindWindow','EnumWindows','GetWindowRect','ScreenToClient','ClientToScreen','GetKeyboardState','GetAsyncKeyState','mouse_event','keybd_event','PlaySound','sndPlaySound','mciSendString','avmpath','OpenPrinter','StartDocPrinter','WritePrinter','GetPrinter','CreateDC','GetDeviceCaps','OemToChar','CharUpper','lstrcomp','lstrcmpi','StrAlloc','SysAllocString','VariantInit','VariantClear','SafeArrayCreate','CreateStreamOnHGlobal','CoInitialize','CoUninitialize','StringFromGUID2','CLSIDFromProgID','OleInitialize','GetErrorInfo','GetActiveObject','URLDownloadToFile','PathFileExists','SHGetSpecialFolderLocation','SHGetFolderPath','GetTempPath','GetWindowsDirectory','GetSystemDirectory','GetModuleFileName','GetCommandLine','GetEnvironmentVariable','ExpandEnvironmentStrings','GetFileAttributes','SetFileAttributes','FindFirstFile','FindNextFile','GetTimeZoneInformation','GetDateFormat','GetTimeFormat','timeBeginPeriod','timeEndPeriod','joyGetPos','PlaySound','waveOutOpen','midiOutOpen','GetDesktopWindow','GetSystemMetrics','SystemParametersInfo','IsDebuggerPresent','GetTickCount','GetMessagePos','GetQueueStatus','SendInput','GetCursorPos','SetCursorPos','WindowFromPoint','PtInRect','IntersectRect','OffsetRect','CopyRect','InflateRect','EqualRect','PtInRect','MapWindowPoints','GetWindowLongPtr','SetWindowLongPtr','DefDlgProc','DialogBoxParam','EndDialog','CreateWindowExW','MessageBoxW','Shell_NotifyIconW']
seen={}
for nm in names:
    b=nm.encode()
    idxs=[m.start() for m in re.finditer(re.escape(b),d)]
    if idxs: seen[nm]=idxs[:4]
print('found ascii API names:',len(seen))
for k,v in seen.items(): print(' ',k,[hex(x) for x in v])
print()
# also count total ascii string-like runs in whole file
runs=[m.group().decode('latin1') for m in re.finditer(rb'[\x20-\x7E]{3,}',d)]
print('ascii runs>=3:',len(runs))
import collections
# words with >=3 alpha
words=[r for r in runs if sum(c.isalpha() for c in r)>=3]
print('alpha-ish runs:',len(words))
uniq=sorted(set(words))
print('unique:',len(uniq))
for w in uniq[:200]: print('  ',w[:60])
