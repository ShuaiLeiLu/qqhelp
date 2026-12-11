// rea decompile_all
// name: FUN_004ddb4c
// address: 0x4ddb4c
// body: available
// range: 0x4ddb4c-0x4de150 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4ddb76 (push 0x4de199 followed by fs-segment stack chaining); handler 0x4de199 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4ddb84 (push 0x4de16a followed by fs-segment stack chaining); handler 0x4de16a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4de0f7 (push 0x4de151 followed by fs-segment stack chaining); handler 0x4de151 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004ddb4c(int param_1,int *param_2,WPARAM param_3,HDC param_4)

{
  WPARAM WVar1;
  char cVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  HGDIOBJ pvVar6;
  HDC pHVar7;
  int iVar8;
  LRESULT LVar9;
  int iVar10;
  LPCSTR lpString;
  uint uVar11;
  undefined4 uVar12;
  undefined4 *in_FS_OFFSET;
  byte bVar13;
  int aiStackY_1850 [1216];
  DWORD rop;
  tagSIZE *psizl;
  undefined1 auStack_51e [18];
  undefined4 uStack_50c;
  undefined1 *puStack_508;
  undefined1 *puStack_504;
  undefined4 uStack_500;
  undefined1 *puStack_4fc;
  undefined1 *puStack_4f8;
  undefined1 local_4e8 [56];
  undefined4 local_4b0;
  undefined1 local_49c;
  undefined1 local_498 [1024];
  undefined4 local_98 [2];
  undefined1 *local_90;
  undefined4 local_88;
  uint local_84;
  int local_7c;
  tagRECT local_74;
  int local_64;
  int local_60;
  int local_5c;
  int local_58;
  int local_54;
  int aiStack_50 [4];
  int local_40;
  int iStack_3c;
  int iStack_38;
  int local_34;
  int local_30;
  int local_2c;
  tagSIZE local_28;
  undefined4 local_20;
  byte local_19;
  undefined4 local_18;
  int local_14;
  int *local_10;
  HDC local_c;
  int local_8;
  
  bVar13 = 0;
  puStack_4f8 = (undefined1 *)(aiStack_50 + 0x13);
  puStack_504 = (undefined1 *)(aiStack_50 + 0x13);
  local_20 = 0;
  aiStack_50[3] = *param_2;
  local_40 = param_2[1];
  iStack_3c = param_2[2];
  iStack_38 = param_2[3];
  puStack_4fc = &LAB_004de199;
  uStack_500 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_500;
  puStack_508 = &LAB_004de16a;
  uStack_50c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50c;
  local_8 = param_1;
  uVar3 = FUN_0055aa68(aiStack_50 + 3,1);
  uVar4 = FUN_0055aa54(aiStack_50 + 3,1);
  local_10 = (int *)FUN_00515d88(uVar4,uVar3);
  (**(code **)(*local_10 + 0x20))();
  uVar3 = (**(code **)(*local_10 + 0x2c))();
  FUN_00407b64(0,0,uVar3);
  WVar1 = *(WPARAM *)(local_8 + 0xd4);
  if ((int)WVar1 < 0) {
    if (param_3 == *(WPARAM *)(local_8 + 0xd8)) {
      iVar5 = 1;
    }
    else {
      iVar5 = 0;
    }
  }
  else {
    iVar5 = FUN_0055a910(CONCAT31((int3)(WVar1 >> 8),param_3 == WVar1),2,0);
  }
  local_49c = 0;
  iVar8 = *(int *)(*(int *)(local_8 + 0x6c) + 0x44);
  if (iVar8 == 0) {
    local_4b0 = FUN_004358a0(0xff000005);
  }
  else {
    local_4b0 = *(undefined4 *)(iVar8 + 0x70);
  }
  FUN_0056d940(*(undefined4 *)(local_8 + 0x6c));
  local_14 = FUN_0050ee28(local_10,s_COLHEADER_004de1c4,s_BUTTON_004de1b4);
  pvVar6 = (HGDIOBJ)SendMessageA(*(HWND *)(local_8 + 0x54),0x31,0,0);
  if (pvVar6 == (HGDIOBJ)0x0) {
    pvVar6 = (HGDIOBJ)0x0;
  }
  else {
    FUN_0043b8dc(local_10);
    pHVar7 = (HDC)FUN_00436ed0();
    pvVar6 = SelectObject(pHVar7,pvVar6);
  }
  local_74.left = local_54;
  aiStack_50[(uint)bVar13 * -2 + -8] = aiStack_50[(uint)bVar13 * -2];
  aiStack_50[(uint)bVar13 * -2 + (uint)bVar13 * -2 + -7] =
       aiStack_50[(uint)bVar13 * -2 + (uint)bVar13 * -2 + 1];
  (aiStack_50 + (uint)bVar13 * -2 + (uint)bVar13 * -2 + -7)[(uint)bVar13 * -2 + 1] =
       (aiStack_50 + (uint)bVar13 * -2 + (uint)bVar13 * -2 + 1)[(uint)bVar13 * -2 + 1];
  InflateRect(&local_74,-4,-1);
  iVar8 = FUN_0043b8dc(local_10);
  FUN_00436648(*(undefined4 *)(iVar8 + 0x14),1);
  FUN_00403aac(local_98,0x24,0);
  FUN_00403aac(local_498,0x400,0);
  local_90 = local_498;
  local_88 = 0x400;
  local_98[0] = 0xb6;
  if ((-1 < (int)param_3) &&
     (LVar9 = SendMessageA(*(HWND *)(local_8 + 200),0x1203,param_3,(LPARAM)local_98), LVar9 != 0)) {
    FUN_004054d4(&local_20,local_90);
    local_18 = 0x8064;
    iVar8 = *(int *)(local_8 + 0x6c);
    iVar10 = *(int *)(iVar8 + 0x44);
    if ((iVar10 == 0) || ((*(int *)(iVar10 + 0x21c) == 0 || ((local_84 & 0x8800) == 0)))) {
      local_7c = -1;
      local_34 = 0;
    }
    else {
      local_34 = *(int *)(*(int *)(iVar10 + 0x21c) + 0x34) + 4;
    }
    if ((local_84 & 0x200) == 0x200) {
      local_19 = 3;
      iVar8 = FUN_0056d940(iVar8);
      iVar8 = *(int *)(iVar8 + 0x790c + (uint)local_19 * 0x18);
    }
    else if ((local_84 & 0x400) == 0x400) {
      local_19 = 1;
      iVar8 = FUN_0056d940(iVar8);
      iVar8 = *(int *)(iVar8 + 0x790c + (uint)local_19 * 0x18);
    }
    else {
      local_19 = 0;
      iVar8 = -2;
    }
    if (iVar8 == -2) {
      local_30 = 0;
      local_2c = 0;
    }
    else if (iVar8 < 0) {
      local_30 = 6;
      local_2c = 3;
    }
    else {
      iVar10 = FUN_0056d940(*(undefined4 *)(local_8 + 0x6c));
      local_30 = FUN_004b5f40(*(int *)(iVar10 + 0x788c) + iVar8 * 0x38);
      local_30 = local_30 + 6;
      iVar10 = FUN_0056d940(*(undefined4 *)(local_8 + 0x6c));
      local_2c = FUN_004b5f78(*(int *)(iVar10 + 0x788c) + iVar8 * 0x38);
    }
    psizl = &local_28;
    iVar10 = FUN_0040559c(local_20);
    lpString = (LPCSTR)FUN_0040579c(local_20);
    FUN_0043b8dc(local_10);
    pHVar7 = (HDC)FUN_00436ed0();
    GetTextExtentPoint32A(pHVar7,lpString,iVar10,psizl);
    local_28.cx = local_28.cx + 5;
    if ((local_84 & 0xff) == 1) {
      local_74.right = local_74.right - local_30;
      local_74.left = local_74.right - local_28.cx;
    }
    else if ((local_84 & 0xff) == 2) {
      iVar10 = FUN_0055aa54(&local_74,0);
      uVar11 = ((iVar10 - local_28.cx) - local_30) - local_34;
      iVar10 = (int)uVar11 >> 1;
      if (iVar10 < 0) {
        iVar10 = iVar10 + (uint)((uVar11 & 1) != 0);
      }
      local_74.left = iVar10 + local_74.left + local_34;
      local_74.right = local_74.left + local_28.cx;
    }
    else {
      local_74.left = local_74.left + local_34;
      local_74.right = local_74.left + local_28.cx;
    }
    if (iVar8 < 0) {
      if (iVar8 == -1) {
        local_64 = local_74.right + 6;
        iVar8 = FUN_0055aa68(&local_74,0);
        local_60 = iVar8 - local_2c >> 1;
        if (local_60 < 0) {
          local_60 = local_60 + (uint)((iVar8 - local_2c & 1U) != 0);
        }
        local_5c = local_64 + 6;
        local_58 = local_60 + 3;
        iVar8 = FUN_0043da8c(iVar5,1);
        iVar10 = FUN_0056d940(*(undefined4 *)(local_8 + 0x6c));
        uVar3 = *(undefined4 *)(*(int *)(iVar10 + 0x7894) + local_14 * 300 + 0x10 + iVar8 * 0x38);
        uVar4 = FUN_0043b8dc(local_10);
        FUN_0050b554(uVar4,uVar3,&local_64);
      }
    }
    else {
      FUN_0056d940(*(undefined4 *)(local_8 + 0x6c));
      FUN_0055af0c(local_10,0,0);
      iVar8 = FUN_0055aa68(&local_74,0);
      iVar10 = iVar8 - local_2c >> 1;
      if (iVar10 < 0) {
        iVar10 = iVar10 + (uint)((iVar8 - local_2c & 1U) != 0);
      }
      FUN_00407b80(local_74.right + 6,iVar10,local_4e8);
      FUN_00525ecc(local_10,local_4e8,iVar5);
    }
    if ((iVar5 == 2) &&
       ((cVar2 = FUN_0056e41c(*(undefined4 *)(local_8 + 0x6c),0), cVar2 == '\0' ||
        ((iVar8 = FUN_0056d940(*(undefined4 *)(local_8 + 0x6c)), iVar8 != 0 &&
         (iVar8 = FUN_0056d940(*(undefined4 *)(local_8 + 0x6c)),
         *(char *)(*(int *)(iVar8 + 0xbc) + 5) != '\0')))))) {
      FUN_00407c24(&local_74,1,1);
    }
    uVar11 = (uint)(iVar5 != 0);
    uVar3 = FUN_0056d940(*(undefined4 *)(local_8 + 0x6c));
    uVar4 = FUN_0043b8dc(local_10);
    uVar12 = FUN_0040579c(local_20);
    FUN_00511c24(uVar4,uVar12,1,uVar3,uVar11);
    if ((0 < local_7c) && (*(int *)(*(int *)(local_8 + 0x6c) + 0x44) != 0)) {
      FUN_0055aa68(&local_74,0);
      (**(code **)(**(int **)(*(int *)(local_8 + 0x6c) + 0x44) + 0x50))();
      uVar3 = FUN_0043b8dc(local_10);
      FUN_00467e90(*(undefined4 *)(*(int *)(*(int *)(local_8 + 0x6c) + 0x44) + 0x21c),uVar3,
                   local_74.left - local_34);
    }
  }
  if (pvVar6 != (HGDIOBJ)0x0) {
    FUN_0043b8dc(local_10);
    pHVar7 = (HDC)FUN_00436ed0();
    SelectObject(pHVar7,pvVar6);
  }
  if (param_4 == (HDC)0x0) {
    local_c = GetDC(*(HWND *)(local_8 + 200));
  }
  else {
    local_c = param_4;
  }
  uVar3 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStack_51e + -0xe;
  rop = 0xcc0020;
  iVar8 = 0;
  iVar5 = 0;
  FUN_0043b8dc(local_10);
  pHVar7 = (HDC)FUN_00436ed0();
  BitBlt(local_c,aiStack_50[3],local_40,aiStack_50[1],aiStack_50[2],pHVar7,iVar5,iVar8,rop);
  *in_FS_OFFSET = uVar3;
  if (param_4 == (HDC)0x0) {
    ReleaseDC(*(HWND *)(local_8 + 200),local_c);
  }
  return;
}

