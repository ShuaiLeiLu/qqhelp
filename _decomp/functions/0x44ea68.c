// rea decompile_all
// name: FUN_0044ea68
// address: 0x44ea68
// body: available
// range: 0x44ea68-0x44eb37 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0044ea68(int *param_1)

{
  HWND pHVar1;
  HWND hWndInsertAfter;
  int X;
  int Y;
  int cx;
  int cy;
  WPARAM wParam;
  UINT UVar2;
  int *lParam;
  
  cx = param_1[0x12];
  cy = param_1[0x13];
  FUN_0045da9c(param_1);
  UVar2 = 0x14;
  Y = param_1[0x11];
  X = param_1[0x10];
  hWndInsertAfter = (HWND)0x0;
  pHVar1 = (HWND)FUN_00460b1c(param_1);
  SetWindowPos(pHVar1,hWndInsertAfter,X,Y,cx,cy,UVar2);
  if (param_1[0x8f] != 0) {
    lParam = param_1 + 0x8f;
    wParam = 1;
    UVar2 = 0x192;
    pHVar1 = (HWND)FUN_00460b1c(param_1);
    SendMessageA(pHVar1,UVar2,wParam,(LPARAM)lParam);
  }
  FUN_0044e2d4(param_1);
  if ((param_1[0x8d] != -1) || (param_1[0x90] != 0)) {
    if ((byte)((char)param_1[0x8e] - 3U) < 2) {
      FUN_0044f430(param_1,param_1[0x8d]);
    }
    if (param_1[0x90] != 0) {
      (**(code **)(*(int *)param_1[0x86] + 8))((int *)param_1[0x86],param_1[0x90]);
      FUN_00414340(param_1 + 0x90);
    }
    FUN_0044e7e4(param_1,param_1[0x91]);
    (**(code **)(*param_1 + 0xd0))(param_1,param_1[0x92]);
    param_1[0x8d] = -1;
  }
  return;
}

