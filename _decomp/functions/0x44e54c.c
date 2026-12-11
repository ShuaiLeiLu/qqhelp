// rea decompile_all
// name: FUN_0044e54c
// address: 0x44e54c
// body: available
// range: 0x44e54c-0x44e5fb inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0044e54c(int param_1,WPARAM param_2,byte param_3)

{
  uint wParam;
  HWND pHVar1;
  LRESULT LVar2;
  UINT UVar3;
  WPARAM wParam_00;
  LPARAM LVar4;
  WPARAM local_14;
  undefined1 local_10;
  
  local_14 = param_2;
  if (*(char *)(param_1 + 0x208) == '\0') {
    if (param_3 == 0) {
      LVar4 = 0;
      wParam_00 = 0xffffffff;
      UVar3 = 0x186;
      pHVar1 = (HWND)FUN_00460b1c(param_1);
      SendMessageA(pHVar1,UVar3,wParam_00,LVar4);
    }
    else {
      LVar4 = 0;
      UVar3 = 0x186;
      pHVar1 = (HWND)FUN_00460b1c(param_1);
      LVar2 = SendMessageA(pHVar1,UVar3,param_2,LVar4);
      if (LVar2 == -1) {
        local_10 = 0;
        FUN_004125d8(PTR_DAT_00425eb8,1,PTR_PTR_00787324,0,&local_14);
        FUN_00404c50();
      }
    }
  }
  else {
    wParam = (uint)param_3;
    UVar3 = 0x185;
    pHVar1 = (HWND)FUN_00460b1c(param_1);
    LVar2 = SendMessageA(pHVar1,UVar3,wParam,param_2);
    if (LVar2 == -1) {
      local_10 = 0;
      FUN_004125d8(PTR_DAT_00425eb8,1,PTR_PTR_00787324,0,&local_14);
      FUN_00404c50();
    }
  }
  return;
}

