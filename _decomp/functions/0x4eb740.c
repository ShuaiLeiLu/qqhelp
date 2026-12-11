// rea decompile_all
// name: FUN_004eb740
// address: 0x4eb740
// body: available
// range: 0x4eb740-0x4eb9d7 inclusive
// range: 0x4eb9df-0x4eb9e5 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4eb7f0 (push 0x4eb9d8 followed by fs-segment stack chaining); handler 0x4eb9d8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004eb740(int param_1,HDC param_2)

{
  bool bVar1;
  char cVar2;
  undefined1 uVar3;
  HWND pHVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int *in_FS_OFFSET;
  int in_stack_ffffff58;
  HDC in_stack_ffffff5c;
  int in_stack_ffffff60;
  int in_stack_ffffff64;
  DWORD in_stack_ffffff68;
  int in_stack_ffffff6c;
  HDC pHVar8;
  undefined1 *puVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  int iStack_74;
  undefined1 *puStack_70;
  undefined1 local_5c [8];
  undefined1 local_54 [16];
  undefined1 local_44 [16];
  tagRECT local_34;
  tagRECT local_24;
  int local_14;
  HDC local_10;
  HDC local_c;
  int local_8;
  
  if ((*(byte *)(*(int *)(*(int *)(param_1 + 0x6c) + 0x44) + 0x1c) & 8) != 0) {
    return;
  }
  iVar5 = *(int *)(*(int *)(*(int *)(param_1 + 0x6c) + 0x44) + 0x30);
  if ((iVar5 != 0) && ((*(byte *)(iVar5 + 0x54) & 0x40) != 0)) {
    return;
  }
  local_c = param_2;
  local_8 = param_1;
  cVar2 = FUN_0056d954(*(int *)(param_1 + 0x6c));
  if (cVar2 != '\0') {
    return;
  }
  puStack_70 = (undefined1 *)(local_8 + 0x1c);
  iStack_74 = local_8 + 0x24;
  FUN_004d615c(*(undefined4 *)(local_8 + 0x54),local_8 + 0x3c,local_8 + 0xc);
  if (local_c == (HDC)0x0) {
    pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x78));
    puStack_70 = (undefined1 *)0x4eb7ce;
    local_10 = GetWindowDC(pHVar4);
  }
  else {
    local_10 = local_c;
  }
  puStack_70 = (undefined1 *)0x4eb7e2;
  local_14 = SaveDC(local_10);
  puStack_70 = &LAB_004eb9d8;
  iStack_74 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_74;
  iVar5 = *(int *)(local_8 + 0x6c);
  if ((*(char *)(iVar5 + 0x40) == '\0') && (*(char *)(iVar5 + 0x80) == '\0')) {
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  cVar2 = FUN_0056e030(iVar5);
  if (cVar2 == '\0') {
    *(undefined1 *)(*(int *)(local_8 + 0x6c) + 0x40) = 0;
  }
  else {
    GetClipBox(local_10,&local_24);
    iVar5 = FUN_0055aa54(&local_24,0);
    if ((iVar5 == *(int *)(*(int *)(local_8 + 0x78) + 0x48)) &&
       (iVar5 = FUN_0055aa68(&local_24,0), iVar5 == *(int *)(*(int *)(local_8 + 0x78) + 0x4c))) {
      uVar3 = 0;
    }
    else {
      uVar3 = 1;
    }
    *(undefined1 *)(*(int *)(local_8 + 0x6c) + 0x40) = uVar3;
  }
  if (bVar1) {
    FUN_004ebdcc(local_8);
  }
  GetClientRect(*(HWND *)(local_8 + 0x54),&local_34);
  iVar5 = FUN_0055aa54(local_8 + 0xc,0);
  iVar6 = FUN_0055aa54(&local_34,0);
  iVar7 = iVar5 - iVar6 >> 1;
  if (iVar7 < 0) {
    iVar7 = iVar7 + (uint)((iVar5 - iVar6 & 1U) != 0);
  }
  iVar5 = *(int *)(local_8 + 0x78);
  if (iVar5 == 0) {
    FUN_0043b8dc(*(undefined4 *)(*(int *)(local_8 + 0x6c) + 0x4c));
    FUN_00436ed0();
    (**(code **)(**(int **)(*(int *)(local_8 + 0x6c) + 0x4c) + 0x20))();
    iVar5 = (**(code **)(**(int **)(*(int *)(local_8 + 0x6c) + 0x4c) + 0x2c))();
    BitBlt(local_10,0,0,iVar5,in_stack_ffffff58,in_stack_ffffff5c,in_stack_ffffff60,
           in_stack_ffffff64,in_stack_ffffff68);
  }
  else {
    FUN_00407b64(0,0,*(int *)(*(int *)(local_8 + 0x78) + 0x48) + iVar7 * -2,local_44,
                 *(int *)(*(int *)(local_8 + 0x78) + 0x4c) + iVar7 * -2);
    puVar9 = local_44;
    uVar12 = 1;
    uVar11 = 0;
    uVar10 = 0;
    pHVar8 = local_10;
    FUN_00407b64(iVar7,iVar7,0,local_54,0);
    FUN_0056fc60(iVar5,*(undefined4 *)(local_8 + 0x6c),local_54,uVar10,uVar11,uVar12,pHVar8,puVar9);
    FUN_00407b80(0,0,local_5c);
    puVar9 = local_5c;
    uVar10 = 0;
    in_stack_ffffff6c = 1;
    if ((bVar1) && (cVar2 = FUN_0056e030(*(undefined4 *)(local_8 + 0x6c)), cVar2 != '\0')) {
      uVar11 = 1;
    }
    else {
      uVar11 = 0;
    }
    FUN_0051c1a0(local_10,*(undefined4 *)(local_8 + 0x78),uVar11,in_stack_ffffff6c,uVar10,puVar9);
    FUN_0051bf58(*(undefined4 *)(local_8 + 0x78));
  }
  *in_FS_OFFSET = in_stack_ffffff6c;
  RestoreDC(local_10,local_14);
  if (local_c == (HDC)0x0) {
    pHVar8 = local_10;
    pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x78));
    ReleaseDC(pHVar4,pHVar8);
  }
  return;
}

