// rea decompile_all
// name: FUN_00520088
// address: 0x520088
// body: available
// range: 0x520088-0x5203c1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5200b5 (push 0x5203c2 followed by fs-segment stack chaining); handler 0x5203c2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00520088(int param_1,undefined4 param_2,int *param_3,undefined4 param_4,undefined4 param_5,
                 int param_6)

{
  char cVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  HDC pHVar7;
  int iVar8;
  int iVar9;
  HDC pHVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  undefined1 *puVar13;
  undefined4 uVar14;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar15;
  int iVar16;
  tagRECT *ptVar17;
  int y;
  DWORD DVar18;
  undefined4 uStack_80;
  undefined1 *puStack_7c;
  undefined1 *puStack_78;
  undefined1 local_68 [36];
  undefined1 local_44 [8];
  tagRECT local_3c;
  int local_2c;
  int local_28;
  int iStack_24;
  int iStack_20;
  int local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  int *local_c;
  undefined4 local_8;
  
  puStack_78 = local_44 + 0x40;
  local_10 = 0;
  local_14 = 0;
  local_2c = *param_3;
  local_28 = param_3[1];
  iStack_24 = param_3[2];
  iStack_20 = param_3[3];
  puStack_7c = &LAB_005203c2;
  uStack_80 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_80;
  local_8 = param_2;
  uVar2 = FUN_0055aa68(&local_2c,0);
  uVar3 = FUN_0055aa54(&local_2c,0);
  local_c = (int *)FUN_00515d88(uVar3,uVar2);
  iVar4 = (**(code **)(*local_c + 0x20))();
  iVar4 = iVar4 + -1;
  ptVar17 = &local_3c;
  iVar5 = (**(code **)(*local_c + 0x2c))();
  iVar5 = iVar5 + -1;
  iVar6 = FUN_0052131c(param_1,param_4);
  FUN_00407b64(iVar6 + 1,1,iVar5,ptVar17,iVar4);
  FUN_00405374(&local_14,s_MENUCAPTION_005203dc);
  iVar4 = FUN_00566eac(*(undefined4 *)(param_1 + 0x38),local_14);
  if (iVar4 < 0) {
    FUN_00405374(&local_14,s_TOOLBAR_005203f0);
    iVar4 = FUN_00566eac(*(undefined4 *)(param_1 + 0x38),local_14);
  }
  iVar5 = FUN_0052131c(param_1,param_4);
  if (0 < iVar5) {
    DVar18 = 0xcc0020;
    iVar5 = local_28 + 3;
    iVar6 = local_2c + 3;
    FUN_0043b8dc(param_5);
    pHVar7 = (HDC)FUN_00436ed0();
    iVar8 = (**(code **)(*local_c + 0x20))();
    iVar9 = FUN_0052131c(param_1,param_4);
    iVar9 = iVar9 + 1;
    y = 0;
    iVar16 = 0;
    FUN_0043b8dc(local_c);
    pHVar10 = (HDC)FUN_00436ed0();
    BitBlt(pHVar10,iVar16,y,iVar9,iVar8,pHVar7,iVar6,iVar5,DVar18);
  }
  uVar3 = (**(code **)(*local_c + 0x2c))();
  uVar11 = (**(code **)(*local_c + 0x20))();
  FUN_0043b8dc(param_5);
  uVar12 = FUN_00436ed0();
  puVar13 = (undefined1 *)(local_2c + 3);
  iVar5 = local_28 + 3;
  uVar2 = 1;
  FUN_0043b8dc(local_c);
  uVar14 = FUN_00436ed0();
  FUN_00510a34(uVar14,0,0,uVar2,iVar5,puVar13,uVar12,uVar11,uVar3);
  cVar1 = FUN_005606e4(*(undefined4 *)(param_1 + 0x38),iVar4);
  if (cVar1 != '\0') {
    uVar3 = 1;
    uVar2 = 0;
    ptVar17 = &local_3c;
    iVar5 = FUN_0052131c(param_1,param_4);
    FUN_00407b80(iVar5 + local_2c,local_28,local_44,ptVar17,uVar2,uVar3);
    puVar13 = local_44;
    FUN_0043b8dc(local_c);
    uVar3 = FUN_00436ed0();
    uVar2 = *(undefined4 *)(param_1 + 0x38);
    FUN_0055af0c(param_5,4,4,local_68);
    FUN_0050e894(iVar4,local_14,local_68,uVar2,uVar3);
  }
  if (DAT_0077ae78 == 0) {
    if (*(int *)(param_1 + 0x18) == 0) {
      if (*(int *)(*(int *)PTR_DAT_007876e4 + 0x88) != 0) {
        iVar5 = FUN_0043b8dc(local_c);
        (**(code **)(**(int **)(iVar5 + 0xc) + 8))
                  (*(int **)(iVar5 + 0xc),*(undefined4 *)(*(int *)PTR_DAT_007876e4 + 0x88));
      }
    }
    else {
      iVar5 = FUN_0043b8dc(local_c);
      (**(code **)(**(int **)(iVar5 + 0xc) + 8))
                (*(int **)(iVar5 + 0xc),*(undefined4 *)(param_1 + 0x18));
    }
  }
  else {
    iVar5 = FUN_0043b8dc(local_c);
    (**(code **)(**(int **)(iVar5 + 0xc) + 8))(*(int **)(iVar5 + 0xc),DAT_0077ae78);
    thunk_FUN_0046cbc8(param_6);
    local_1c = FUN_0051cb04();
    if (local_1c != 0) {
      uVar3 = FUN_00436088(*(undefined4 *)(local_1c + 0x68));
      iVar5 = FUN_0043b8dc(local_c);
      FUN_00436090(*(undefined4 *)(iVar5 + 0xc),uVar3);
    }
  }
  FUN_0055abd8(1,*(undefined4 *)(param_6 + 0x30),&DAT_005203f8,&local_10);
  local_18 = 0x100015;
  uVar3 = (**(code **)(*local_c + 0x20))();
  ptVar17 = &local_3c;
  uVar11 = (**(code **)(*local_c + 0x2c))();
  uVar12 = FUN_0052131c(param_1,param_4);
  FUN_00407b64(uVar12,0,uVar11,ptVar17,uVar3);
  InflateRect(&local_3c,0,-2 - *(int *)(param_1 + 8));
  ptVar17 = &local_3c;
  uVar15 = 0;
  uVar14 = 0;
  uVar3 = local_18;
  uVar11 = FUN_0043b8dc(local_c);
  uVar12 = FUN_0040579c(local_10);
  FUN_00511c24(uVar11,uVar12,1,uVar14,uVar15,iVar4,uVar3,ptVar17);
  DVar18 = 0xcc0020;
  iVar16 = 0;
  iVar9 = 0;
  FUN_0043b8dc(local_c);
  pHVar7 = (HDC)FUN_00436ed0();
  iVar6 = (**(code **)(*local_c + 0x20))();
  iVar8 = (**(code **)(*local_c + 0x2c))();
  iVar4 = local_2c;
  iVar5 = local_28;
  pHVar10 = (HDC)FUN_00436ed0(local_8);
  BitBlt(pHVar10,iVar4,iVar5,iVar8,iVar6,pHVar7,iVar9,iVar16,DVar18);
  FUN_00414340(&local_c);
  *in_FS_OFFSET = uVar2;
  FUN_00405300(&local_14,2,puVar13,&LAB_005203c9);
  return;
}

