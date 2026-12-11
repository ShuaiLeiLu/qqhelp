// rea decompile_all
// name: FUN_004c9610
// address: 0x4c9610
// body: available
// range: 0x4c9610-0x4c9719 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4c96a1 (push 0x4c971a followed by fs-segment stack chaining); handler 0x4c971a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004c9610(int param_1,HDC param_2)

{
  char cVar1;
  HWND pHVar2;
  undefined4 *in_FS_OFFSET;
  undefined1 auStackY_e4 [128];
  undefined4 uVar3;
  RECT *lpRect;
  HDC hDC;
  tagPAINTSTRUCT *ptVar4;
  BOOL bErase;
  tagPAINTSTRUCT local_54;
  int local_14;
  HDC local_10;
  HDC local_c;
  int local_8;
  
  local_c = param_2;
  local_8 = param_1;
  if (((*(byte *)(*(int *)(param_1 + 0x34) + 0x1c) & 8) == 0) &&
     (*(int *)(*(int *)(param_1 + 0x34) + 0x30) != 0)) {
    cVar1 = FUN_0056b7b0(*(undefined4 *)(param_1 + 0x30));
    if (cVar1 == '\0') {
      bErase = -1;
      lpRect = (RECT *)0x0;
      pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x34));
      InvalidateRect(pHVar2,lpRect,bErase);
    }
  }
  ptVar4 = &local_54;
  pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x34));
  BeginPaint(pHVar2,ptVar4);
  if (local_c == (HDC)0x0) {
    pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x34));
    local_10 = GetDC(pHVar2);
  }
  else {
    local_10 = local_c;
  }
  local_14 = SaveDC(local_10);
  uVar3 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStackY_e4 + 0x80;
  cVar1 = FUN_0056b7b0(*(undefined4 *)(local_8 + 0x30));
  if (cVar1 != '\0') {
    cVar1 = FUN_0056b834(*(undefined4 *)(local_8 + 0x30),0);
    if (cVar1 == '\0') {
      FUN_004ca790(local_8,local_10);
    }
  }
  *in_FS_OFFSET = uVar3;
  RestoreDC(local_10,local_14);
  if (local_c == (HDC)0x0) {
    hDC = local_10;
    pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x34));
    ReleaseDC(pHVar2,hDC);
  }
  ptVar4 = &local_54;
  pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x34));
  EndPaint(pHVar2,ptVar4);
  return;
}

