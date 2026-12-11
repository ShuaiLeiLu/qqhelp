// rea decompile_all
// name: FUN_006608e0
// address: 0x6608e0
// body: available
// range: 0x6608e0-0x660c75 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x660919 (push 0x660c76 followed by fs-segment stack chaining); handler 0x660c76 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006608e0(int param_1,int *param_2,undefined4 *param_3)

{
  char cVar1;
  undefined4 uVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  int *piVar7;
  int iVar8;
  HDC hdcSrc;
  int cy;
  int cx;
  HDC hdc;
  int iVar9;
  undefined4 *puVar10;
  uint *in_FS_OFFSET;
  int *piVar11;
  undefined4 uVar12;
  undefined1 *puVar13;
  undefined1 *puVar14;
  int x1;
  int y1;
  DWORD rop;
  uint uStack_90;
  undefined1 *puStack_8c;
  undefined1 *puStack_88;
  undefined4 local_78;
  undefined4 local_74;
  undefined1 local_70 [16];
  undefined4 local_60;
  undefined1 local_5c [8];
  undefined1 local_54 [16];
  undefined4 local_44 [8];
  char local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  uint local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_88 = (undefined1 *)(local_44 + 0x10);
  local_78 = 0;
  local_74 = 0;
  local_60 = 0;
  local_8 = 0;
  puVar10 = local_44;
  for (iVar9 = 9; iVar9 != 0; iVar9 = iVar9 + -1) {
    *puVar10 = *param_3;
    param_3 = param_3 + 1;
    puVar10 = puVar10 + 1;
  }
  local_20 = *param_2;
  local_1c = param_2[1];
  local_18 = param_2[2];
  local_14 = param_2[3];
  puStack_8c = &LAB_00660c76;
  uStack_90 = *in_FS_OFFSET;
  *in_FS_OFFSET = (uint)&uStack_90;
  if ((*(int *)(param_1 + 0x224) == 0) || (*(char *)(param_1 + 0x210) == '\x01')) {
    local_10 = 0x25;
  }
  else {
    local_10 = 0x8024;
  }
  cVar1 = FUN_0045a80c(param_1);
  if (cVar1 != '\0') {
    local_10 = local_10 | 0x20000;
  }
  if (*(int *)(param_1 + 0x21c) == 0) {
    FUN_0056cd04(*(undefined4 *)(param_1 + 0x218),local_44);
    FUN_00405374(&local_8,s_CHECKBOX_00660c8c);
    uVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x218));
    local_c = FUN_00566eac(uVar2,local_8);
    if (local_24 == '\0') {
      FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x218) + 0x4c));
      uVar2 = FUN_00436ed0();
      FUN_00510860(uVar2,&local_20,local_44[3]);
    }
    else {
      uVar5 = 1;
      uVar3 = FUN_004045b4(param_1);
      uVar3 = uVar3 & 0x7f;
      piVar11 = &local_20;
      FUN_00407b80(*(int *)(param_1 + 0x40) + local_20,*(int *)(param_1 + 0x44) + local_1c,local_5c,
                   piVar11,uVar3,uVar5);
      puVar13 = local_5c;
      uVar2 = *(undefined4 *)(*(int *)(param_1 + 0x218) + 0x4c);
      uVar4 = FUN_0056d940(*(int *)(param_1 + 0x218));
      FUN_0050e9fc(local_c,local_8,local_44,0xffffffff,0xffffffff,uVar4,uVar2,puVar13,piVar11,uVar3,
                   uVar5);
    }
    iVar9 = *(int *)(param_1 + 0x220);
    local_20 = local_20 + *(int *)(iVar9 + 8);
    local_1c = local_1c + *(int *)(iVar9 + 0xc);
    local_18 = local_18 - *(int *)(iVar9 + 0x10);
    local_14 = local_14 - *(int *)(iVar9 + 0x14);
    piVar11 = &local_20;
    uVar2 = *(undefined4 *)(param_1 + 0x218);
    uVar12 = 0;
    uVar3 = local_10;
    uVar4 = FUN_0056d940(uVar2);
    FUN_0045a1b0(param_1,&local_60);
    uVar5 = FUN_0040579c(local_60);
    uVar6 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x218) + 0x4c));
    FUN_00511c04(uVar6,uVar5,1,uVar4,uVar12,uVar2,uVar3,piVar11);
  }
  else {
    FUN_0055af0c(*(undefined4 *)(*(int *)(param_1 + 0x218) + 0x4c),0,0,local_44);
    FUN_00405374(&local_8,*(undefined4 *)(param_1 + 0x21c));
    uVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x218));
    local_c = FUN_00566eac(uVar2,local_8);
    uVar2 = FUN_0055aa68(&local_20,0);
    uVar4 = FUN_0055aa54(&local_20,0);
    piVar7 = (int *)FUN_00515d88(uVar4,uVar2);
    iVar9 = FUN_0043b8dc(piVar7);
    (**(code **)(**(int **)(iVar9 + 0xc) + 8))
              (*(int **)(iVar9 + 0xc),*(undefined4 *)(param_1 + 0x68));
    uVar5 = 1;
    uVar3 = FUN_004045b4(param_1);
    uVar3 = uVar3 & 0x7f;
    uVar2 = (**(code **)(*piVar7 + 0x20))();
    puVar13 = local_70;
    uVar4 = (**(code **)(*piVar7 + 0x2c))();
    FUN_00407b64(0,0,uVar4,puVar13,uVar2);
    puVar13 = local_70;
    FUN_00407b80(local_20,local_1c,local_5c,puVar13,uVar3,uVar5);
    puVar14 = local_5c;
    piVar11 = piVar7;
    uVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x218));
    FUN_0050e9fc(local_c,local_8,local_44,0xffffffff,0xffffffff,uVar2,piVar11,puVar14,puVar13,uVar3,
                 uVar5);
    iVar9 = (**(code **)(*piVar7 + 0x20))();
    iVar9 = iVar9 - *(int *)(*(int *)(param_1 + 0x220) + 0x14);
    puVar13 = local_54;
    iVar8 = (**(code **)(*piVar7 + 0x2c))();
    FUN_00407b64(*(undefined4 *)(*(int *)(param_1 + 0x220) + 8),
                 *(undefined4 *)(*(int *)(param_1 + 0x220) + 0xc),
                 iVar8 - *(int *)(*(int *)(param_1 + 0x220) + 0x10),puVar13,iVar9);
    if (*(char *)(*(int *)(param_1 + 0x218) + 0xc) == '\0') {
      puVar13 = local_54;
      uVar12 = 0;
      uVar2 = local_c;
      uVar3 = local_10;
      uVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x218));
      FUN_0045a1b0(param_1,&local_74);
      uVar5 = FUN_0040579c(local_74);
      uVar6 = FUN_0043b8dc(piVar7);
      FUN_00511c24(uVar6,uVar5,1,uVar4,uVar12,uVar2,uVar3,puVar13);
    }
    else {
      iVar9 = FUN_0043b8dc(piVar7);
      (**(code **)(**(int **)(iVar9 + 0xc) + 8))
                (*(int **)(iVar9 + 0xc),*(undefined4 *)(param_1 + 0x68));
      puStack_8c = local_54;
      uStack_90 = local_10;
      FUN_0045a1b0(param_1,&local_78);
      uVar2 = FUN_0040579c(local_78);
      uVar4 = FUN_0043b8dc(piVar7);
      FUN_00511c48(uVar4,uVar2,1);
    }
    rop = 0xcc0020;
    y1 = 0;
    x1 = 0;
    FUN_0043b8dc(piVar7);
    hdcSrc = (HDC)FUN_00436ed0();
    cy = (**(code **)(*piVar7 + 0x20))();
    cx = (**(code **)(*piVar7 + 0x2c))();
    iVar9 = local_20;
    iVar8 = local_1c;
    FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x218) + 0x4c));
    hdc = (HDC)FUN_00436ed0();
    BitBlt(hdc,iVar9,iVar8,cx,cy,hdcSrc,x1,y1,rop);
    FUN_004043ac(piVar7);
  }
  puVar13 = puStack_88;
  *in_FS_OFFSET = uStack_90;
  puStack_88 = &LAB_00660c7d;
  puStack_8c = (undefined1 *)0x660c65;
  FUN_00405300(&local_78,2,puVar13);
  puStack_8c = (undefined1 *)0x660c6d;
  FUN_004052dc(&local_60);
  puStack_8c = (undefined1 *)0x660c75;
  FUN_004052dc(&local_8);
  return;
}

