// rea decompile_all
// name: FUN_004d8cdc
// address: 0x4d8cdc
// body: available
// range: 0x4d8cdc-0x4d957d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_004d8cdc(int param_1,int param_2,HDC param_3,int param_4,int param_5,int *param_6)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  HWND hWnd;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined4 uVar8;
  uint uVar9;
  HDC hdcSrc;
  int iVar10;
  undefined1 *puVar11;
  undefined4 uVar12;
  undefined4 uVar13;
  undefined4 uVar14;
  undefined4 *puVar15;
  tagRECT *lpRect;
  DWORD rop;
  undefined1 local_f0 [16];
  int local_e0;
  int local_dc;
  undefined4 local_d8;
  undefined4 local_d4;
  undefined4 local_d0;
  undefined4 local_cc;
  char local_b8;
  undefined1 local_b4 [8];
  int local_ac;
  int local_a8;
  undefined1 local_83;
  tagRECT local_7c;
  tagRECT local_6c;
  int local_5c;
  int local_58;
  int local_54;
  int local_50;
  undefined4 *local_4c;
  undefined4 *local_48;
  undefined4 *local_44;
  undefined4 *local_40;
  char local_39;
  undefined4 local_38;
  int local_34;
  undefined4 local_30;
  undefined4 local_2c;
  int *local_28;
  char local_23;
  byte local_22;
  char local_21;
  int local_20;
  uint local_1c;
  int local_18;
  int local_14;
  undefined4 local_10;
  HDC local_c;
  int local_8;
  
  local_5c = *param_6;
  local_58 = param_6[1];
  local_54 = param_6[2];
  local_50 = param_6[3];
  local_10 = 0;
  iVar10 = *(int *)(param_1 + 0x20);
  if (*(char *)(iVar10 + 0x84) != '\0') {
    return 0;
  }
  if (*(char *)(iVar10 + 0x5c) != '\0') {
    return 0;
  }
  iVar10 = *(int *)(iVar10 + 0x58);
  if (*(char *)(param_1 + 0x24) == '\0') {
    return 0;
  }
  if (iVar10 == 0) {
    return 0;
  }
  local_c = param_3;
  local_8 = param_2;
  cVar1 = FUN_005606e4(iVar10,*(undefined4 *)(iVar10 + 0x797c));
  if (cVar1 == '\0') {
    return local_10;
  }
  iVar2 = FUN_0055aa68(&local_5c,0);
  if (iVar2 < 2) {
    return local_10;
  }
  GetScrollInfo(*(HWND *)(*(int *)(param_1 + 0x20) + 0x54),(uint)*(ushort *)(param_1 + 0x1a),
                (LPSCROLLINFO)(param_1 + 0x25));
  iVar2 = FUN_004d7ad8(param_1,0,1);
  local_14 = local_50 - local_58;
  if (local_14 < 1) {
    return local_10;
  }
  local_10 = 1;
  local_18 = local_14 + iVar2 * -2;
  local_1c = 0;
  local_20 = 0;
  if (*(int *)(*(int *)(*(int *)(param_1 + 0x20) + 0x6c) + 0x44) == 0) {
    local_39 = FUN_004d7e08(param_1);
  }
  else {
    cVar1 = FUN_004d7e08(param_1);
    if ((cVar1 == '\0') ||
       (cVar1 = (**(code **)(**(int **)(*(int *)(*(int *)(param_1 + 0x20) + 0x6c) + 0x44) + 0x50))()
       , cVar1 == '\0')) {
      local_39 = '\0';
    }
    else {
      local_39 = '\x01';
    }
  }
  local_22 = *(ushort *)(param_1 + 0x1a) == DAT_0077adbc;
  if (local_8 == DAT_0077add0) {
    if (((!(DAT_0077adc8 == 0 && (bool)local_22)) || (local_39 == '\0')) ||
       (local_8 != DAT_0077add0)) {
      local_21 = '\0';
    }
    else {
      local_21 = '\x01';
    }
    if (((!(DAT_0077adc8 == 1 && (bool)local_22)) || (local_39 == '\0')) ||
       (local_8 != DAT_0077add0)) {
      local_23 = '\0';
    }
    else {
      local_23 = '\x01';
    }
  }
  else {
    local_21 = '\0';
    local_23 = '\0';
  }
  if (local_8 != DAT_0077add0) {
    param_5 = -1;
  }
  FUN_004d7ef8(param_1,&local_5c,&local_1c,&local_20);
  if (param_4 != -1) {
    local_20 = param_4;
  }
  if (local_8 == DAT_0077add0) {
    if (param_5 == 0) {
      local_2c = 2;
    }
    else if (local_21 == '\0') {
      local_2c = 0;
    }
    else {
      local_2c = 1;
    }
    if (param_5 == 1) {
      local_30 = 2;
    }
    else if (local_23 == '\0') {
      local_30 = 0;
    }
    else {
      local_30 = 1;
    }
  }
  else {
    local_2c = 0;
    local_30 = 0;
  }
  uVar3 = FUN_0055aa68(&local_5c,1);
  uVar4 = FUN_0055aa54(&local_5c,1);
  local_28 = (int *)FUN_00515d88(uVar4,uVar3);
  local_83 = 0;
  FUN_0050c810(local_b4,local_8,0);
  cVar1 = FUN_00404544(*(undefined4 *)(param_1 + 0x20),PTR_PTR_004d569c);
  if (cVar1 == '\0') {
    if ((*(int *)(*(int *)(*(int *)(param_1 + 0x20) + 0x6c) + 0x48) != 0) &&
       (cVar1 = FUN_00404544(*(undefined4 *)(*(int *)(*(int *)(param_1 + 0x20) + 0x6c) + 0x48),
                             PTR_PTR_0052e690), cVar1 != '\0')) {
      if (*(int *)(*(int *)(*(int *)(*(int *)(param_1 + 0x20) + 0x6c) + 0x48) + 0x280) == 0) {
        FUN_00407b80(0,0,&local_e0);
        local_ac = local_e0;
        local_a8 = local_dc;
      }
      else {
        iVar6 = FUN_0053092c(*(undefined4 *)
                              (*(int *)(*(int *)(*(int *)(param_1 + 0x20) + 0x6c) + 0x48) + 0x280));
        iVar7 = FUN_0056d940(*(undefined4 *)(*(int *)(param_1 + 0x20) + 0x6c));
        iVar6 = iVar6 + *(int *)(iVar7 + 0x7a94);
        iVar7 = FUN_00530968(*(undefined4 *)
                              (*(int *)(*(int *)(*(int *)(param_1 + 0x20) + 0x6c) + 0x48) + 0x280));
        iVar5 = FUN_0056d940(*(undefined4 *)(*(int *)(param_1 + 0x20) + 0x6c));
        FUN_00407b80(iVar7 + *(int *)(iVar5 + 0x7a90),iVar6,&local_e0);
        local_ac = local_e0;
        local_a8 = local_dc;
      }
    }
  }
  else {
    GetWindowRect(*(HWND *)(*(int *)(*(int *)(param_1 + 0x20) + 0xa0) + 0x254),&local_7c);
    lpRect = &local_6c;
    hWnd = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)(param_1 + 0x20) + 0xa0));
    GetWindowRect(hWnd,lpRect);
    local_ac = local_7c.left - local_6c.left;
    local_a8 = local_7c.top - local_6c.top;
  }
  FUN_0050c930(local_b4,&local_d8);
  if (iVar2 * 2 < local_14) {
    iVar6 = (int)local_1c >> 1;
    if (iVar6 < 0) {
      iVar6 = iVar6 + (uint)((local_1c & 1) != 0);
    }
    iVar7 = (iVar6 + local_20) - local_58;
    local_40 = (undefined4 *)(iVar10 + 0x797c);
    uVar3 = *(undefined4 *)(iVar10 + 0x798c);
    uVar4 = *(undefined4 *)(iVar10 + 0x7990);
    puVar15 = &local_d8;
    uVar12 = 1;
    iVar6 = (uint)(param_5 == 2) * 2;
    puVar11 = local_f0;
    local_34 = iVar7;
    uVar8 = (**(code **)(*local_28 + 0x2c))();
    FUN_00407b64(0,0,uVar8,puVar11,iVar7);
    puVar11 = local_f0;
    FUN_00407b80(local_5c,local_58,&local_e0,puVar11,iVar6,uVar12,puVar15,uVar4,uVar3);
    FUN_0050ed10(*local_40,local_40[1],local_40[3],iVar10,local_28,&local_e0,puVar11,iVar6,uVar12,
                 puVar15,uVar4,uVar3);
    local_44 = (undefined4 *)(iVar10 + 0x79ac);
    uVar3 = *(undefined4 *)(iVar10 + 0x79bc);
    uVar4 = *(undefined4 *)(iVar10 + 0x79c0);
    puVar15 = &local_d8;
    uVar13 = 1;
    iVar6 = (uint)(param_5 == 3) * 2;
    uVar8 = (**(code **)(*local_28 + 0x20))();
    puVar11 = local_f0;
    uVar12 = (**(code **)(*local_28 + 0x2c))();
    FUN_00407b64(0,local_34,uVar12,puVar11,uVar8);
    puVar11 = local_f0;
    FUN_00407b80(local_5c,local_58 + local_34,&local_e0,puVar11,iVar6,uVar13,puVar15,uVar4,uVar3);
    FUN_0050ed10(*local_44,local_44[1],local_44[3],iVar10,local_28,&local_e0,puVar11,iVar6,uVar13,
                 puVar15,uVar4,uVar3);
    SetRect(&local_6c,local_5c,local_58,local_54,local_58 + iVar2);
    FUN_00407c24(&local_6c,-local_5c,-local_58);
    FUN_004d8100(&local_6c,local_2c,local_28,1,*(undefined4 *)(*(int *)(param_1 + 0x20) + 0x6c));
    SetRect(&local_6c,local_5c,local_50 - iVar2,local_54,local_50);
    FUN_00407c24(&local_6c,-local_5c,-local_58);
    FUN_004d8100(&local_6c,local_30,local_28,3,*(undefined4 *)(*(int *)(param_1 + 0x20) + 0x6c));
    iVar2 = MulDiv(*(int *)(param_1 + 0x35),local_14 + iVar2 * -2,
                   *(int *)(param_1 + 0x31) - *(int *)(param_1 + 0x2d));
    if ((iVar2 < *(int *)(param_1 + 0x1c)) || (iVar2 < local_18 + -1)) {
      iVar2 = FUN_0043da8c(*(int *)(param_1 + 0x1c),local_18 + -1);
    }
    if (((local_39 != '\0') && (0 < (int)local_1c)) && (iVar2 <= local_18)) {
      SetRect(&local_7c,local_5c,local_20,local_54,local_20 + local_1c);
      FUN_00407c24(&local_7c,-local_5c,-local_58);
      if ((((DAT_0077adc8 == 5 & local_22) == 0) || (local_39 == '\0')) || (local_8 != DAT_0077add0)
         ) {
        uVar3 = 0;
      }
      else {
        uVar3 = 1;
      }
      FUN_004d830c(&local_7c,uVar3,local_28,1,iVar10);
    }
  }
  else {
    uVar9 = (**(code **)(*local_28 + 0x20))();
    iVar2 = (int)uVar9 >> 1;
    if (iVar2 < 0) {
      iVar2 = iVar2 + (uint)((uVar9 & 1) != 0);
    }
    local_48 = (undefined4 *)(iVar10 + 0x797c);
    uVar3 = *(undefined4 *)(iVar10 + 0x798c);
    uVar4 = *(undefined4 *)(iVar10 + 0x7990);
    puVar15 = &local_d8;
    uVar13 = 1;
    uVar12 = 0;
    puVar11 = local_f0;
    iVar6 = iVar2;
    uVar8 = (**(code **)(*local_28 + 0x2c))();
    FUN_00407b64(0,0,uVar8,puVar11,iVar6);
    puVar11 = local_f0;
    FUN_00407b80(local_5c,local_58,&local_e0,puVar11,uVar12,uVar13,puVar15,uVar4,uVar3);
    FUN_0050ed10(*local_48,local_48[1],local_48[3],iVar10,local_28,&local_e0,puVar11,uVar12,uVar13,
                 puVar15,uVar4,uVar3);
    local_4c = (undefined4 *)(iVar10 + 0x79ac);
    uVar3 = *(undefined4 *)(iVar10 + 0x79bc);
    uVar4 = *(undefined4 *)(iVar10 + 0x79c0);
    puVar15 = &local_d8;
    uVar14 = 1;
    uVar13 = 0;
    uVar8 = (**(code **)(*local_28 + 0x20))();
    puVar11 = local_f0;
    uVar12 = (**(code **)(*local_28 + 0x2c))();
    FUN_00407b64(0,iVar2,uVar12,puVar11,uVar8);
    puVar11 = local_f0;
    FUN_00407b80(local_5c,iVar2,&local_e0,puVar11,uVar13,uVar14,puVar15,uVar4,uVar3);
    FUN_0050ed10(*local_4c,local_4c[1],local_4c[3],iVar10,local_28,&local_e0,puVar11,uVar13,uVar14,
                 puVar15,uVar4,uVar3);
    uVar3 = *(undefined4 *)(*(int *)(param_1 + 0x20) + 0x6c);
    uVar8 = 1;
    puVar11 = local_f0;
    iVar10 = iVar2;
    uVar4 = (**(code **)(*local_28 + 0x2c))();
    FUN_00407b64(0,0,uVar4,puVar11,iVar10);
    FUN_004d8100(local_f0,local_2c,local_28,uVar8,uVar3);
    uVar3 = *(undefined4 *)(*(int *)(param_1 + 0x20) + 0x6c);
    uVar12 = 3;
    uVar4 = (**(code **)(*local_28 + 0x20))();
    puVar11 = local_f0;
    uVar8 = (**(code **)(*local_28 + 0x2c))();
    iVar10 = (**(code **)(*local_28 + 0x20))();
    FUN_00407b64(0,iVar10 - iVar2,uVar8,puVar11,uVar4);
    FUN_004d8100(local_f0,local_30,local_28,uVar12,uVar3);
  }
  if (local_39 == '\0') {
    local_83 = 0;
    FUN_0050c810(local_b4,local_8,0);
    FUN_0050c930(local_b4,&local_d8);
    iVar10 = *(int *)(*(int *)(*(int *)(param_1 + 0x20) + 0x6c) + 0x48);
    if ((iVar10 != 0) && (cVar1 = FUN_00404544(iVar10,PTR_PTR_0052e690), cVar1 != '\0')) {
      local_d4 = 0;
      local_d0 = 0;
    }
    if (local_b8 == '\0') {
      local_38 = local_cc;
      uVar4 = 0;
      uVar3 = 0;
      iVar10 = (**(code **)(*local_28 + 0x20))();
      iVar10 = iVar10 + 1;
      puVar11 = local_f0;
      iVar2 = (**(code **)(*local_28 + 0x2c))();
      FUN_00407b64(0,0,iVar2 + 1,puVar11,iVar10);
      FUN_0051264c(local_28,local_f0,0x3c,uVar3,uVar4,local_cc);
    }
    else {
      FUN_005128fc(local_28,0,0,0xff00ff,*(undefined4 *)PTR_DAT_007874e8,
                   *(undefined4 *)(PTR_DAT_007874e8 + 4),&local_5c,local_d8);
    }
  }
  rop = 0xcc0020;
  iVar7 = 0;
  iVar6 = 0;
  FUN_0043b8dc(local_28);
  hdcSrc = (HDC)FUN_00436ed0();
  iVar10 = (**(code **)(*local_28 + 0x20))();
  iVar2 = (**(code **)(*local_28 + 0x2c))();
  BitBlt(local_c,local_5c,local_58,iVar2,iVar10,hdcSrc,iVar6,iVar7,rop);
  FUN_00414340(&local_28);
  return local_10;
}

