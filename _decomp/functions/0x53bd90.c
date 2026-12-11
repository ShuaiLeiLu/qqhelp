// rea decompile_all
// name: FUN_0053bd90
// address: 0x53bd90
// body: available
// range: 0x53bd90-0x53bfb5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x53be1f (push 0x53bfb6 followed by fs-segment stack chaining); handler 0x53bfb6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0053bd90(int param_1,HDC param_2)

{
  char cVar1;
  int iVar2;
  HWND pHVar3;
  int iVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffbc;
  HDC pHVar6;
  undefined1 *in_stack_ffffffc4;
  undefined4 uStack_38;
  undefined1 local_28 [8];
  tagRECT local_20;
  HDC local_10;
  HDC local_c;
  int local_8;
  
  local_c = param_2;
  local_8 = param_1;
  if (*(char *)(param_1 + 0x236) != '\0') {
    uStack_38 = 0x53bdb6;
    iVar2 = GetClipBox(param_2,&local_20);
    if (iVar2 != 1) {
      iVar2 = FUN_0055aa54(&local_20,0);
      if (iVar2 != 0) {
        iVar2 = FUN_0055aa68(&local_20,0);
        if (iVar2 != 0) goto LAB_0053bdda;
      }
    }
    local_c = (HDC)0x0;
  }
LAB_0053bdda:
  if ((local_c == (HDC)0x0) ||
     ((pHVar6 = *(HDC *)(*(int *)(local_8 + 0xc0) + 0x5c), pHVar6 != (HDC)0x0 && (pHVar6 != local_c)
      ))) {
    pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x264));
    local_10 = GetDC(pHVar3);
  }
  else {
    local_10 = local_c;
  }
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  *(undefined1 *)(*(int *)(local_8 + 0xc0) + 0x28) = 0;
  if ((*(char *)(local_8 + 0x23b) == '\0') &&
     ((*(byte *)(*(int *)(local_8 + 0x264) + 0x1c) & 8) == 0)) {
    if ((*(char *)(*(int *)(local_8 + 0x264) + 0x22f) == '\x01') &&
       ((*(int *)PTR_DAT_007872e8 != 0 && ((char)PTR_LAB_00408cff_1_0077aed4 == '\0')))) {
      iVar2 = FUN_00474718(*(undefined4 *)(*(int *)PTR_DAT_007872e8 + 0x264));
      if (iVar2 != 0) {
        iVar2 = FUN_00474718(*(undefined4 *)(*(int *)PTR_DAT_007872e8 + 0x264));
        if (*(char *)(iVar2 + 0x22b) == '\x02') {
          in_stack_ffffffc4 = (undefined1 *)0x53beba;
          iVar2 = FUN_00474718(*(undefined4 *)(*(int *)PTR_DAT_007872e8 + 0x264));
          if (iVar2 != *(int *)(local_8 + 0x264)) goto LAB_0053bf88;
        }
      }
    }
    iVar2 = SaveDC(local_10);
    FUN_00510afc(local_10,*(undefined4 *)(local_8 + 0x264),0,0,0);
    FUN_00535e00(local_8,local_10,1);
    cVar1 = FUN_00530b60(local_8);
    if (cVar1 != '\0') {
      iVar4 = FUN_00539e28(local_8);
      iVar4 = -iVar4;
      iVar5 = FUN_00539d90(local_8);
      FUN_00458aec(local_10,-iVar5,iVar4);
      FUN_00530bb0(local_10,local_8);
    }
    RestoreDC(local_10,iVar2);
    FUN_00407b80(0,0,local_28);
    in_stack_ffffffc4 = local_28;
    in_stack_ffffffbc = 1;
    FUN_0051c1a0(local_10,*(undefined4 *)(local_8 + 0x264),1,1,0);
    iVar2 = FUN_0056d940(*(undefined4 *)(local_8 + 0xc0));
    if (*(char *)(*(int *)(iVar2 + 0x80) + 7) == '\0') {
      FUN_0051bf58(*(undefined4 *)(local_8 + 0x264));
    }
  }
LAB_0053bf88:
  *in_FS_OFFSET = in_stack_ffffffbc;
  if (local_10 != local_c) {
    pHVar6 = local_10;
    pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x264),in_stack_ffffffbc,in_stack_ffffffc4
                                ,local_10,&LAB_0053bfbd);
    ReleaseDC(pHVar3,pHVar6);
  }
  return;
}

