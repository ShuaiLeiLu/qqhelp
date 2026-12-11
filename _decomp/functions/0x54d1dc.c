// rea decompile_all
// name: FUN_0054d1dc
// address: 0x54d1dc
// body: available
// range: 0x54d1dc-0x54d3ec inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0054d1dc(LPVOID param_1)

{
  HWND pHVar1;
  LRESULT LVar2;
  HANDLE hProcess;
  LRESULT LVar3;
  BOOL BVar4;
  WPARAM wParam;
  DWORD local_68;
  LPVOID local_64;
  SIZE_T local_60;
  int local_5c;
  undefined1 local_58 [8];
  byte local_50;
  byte local_4f;
  LPCVOID local_4c;
  tagRECT local_44;
  _SYSTEM_INFO local_34;
  
  FUN_00403aac(param_1,0x10,0);
  GetSystemInfo(&local_34);
  pHVar1 = GetDesktopWindow();
  if (pHVar1 != (HWND)0x0) {
    pHVar1 = FindWindowExA(pHVar1,(HWND)0x0,s_Shell_TrayWnd_0054d3f0,(LPCSTR)0x0);
    if (pHVar1 != (HWND)0x0) {
      pHVar1 = FindWindowExA(pHVar1,(HWND)0x0,s_ReBarWindow32_0054d400,(LPCSTR)0x0);
      if (pHVar1 != (HWND)0x0) {
        pHVar1 = FindWindowExA(pHVar1,(HWND)0x0,s_MSTaskSwWClass_0054d410,(LPCSTR)0x0);
        if (pHVar1 != (HWND)0x0) {
          pHVar1 = FindWindowExA(pHVar1,(HWND)0x0,s_ToolbarWindow32_0054d420,(LPCSTR)0x0);
          if (pHVar1 != (HWND)0x0) {
            LVar2 = SendMessageA(pHVar1,0x418,0,0);
            if (0 < LVar2) {
              local_68 = 0;
              GetWindowThreadProcessId(pHVar1,&local_68);
              if (local_68 != 0) {
                hProcess = OpenProcess(0x1f0fff,0,local_68);
                if (hProcess != (HANDLE)0x0) {
                  local_64 = VirtualAllocEx(hProcess,(LPVOID)0x0,0x1000,0x1000,0x40);
                  if (local_64 != (LPVOID)0x0) {
                    wParam = 0xffffffff;
                    if (-1 < LVar2) {
                      do {
                        wParam = wParam + 1;
                        LVar3 = SendMessageA(pHVar1,0x417,wParam,(LPARAM)local_64);
                        if (LVar3 != 0) {
                          BVar4 = ReadProcessMemory(hProcess,local_64,local_58,0x18,&local_60);
                          if (((BVar4 != 0) && ((local_4f & 0xd) == 0)) && ((local_50 & 8) != 8)) {
                            BVar4 = ReadProcessMemory(hProcess,local_4c,&local_5c,4,&local_60);
                            if (((BVar4 != 0) && (local_60 != 0)) &&
                               (*(int *)(*(int *)PTR_DAT_007870d0 + 0x30) == local_5c)) {
                              LVar2 = SendMessageA(pHVar1,0x41d,wParam,(LPARAM)local_64);
                              if (LVar2 != 0) {
                                ReadProcessMemory(hProcess,local_64,param_1,0x10,&local_60);
                              }
                              if (local_60 != 0) {
                                GetWindowRect(pHVar1,&local_44);
                                FUN_00407c24(param_1,local_44.left,local_44.top);
                              }
                              break;
                            }
                          }
                        }
                      } while ((int)wParam < LVar2);
                    }
                    VirtualFreeEx(hProcess,local_64,0,0x8000);
                    CloseHandle(hProcess);
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  return;
}

