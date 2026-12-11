// rea decompile_all
// name: FUN_005192e0
// address: 0x5192e0
// body: available
// range: 0x5192e0-0x51941c inclusive
// range: 0x519424-0x51959b inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x51931b (push 0x51941d followed by fs-segment stack chaining); handler 0x51941d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005192e0(int param_1,int *param_2,char param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  HDC hdc;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  HDC pHVar9;
  undefined4 uVar10;
  undefined4 *in_FS_OFFSET;
  undefined1 *puVar11;
  DWORD rop;
  undefined4 uVar12;
  undefined4 local_58;
  int local_54;
  undefined1 local_50 [16];
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  tagRECT local_30;
  int local_20;
  int local_1c;
  HDC local_10;
  int local_c;
  int local_8;
  
  local_8 = param_1;
  if (param_3 != '\0') {
    local_10 = GetWindowDC(*(HWND *)(param_1 + 0x54));
    local_c = SaveDC(local_10);
    uVar10 = *in_FS_OFFSET;
    *in_FS_OFFSET = local_50 + -0x1c;
    FUN_0051cd08(*(undefined4 *)(local_8 + 0x54),&local_20);
    rop = 0xcc0020;
    pHVar9 = local_10;
    iVar1 = FUN_0055aa68(&local_20,0);
    iVar2 = FUN_0055aa54(&local_20,0);
    iVar3 = FUN_004fb2f8(local_8);
    iVar4 = FUN_004fb2ac(local_8);
    FUN_0043b8dc(param_2);
    hdc = (HDC)FUN_00436ed0();
    BitBlt(hdc,iVar4,iVar3,iVar2,iVar1,pHVar9,local_20,local_1c,rop);
    uVar12 = 0x1fffffff;
    uVar5 = (**(code **)(*param_2 + 0x20))();
    iVar1 = FUN_0055aa68(&local_20,0);
    iVar2 = FUN_004fb2f8(local_8);
    uVar5 = FUN_0043da8c(iVar1 + iVar2,uVar5);
    puVar11 = local_50;
    uVar6 = (**(code **)(*param_2 + 0x2c))();
    iVar1 = FUN_0055aa54(&local_20,0);
    iVar2 = FUN_004fb2ac(local_8);
    uVar6 = FUN_0043da8c(iVar1 + iVar2,uVar6);
    uVar7 = FUN_004fb2f8(local_8);
    uVar8 = FUN_004fb2ac(local_8);
    FUN_00407b64(uVar8,uVar7,uVar6,puVar11,uVar5);
    FUN_00523bc4(param_2,local_50,0xff,uVar12);
    *in_FS_OFFSET = uVar10;
    RestoreDC(local_10,local_c);
    ReleaseDC(*(HWND *)(local_8 + 0x54),local_10);
    return;
  }
  GetClientRect(*(HWND *)(param_1 + 0x54),&local_30);
  FUN_0043b8dc(param_2);
  FUN_004369bc();
  FUN_0043b8dc(param_2);
  pHVar9 = (HDC)FUN_00436ed0();
  local_c = SaveDC(pHVar9);
  uVar10 = FUN_004fb2f8(local_8);
  uVar5 = FUN_004fb2ac(local_8);
  FUN_00407b80(uVar5,uVar10,&local_58);
  local_40 = local_58;
  local_3c = local_54;
  FUN_0043b8dc(param_2);
  uVar10 = FUN_00436ed0();
  FUN_00458aec(uVar10,local_40,local_3c);
  iVar1 = FUN_0055aa68(&local_30,0);
  iVar2 = FUN_0055aa54(&local_30,0);
  iVar4 = 0;
  iVar3 = 0;
  FUN_0043b8dc(param_2);
  pHVar9 = (HDC)FUN_00436ed0();
  IntersectClipRect(pHVar9,iVar3,iVar4,iVar2,iVar1);
  FUN_0043b8dc(param_2);
  uVar10 = FUN_00436ed0();
  FUN_004f900c(*(undefined4 *)(local_8 + 0x1b4),*(undefined4 *)(local_8 + 0x54),uVar10);
  if (*(int *)(local_8 + 0xbc) == 0) {
    (**(code **)(*param_2 + 0x20))();
    uVar10 = (**(code **)(*param_2 + 0x2c))();
    FUN_00407b64(0,0,uVar10);
    FUN_00523bc4(param_2,local_50,0xff);
  }
  else {
    uVar10 = FUN_004fb2f8(local_8);
    uVar5 = FUN_004fb2ac(local_8);
    FUN_00407b80(uVar5,uVar10,&local_58);
    local_40 = local_58;
    local_3c = local_54;
    local_38 = FUN_0055aa54(&local_30,0);
    local_38 = local_38 + local_40;
    local_34 = FUN_0055aa68(&local_30,0);
    local_34 = local_34 + local_3c;
    FUN_00523bc4(param_2,&local_40,0xff);
  }
  iVar1 = local_c;
  FUN_0043b8dc(param_2);
  pHVar9 = (HDC)FUN_00436ed0();
  RestoreDC(pHVar9,iVar1);
  FUN_0043b8dc(param_2);
  FUN_00436da4();
  return;
}

