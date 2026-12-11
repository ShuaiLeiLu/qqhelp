// rea decompile_all
// name: FUN_0053c79c
// address: 0x53c79c
// body: available
// range: 0x53c79c-0x53c9a2 inclusive
// range: 0x53c9aa-0x53c9ad inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x53c84e (push 0x53c9a3 followed by fs-segment stack chaining); handler 0x53c9a3 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Type propagation algorithm not settling */

void FUN_0053c79c(int param_1,int param_2)

{
  undefined1 uVar1;
  HWND pHVar2;
  HDC pHVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 *in_FS_OFFSET;
  undefined1 auStackY_d8 [128];
  PAINTSTRUCT *pPVar7;
  LPPAINTSTRUCT ptVar8;
  undefined1 *puVar9;
  tagPAINTSTRUCT local_4c;
  int local_c;
  undefined4 local_8;
  
  puVar9 = (undefined1 *)((int)&local_4c + 0x48);
  local_8 = param_1;
  if ((*(char *)(param_1 + 0x23b) != '\0') ||
     (((*PTR_PTR_007867a0 != '\0' && (*(int *)(param_2 + 4) == 0)) ||
      ((*(byte *)(*(int *)(param_1 + 0x264) + 0x1c) & 8) != 0)))) {
    ptVar8 = &local_4c;
    pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
    BeginPaint(pHVar2,ptVar8);
    pPVar7 = &local_4c;
    pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x264));
    EndPaint(pHVar2,pPVar7);
    return;
  }
  if (*PTR_PTR_007867a0 == '\0') {
    ptVar8 = &local_4c;
    pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
    BeginPaint(pHVar2,ptVar8);
  }
  FUN_00474900(*(undefined4 *)(local_8 + 0x264));
  pHVar3 = (HDC)FUN_00436ed0();
  local_c = SaveDC(pHVar3);
  uVar6 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStackY_d8 + 0x80;
  FUN_00474900(*(undefined4 *)(local_8 + 0x264));
  FUN_004369bc();
  if (*(int *)(*(int *)(local_8 + 0x264) + 0x30) == 0) {
    *(undefined1 *)(*(int *)(local_8 + 0xc0) + 0x28) = 0;
  }
  else {
    uVar1 = FUN_0056d954(*(undefined4 *)(local_8 + 0xc0));
    *(undefined1 *)(*(int *)(local_8 + 0xc0) + 0x28) = uVar1;
  }
  if (((*(char *)(*(int *)(local_8 + 0x264) + 0x22f) == '\x01') && (*(int *)PTR_DAT_007872e8 != 0))
     && ((char)PTR_LAB_00408cff_1_0077aed4 == '\0')) {
    iVar4 = FUN_00474718(*(undefined4 *)(*(int *)PTR_DAT_007872e8 + 0x264));
    if (iVar4 != 0) {
      iVar4 = FUN_00474718(*(undefined4 *)(*(int *)PTR_DAT_007872e8 + 0x264));
      if (*(char *)(iVar4 + 0x22b) == '\x02') {
        iVar4 = FUN_00474718(*(undefined4 *)(*(int *)PTR_DAT_007872e8 + 0x264));
        if (iVar4 != *(int *)(local_8 + 0x264)) goto LAB_0053c92e;
      }
    }
  }
  FUN_00474900(*(undefined4 *)(local_8 + 0x264));
  uVar5 = FUN_00436ed0();
  FUN_00535e00(local_8,uVar5,1);
LAB_0053c92e:
  *in_FS_OFFSET = uVar6;
  FUN_00474900(*(undefined4 *)(local_8 + 0x264),uVar6,puVar9);
  FUN_00436da4();
  iVar4 = local_c;
  FUN_00474900(*(undefined4 *)(local_8 + 0x264));
  pHVar3 = (HDC)FUN_00436ed0();
  RestoreDC(pHVar3,iVar4);
  uVar6 = FUN_00474900(*(undefined4 *)(local_8 + 0x264));
  FUN_00436f50(uVar6,0);
  if (*PTR_PTR_007867a0 == '\0') {
    pPVar7 = &local_4c;
    pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x264));
    EndPaint(pHVar2,pPVar7);
  }
  return;
}

