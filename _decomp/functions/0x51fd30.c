// rea decompile_all
// name: FUN_0051fd30
// address: 0x51fd30
// body: available
// range: 0x51fd30-0x52004d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x51fd5a (push 0x52004e followed by fs-segment stack chaining); handler 0x52004e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0051fd30(int param_1,int param_2,int *param_3,undefined4 param_4,int param_5)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  HDC pHVar6;
  int iVar7;
  int iVar8;
  HDC pHVar9;
  undefined4 *in_FS_OFFSET;
  byte bVar10;
  int aiStackY_1810 [1502];
  int iVar11;
  int iVar12;
  DWORD DVar13;
  char *pcStack_74;
  undefined4 uStack_70;
  undefined1 *puStack_6c;
  undefined1 *puStack_68;
  undefined1 local_58 [36];
  int local_34;
  int local_30 [4];
  int local_20;
  int iStack_1c;
  int iStack_18;
  int local_14;
  int local_10;
  int local_c;
  int local_8;
  
  bVar10 = 0;
  puStack_68 = (undefined1 *)(local_30 + 0xb);
  local_10 = 0;
  local_30[3] = *param_3;
  local_20 = param_3[1];
  iStack_1c = param_3[2];
  iStack_18 = param_3[3];
  puStack_6c = &LAB_0052004e;
  uStack_70 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_70;
  local_8 = param_2;
  FUN_00405374(local_30 + 8,s_DIVIDERV_00520068);
  uVar2 = FUN_00566eac(*(undefined4 *)(param_1 + 0x38),local_10);
  pcStack_74 = s_BORDERSMASK_0052007c;
  local_c = FUN_00566f04(*(undefined4 *)(param_1 + 0x38),uVar2,local_10);
  local_34 = local_30[3];
  local_30[(uint)bVar10 * -2] = local_30[(uint)bVar10 * -2 + 4];
  local_30[(uint)bVar10 * -2 + (uint)bVar10 * -2 + 1] =
       local_30[(uint)bVar10 * -2 + (uint)bVar10 * -2 + 5];
  (local_30 + (uint)bVar10 * -2 + (uint)bVar10 * -2 + 1)[(uint)bVar10 * -2 + 1] =
       (local_30 + (uint)bVar10 * -2 + (uint)bVar10 * -2 + 5)[(uint)bVar10 * -2 + 1];
  iVar3 = FUN_00566eac(*(int *)(param_1 + 0x38),
                       *(undefined4 *)(*(int *)(*(int *)(param_1 + 0x38) + 0x68) + 4));
  if ((iVar3 < 0) ||
     ((99 < *(int *)(*(int *)(*(int *)(param_1 + 0x38) + 0x7894) + 0x40 + iVar3 * 300) &&
      (*(int *)(*(int *)(*(int *)(param_1 + 0x38) + 0x7894) + 0x88 + iVar3 * 300) < 0)))) {
    iVar3 = FUN_0052131c(param_1,param_4);
    FUN_00407c24(&local_34,iVar3 + (*(int *)(param_1 + 8) - local_34),-local_30[0]);
    iVar3 = FUN_0052131c(param_1,param_4);
    local_30[1] = local_30[1] - (iVar3 + *(int *)(param_1 + 8) * 2);
    iVar3 = FUN_0052131c(param_1,param_4);
    if (local_34 < iVar3) {
      local_34 = FUN_0052131c(param_1,param_4);
      local_34 = local_34 + 2;
    }
  }
  else {
    iVar3 = FUN_0052131c(param_1,param_4);
    FUN_00407c24(&local_34,iVar3 + (*(int *)(param_1 + 8) - local_34) + *(int *)(param_1 + 0x20),
                 -local_30[0]);
    iVar3 = FUN_0052131c(param_1,param_4);
    local_30[1] = local_30[1] - (iVar3 + *(int *)(param_1 + 8) * 2 + *(int *)(param_1 + 0x20));
    iVar3 = FUN_0052131c(param_1,param_4);
    if (local_34 < iVar3 + DAT_0077ae8c) {
      iVar3 = FUN_0052131c(param_1,param_4);
      local_34 = iVar3 + DAT_0077ae8c + 2;
    }
  }
  if (local_c < 0) {
    DVar13 = 0xcc0020;
    iVar7 = local_20 + 3;
    iVar8 = local_30[3] + 3;
    FUN_0043b8dc(param_5);
    pHVar6 = (HDC)FUN_00436ed0();
    iVar11 = FUN_0055aa68(local_30 + 3,0);
    iVar12 = FUN_0055aa54(local_30 + 3,0);
    iVar3 = local_30[3];
    iVar5 = local_20;
    pHVar9 = (HDC)FUN_00436ed0(local_8);
    BitBlt(pHVar9,iVar3,iVar5,iVar12,iVar11,pHVar6,iVar8,iVar7,DVar13);
    iVar3 = *(int *)(*(int *)(param_1 + 0x38) + 0x7b20);
    if (iVar3 == 0xff00ff) {
      FUN_0043624c(*(undefined4 *)(local_8 + 0x10),0xff000010);
    }
    else {
      FUN_0043624c(*(undefined4 *)(local_8 + 0x10),iVar3);
    }
    FUN_00436328(*(undefined4 *)(local_8 + 0x10),0);
    FUN_004369e4(local_8,local_34,local_20);
    FUN_00436984(local_8,local_30[1],local_20);
  }
  else {
    uVar2 = FUN_0055aa68(local_30 + 3,0);
    uVar4 = FUN_0055aa54(local_30 + 3,0);
    local_14 = FUN_00515d88(uVar4,uVar2);
    if (param_5 != 0) {
      DVar13 = 0xcc0020;
      iVar3 = local_20 + 3;
      iVar5 = local_30[3] + 3;
      FUN_0043b8dc(param_5);
      pHVar6 = (HDC)FUN_00436ed0();
      iVar7 = FUN_0055aa68(local_30 + 3,0);
      iVar8 = FUN_0055aa54(local_30 + 3,0);
      iVar12 = 0;
      iVar11 = 0;
      FUN_0043b8dc(local_14);
      pHVar9 = (HDC)FUN_00436ed0();
      BitBlt(pHVar9,iVar11,iVar12,iVar8,iVar7,pHVar6,iVar5,iVar3,DVar13);
    }
    FUN_0055af0c(local_14,0,0,local_58);
    FUN_00523da0(local_14,&local_34,local_58,1,0,
                 *(int *)(*(int *)(param_1 + 0x38) + 0x788c) + local_c * 0x38);
    DVar13 = 0xcc0020;
    iVar12 = 0;
    iVar11 = 0;
    FUN_0043b8dc(local_14);
    pHVar6 = (HDC)FUN_00436ed0();
    iVar7 = FUN_0055aa68(local_30 + 3,0);
    iVar8 = FUN_0055aa54(local_30 + 3,0);
    iVar3 = local_30[3];
    iVar5 = local_20;
    pHVar9 = (HDC)FUN_00436ed0(local_8);
    BitBlt(pHVar9,iVar3,iVar5,iVar8,iVar7,pHVar6,iVar11,iVar12,DVar13);
    FUN_00414340(local_30 + 7);
  }
  puVar1 = puStack_6c;
  *in_FS_OFFSET = pcStack_74;
  puStack_6c = &LAB_00520055;
  uStack_70 = 0x52004d;
  FUN_004052dc(local_30 + 8,pcStack_74,puVar1);
  return;
}

