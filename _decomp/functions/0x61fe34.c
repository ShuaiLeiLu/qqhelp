// rea decompile_all
// name: FUN_0061fe34
// address: 0x61fe34
// body: available
// range: 0x61fe34-0x61ff02 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x61fe97 (push 0x61ff03 followed by fs-segment stack chaining); handler 0x61ff03 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0061fe34(int param_1,undefined4 *param_2)

{
  char cVar1;
  HWND pHVar2;
  undefined4 *in_FS_OFFSET;
  undefined1 auStackY_f4 [128];
  undefined4 uVar3;
  tagPAINTSTRUCT *ptVar4;
  tagPAINTSTRUCT local_60;
  undefined4 local_20;
  HDC local_1c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  int local_10;
  HDC local_c;
  int local_8;
  
  local_20 = *param_2;
  local_1c = (HDC)param_2[1];
  uStack_18 = param_2[2];
  uStack_14 = param_2[3];
  local_c = local_1c;
  local_8 = param_1;
  if ((local_1c == (HDC)0x0) || ((*(ushort *)(*(int *)(param_1 + 0x218) + 0x56) & 0x200) != 0x200))
  {
    ptVar4 = &local_60;
    pHVar2 = (HWND)FUN_00460b1c(param_1);
    local_c = BeginPaint(pHVar2,ptVar4);
  }
  local_10 = SaveDC(local_c);
  uVar3 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStackY_f4 + 0x80;
  cVar1 = FUN_0056b834(*(undefined4 *)(local_8 + 0x218),0);
  if (cVar1 == '\0') {
    FUN_0061fcc4(local_8,local_c);
  }
  *in_FS_OFFSET = uVar3;
  RestoreDC(local_c,local_10);
  if ((local_1c == (HDC)0x0) || ((*(ushort *)(*(int *)(local_8 + 0x218) + 0x56) & 0x200) != 0x200))
  {
    ptVar4 = &local_60;
    pHVar2 = (HWND)FUN_00460b1c(local_8);
    EndPaint(pHVar2,ptVar4);
  }
  return;
}

