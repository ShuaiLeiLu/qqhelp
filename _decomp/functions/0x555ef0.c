// rea decompile_all
// name: FUN_00555ef0
// address: 0x555ef0
// body: available
// range: 0x555ef0-0x55657e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x555f13 (push 0x5565c7 followed by fs-segment stack chaining); handler 0x5565c7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x555f21 (push 0x556598 followed by fs-segment stack chaining); handler 0x556598 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x55651d (push 0x55657f followed by fs-segment stack chaining); handler 0x55657f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00555ef0(int *param_1,int *param_2,WPARAM param_3)

{
  WPARAM WVar1;
  char cVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  LRESULT LVar7;
  int iVar8;
  LPCSTR lpString;
  HDC pHVar9;
  uint uVar10;
  undefined4 uVar11;
  undefined4 *in_FS_OFFSET;
  byte bVar12;
  int aiStackY_1844 [1439];
  DWORD rop;
  tagSIZE *psizl;
  undefined1 auStack_196 [18];
  undefined4 uStack_184;
  undefined1 *puStack_180;
  undefined1 *puStack_17c;
  undefined4 uStack_178;
  undefined1 *puStack_174;
  undefined1 *puStack_170;
  undefined1 local_160 [56];
  int local_128;
  undefined1 local_114;
  undefined1 local_10d [129];
  undefined4 local_8c [2];
  undefined1 *local_84;
  undefined4 local_7c;
  uint local_78;
  int local_70;
  tagRECT local_68;
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  int aiStack_44 [6];
  tagSIZE local_2c;
  undefined4 local_24;
  undefined1 local_1d;
  uint local_1c;
  int local_18;
  int local_14;
  int *local_10;
  HDC local_c;
  int *local_8;
  
  bVar12 = 0;
  puStack_170 = (undefined1 *)(aiStack_44 + 0x10);
  puStack_17c = (undefined1 *)(aiStack_44 + 0x10);
  local_24 = 0;
  puStack_174 = &LAB_005565c7;
  uStack_178 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_178;
  puStack_180 = &LAB_00556598;
  uStack_184 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_184;
  local_8 = param_1;
  uVar3 = FUN_0055aa68(param_2,0);
  uVar4 = FUN_0055aa54(param_2,0);
  local_10 = (int *)FUN_00515d88(uVar4,uVar3);
  (**(code **)(*local_10 + 0x20))();
  uVar3 = (**(code **)(*local_10 + 0x2c))();
  FUN_00407b64(0,0,uVar3);
  WVar1 = local_8[0xe2];
  if ((int)WVar1 < 0) {
    if (param_3 == local_8[0xe4]) {
      iVar5 = 1;
    }
    else {
      iVar5 = 0;
    }
  }
  else {
    iVar5 = FUN_0055a910(CONCAT31((int3)(WVar1 >> 8),param_3 == WVar1),2,0);
  }
  local_114 = 0;
  local_128 = local_8[0x1c];
  FUN_0056d940(local_8[0xe3]);
  local_14 = FUN_0050ee28(local_10,s_COLHEADER_005565f0,s_BUTTON_005565e0);
  iVar6 = FUN_0043b8dc(local_10);
  (**(code **)(**(int **)(iVar6 + 0xc) + 8))(*(int **)(iVar6 + 0xc),local_8[0x1a]);
  local_68.left = local_48;
  aiStack_44[(uint)bVar12 * -2 + -8] = aiStack_44[(uint)bVar12 * -2];
  aiStack_44[(uint)bVar12 * -2 + (uint)bVar12 * -2 + -7] =
       aiStack_44[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1];
  (aiStack_44 + (uint)bVar12 * -2 + (uint)bVar12 * -2 + -7)[(uint)bVar12 * -2 + 1] =
       (aiStack_44 + (uint)bVar12 * -2 + (uint)bVar12 * -2 + 1)[(uint)bVar12 * -2 + 1];
  InflateRect(&local_68,-4,-1);
  iVar6 = FUN_0043b8dc(local_10);
  FUN_00436648(*(undefined4 *)(iVar6 + 0x14),1);
  FUN_00403aac(local_8c,0x24,0);
  FUN_00403aac(local_10d,0x81,0);
  local_84 = local_10d;
  local_7c = 0x81;
  local_8c[0] = 0x36;
  if ((-1 < (int)param_3) &&
     (LVar7 = SendMessageA((HWND)local_8[0xdf],0x1203,param_3,(LPARAM)local_8c), LVar7 != 0)) {
    FUN_004054d4(&local_24,local_84);
    local_1c = 0x8064;
    if ((local_8[0x87] == 0) || ((local_78 & 0x8800) == 0)) {
      local_70 = -1;
      aiStack_44[3] = 0;
    }
    else {
      aiStack_44[3] = *(int *)(local_8[0x87] + 0x34) + 4;
    }
    if ((local_78 & 0x200) == 0x200) {
      local_1d = 3;
      iVar6 = FUN_0056d940(local_8[0xe3]);
      iVar6 = *(int *)(iVar6 + 0x7954);
    }
    else if ((local_78 & 0x400) == 0x400) {
      local_1d = 1;
      iVar6 = FUN_0056d940(local_8[0xe3]);
      iVar6 = *(int *)(iVar6 + 0x7924);
    }
    else {
      local_1d = 0;
      iVar6 = -2;
    }
    if (iVar6 == -2) {
      aiStack_44[4] = 0;
      aiStack_44[5] = 0;
    }
    else if (iVar6 < 0) {
      aiStack_44[4] = 6;
      aiStack_44[5] = 3;
    }
    else {
      iVar8 = FUN_0056d940(local_8[0xe3]);
      aiStack_44[4] = FUN_004b5f40(*(int *)(iVar8 + 0x788c) + iVar6 * 0x38);
      aiStack_44[4] = aiStack_44[4] + 6;
      iVar8 = FUN_0056d940(local_8[0xe3]);
      aiStack_44[5] = FUN_004b5f78(*(int *)(iVar8 + 0x788c) + iVar6 * 0x38);
    }
    psizl = &local_2c;
    iVar8 = FUN_0040559c(local_24);
    lpString = (LPCSTR)FUN_0040579c(local_24);
    FUN_0043b8dc(local_10);
    pHVar9 = (HDC)FUN_00436ed0();
    GetTextExtentPoint32A(pHVar9,lpString,iVar8,psizl);
    local_2c.cx = local_2c.cx + 6;
    local_18 = FUN_0055aa54(param_2,1);
    local_18 = local_18 + -6;
    if ((local_78 & 0xff) == 1) {
      local_68.right = local_68.right - aiStack_44[4];
      if (local_2c.cx + aiStack_44[3] + aiStack_44[4] + 6 < local_18) {
        local_68.left = local_68.right - local_2c.cx;
      }
      else {
        local_68.left = aiStack_44[3] + 6;
      }
    }
    else if ((local_78 & 0xff) == 2) {
      if (local_2c.cx + aiStack_44[3] + aiStack_44[4] + 6 < local_18) {
        iVar8 = FUN_0055aa54(&local_68,0);
        uVar10 = ((iVar8 - local_2c.cx) - aiStack_44[4]) - aiStack_44[3];
        iVar8 = (int)uVar10 >> 1;
        if (iVar8 < 0) {
          iVar8 = iVar8 + (uint)((uVar10 & 1) != 0);
        }
        local_68.left = iVar8 + local_68.left + aiStack_44[3];
        local_68.right = local_68.left + local_2c.cx;
      }
      else {
        local_68.left = aiStack_44[3] + 6;
        local_68.right = local_68.right - aiStack_44[4];
      }
    }
    else {
      local_68.left = local_68.left + aiStack_44[3];
      local_68.right = FUN_0043da8c(local_18,local_68.left + local_2c.cx);
    }
    if (iVar6 < 0) {
      if (iVar6 == -1) {
        local_58 = local_68.right + 6;
        iVar6 = FUN_0055aa68(&local_68,0);
        local_54 = iVar6 - aiStack_44[5] >> 1;
        if (local_54 < 0) {
          local_54 = local_54 + (uint)((iVar6 - aiStack_44[5] & 1U) != 0);
        }
        local_50 = local_58 + 6;
        local_4c = local_54 + 3;
        iVar6 = FUN_0043da8c(iVar5,1);
        iVar8 = FUN_0056d940(local_8[0xe3]);
        uVar3 = *(undefined4 *)(*(int *)(iVar8 + 0x7894) + local_14 * 300 + 0x10 + iVar6 * 0x38);
        uVar4 = FUN_0043b8dc(local_10);
        FUN_0050b554(uVar4,uVar3,&local_58);
      }
    }
    else {
      FUN_0056d940(local_8[0xe3]);
      FUN_0055af0c(local_10,0,0);
      iVar6 = FUN_0055aa68(&local_68,0);
      iVar8 = iVar6 - aiStack_44[5] >> 1;
      if (iVar8 < 0) {
        iVar8 = iVar8 + (uint)((iVar6 - aiStack_44[5] & 1U) != 0);
      }
      FUN_00407b80(local_68.right + 6,iVar8,local_160);
      FUN_00525ecc(local_10,local_160,iVar5);
    }
    if (iVar5 == 2) {
      FUN_00407c24(&local_68,1,1);
    }
    cVar2 = FUN_0045a80c(local_8);
    if (cVar2 != '\0') {
      local_1c = local_1c | 0x20000;
    }
    uVar10 = (uint)(iVar5 != 0);
    uVar3 = FUN_0056d940(local_8[0xe3]);
    uVar4 = FUN_0043b8dc(local_10);
    uVar11 = FUN_0040579c(local_24);
    FUN_00511c24(uVar4,uVar11,1,uVar3,uVar10);
    if (local_70 != -1) {
      cVar2 = FUN_00404544(local_8[0x87],PTR_PTR_004d274c);
      if ((cVar2 == '\0') ||
         (iVar6 = FUN_0056d940(local_8[0xe3]), *(char *)(*(int *)(iVar6 + 0x80) + 6) == '\0')) {
        FUN_0055aa68(&local_68,0);
        (**(code **)(*local_8 + 0x50))();
        uVar3 = FUN_0043b8dc(local_10);
        FUN_00467e90(local_8[0x87],uVar3,local_68.left - aiStack_44[3]);
      }
      else {
        if (iVar5 == 0) {
          if (local_14 == -1) {
            uVar3 = 0xff00000f;
          }
          else {
            iVar5 = FUN_0056d940(local_8[0xe3]);
            uVar3 = *(undefined4 *)(*(int *)(iVar5 + 0x7894) + 0xc + local_14 * 300);
          }
        }
        else {
          uVar3 = 0x1fffffff;
        }
        FUN_0055aa68(&local_68,0);
        FUN_004d2928(local_8[0x87],local_10,local_68.left - aiStack_44[3],local_160,0,1,0,uVar3);
      }
    }
  }
  local_c = *(HDC *)(local_8[0xe3] + 0x5c);
  if (local_c == (HDC)0x0) {
    local_c = GetDC((HWND)local_8[0xdf]);
  }
  uVar3 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStack_196 + -0xe;
  rop = 0xcc0020;
  iVar6 = 0;
  iVar5 = 0;
  FUN_0043b8dc(local_10);
  pHVar9 = (HDC)FUN_00436ed0();
  BitBlt(local_c,*param_2,param_2[1],aiStack_44[1],aiStack_44[2],pHVar9,iVar5,iVar6,rop);
  *in_FS_OFFSET = uVar3;
  if (*(int *)(local_8[0xe3] + 0x5c) == 0) {
    ReleaseDC((HWND)local_8[0xdf],local_c);
  }
  return;
}

