// rea decompile_all
// name: FUN_0045df84
// address: 0x45df84
// body: available
// range: 0x45df84-0x45e019 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0045df84(int *param_1)

{
  HWND hWndInsertAfter;
  int iVar1;
  int iVar2;
  int cx;
  int cy;
  UINT uFlags;
  
  if (param_1[0x60] == 0) {
    (**(code **)(*param_1 + 0xa0))();
    SetPropA((HWND)param_1[0x60],(LPCSTR)(uint)DAT_0078ae9a,param_1);
    SetPropA((HWND)param_1[0x60],(LPCSTR)(uint)DAT_0078ae98,param_1);
    if (param_1[0xc] != 0) {
      uFlags = 0x13;
      cy = 0;
      cx = 0;
      iVar2 = 0;
      iVar1 = 0;
      hWndInsertAfter = (HWND)FUN_0045df3c(param_1[0xc],param_1);
      SetWindowPos((HWND)param_1[0x60],hWndInsertAfter,iVar1,iVar2,cx,cy,uFlags);
    }
    iVar1 = FUN_0045d814(param_1);
    if (-1 < iVar1 + -1) {
      iVar2 = 0;
      do {
        FUN_0045d7d8(param_1,iVar2);
        FUN_00459804();
        iVar2 = iVar2 + 1;
        iVar1 = iVar1 + -1;
      } while (iVar1 != 0);
    }
  }
  return;
}

