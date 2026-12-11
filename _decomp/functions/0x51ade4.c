// rea decompile_all
// name: FUN_0051ade4
// address: 0x51ade4
// body: available
// range: 0x51ade4-0x51bf55 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0051ade4(int param_1,uint param_2,uint param_3,char param_4)

{
  char *pcVar1;
  char *pcVar2;
  int *piVar3;
  char cVar4;
  WPARAM WVar5;
  HWND pHVar6;
  LRESULT LVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  HWND pHVar13;
  DWORD DVar14;
  DWORD DVar15;
  uint uVar16;
  HDC pHVar17;
  int wSrc;
  int hDest;
  int wDest;
  HDC hdcDest;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  uint extraout_EDX;
  undefined2 extraout_var_01;
  undefined2 extraout_var_02;
  undefined2 uVar18;
  undefined2 extraout_var_03;
  undefined2 extraout_var_04;
  int *piVar19;
  byte bVar20;
  int aiStackY_1908 [1506];
  RECT *pRVar21;
  HRGN pHVar22;
  undefined1 *puVar23;
  BOOL BVar24;
  int xDest;
  int yDest;
  undefined1 *puVar25;
  UINT UVar26;
  int iVar27;
  LPARAM LVar28;
  undefined4 uVar29;
  LONG dwNewLong;
  tagRECT *ptVar30;
  undefined4 local_134;
  undefined4 local_130;
  int local_12c;
  int local_128 [3];
  undefined1 local_11c [8];
  undefined4 local_114;
  undefined4 local_110;
  int local_10c;
  undefined4 auStack_108 [7];
  undefined1 local_ec;
  undefined4 local_e8;
  tagRECT local_e4;
  int local_d4;
  int local_d0;
  int local_cc;
  int local_c8;
  int local_c4;
  int local_c0;
  int local_bc;
  int local_b8;
  int local_b4;
  int *local_b0;
  undefined4 local_ac;
  undefined1 local_a8 [8];
  int local_a0;
  int local_9c;
  UINT local_98;
  char local_91;
  int local_90;
  int local_8c;
  int local_88;
  int local_84;
  int local_80;
  int local_7c;
  int local_78;
  HDC local_74;
  int local_70;
  int *local_6c;
  int *local_68;
  int *local_64;
  int *local_60;
  int *local_5c;
  undefined1 local_58;
  undefined1 local_57;
  byte local_56;
  undefined1 local_55;
  int *local_20 [3];
  uint local_14;
  uint local_10;
  
  bVar20 = 0;
  PTR_LAB_00408cff_1_0077ae5c._0_1_ = 1;
  local_10 = param_3;
  cVar4 = FUN_00404544(param_1,PTR_PTR_0046fef8);
  if (cVar4 == '\0') {
    LVar7 = 0;
  }
  else {
    LVar28 = 0;
    WVar5 = FUN_00408bc8(0,CONCAT22(extraout_var,4));
    UVar26 = 0xa100;
    pHVar6 = (HWND)FUN_00460b1c(param_1);
    LVar7 = SendMessageA(pHVar6,UVar26,WVar5,LVar28);
  }
  if (((LVar7 == 0) || (*(int *)(LVar7 + 0x280) == 0)) || (cVar4 = FUN_0050c03c(), cVar4 == '\0')) {
    local_91 = '\0';
  }
  else {
    local_91 = '\x01';
  }
  cVar4 = FUN_0050c03c();
  if ((cVar4 != '\0') && (cVar4 = FUN_00404544(param_1,PTR_PTR_0046fef8), cVar4 != '\0')) {
    if (*(int *)(LVar7 + 0x280) != 0) {
      if (*(int *)(LVar7 + 0xe4) == 0) {
        local_b0 = (int *)FUN_00515d88(0,0);
        (**(code **)(*local_b0 + 8))(local_b0,*(undefined4 *)(*(int *)(LVar7 + 0xc0) + 0x4c));
      }
      else {
        local_b0 = *(int **)(LVar7 + 0xe4);
        *(undefined4 *)(LVar7 + 0xe4) = 0;
      }
    }
    FUN_00537b50(LVar7);
    uVar8 = (**(code **)(**(int **)(*(int *)(LVar7 + 0xc0) + 0x4c) + 0x20))();
    uVar9 = (**(code **)(**(int **)(*(int *)(LVar7 + 0xc0) + 0x4c) + 0x2c))();
    local_20[0] = (int *)FUN_00515d88(uVar9,uVar8);
    FUN_0043b8dc(local_20[0]);
    FUN_004369bc();
    FUN_00517f10(local_20[0],param_1,0,LVar7,0);
    if (local_20[0] == (int *)0x0) {
      return;
    }
    if (*(int *)(LVar7 + 0x280) == 0) {
      uVar29 = 0x1fffffff;
      uVar8 = (**(code **)(*local_20[0] + 0x20))();
      puVar23 = (undefined1 *)&local_12c;
      uVar9 = (**(code **)(*local_20[0] + 0x2c))();
      FUN_00407b64(0,0,uVar9,puVar23,uVar8);
      FUN_00523bc4(local_20[0],&local_12c,0xff,uVar29);
    }
    FUN_0043b8dc(local_20[0]);
    FUN_00436da4();
    local_14 = (param_2 & 0xffff) / 0xc;
    local_98 = 0x11b;
    local_a0 = (**(code **)(*local_20[0] + 0x2c))();
    local_9c = (**(code **)(*local_20[0] + 0x20))();
    FUN_00407b80(0,0,local_a8);
    if ((int)local_14 < 1) {
      local_56 = (byte)local_10;
    }
    else {
      local_56 = 0;
    }
    local_58 = 0;
    local_57 = 0;
    local_55 = 1;
    if (*(int *)(LVar7 + 0x280) == 0) {
      ptVar30 = &local_e4;
      pHVar6 = (HWND)FUN_00460b1c(param_1);
      GetWindowRect(pHVar6,ptVar30);
      iVar27 = FUN_00472e74(PTR_PTR_004701fc,1,0);
      DAT_0077ae58 = iVar27;
      *(undefined4 *)(iVar27 + 0xc) = 0x100;
      FUN_00474648(iVar27,0);
      FUN_00459920(DAT_0077ae58,*(undefined4 *)(param_1 + 0x40));
      FUN_00459944(DAT_0077ae58,*(undefined4 *)(param_1 + 0x44));
      FUN_0045996c(DAT_0077ae58,*(undefined4 *)(param_1 + 0x48));
      FUN_00459990(DAT_0077ae58,*(undefined4 *)(param_1 + 0x4c));
      iVar27 = -0x14;
      pHVar6 = (HWND)FUN_00460b1c(param_1);
      uVar16 = GetWindowLongA(pHVar6,iVar27);
      if ((uVar16 & 8) == 8) {
        FUN_00474944(DAT_0077ae58,3);
        pHVar6 = (HWND)0xffffffff;
      }
      else {
        UVar26 = 3;
        pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)(LVar7 + 0x264));
        pHVar6 = GetWindow(pHVar6,UVar26);
      }
      uVar16 = local_98 & 0xfffffffd;
      iVar27 = *(int *)(DAT_0077ae58 + 0x44);
      iVar10 = *(int *)(DAT_0077ae58 + 0x40);
      iVar11 = local_a0;
      iVar12 = local_9c;
      pHVar13 = (HWND)FUN_00460b1c(DAT_0077ae58);
      SetWindowPos(pHVar13,pHVar6,iVar10,iVar27,iVar11,iVar12,uVar16);
      local_74 = GetDC((HWND)0x0);
      iVar27 = -0x14;
      pHVar6 = (HWND)FUN_00460b1c(DAT_0077ae58);
      uVar16 = GetWindowLongA(pHVar6,iVar27);
      uVar16 = uVar16 | 0x8080000;
      iVar27 = -0x14;
      pHVar6 = (HWND)FUN_00460b1c(DAT_0077ae58);
      SetWindowLongA(pHVar6,iVar27,uVar16);
      FUN_0043b8dc(local_20[0]);
      FUN_00436ed0();
      FUN_00460b1c(DAT_0077ae58);
      (**(code **)PTR_DAT_00786714)();
      iVar27 = 4;
      pHVar6 = (HWND)FUN_00460b1c(DAT_0077ae58);
      ShowWindow(pHVar6,iVar27);
      local_5c = (int *)FUN_00515d88(local_a0,local_9c);
      uVar8 = (**(code **)(*local_5c + 0x20))();
      puVar23 = (undefined1 *)&local_12c;
      uVar9 = (**(code **)(*local_5c + 0x2c))();
      FUN_00407b64(0,0,uVar9,puVar23,uVar8);
      puVar23 = (undefined1 *)&local_12c;
      FUN_0043b8dc(local_5c);
      uVar8 = FUN_00436ed0();
      FUN_00510860(uVar8,puVar23,0);
      if (0 < (int)local_14) {
        FUN_0051aab0();
        local_78 = 0;
        if (-1 < (int)local_14) {
          do {
            DVar14 = GetTickCount();
            FUN_0051abcc();
            FUN_0043b8dc(local_5c);
            FUN_00436ed0();
            FUN_00460b1c(DAT_0077ae58);
            (**(code **)PTR_DAT_00786714)();
            FUN_0051ad88();
            local_78 = local_78 + 1;
            if (0 < (int)local_14) {
              do {
                DVar15 = GetTickCount();
              } while (DVar15 < DVar14 + 0xc);
            }
          } while (local_78 <= (int)local_14);
        }
        local_56 = (byte)local_10;
      }
      ReleaseDC((HWND)0x0,local_74);
      PTR_LAB_00408cff_1_0077ae5c._0_1_ = 0;
      if (*(char *)(*(int *)(LVar7 + 0x264) + 0x2e0) != '\0') {
        FUN_00477b18(*(undefined4 *)(LVar7 + 0x264),local_10 & 0xff);
      }
      LVar28 = 0;
      WVar5 = 1;
      UVar26 = 0xb;
      pHVar6 = (HWND)FUN_00460b1c(param_1);
      SendMessageA(pHVar6,UVar26,WVar5,LVar28);
      UVar26 = 0x585;
      pHVar22 = (HRGN)0x0;
      pRVar21 = (RECT *)0x0;
      pHVar6 = (HWND)FUN_00460b1c(param_1);
      RedrawWindow(pHVar6,pRVar21,pHVar22,UVar26);
      FUN_00414340(&DAT_0077ae58);
    }
    else {
      if (*(int *)(*(int *)(LVar7 + 0x280) + 0x18) == 0) {
        FUN_0054c1e8();
      }
      iVar27 = *(int *)(LVar7 + 0x280);
      iVar10 = *(int *)(iVar27 + 0x18);
      *(undefined4 *)(iVar10 + 0x38) = *(undefined4 *)(iVar27 + 0x20);
      *(undefined4 *)(iVar10 + 0x3c) = *(undefined4 *)(iVar27 + 0x24);
      if (*(int *)(iVar27 + 0x30) != 0) {
        dwNewLong = *(LONG *)(*(int *)(LVar7 + 0x280) + 0x30);
        iVar27 = -8;
        pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)(LVar7 + 0x280) + 0x18));
        SetWindowLongA(pHVar6,iVar27,dwNewLong);
      }
      local_ac = *(undefined4 *)(*(int *)(LVar7 + 0x280) + 0x18);
      FUN_0054c1e8(*(undefined4 *)(LVar7 + 0x280));
      if (*(char *)(LVar7 + 0x220) == '\0') {
        iVar27 = FUN_0056d940(*(undefined4 *)(LVar7 + 0xc0));
        iVar27 = *(int *)(iVar27 + 0x7888);
        pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)(LVar7 + 0x264));
        BVar24 = IsZoomed(pHVar6);
        if ((BVar24 == 0) || (*(int *)(iVar27 + 0x38) == *(int *)(iVar27 + 0x34))) {
          uVar8 = FUN_00460b1c(*(undefined4 *)(LVar7 + 0x264));
          iVar27 = FUN_00530800(uVar8,*(undefined4 *)(LVar7 + 0x280),0);
          FUN_0053d1fc(LVar7,&local_12c);
          iVar10 = FUN_005308e0(*(undefined4 *)(LVar7 + 0x280));
          iVar11 = FUN_00530868(*(undefined4 *)(LVar7 + 0x264));
          local_8c = ((local_128[0] + iVar10) - iVar11) - iVar27;
        }
        else {
          uVar8 = FUN_00460b1c(*(undefined4 *)(LVar7 + 0x264));
          iVar10 = FUN_00530800(uVar8,*(undefined4 *)(LVar7 + 0x280),0);
          FUN_0053d1fc(LVar7,&local_12c);
          iVar11 = FUN_005308e0(*(undefined4 *)(LVar7 + 0x280));
          iVar11 = local_128[0] + iVar11;
          iVar12 = FUN_00530868(*(undefined4 *)(LVar7 + 0x264));
          local_8c = (((iVar11 - iVar12) - iVar10) + *(int *)(iVar27 + 0x34)) -
                     *(int *)(iVar27 + 0x38);
        }
      }
      else {
        FUN_0053d1fc(LVar7,&local_12c);
        local_8c = local_128[0];
      }
      uVar8 = FUN_00460b1c(*(undefined4 *)(LVar7 + 0x264));
      iVar27 = FUN_00530800(uVar8,*(undefined4 *)(LVar7 + 0x280),0);
      iVar10 = FUN_00530900(*(undefined4 *)(LVar7 + 0x280));
      FUN_0053d1fc(LVar7,&local_12c);
      local_90 = (iVar10 - iVar27) + local_12c;
      ptVar30 = &local_e4;
      pHVar6 = (HWND)FUN_00460b1c(param_1);
      GetWindowRect(pHVar6,ptVar30);
      FUN_00459920(*(undefined4 *)(*(int *)(LVar7 + 0x280) + 0x18),local_e4.left - local_90);
      FUN_00459944(*(undefined4 *)(*(int *)(LVar7 + 0x280) + 0x18),local_e4.top - local_8c);
      FUN_0045996c(*(undefined4 *)(*(int *)(LVar7 + 0x280) + 0x18),local_a0);
      FUN_00459990(*(undefined4 *)(*(int *)(LVar7 + 0x280) + 0x18),local_9c);
      UVar26 = 3;
      pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)(LVar7 + 0x264));
      pHVar6 = GetWindow(pHVar6,UVar26);
      iVar11 = local_e4.top - local_8c;
      iVar12 = local_e4.left - local_90;
      iVar27 = local_a0;
      iVar10 = local_9c;
      UVar26 = local_98;
      pHVar13 = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)(LVar7 + 0x280) + 0x18));
      SetWindowPos(pHVar13,pHVar6,iVar12,iVar11,iVar27,iVar10,UVar26);
      local_74 = GetDC((HWND)0x0);
      FUN_0043b8dc(local_20[0]);
      FUN_00436ed0();
      FUN_00460b1c(*(undefined4 *)(*(int *)(LVar7 + 0x280) + 0x18));
      (**(code **)PTR_DAT_00786714)();
      iVar27 = 4;
      pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)(LVar7 + 0x280) + 0x18));
      ShowWindow(pHVar6,iVar27);
      local_5c = (int *)FUN_00515d88(local_a0,local_9c);
      uVar8 = (**(code **)(*local_5c + 0x20))();
      puVar23 = (undefined1 *)&local_12c;
      uVar9 = (**(code **)(*local_5c + 0x2c))();
      FUN_00407b64(0,0,uVar9,puVar23,uVar8);
      puVar23 = (undefined1 *)&local_12c;
      FUN_0043b8dc(local_5c);
      uVar8 = FUN_00436ed0();
      FUN_00510860(uVar8,puVar23,0);
      if (0 < (int)local_14) {
        FUN_0051aab0();
        local_78 = 0;
        if (-1 < (int)local_14) {
          do {
            DVar14 = GetTickCount();
            FUN_0051abcc();
            FUN_0043b8dc(local_5c);
            FUN_00436ed0();
            FUN_00460b1c(*(undefined4 *)(*(int *)(LVar7 + 0x280) + 0x18));
            (**(code **)PTR_DAT_00786714)();
            uVar29 = 0;
            uVar8 = FUN_0043db50(0,(local_10 - local_56) * 3);
            uVar8 = FUN_0043da8c(0xff,uVar8);
            uVar9 = FUN_00460b1c(local_ac);
            FUN_0052f6bc(uVar9,local_b0,uVar8,uVar29);
            FUN_0051ad88();
            local_78 = local_78 + 1;
            if (0 < (int)local_14) {
              do {
                DVar15 = GetTickCount();
              } while (DVar15 < DVar14 + 0xc);
            }
          } while (local_78 <= (int)local_14);
        }
        local_56 = (byte)local_10;
      }
      ReleaseDC((HWND)0x0,local_74);
      PTR_LAB_00408cff_1_0077ae5c._0_1_ = 0;
      if (*(char *)(*(int *)(LVar7 + 0x264) + 0x2e0) != '\0') {
        FUN_00477b18(*(undefined4 *)(LVar7 + 0x264),local_10 & 0xff);
      }
      LVar28 = 0;
      WVar5 = 1;
      UVar26 = 0xb;
      pHVar6 = (HWND)FUN_00460b1c(param_1);
      SendMessageA(pHVar6,UVar26,WVar5,LVar28);
      UVar26 = 0x585;
      pHVar22 = (HRGN)0x0;
      pRVar21 = (RECT *)0x0;
      pHVar6 = (HWND)FUN_00460b1c(param_1);
      RedrawWindow(pHVar6,pRVar21,pHVar22,UVar26);
      BVar24 = 0;
      pHVar22 = (HRGN)FUN_0054c080(*(undefined4 *)(LVar7 + 0x280),0,0);
      pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)(LVar7 + 0x280) + 0x18));
      SetWindowRgn(pHVar6,pHVar22,BVar24);
      uVar16 = local_98 | 4;
      iVar11 = local_e4.top - local_8c;
      iVar12 = local_e4.left - local_90;
      pHVar13 = (HWND)0x0;
      iVar27 = local_a0;
      iVar10 = local_9c;
      pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)(LVar7 + 0x280) + 0x18));
      SetWindowPos(pHVar6,pHVar13,iVar12,iVar11,iVar27,iVar10,uVar16);
      FUN_0054afdc(*(undefined4 *)(LVar7 + 0x280),0,0xff);
      FUN_00414340(&local_b0);
      FUN_00414340(&local_ac);
    }
    FUN_00414340(&local_5c);
    FUN_00414340(local_20);
    return;
  }
  if (DAT_0077ae58 == 0) {
    FUN_0051a400(param_1,0);
  }
  if (DAT_0077ae58 == 0) {
    return;
  }
  local_20[0] = (int *)FUN_00515d88(*(undefined4 *)(param_1 + 0x48),*(undefined4 *)(param_1 + 0x4c))
  ;
  FUN_0043b8dc(local_20[0]);
  FUN_004369bc();
  FUN_0043b8dc(local_20[0]);
  pHVar17 = (HDC)FUN_00436ed0();
  local_70 = SaveDC(pHVar17);
  FUN_00517f10(local_20[0],param_1,0,0,0);
  if (local_20[0] == (int *)0x0) {
    return;
  }
  iVar27 = local_70;
  FUN_0043b8dc(local_20[0]);
  pHVar17 = (HDC)FUN_00436ed0();
  RestoreDC(pHVar17,iVar27);
  FUN_0043b8dc(local_20[0]);
  FUN_00436da4();
  local_60 = (int *)FUN_00515d88(*(undefined4 *)(param_1 + 0x48),*(undefined4 *)(param_1 + 0x4c));
  local_14 = (param_2 & 0xffff) / 0xc;
  if ((local_91 == '\0') && (LVar7 != 0)) {
    FUN_00531314(LVar7,(param_2 & 0xffff) % 0xc);
    if (DAT_0077ae58 == 0) {
      return;
    }
    BVar24 = 0;
    pHVar22 = (HRGN)FUN_005317b4(LVar7,0,0);
    pHVar6 = (HWND)FUN_00460b1c(DAT_0077ae58);
    SetWindowRgn(pHVar6,pHVar22,BVar24);
  }
  if (param_4 == '\x02') {
    local_64 = (int *)FUN_00515c24(local_20[0]);
    local_68 = (int *)FUN_00515c24(local_20[0]);
    local_6c = (int *)FUN_00515d88(0,0);
    FUN_0043b8dc(local_64);
    local_e8 = FUN_00436ed0();
    FUN_00407b64(0,0,*(undefined4 *)(param_1 + 0x48),&local_12c,*(undefined4 *)(param_1 + 0x4c));
    local_10c = local_12c;
    auStack_108[(uint)bVar20 * -2] = *(undefined4 *)(local_11c + (uint)bVar20 * -8 + -0xc);
    auStack_108[(uint)bVar20 * -2 + (uint)bVar20 * -2 + 1] =
         *(undefined4 *)(local_11c + (uint)bVar20 * -8 + (uint)bVar20 * -8 + -8);
    (auStack_108 + (uint)bVar20 * -2 + (uint)bVar20 * -2 + 1)[(uint)bVar20 * -2 + 1] =
         *(undefined4 *)
          ((int)(local_11c + (uint)bVar20 * -8 + (uint)bVar20 * -8 + -8) +
          ((uint)bVar20 * -2 + 1) * 4);
    FUN_00407b80(0,0,&local_134);
    local_114 = local_134;
    local_110 = local_130;
    local_ec = 0;
    FUN_0043b8dc(local_64);
    FUN_004369bc();
    uVar8 = FUN_00460b1c(param_1);
    FUN_0050c810(local_11c,uVar8,1);
    FUN_0043b8dc(local_64);
    FUN_00436da4();
    cVar4 = FUN_0050b4d0(local_64,&local_b8,&local_c8);
    if (((cVar4 != '\0') && (cVar4 = FUN_0050b4d0(local_20[0],&local_c0,&local_cc), cVar4 != '\0'))
       && (iVar27 = (**(code **)(*local_64 + 0x20))(), -1 < iVar27 + -1)) {
      local_b4 = 0;
      local_d0 = iVar27;
      do {
        local_bc = local_c8 * local_b4 + local_b8;
        local_c4 = local_cc * local_b4 + local_c0;
        iVar27 = (**(code **)(*local_64 + 0x2c))();
        if (-1 < iVar27 + -1) {
          iVar10 = 0;
          local_d4 = iVar27;
          do {
            pcVar1 = (char *)(local_bc + iVar10 * 4);
            pcVar2 = (char *)(local_c4 + iVar10 * 4);
            if (((pcVar1[2] == pcVar2[2]) && (pcVar1[1] == pcVar2[1])) && (*pcVar1 == *pcVar2)) {
              pcVar2[0] = '\0';
              pcVar2[1] = '\0';
              pcVar2[2] = '\0';
              pcVar2[3] = '\0';
            }
            else {
              pcVar2[3] = -1;
            }
            iVar10 = iVar10 + 1;
            local_d4 = local_d4 + -1;
          } while (local_d4 != 0);
        }
        local_b4 = local_b4 + 1;
        local_d0 = local_d0 + -1;
      } while (local_d0 != 0);
    }
    (**(code **)(*local_68 + 8))(local_68,local_20[0]);
  }
  else {
    local_64 = (int *)0x0;
    local_68 = (int *)0x0;
    local_6c = (int *)0x0;
  }
  pHVar6 = (HWND)FUN_00460b1c(DAT_0077ae58);
  local_74 = GetWindowDC(pHVar6);
  uVar18 = extraout_var_00;
  if (0 < (int)local_14) {
    local_84 = (int)(0xff / (longlong)(int)local_14);
    uVar16 = (uint)(0xff % (longlong)(int)local_14);
    iVar27 = 0x80 - local_84;
    local_88 = 0xff;
    if (param_4 == '\x02') {
      FUN_00511a78(DAT_0077ae6c,uVar16);
      uVar16 = extraout_EDX;
    }
    local_78 = 0;
    while ((uVar18 = (undefined2)(uVar16 >> 0x10), local_78 <= (int)local_14 && (-1 < local_88))) {
      DVar14 = GetTickCount();
      if (param_4 == '\x02') {
        FUN_00511a78(DAT_0077ae6c);
        if (local_78 < 1) {
          (**(code **)(*local_60 + 8))(local_60,local_64);
          FUN_00407b80(0,0,&local_134);
          puVar23 = (undefined1 *)&local_134;
          iVar10 = iVar27;
          uVar8 = (**(code **)(*DAT_0077ae6c + 0x20))();
          puVar25 = (undefined1 *)&local_12c;
          uVar9 = (**(code **)(*DAT_0077ae6c + 0x2c))();
          FUN_00407b64(0,0,uVar9,puVar25,uVar8);
          FUN_0051a854(local_60,&local_12c,DAT_0077ae6c,iVar10,puVar23);
        }
        else {
          local_80 = FUN_00406858(DAT_0078cbf4);
          (**(code **)(*local_60 + 8))(local_60,local_64);
          if ((0 < iVar27) && (-1 < local_80 + -1)) {
            local_d0 = local_80;
            local_7c = 0;
            do {
              piVar3 = (int *)(DAT_0078cbf4 + local_7c * 0x10);
              piVar19 = piVar3 + (uint)bVar20 * -2 + 1;
              local_e4.left = *piVar3;
              *(int *)(local_a8 + (uint)bVar20 * -8 + -0x38) = *piVar19;
              *(int *)(local_a8 + (uint)bVar20 * -8 + (uint)bVar20 * -8 + -0x34) =
                   piVar19[(uint)bVar20 * -2 + 1];
              *(int *)((int)(local_a8 + (uint)bVar20 * -8 + (uint)bVar20 * -8 + -0x34) +
                      ((uint)bVar20 * -2 + 1) * 4) =
                   (piVar19 + (uint)bVar20 * -2 + 1)[(uint)bVar20 * -2 + 1];
              InflateRect(&local_e4,local_78 * 2 + 1,local_78 * 2 + 1);
              uVar8 = FUN_0055aa54(&local_e4,0);
              (**(code **)(*local_6c + 0x40))(local_6c,uVar8);
              uVar8 = FUN_0055aa68(&local_e4,0);
              (**(code **)(*local_6c + 0x34))(local_6c,uVar8);
              DVar15 = 0xcc0020;
              iVar12 = FUN_0055aa68(DAT_0078cbf4 + local_7c * 0x10,0);
              wSrc = FUN_0055aa54(DAT_0078cbf4 + local_7c * 0x10,0);
              iVar10 = *(int *)(DAT_0078cbf4 + 4 + local_7c * 0x10);
              iVar11 = *(int *)(DAT_0078cbf4 + local_7c * 0x10);
              FUN_0043b8dc(DAT_0077ae6c);
              pHVar17 = (HDC)FUN_00436ed0();
              hDest = (**(code **)(*local_6c + 0x20))();
              wDest = (**(code **)(*local_6c + 0x2c))();
              yDest = 0;
              xDest = 0;
              FUN_0043b8dc(local_6c);
              hdcDest = (HDC)FUN_00436ed0();
              StretchBlt(hdcDest,xDest,yDest,wDest,hDest,pHVar17,iVar11,iVar10,wSrc,iVar12,DVar15);
              FUN_00407b80(0,0,&local_134);
              FUN_0051a854(local_60,&local_e4,local_6c,iVar27,&local_134);
              local_7c = local_7c + 1;
              local_d0 = local_d0 + -1;
            } while (local_d0 != 0);
            local_d0 = 0;
          }
        }
        FUN_00407b80(0,0,&local_134);
        puVar23 = (undefined1 *)&local_134;
        uVar8 = CONCAT31((int3)((uint)puVar23 >> 8),-1 - (char)local_88);
        uVar9 = (**(code **)(*local_68 + 0x20))();
        puVar25 = (undefined1 *)&local_12c;
        uVar29 = (**(code **)(*local_68 + 0x2c))();
        FUN_00407b64(0,0,uVar29,puVar25,uVar9);
        FUN_0051a854(local_60,&local_12c,local_68,uVar8,puVar23);
        DVar15 = 0xcc0020;
        iVar11 = 0;
        iVar10 = 0;
        FUN_0043b8dc(local_60);
        pHVar17 = (HDC)FUN_00436ed0();
        BitBlt(local_74,0,0,*(int *)(param_1 + 0x48),*(int *)(param_1 + 0x4c),pHVar17,iVar10,iVar11,
               DVar15);
        uVar18 = extraout_var_01;
      }
      else {
        uVar9 = 0;
        uVar8 = FUN_0043db50(0,local_88);
        FUN_005159b4(&local_60,&DAT_0077ae6c,local_20,uVar8,uVar9);
        DVar15 = 0xcc0020;
        iVar11 = 0;
        iVar10 = 0;
        FUN_0043b8dc(local_60);
        pHVar17 = (HDC)FUN_00436ed0();
        BitBlt(local_74,0,0,*(int *)(param_1 + 0x48),*(int *)(param_1 + 0x4c),pHVar17,iVar10,iVar11,
               DVar15);
        uVar18 = extraout_var_02;
      }
      if (*(int *)PTR_DAT_00786f04 != 0) {
        LVar28 = 0;
        WVar5 = FUN_00408bc8(0,CONCAT22(uVar18,3));
        UVar26 = 0xa100;
        pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)PTR_DAT_00786f04);
        SendMessageA(pHVar6,UVar26,WVar5,LVar28);
      }
      local_78 = local_78 + 1;
      iVar27 = FUN_0043db50(0,iVar27 - local_84);
      local_88 = local_88 - local_84;
      uVar18 = extraout_var_03;
      if ((int)local_14 < local_78) break;
      do {
        DVar15 = GetTickCount();
        uVar16 = DVar14 + 0xc;
      } while (DVar15 < uVar16);
    }
  }
  if (param_4 != '\x02') {
    DVar14 = 0xcc0020;
    iVar10 = 0;
    iVar27 = 0;
    FUN_0043b8dc(local_20[0]);
    pHVar17 = (HDC)FUN_00436ed0();
    BitBlt(local_74,0,0,*(int *)(param_1 + 0x48),*(int *)(param_1 + 0x4c),pHVar17,iVar27,iVar10,
           DVar14);
    uVar18 = extraout_var_04;
  }
  if (*(int *)PTR_DAT_00786f04 != 0) {
    LVar28 = 0;
    WVar5 = FUN_00408bc8(0,CONCAT22(uVar18,3));
    UVar26 = 0xa100;
    pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)PTR_DAT_00786f04);
    SendMessageA(pHVar6,UVar26,WVar5,LVar28);
  }
  PTR_LAB_00408cff_1_0077ae5c._0_1_ = 0;
  if (*(char *)(param_1 + 0x57) != '\0') {
    LVar28 = 0;
    WVar5 = 1;
    UVar26 = 0xb;
    pHVar6 = (HWND)FUN_00460b1c(param_1);
    SendMessageA(pHVar6,UVar26,WVar5,LVar28);
    uVar9 = 0;
    uVar8 = FUN_00460b1c(DAT_0077ae58);
    FUN_0052f6bc(uVar8,local_60,0xff,uVar9);
    if (5 < *(int *)PTR_DAT_00786a64) {
      UVar26 = 0x585;
      pHVar22 = (HRGN)0x0;
      pRVar21 = (RECT *)0x0;
      pHVar6 = (HWND)FUN_00460b1c(param_1);
      RedrawWindow(pHVar6,pRVar21,pHVar22,UVar26);
    }
    cVar4 = FUN_00404544(param_1,PTR_PTR_0046fef8);
    if (cVar4 != '\0') {
      iVar27 = -0x14;
      pHVar6 = (HWND)FUN_00460b1c(param_1);
      uVar16 = GetWindowLongA(pHVar6,iVar27);
      if ((uVar16 & 0x80000) == 0x80000) goto LAB_0051bed8;
    }
    UVar26 = 0x9c;
    iVar12 = 0;
    iVar11 = 0;
    iVar10 = 0;
    iVar27 = 0;
    pHVar13 = (HWND)0x0;
    pHVar6 = (HWND)FUN_00460b1c(DAT_0077ae58);
    SetWindowPos(pHVar6,pHVar13,iVar27,iVar10,iVar11,iVar12,UVar26);
  }
LAB_0051bed8:
  pHVar17 = local_74;
  pHVar6 = (HWND)FUN_00460b1c(DAT_0077ae58);
  ReleaseDC(pHVar6,pHVar17);
  FUN_00414340(&DAT_0077ae58);
  FUN_00414340(&local_60);
  FUN_00414340(&DAT_0077ae6c);
  FUN_00414340(local_20);
  if (DAT_0077ae70 != 0) {
    FUN_00414340(&DAT_0077ae70);
  }
  if (local_64 != (int *)0x0) {
    FUN_00414340(&local_64);
  }
  if (local_6c != (int *)0x0) {
    FUN_00414340(&local_6c);
  }
  if (local_68 != (int *)0x0) {
    FUN_00414340(&local_68);
  }
  return;
}

