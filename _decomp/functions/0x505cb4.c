// rea decompile_all
// name: FUN_00505cb4
// address: 0x505cb4
// body: available
// range: 0x505cb4-0x505f79 inclusive
// range: 0x505f81-0x505f96 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x505d6c (push 0x505f7a followed by fs-segment stack chaining); handler 0x505f7a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00505cb4(int param_1,int param_2)

{
  bool bVar1;
  char cVar2;
  undefined1 uVar3;
  int iVar4;
  HWND pHVar5;
  undefined4 *in_FS_OFFSET;
  HDC pHVar6;
  undefined1 *puVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uStack_58;
  undefined1 *puStack_54;
  undefined1 local_48 [8];
  undefined1 local_40 [16];
  undefined1 local_30 [16];
  tagRECT local_20;
  HDC local_10;
  int local_c;
  int local_8;
  
  if ((*(byte *)(*(int *)(param_1 + 0x30) + 0x1c) & 8) != 0) {
    return;
  }
  if ((*(byte *)(param_1 + 0x1c) & 1) != 0) {
    return;
  }
  local_c = param_2;
  local_8 = param_1;
  cVar2 = FUN_0056b834(*(undefined4 *)(param_1 + 0x288),0);
  if (cVar2 == '\0') {
    uVar3 = FUN_0051ca70(*(undefined4 *)(local_8 + 0x30),10);
    *(undefined1 *)(*(int *)(local_8 + 0x288) + 0x28) = uVar3;
  }
  if (*(char *)(*(int *)(local_8 + 0x288) + 0x28) != '\0') {
    uVar8 = FUN_00505c7c(local_8);
    *(undefined4 *)(local_8 + 0x280) = uVar8;
    return;
  }
  if (((*(ushort *)(*(int *)(local_8 + 0x288) + 0x56) & 0x200) == 0x200) &&
     (*(int *)(local_c + 4) == *(int *)(*(int *)(local_8 + 0x288) + 0x5c))) {
    local_10 = *(HDC *)(local_c + 4);
  }
  else {
    pHVar5 = (HWND)FUN_00460b1c(local_8);
    puStack_54 = (undefined1 *)0x505d5e;
    local_10 = GetDC(pHVar5);
  }
  puStack_54 = &LAB_00505f7a;
  uStack_58 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_58;
  if (((*(char *)(*(int *)(local_8 + 0x288) + 0x80) == '\0') &&
      (*(char *)(*(int *)(local_8 + 0x288) + 0x40) == '\0')) &&
     (cVar2 = FUN_0051ca70(*(undefined4 *)(local_8 + 0x30),0xb), cVar2 == '\0')) {
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  GetClipBox(local_10,&local_20);
  iVar4 = FUN_0055aa54(&local_20,0);
  if ((iVar4 == *(int *)(local_8 + 0x48)) &&
     (iVar4 = FUN_0055aa68(&local_20,0), iVar4 == *(int *)(local_8 + 0x4c))) {
    uVar3 = 0;
  }
  else {
    uVar3 = 1;
  }
  *(undefined1 *)(*(int *)(local_8 + 0x288) + 0x40) = uVar3;
  if ((bVar1) && (cVar2 = FUN_0050a0f8(local_8), cVar2 == '\0')) {
    FUN_00404cfc();
    return;
  }
  if (*(int *)(local_8 + 0x2e8) < 0) {
    FUN_00407b64(0,0,*(undefined4 *)(local_8 + 0x48),local_30,*(undefined4 *)(local_8 + 0x4c));
    puVar7 = local_30;
    uVar10 = 1;
    uVar9 = 0;
    uVar8 = 0;
    pHVar6 = local_10;
    FUN_00407b64(0,0,0,local_40,0);
    FUN_0056fc60(local_8,*(undefined4 *)(local_8 + 0x288),local_40,uVar8,uVar9,uVar10,pHVar6,puVar7)
    ;
  }
  else {
    iVar4 = SaveDC(local_10);
    FUN_00490484(local_8,*(undefined4 *)(local_8 + 0x2e8),&local_20);
    ExcludeClipRect(local_10,local_20.left,local_20.top,local_20.right,local_20.bottom);
    FUN_00407b64(0,0,*(undefined4 *)(local_8 + 0x48),local_30,*(undefined4 *)(local_8 + 0x4c));
    puVar7 = local_30;
    uVar10 = 1;
    uVar9 = 0;
    uVar8 = 0;
    pHVar6 = local_10;
    FUN_00407b64(0,0,0,local_40,0);
    FUN_0056fc60(local_8,*(undefined4 *)(local_8 + 0x288),local_40,uVar8,uVar9,uVar10,pHVar6,puVar7)
    ;
    RestoreDC(local_10,iVar4);
  }
  FUN_00407b80(0,0,local_48);
  puVar7 = local_48;
  uVar8 = 1;
  FUN_0051c1a0(local_10,local_8,1,1,0);
  iVar4 = FUN_00505448(local_8);
  if (iVar4 != 0) {
    iVar4 = FUN_00505448(local_8);
    if (*(int *)(iVar4 + 0x16c) != 0) {
      uVar10 = 0;
      uVar9 = FUN_00505448(local_8);
      FUN_0045b388(uVar9,0x85,0,uVar10);
    }
    FUN_00505448(local_8);
    FUN_0051bf58();
  }
  *in_FS_OFFSET = uVar8;
  if (*(HDC *)(local_c + 4) != local_10) {
    pHVar6 = local_10;
    pHVar5 = (HWND)FUN_00460b1c(local_8,uVar8,puVar7,local_10,0x505f81);
    ReleaseDC(pHVar5,pHVar6);
  }
  return;
}

