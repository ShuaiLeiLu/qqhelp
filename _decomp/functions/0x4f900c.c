// rea decompile_all
// name: FUN_004f900c
// address: 0x4f900c
// body: available
// range: 0x4f900c-0x4f90f6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined1 FUN_004f900c(undefined4 param_1,HWND param_2,HDC param_3)

{
  HWND hWnd;
  int nSavedDC;
  HWND hWnd_00;
  uint uVar1;
  tagPOINT *lpPoint;
  tagPOINT local_2b;
  tagRECT local_23;
  
  for (hWnd = GetTopWindow(param_2); hWnd != (HWND)0x0; hWnd = GetWindow(hWnd,2)) {
    nSavedDC = SaveDC(param_3);
    GetWindowRect(hWnd,&local_23);
    local_2b.x = local_23.left;
    local_2b.y = local_23.top;
    lpPoint = &local_2b;
    hWnd_00 = GetParent(hWnd);
    ScreenToClient(hWnd_00,lpPoint);
    FUN_00458aec(param_3,local_2b.x,local_2b.y);
    uVar1 = GetWindowLongA(hWnd,-0x10);
    if (((uVar1 & 0x40000000) == 0x40000000) &&
       (uVar1 = GetWindowLongA(hWnd,-0x10), (uVar1 & 0x10000000) == 0x10000000)) {
      FUN_0051c9dc(hWnd,0x26,param_3);
      SendMessageA(hWnd,0x317,(WPARAM)param_3,0);
      FUN_0051c9dc(hWnd,0x26,0);
    }
    FUN_004f900c(param_1,hWnd,param_3);
    RestoreDC(param_3,nSavedDC);
  }
  return 0;
}

