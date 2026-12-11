// rea decompile_all
// name: FUN_00570bf0
// address: 0x570bf0
// body: available
// range: 0x570bf0-0x570e12 inclusive
// range: 0x570e1a-0x570e1e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x570c6e (push 0x570e13 followed by fs-segment stack chaining); handler 0x570e13 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00570bf0(int *param_1,HDC param_2)

{
  undefined1 uVar1;
  char cVar2;
  byte bVar3;
  HWND pHVar4;
  HDC pHVar5;
  undefined4 *in_FS_OFFSET;
  int iVar6;
  int y1;
  undefined1 *puVar7;
  tagPAINTSTRUCT *ptVar8;
  DWORD rop;
  undefined4 uVar9;
  undefined1 local_74 [2];
  undefined1 auStack_72 [14];
  undefined1 local_64 [16];
  tagPAINTSTRUCT local_54;
  int local_14;
  HDC local_10;
  HDC local_c;
  int *local_8;
  
  local_c = param_2;
  local_8 = param_1;
  if (*PTR_PTR_007867a0 == '\0') {
    ptVar8 = &local_54;
    pHVar4 = (HWND)FUN_00460b1c(param_1);
    BeginPaint(pHVar4,ptVar8);
  }
  local_14 = 0;
  if (local_c == (HDC)0x0) {
    pHVar4 = (HWND)FUN_00460b1c(local_8);
    local_10 = GetWindowDC(pHVar4);
    local_14 = SaveDC(local_10);
  }
  else {
    local_10 = local_c;
  }
  uVar1 = FUN_0056d954(local_8[0x88]);
  iVar6 = local_8[0x88];
  *(undefined1 *)(iVar6 + 0x28) = uVar1;
  uVar9 = *in_FS_OFFSET;
  *in_FS_OFFSET = local_74 + -0x10;
  cVar2 = FUN_0056d954(iVar6);
  if (cVar2 != '\0') goto LAB_00570dc4;
  if ((*(char *)(local_8[0x88] + 0x80) == '\0') && (*(char *)(local_8[0x88] + 0x40) == '\0')) {
    cVar2 = FUN_0051ca70(local_8[0xc],0xb);
    if (cVar2 != '\0') goto LAB_00570cb0;
    uVar1 = 0;
  }
  else {
LAB_00570cb0:
    uVar1 = 1;
  }
  *(undefined1 *)(local_8[0x88] + 0x80) = uVar1;
  (**(code **)(*(int *)local_8[0xc] + 0x44))((int *)local_8[0xc],local_64);
  puVar7 = local_64;
  FUN_00459b50(local_8,local_74);
  bVar3 = FUN_0055a9fc(puVar7,local_74);
  iVar6 = local_8[0x88];
  *(byte *)(iVar6 + 0x40) = bVar3 ^ 1;
  if (*(char *)(iVar6 + 0x80) != '\0') {
    cVar2 = (**(code **)(*local_8 + 0xe8))();
    if (cVar2 == '\0') {
      if (local_c == (HDC)0x0) {
        RestoreDC(local_10,local_14);
        pHVar5 = local_10;
        pHVar4 = (HWND)FUN_00460b1c(local_8);
        ReleaseDC(pHVar4,pHVar5);
      }
      if (*PTR_PTR_007867a0 == '\0') {
        ptVar8 = &local_54;
        pHVar4 = (HWND)FUN_00460b1c(local_8);
        EndPaint(pHVar4,ptVar8);
      }
      *(undefined1 *)(local_8[0x88] + 0x28) = 1;
      FUN_00404cfc();
      return;
    }
  }
  FUN_00527f4c(local_8[0x88],0,DAT_00570e20);
  (**(code **)(*local_8 + 0xf0))(local_8,local_10);
  rop = 0xcc0020;
  y1 = 0;
  iVar6 = 0;
  FUN_0043b8dc(*(undefined4 *)(local_8[0x88] + 0x4c));
  pHVar5 = (HDC)FUN_00436ed0();
  BitBlt(local_10,0,0,local_8[0x12],local_8[0x13],pHVar5,iVar6,y1,rop);
LAB_00570dc4:
  *in_FS_OFFSET = uVar9;
  if (local_c == (HDC)0x0) {
    RestoreDC(local_10,local_14);
    pHVar5 = local_10;
    pHVar4 = (HWND)FUN_00460b1c(local_8);
    ReleaseDC(pHVar4,pHVar5);
  }
  if (*PTR_PTR_007867a0 == '\0') {
    ptVar8 = &local_54;
    pHVar4 = (HWND)FUN_00460b1c(local_8);
    EndPaint(pHVar4,ptVar8);
  }
  return;
}

