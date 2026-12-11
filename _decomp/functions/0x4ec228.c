// rea decompile_all
// name: FUN_004ec228
// address: 0x4ec228
// body: available
// range: 0x4ec228-0x4ec590 inclusive
// range: 0x4ec598-0x4ec5ad inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4ec246 (push 0x4ec5ae followed by fs-segment stack chaining); handler 0x4ec5ae lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4ec2e9 (push 0x4ec591 followed by fs-segment stack chaining); handler 0x4ec591 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004ec228(int *param_1,int param_2)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  HDC pHVar6;
  int iVar7;
  undefined4 *in_FS_OFFSET;
  bool bVar8;
  undefined1 *puVar9;
  int *piVar10;
  undefined4 uVar11;
  int y1;
  undefined4 uVar12;
  DWORD rop;
  undefined4 uVar13;
  undefined4 uStack_68;
  undefined1 *puStack_64;
  undefined1 *puStack_60;
  undefined1 local_54 [8];
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  undefined1 local_3c [36];
  undefined4 local_18;
  int local_14;
  HDC local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_60 = local_3c + 0x38;
  local_18 = 0;
  puStack_64 = &LAB_004ec5ae;
  uStack_68 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_68;
  local_c = param_2;
  local_8 = param_1;
  FUN_004d615c(param_1[0x15],param_1 + 0xf,param_1 + 3);
  local_14 = 0;
  iVar7 = 0;
  cVar1 = FUN_0056b834(local_8[0x1b],0);
  puVar9 = puStack_60;
  if (cVar1 != '\0') {
    *in_FS_OFFSET = uStack_68;
    puStack_60 = &LAB_004ec5b5;
    puStack_64 = (undefined1 *)0x4ec5ad;
    FUN_004052dc(&local_18,uStack_68,puVar9);
    return;
  }
  if (((*(int *)(local_c + 8) == 1) || (*PTR_PTR_007867a0 != '\0')) ||
     ((*(ushort *)(local_8[0x1b] + 0x56) & 0x200) == 0x200)) {
    local_10 = *(HDC *)(local_c + 4);
  }
  else {
    local_10 = GetDC((HWND)local_8[0x15]);
    local_14 = SaveDC(local_10);
  }
  uVar13 = *in_FS_OFFSET;
  *in_FS_OFFSET = local_54 + -0x20;
  *(undefined1 *)(local_8[0x1b] + 0x80) = 1;
  iVar2 = FUN_004ec99c(local_8);
  bVar8 = iVar2 == 1;
  if (iVar2 < 1) {
    FUN_00405374(&local_18,s_CHECKBOX_004ec5c4);
  }
  else {
    FUN_004056e8(*(undefined4 *)(local_8[0x1b] + 8),s_PAGECONTROL_004ec5d8);
    if (bVar8) {
      uVar3 = FUN_004ee418(local_8);
      FUN_004055e8(&local_18,s_PAGECONTROL_004ec5d8,
                   *(undefined4 *)(PTR_DAT_00787080 + (uVar3 & 0x7f) * 4));
    }
    else {
      FUN_00405374(&local_18,*(undefined4 *)(local_8[0x1b] + 8));
    }
  }
  uVar4 = FUN_0056d940(local_8[0x1b]);
  uVar4 = FUN_00566eac(uVar4,local_18);
  *(undefined4 *)(local_8[0x1b] + 0x34) = uVar4;
  FUN_0056cddc(local_8[0x15],local_3c);
  FUN_0056cbe8(local_8[0x1b]);
  if (*(char *)(local_8[0x1b] + 0x80) != '\0') {
    piVar10 = *(int **)(local_8[0x1b] + 0x4c);
    (**(code **)(*piVar10 + 0x40))(piVar10,local_8[7]);
    (**(code **)(**(int **)(local_8[0x1b] + 0x4c) + 0x34))
              (*(int **)(local_8[0x1b] + 0x4c),local_8[8]);
    iVar2 = FUN_004ec99c(local_8);
    if (0 < iVar2) {
      FUN_004ec9b0(local_8,local_3c);
    }
    (**(code **)(*local_8 + 0x20))(local_8,&local_4c);
    uVar12 = 0;
    uVar11 = 0;
    piVar10 = &local_4c;
    FUN_00407b80(local_8[9],local_8[10],local_54,piVar10,0,0);
    puVar9 = local_54;
    uVar4 = *(undefined4 *)(local_8[0x1b] + 0x4c);
    uVar5 = FUN_0056d940(local_8[0x1b]);
    FUN_0050e9fc(*(undefined4 *)(local_8[0x1b] + 0x34),local_18,local_3c,0xffffffff,0xffffffff,uVar5
                 ,uVar4,puVar9,piVar10,uVar11,uVar12);
    *(undefined1 *)(local_8[0x1b] + 0x80) = 0;
  }
  iVar2 = FUN_004ec99c(local_8);
  if (0 < iVar2) {
    iVar2 = FUN_004ecb88(local_8);
    if (-1 < iVar2) {
      piVar10 = &local_4c;
      uVar4 = FUN_004ecb88(local_8);
      FUN_004ecb9c(local_8,uVar4,1,piVar10);
      iVar7 = SaveDC(local_10);
      ExcludeClipRect(local_10,local_4c,local_48,local_44,local_40);
    }
  }
  rop = 0xcc0020;
  y1 = 0;
  iVar2 = 0;
  FUN_0043b8dc(*(undefined4 *)(local_8[0x1b] + 0x4c));
  pHVar6 = (HDC)FUN_00436ed0();
  BitBlt(local_10,0,0,local_8[7],local_8[8],pHVar6,iVar2,y1,rop);
  iVar2 = FUN_004ec99c(local_8);
  if (0 < iVar2) {
    iVar2 = FUN_004ecb88(local_8);
    if (-1 < iVar2) {
      RestoreDC(local_10,iVar7);
      if (*(int *)(local_c + 8) != 1) {
        RestoreDC(local_10,local_14);
        local_14 = SaveDC(local_10);
      }
      pHVar6 = local_10;
      uVar4 = FUN_004ecb88(local_8);
      FUN_004ee0e4(local_8,uVar4,2,pHVar6);
    }
  }
  iVar7 = *(int *)(local_8[0x1b] + 0x44);
  if (iVar7 != 0) {
    FUN_00407b80(0,0,local_54);
    FUN_0051c1a0(local_10,iVar7,1,1,0,local_54);
  }
  *in_FS_OFFSET = uVar13;
  if (*(HDC *)(local_c + 4) != local_10) {
    RestoreDC(local_10,local_14);
    ReleaseDC((HWND)local_8[0x15],local_10);
  }
  return;
}

