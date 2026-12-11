// rea decompile_all
// name: FUN_006656e4
// address: 0x6656e4
// body: available
// range: 0x6656e4-0x6657bd inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006656e4(int param_1,int param_2)

{
  char cVar1;
  HWND pHVar2;
  tagPAINTSTRUCT *ptVar3;
  HDC hDC;
  tagPAINTSTRUCT local_50;
  undefined4 local_10;
  HDC local_c;
  int local_8;
  
  local_8 = param_1;
  cVar1 = FUN_0056e41c(*(undefined4 *)(param_1 + 0x2a4),0);
  if (cVar1 == '\0') {
    FUN_0044ee4c(local_8,param_2);
  }
  else {
    local_c = *(HDC *)(param_2 + 4);
    if (local_c == (HDC)0x0) {
      ptVar3 = &local_50;
      pHVar2 = (HWND)FUN_00460b1c(local_8);
      BeginPaint(pHVar2,ptVar3);
      pHVar2 = (HWND)FUN_00460b1c(local_8);
      local_c = GetDC(pHVar2);
    }
    cVar1 = FUN_0056b834(*(undefined4 *)(local_8 + 0x2a4),0);
    if (cVar1 == '\0') {
      if (*(char *)(local_8 + 0x224) == '\0') {
        local_10 = 0;
      }
      else if (*(char *)(local_8 + 0x1a5) == '\0') {
        local_10 = 1;
      }
      else {
        local_10 = 2;
      }
      FUN_00665428();
    }
    if (*(HDC *)(param_2 + 4) != local_c) {
      hDC = local_c;
      pHVar2 = (HWND)FUN_00460b1c(local_8);
      ReleaseDC(pHVar2,hDC);
      ptVar3 = &local_50;
      pHVar2 = (HWND)FUN_00460b1c(local_8);
      EndPaint(pHVar2,ptVar3);
    }
  }
  return;
}

