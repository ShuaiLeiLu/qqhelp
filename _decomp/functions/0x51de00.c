// rea decompile_all
// name: FUN_0051de00
// address: 0x51de00
// body: available
// range: 0x51de00-0x51e102 inclusive
// range: 0x51e10a-0x51f035 inclusive
// range: 0x51f03d-0x51f05f inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x51de35 (push 0x51f060 followed by fs-segment stack chaining); handler 0x51f060 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x51dedf (push 0x51f036 followed by fs-segment stack chaining); handler 0x51f036 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x51df97 (push 0x51e103 followed by fs-segment stack chaining); handler 0x51e103 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Type propagation algorithm not settling */

void FUN_0051de00(int param_1,int param_2,undefined4 param_3,ushort param_4,int *param_5)

{
  byte bVar1;
  char cVar2;
  int iVar3;
  HDC pHVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  int iVar8;
  int iVar9;
  BOOL BVar10;
  HDC pHVar11;
  undefined4 uVar12;
  int *piVar13;
  int *piVar14;
  HGDIOBJ h;
  undefined4 uVar15;
  undefined4 uVar16;
  undefined2 extraout_var;
  uint uVar17;
  int *in_FS_OFFSET;
  undefined1 uVar18;
  byte bVar19;
  int aiStackY_18bc [1494];
  int iVar20;
  undefined1 *puVar21;
  int iVar22;
  int iVar23;
  DWORD DVar24;
  int *piVar25;
  int *piVar26;
  int iStack_134;
  undefined1 auStack_132 [2];
  int *piStack_130;
  int *piStack_12c;
  undefined1 local_11c [52];
  int local_e8;
  int local_e4;
  int local_e0;
  int aiStack_dc [3];
  undefined1 local_d0 [4];
  int *local_cc;
  tagMSG local_c0;
  int *local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  undefined1 local_84;
  int local_80 [3];
  int local_74;
  tagRECT local_70;
  tagRECT local_60;
  undefined4 local_50;
  int *local_4c;
  uint local_48;
  HDC local_44;
  HWND local_40;
  int local_3c;
  undefined4 local_38;
  int local_34;
  undefined4 local_30;
  int local_2c;
  char *local_28;
  int *local_24;
  int local_20;
  int local_1c;
  char local_15;
  int local_14;
  int local_10 [3];
  
  bVar19 = 0;
  piStack_12c = local_10 + 3;
  piVar25 = local_10 + 3;
  piVar26 = local_10 + 3;
  local_38 = 0;
  local_28 = (char *)0x0;
  local_3c = 0;
  local_14 = *param_5;
  local_10[0] = param_5[1];
  local_10[1] = param_5[2];
  local_10[2] = param_5[3];
  piStack_130 = (int *)&LAB_0051f060;
  iStack_134 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&stack0xfffffecc;
  piVar13 = local_10 + 3;
  local_30 = param_3;
  local_2c = param_2;
  local_1c = param_1;
  if ((*(int *)(param_1 + 0x38) != 0) &&
     (piVar13 = local_10 + 3, *(char *)(*(int *)(param_1 + 0x38) + 0x3c) != '\0')) {
    piVar13 = local_10 + 3;
    local_20 = param_2;
    if ((PTR_DAT_00787768[0xd] == '\0') ||
       (iVar3 = thunk_FUN_0046cbc8(param_2), piVar13 = piStack_12c, *(char *)(iVar3 + 0x30) == '\0')
       ) {
      piStack_12c = piVar13;
      local_15 = '\0';
    }
    else {
      local_15 = '\x01';
    }
    bVar1 = FUN_0051da5c(local_20);
    local_48 = (bVar1 ^ 1) & 0x7f;
    if (*(int *)PTR_DAT_007869f4 != 0) {
      if (*PTR_PTR_007873b8 != '\0') {
        FUN_0047afc4(*(undefined4 *)PTR_DAT_007870d0,*PTR_DAT_007876f8);
      }
      FUN_0051ca00(*(undefined4 *)PTR_DAT_007869f4,0x2a3,0);
      *(undefined4 *)PTR_DAT_007869f4 = 0;
    }
    FUN_004369bc(local_30);
    *in_FS_OFFSET = (int)(local_11c + -0x24);
    if (*PTR_DAT_00786cb0 == '\0') {
      local_40 = (HWND)0x0;
    }
    else {
      pHVar4 = (HDC)FUN_00436ed0(local_30);
      local_40 = WindowFromDC(pHVar4);
    }
    FUN_00521e1c(local_1c,local_20,0,local_d0,local_40,local_30,0);
    piVar13 = local_cc;
    local_60.top = 0;
    local_60.left = 0;
    local_60.right = (**(code **)(*local_cc + 0x2c))();
    local_60.bottom = (**(code **)(*piVar13 + 0x20))();
    local_4c = piVar13;
    if (((*PTR_DAT_00786cb0 != '\0') && (local_40 != (HWND)0x0)) &&
       (local_44 = GetWindowDC(local_40), local_4c != (int *)0x0)) {
      FUN_0043b8dc(local_4c);
      iVar3 = FUN_00436ed0();
      if (iVar3 != 0) {
        iVar3 = *in_FS_OFFSET;
        *in_FS_OFFSET = (int)(local_11c + -0x24);
        cVar2 = FUN_0051dd48(local_20);
        if (cVar2 != '\0') {
          DVar24 = 0xcc0020;
          iVar22 = 0;
          iVar20 = 0;
          FUN_0043b8dc(local_4c);
          pHVar4 = (HDC)FUN_00436ed0();
          iVar6 = *(int *)(local_1c + 0x14);
          iVar5 = (**(code **)(*local_4c + 0x2c))();
          BitBlt(local_44,0,0,iVar5,iVar6,pHVar4,iVar20,iVar22,DVar24);
          DVar24 = 0xcc0020;
          iVar23 = 0;
          iVar22 = 0;
          FUN_0043b8dc(local_4c);
          pHVar4 = (HDC)FUN_00436ed0();
          iVar6 = (**(code **)(*local_cc + 0x20))();
          iVar5 = FUN_0052131c(local_1c,local_d0);
          iVar5 = iVar5 * local_48;
          uVar7 = FUN_005212a4(local_1c);
          iVar20 = FUN_0043db50(uVar7,*(undefined4 *)(local_1c + 0x14));
          BitBlt(local_44,0,0,iVar5 + iVar20,iVar6,pHVar4,iVar22,iVar23,DVar24);
        }
        cVar2 = FUN_0051dd98(local_20);
        if (cVar2 != '\0') {
          DVar24 = 0xcc0020;
          iVar5 = (**(code **)(*local_4c + 0x20))();
          iVar5 = iVar5 - *(int *)(local_1c + 0x14);
          iVar23 = 0;
          FUN_0043b8dc(local_4c);
          pHVar4 = (HDC)FUN_00436ed0();
          iVar6 = *(int *)(local_1c + 0x14);
          iVar20 = (**(code **)(*local_4c + 0x2c))();
          iVar22 = (**(code **)(*local_4c + 0x20))();
          BitBlt(local_44,0,iVar22 - *(int *)(local_1c + 0x14),iVar20,iVar6,pHVar4,iVar23,iVar5,
                 DVar24);
        }
        DVar24 = 0xcc0020;
        iVar6 = *(int *)(local_1c + 0x14);
        iVar20 = iVar6 + local_10[0];
        iVar22 = (**(code **)(*local_4c + 0x2c))();
        iVar22 = iVar22 - iVar6;
        FUN_0043b8dc(local_4c);
        pHVar4 = (HDC)FUN_00436ed0();
        iVar23 = FUN_0055aa68(&local_14,0);
        iVar6 = *(int *)(local_1c + 0x14);
        iVar8 = iVar6 + local_10[0];
        iVar5 = iVar6;
        iVar9 = (**(code **)(*local_4c + 0x2c))();
        BitBlt(local_44,iVar9 - iVar6,iVar8,iVar5,iVar23,pHVar4,iVar22,iVar20,DVar24);
        *in_FS_OFFSET = iVar3;
        ReleaseDC(local_40,local_44);
        return;
      }
    }
    if (((local_40 == (HWND)0x0) && (*(HWND *)(*(int *)PTR_DAT_007870d0 + 0x30) != (HWND)0x0)) &&
       (BVar10 = PeekMessageA(&local_c0,*(HWND *)(*(int *)PTR_DAT_007870d0 + 0x30),0xbcb3,0xbcb4,0),
       BVar10 == 0)) {
      PostMessageA(*(HWND *)(*(int *)PTR_DAT_007870d0 + 0x30),0xbcb3,0,local_20);
    }
    cVar2 = FUN_0046d6cc(local_20);
    if (cVar2 == '\0') {
      cVar2 = FUN_0051fc20(local_1c,local_20);
      if (cVar2 == '\0') {
        *(undefined1 *)(local_1c + 4) = 2;
        if (local_4c != (int *)0x0) {
          iVar3 = FUN_0046c670(local_20);
          iVar6 = FUN_0046c608(*(undefined4 *)(local_20 + 100));
          if (iVar3 < iVar6 + -1) {
            iVar3 = FUN_0046c670(local_20);
            iVar3 = FUN_0046c618(*(undefined4 *)(local_20 + 100),iVar3 + 1);
            if (*(char *)(iVar3 + 0x48) != '\0') {
              DVar24 = 0xcc0020;
              iVar5 = local_10[2] + 3;
              iVar20 = local_14 + 3;
              FUN_0043b8dc(local_4c);
              pHVar4 = (HDC)FUN_00436ed0();
              iVar3 = (**(code **)(*local_4c + 0x20))();
              iVar22 = (iVar3 + -6) - local_10[2];
              iVar23 = FUN_0055aa54(&local_14,0);
              iVar3 = local_14;
              iVar6 = local_10[2];
              pHVar11 = (HDC)FUN_00436ed0(local_30);
              BitBlt(pHVar11,iVar3,iVar6,iVar23,iVar22,pHVar4,iVar20,iVar5,DVar24);
            }
          }
          else {
            iVar3 = (**(code **)(*local_4c + 0x20))();
            if (local_10[2] < iVar3 + -6) {
              DVar24 = 0xcc0020;
              iVar5 = local_10[2] + 3;
              iVar20 = local_14 + 3;
              FUN_0043b8dc(local_4c);
              pHVar4 = (HDC)FUN_00436ed0();
              iVar3 = (**(code **)(*local_4c + 0x20))();
              iVar22 = (iVar3 + -6) - local_10[2];
              iVar23 = FUN_0055aa54(&local_14,0);
              iVar3 = local_14;
              iVar6 = local_10[2];
              pHVar11 = (HDC)FUN_00436ed0(local_30);
              BitBlt(pHVar11,iVar3,iVar6,iVar23,iVar22,pHVar4,iVar20,iVar5,DVar24);
            }
          }
          if (*(char *)(local_20 + 0x48) != '\0') {
            DVar24 = 0xcc0020;
            iVar6 = local_10[0] + 3;
            iVar5 = local_14 + -1;
            FUN_0043b8dc(local_4c);
            pHVar4 = (HDC)FUN_00436ed0();
            iVar20 = (**(code **)(*local_4c + 0x20))();
            iVar20 = iVar20 + -6;
            iVar23 = 4;
            iVar22 = local_14 + -4;
            iVar3 = local_10[0];
            pHVar11 = (HDC)FUN_00436ed0(local_30);
            BitBlt(pHVar11,iVar22,iVar3,iVar23,iVar20,pHVar4,iVar5,iVar6,DVar24);
          }
          iVar3 = FUN_0055aa54(&local_14,1);
          iVar6 = FUN_0052131c(local_1c,local_d0);
          uVar7 = FUN_0043db50(iVar3 - iVar6 * local_48,0);
          uVar12 = FUN_0055aa68(&local_14,1);
          local_24 = (int *)FUN_00515d88(uVar7,uVar12);
          uVar7 = FUN_00566eac(*(undefined4 *)(local_1c + 0x38),s_MENUITEM_0051f078);
          cVar2 = FUN_005606e4(*(undefined4 *)(local_1c + 0x38),uVar7);
          if (cVar2 != '\0') {
            FUN_0055af0c(local_4c,3,3);
            FUN_0055aa68(&local_14,0);
            uVar12 = (**(code **)(*local_24 + 0x2c))();
            piStack_130 = (int *)0x51e41e;
            FUN_00407b64(0,0,uVar12);
            piStack_12c = (int *)0x51e433;
            iVar3 = FUN_0052131c(local_1c,local_d0);
            piStack_12c = (int *)0x51e447;
            FUN_00407b80(iVar3 * local_48 + local_14,local_10[0],&local_e8);
            piStack_12c = &local_e8;
            piStack_130 = (int *)0x51e456;
            FUN_0043b8dc(local_24);
            piStack_130 = (int *)0x51e45b;
            piStack_130 = (int *)FUN_00436ed0();
            iStack_134 = *(int *)(local_1c + 0x38);
            FUN_0050e894(uVar7,s_MENUITEM_0051f078,&local_a4);
          }
          if ((param_4 & 8) != 0) {
            piVar13 = (int *)FUN_0046ca64(local_20);
            cVar2 = (**(code **)(*piVar13 + 0x1c))();
            if ((cVar2 != '\0') &&
               ((iVar3 = FUN_0046c1e0(local_20), iVar3 == 0 || (*(int *)(local_20 + 0x40) < 0)))) {
              if (*(char *)(local_20 + 0x3d) == '\0') {
                iVar3 = FUN_0056725c(*(undefined4 *)(local_1c + 0x38),s_GLOBALINFO_0051f0a4,
                                     s_CHECK_0051f0b8);
              }
              else {
                iVar3 = FUN_0056725c(*(undefined4 *)(local_1c + 0x38),s_GLOBALINFO_0051f0a4,
                                     s_RADIOCHECKED_0051f08c);
              }
              if (iVar3 == -1) {
                iVar3 = FUN_0056725c(*(undefined4 *)(local_1c + 0x38),s_GLOBALINFO_0051f0a4,
                                     s_BOXCHECKED_0051f0c8);
              }
              if (-1 < iVar3) {
                local_80[1] = 0;
                local_74 = FUN_004b5f78(*(int *)(*(int *)(local_1c + 0x38) + 0x788c) + iVar3 * 0x38)
                ;
                if (local_15 == '\0') {
                  local_80[0] = 2;
                  local_80[2] = FUN_004b5f40(*(int *)(*(int *)(local_1c + 0x38) + 0x788c) +
                                             iVar3 * 0x38);
                  local_80[2] = local_80[2] + 2;
                }
                else {
                  local_80[2] = (**(code **)(*local_24 + 0x2c))();
                  local_80[2] = local_80[2] + -2;
                  local_80[0] = FUN_004b5f40(*(int *)(*(int *)(local_1c + 0x38) + 0x788c) +
                                             iVar3 * 0x38);
                  local_80[0] = local_80[2] - local_80[0];
                }
                iVar3 = FUN_0055aa68(&local_14,0);
                iVar6 = iVar3 - local_74 >> 1;
                if (iVar6 < 0) {
                  iVar6 = iVar6 + (uint)((iVar3 - local_74 & 1U) != 0);
                }
                FUN_00407c24(local_80,*(undefined4 *)(local_1c + 8),iVar6);
                FUN_0055af0c(local_24,0,0);
                if ((*(char *)(local_20 + 0x39) == '\0') || ((param_4 & 1) == 0)) {
                  uVar7 = 0;
                }
                else {
                  uVar7 = 1;
                }
                FUN_00525ecc(local_24,local_80,uVar7);
              }
            }
          }
          piVar13 = (int *)FUN_0046ca64(local_20);
          cVar2 = (**(code **)(*piVar13 + 0x1c))();
          if (cVar2 == '\0') {
            FUN_0051da94(local_20,0,&local_e8);
            iVar3 = (**(code **)(*local_24 + 0x20))();
            iVar6 = iVar3 - local_e4 >> 1;
            if (iVar6 < 0) {
              iVar6 = iVar6 + (uint)((iVar3 - local_e4 & 1U) != 0);
            }
            local_70.top = iVar6;
            if (local_15 == '\0') {
              local_70.left = FUN_0043da8c(3,iVar6);
            }
            else {
              FUN_0051da94(local_20,0,&local_e8);
              iVar6 = local_10[1] - iVar6;
              local_70.left = FUN_0052131c(local_1c,local_d0);
              local_70.left = (iVar6 - local_e8) - local_70.left;
            }
            piVar13 = (int *)FUN_0046ca64(local_20);
            local_70.bottom = (**(code **)(*piVar13 + 0x20))();
            local_70.bottom = local_70.bottom + local_70.top;
            piVar13 = (int *)FUN_0046ca64(local_20);
            local_70.right = (**(code **)(*piVar13 + 0x2c))();
            local_70.right = local_70.right + local_70.left;
            if (((param_4 & 8) != 0) &&
               (iVar3 = FUN_00566eac(*(undefined4 *)(local_1c + 0x38),s_SPEEDBUTTON_SMALL_0051f0dc),
               -1 < iVar3)) {
              local_a4 = local_24;
              InflateRect(&local_70,1,1);
              local_a0 = 0;
              local_9c = 0;
              local_84 = 1;
              FUN_00407b80(0,0,&local_e8);
              FUN_0050e9fc(iVar3,s_SPEEDBUTTON_SMALL_0051f0dc,&local_a4,0xffffffff,0xffffffff,
                           *(undefined4 *)(local_1c + 0x38),local_24,&local_e8);
              InflateRect(&local_70,-1,-1);
            }
            FUN_0046ca64(local_20);
            cVar2 = FUN_0043b9c8();
            if (cVar2 == '\a') {
              FUN_0046ca64(local_20);
              piVar13 = (int *)FUN_0046ca64(local_20);
              uVar7 = (**(code **)(*piVar13 + 0x20))();
              piVar13 = &local_e0;
              piVar14 = (int *)FUN_0046ca64(local_20);
              uVar12 = (**(code **)(*piVar14 + 0x2c))();
              FUN_00407b64(0,0,uVar12,piVar13,uVar7);
              piVar13 = &local_e0;
              piVar14 = (int *)FUN_0046ca64(local_20);
              iVar3 = (**(code **)(*piVar14 + 0x20))();
              iVar3 = iVar3 + local_70.top;
              puVar21 = local_11c;
              piVar14 = (int *)FUN_0046ca64(local_20);
              iVar6 = (**(code **)(*piVar14 + 0x2c))();
              FUN_00407b64(local_70.left,local_70.top,iVar6 + local_70.left,puVar21,iVar3);
              FUN_00513174(local_11c,piVar13,local_24);
            }
            else {
              FUN_0046ca64(local_20);
              uVar7 = FUN_0043b8dc(local_24);
              FUN_00436824(uVar7,local_70.left,local_70.top);
            }
          }
          else {
            iVar3 = FUN_0046c1e0(local_20);
            if ((iVar3 == 0) || (*(int *)(local_20 + 0x40) < 0)) {
              iVar3 = thunk_FUN_0046cbc8(local_20);
              if (iVar3 != 0) {
                iVar3 = thunk_FUN_0046cbc8(local_20);
                iVar3 = FUN_004058e0(s_acSysMenu_0051f0f8,*(undefined4 *)(iVar3 + 8));
                if (iVar3 == 1) {
                  FUN_00405374(&local_38,&DAT_0051f10c);
                  iVar3 = FUN_0043b8dc(local_24);
                  FUN_00435f88(*(undefined4 *)(iVar3 + 0xc),s_Webdings_0051f118);
                  iVar3 = FUN_0043b8dc(local_24);
                  FUN_0043602c(*(undefined4 *)(iVar3 + 0xc),DAT_0051f124);
                  iVar3 = FUN_0043b8dc(local_24);
                  FUN_00436000(*(undefined4 *)(iVar3 + 0xc),10);
                  iVar3 = *(int *)(local_20 + 0xc);
                  uVar18 = iVar3 == 0xf020;
                  if ((bool)uVar18) {
                    FUN_00405374(&local_38,&DAT_0051f130);
                  }
                  else {
                    uVar18 = iVar3 == 0xf030;
                    if ((bool)uVar18) {
                      FUN_00405374(&local_38,&DAT_0051f13c);
                    }
                    else {
                      uVar18 = iVar3 == 0xf060;
                      if ((bool)uVar18) {
                        FUN_00405374(&local_38,&DAT_0051f154);
                      }
                      else {
                        uVar18 = iVar3 == 0xf120;
                        if ((bool)uVar18) {
                          FUN_00405374(&local_38,&DAT_0051f148);
                        }
                      }
                    }
                  }
                  FUN_004056e8(local_38,&DAT_0051f10c);
                  if (!(bool)uVar18) {
                    uVar7 = FUN_0043b8dc(local_24);
                    iVar3 = FUN_00436d28(uVar7,local_38);
                    iVar6 = (**(code **)(*local_24 + 0x20))();
                    local_70.top = iVar6 - iVar3 >> 1;
                    if (local_70.top < 0) {
                      local_70.top = local_70.top + (uint)((iVar6 - iVar3 & 1U) != 0);
                    }
                    local_70.bottom = local_70.top + iVar3;
                    if (local_15 == '\0') {
                      local_70.left = 4;
                      local_70.right = iVar3 + 0xe;
                    }
                    else {
                      local_70.right = local_10[1] + -4;
                      local_70.left = local_70.right - iVar3;
                    }
                    if ((*(char *)(local_20 + 0x39) == '\0') ||
                       (((param_4 & 1) == 0 && ((param_4 & 0x40) == 0)))) {
                      uVar7 = 0;
                    }
                    else {
                      uVar7 = 1;
                    }
                    uVar12 = *(undefined4 *)(local_1c + 0x38);
                    uVar15 = FUN_0043b8dc(local_24);
                    uVar16 = FUN_0040579c(local_38);
                    FUN_00511c24(uVar15,uVar16,1,uVar12,uVar7);
                  }
                }
              }
            }
            else {
              iVar3 = (**(code **)(*local_24 + 0x20))();
              iVar6 = FUN_0046c1e0(local_20);
              uVar17 = iVar3 - *(int *)(iVar6 + 0x30);
              local_70.top = (int)uVar17 >> 1;
              if (local_70.top < 0) {
                local_70.top = local_70.top + (uint)((uVar17 & 1) != 0);
              }
              if (local_15 == '\0') {
                local_70.left = FUN_0043da8c(3,local_70.top);
              }
              else {
                FUN_0051da94(local_20,0,&local_e8);
                iVar3 = (**(code **)(*local_24 + 0x2c))();
                local_70.left = (iVar3 - local_70.top) - local_e8;
              }
              iVar3 = FUN_0046c1e0(local_20);
              local_70.bottom = *(int *)(iVar3 + 0x30) + local_70.top;
              iVar3 = FUN_0046c1e0(local_20);
              local_70.right = *(int *)(iVar3 + 0x34) + local_70.left;
              if (((param_4 & 8) != 0) &&
                 (iVar3 = FUN_00566eac(*(undefined4 *)(local_1c + 0x38),s_SPEEDBUTTON_SMALL_0051f0dc
                                      ), -1 < iVar3)) {
                FUN_0055af0c(local_24,0,0);
                InflateRect(&local_70,1,1);
                FUN_00407b80(0,0,&local_e8);
                FUN_0050e9fc(iVar3,s_SPEEDBUTTON_SMALL_0051f0dc,&local_a4,0xffffffff,0xffffffff,
                             *(undefined4 *)(local_1c + 0x38),local_24,&local_e8);
                InflateRect(&local_70,-1,-1);
              }
              uVar7 = FUN_0043b8dc(local_24);
              uVar12 = FUN_0046c1e0(local_20);
              FUN_00467e90(uVar12,uVar7,local_70.left);
            }
          }
          if (DAT_0077ae78 == 0) {
            if (*(int *)(*(int *)PTR_DAT_007876e4 + 0x88) != 0) {
              iVar3 = FUN_0043b8dc(local_24);
              (**(code **)(**(int **)(iVar3 + 0xc) + 8))
                        (*(int **)(iVar3 + 0xc),*(undefined4 *)(*(int *)PTR_DAT_007876e4 + 0x88));
            }
          }
          else {
            iVar3 = FUN_0043b8dc(local_24);
            (**(code **)(**(int **)(iVar3 + 0xc) + 8))(*(int **)(iVar3 + 0xc),DAT_0077ae78);
          }
          thunk_FUN_0046cbc8(local_20);
          iVar3 = FUN_0051cb04();
          if (iVar3 != 0) {
            uVar7 = FUN_00436088(*(undefined4 *)(iVar3 + 0x68));
            iVar3 = FUN_0043b8dc(local_24);
            FUN_00436090(*(undefined4 *)(iVar3 + 0xc),uVar7);
          }
          if ((param_4 & 0x20) != 0) {
            iVar3 = FUN_0043b8dc(local_24);
            FUN_0043602c(*(undefined4 *)(iVar3 + 0xc),DAT_0051f158);
          }
          iVar3 = FUN_0043b8dc(local_24);
          local_50 = *(undefined4 *)(iVar3 + 0xc);
          if (*(short *)(*(int *)(local_1c + 0x38) + 0xa2) != 0) {
            iVar3 = FUN_0043b8dc(local_24);
            local_34 = *(undefined4 *)(*(int *)(iVar3 + 0xc) + 0x18);
            (**(code **)(*(int *)(local_1c + 0x38) + 0xa0))
                      (*(undefined4 *)(*(int *)(local_1c + 0x38) + 0xa4),local_20,
                       CONCAT22(extraout_var,param_4));
            iVar3 = FUN_0043b8dc(local_24);
            h = (HGDIOBJ)FUN_00435d74(*(undefined4 *)(iVar3 + 0xc));
            FUN_0043b8dc(local_24);
            pHVar4 = (HDC)FUN_00436ed0();
            SelectObject(pHVar4,h);
            FUN_0043b8dc(local_24);
          }
          FUN_0051dbd8(&local_e0);
          local_60.left = local_e0;
          local_10[(uint)bVar19 * -2 + -0x13] = aiStack_dc[(uint)bVar19 * -2];
          local_10[(uint)bVar19 * -2 + (uint)bVar19 * -2 + -0x12] =
               aiStack_dc[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 1];
          (local_10 + (uint)bVar19 * -2 + (uint)bVar19 * -2 + -0x12)[(uint)bVar19 * -2 + 1] =
               (aiStack_dc + (uint)bVar19 * -2 + (uint)bVar19 * -2 + 1)[(uint)bVar19 * -2 + 1];
          local_60.top = local_60.top + 1;
          FUN_00405374(&local_28,*(undefined4 *)(local_20 + 0x30),piVar25);
          local_34 = FUN_004058e0(&DAT_0051f164,local_28);
          if (local_34 == 0) {
            if ((local_28 != (char *)0x0) && (*local_28 == '\b')) {
              FUN_0040583c(&local_28,1,1);
              FUN_004055a4(&local_28,s__0051f170);
            }
          }
          else {
            iVar3 = FUN_0040559c(local_28);
            iVar3 = iVar3 - local_34;
            FUN_004057fc(local_28,local_34 + 1,iVar3);
            FUN_0040583c(&local_28,local_34,iVar3 + 1);
          }
          FUN_004058e0(&DAT_0051f180,local_28);
          if (local_15 != '\0') {
            iVar3 = FUN_0052131c(local_1c,local_d0);
            local_60.right = local_60.right - iVar3;
          }
          InflateRect(&local_60,0,-*(int *)(local_1c + 8));
          if ((*(char *)(local_20 + 0x39) == '\0') ||
             (((param_4 & 1) == 0 && ((param_4 & 0x40) == 0)))) {
            uVar7 = 0;
          }
          else {
            uVar7 = 1;
          }
          uVar12 = *(undefined4 *)(local_1c + 0x38);
          uVar15 = FUN_0043b8dc(local_24);
          uVar16 = FUN_0040579c(local_28);
          FUN_00511c24(uVar15,uVar16,1,uVar12,uVar7);
          FUN_00469cb0(*(undefined2 *)(local_2c + 0x60),&local_28);
          if (local_28 != (char *)0x0) {
            FUN_0051dc70(local_28,&local_e0);
            local_60.left = local_e0;
            local_10[(uint)bVar19 * -2 + -0x13] = aiStack_dc[(uint)bVar19 * -2];
            local_10[(uint)bVar19 * -2 + (uint)bVar19 * -2 + -0x12] =
                 aiStack_dc[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 1];
            (local_10 + (uint)bVar19 * -2 + (uint)bVar19 * -2 + -0x12)[(uint)bVar19 * -2 + 1] =
                 (aiStack_dc + (uint)bVar19 * -2 + (uint)bVar19 * -2 + 1)[(uint)bVar19 * -2 + 1];
            local_60.right = local_60.right + -8;
            iVar3 = FUN_0052131c(local_1c,local_d0,piVar26);
            FUN_00407c24(&local_60,-iVar3,0);
            if ((*(char *)(local_20 + 0x39) == '\0') ||
               (((param_4 & 1) == 0 && ((param_4 & 0x40) == 0)))) {
              uVar7 = 0;
            }
            else {
              uVar7 = 1;
            }
            uVar12 = *(undefined4 *)(local_1c + 0x38);
            uVar15 = FUN_0043b8dc(local_24);
            uVar16 = FUN_0040579c(local_28);
            FUN_00511c24(uVar15,uVar16,1,uVar12,uVar7);
          }
          if (local_3c != 0) {
            local_60.right = local_60.right + -8;
            iVar3 = FUN_0052131c(local_1c,local_d0);
            FUN_00407c24(&local_60,-iVar3,0);
            if ((*(char *)(local_20 + 0x39) == '\0') ||
               (((param_4 & 1) == 0 && ((param_4 & 0x40) == 0)))) {
              uVar7 = 0;
            }
            else {
              uVar7 = 1;
            }
            uVar12 = *(undefined4 *)(local_1c + 0x38);
            uVar15 = FUN_0043b8dc(local_24);
            uVar16 = FUN_0040579c(local_3c);
            FUN_00511c24(uVar15,uVar16,1,uVar12,uVar7);
          }
          if (*(short *)(local_1c + 0x2a) != 0) {
            (**(code **)(*local_24 + 0x20))();
            uVar7 = (**(code **)(*local_24 + 0x2c))();
            FUN_00407b64(0,0,uVar7);
            uVar7 = FUN_0043b8dc(local_24);
            (**(code **)(local_1c + 0x28))(*(undefined4 *)(local_1c + 0x2c),local_20,uVar7);
          }
          if (*(char *)(local_20 + 0x39) == '\0') {
            local_60.left = local_14;
            local_10[(uint)bVar19 * -2 + -0x13] = local_10[(uint)bVar19 * -2];
            local_10[(uint)bVar19 * -2 + (uint)bVar19 * -2 + -0x12] =
                 local_10[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 1];
            (local_10 + (uint)bVar19 * -2 + (uint)bVar19 * -2 + -0x12)[(uint)bVar19 * -2 + 1] =
                 (local_10 + (uint)bVar19 * -2 + (uint)bVar19 * -2 + 1)[(uint)bVar19 * -2 + 1];
            iVar3 = FUN_0052131c(local_1c,local_d0);
            FUN_00407c24(&local_60,iVar3 * local_48 + *(int *)(local_1c + 0x14),
                         *(undefined4 *)(local_1c + 0x14));
            FUN_005128fc(local_24,0,0,0xff00ff,*(undefined4 *)PTR_DAT_007874e8);
          }
          DVar24 = 0xcc0020;
          iVar8 = 0;
          iVar23 = 0;
          FUN_0043b8dc(local_24);
          pHVar4 = (HDC)FUN_00436ed0();
          iVar6 = (**(code **)(*local_24 + 0x20))();
          iVar5 = (**(code **)(*local_24 + 0x2c))();
          iVar3 = local_10[0];
          iVar20 = FUN_0052131c(local_1c,local_d0);
          iVar22 = (int)((longlong)iVar20 * (longlong)(int)local_48) + local_14;
          pHVar11 = (HDC)FUN_00436ed0(local_30,(int)((ulonglong)
                                                     ((longlong)iVar20 * (longlong)(int)local_48) >>
                                                    0x20));
          BitBlt(pHVar11,iVar22,iVar3,iVar5,iVar6,pHVar4,iVar23,iVar8,DVar24);
          iVar3 = FUN_0046c618(*(undefined4 *)(local_20 + 100),0);
          if (((iVar3 == local_20) && (iVar3 = FUN_0052131c(local_1c,local_d0), 0 < iVar3)) &&
             ((*PTR_DAT_00786cb0 == '\0' || (5 < *(int *)PTR_DAT_00786a64)))) {
            DVar24 = 0xcc0020;
            iVar8 = 3;
            iVar23 = 3;
            FUN_0043b8dc(local_4c);
            pHVar4 = (HDC)FUN_00436ed0();
            iVar3 = (**(code **)(*local_4c + 0x20))();
            iVar6 = FUN_0052131c(local_1c,local_d0);
            iVar5 = (int)((longlong)iVar6 * (longlong)(int)local_48);
            iVar22 = 0;
            iVar20 = 0;
            pHVar11 = (HDC)FUN_00436ed0(local_30,(int)((ulonglong)
                                                       ((longlong)iVar6 * (longlong)(int)local_48)
                                                      >> 0x20));
            BitBlt(pHVar11,iVar20,iVar22,iVar5,iVar3,pHVar4,iVar23,iVar8,DVar24);
          }
          FUN_00414340(&local_24);
          *in_FS_OFFSET = iStack_134;
          piStack_12c = (int *)0x51f03d;
          if (*(short *)(local_20 + 0x92) != 0) {
            piStack_130 = &local_14;
            iStack_134 = CONCAT31((int3)((uint)piStack_130 >> 8),(param_4 & 1) != 0);
            (**(code **)(local_20 + 0x90))(*(undefined4 *)(local_20 + 0x94),local_20,local_30);
          }
          piStack_130 = (int *)0x51f035;
          FUN_00436da4(local_30);
          return;
        }
        FUN_00436da4(local_30);
        FUN_00404cfc();
        piVar13 = piStack_12c;
      }
      else {
        FUN_0055aa68(&local_60,0);
        puVar21 = local_d0;
        uVar7 = FUN_0055aa54(&local_60,0);
        FUN_00521e1c(local_1c,local_20,uVar7,puVar21);
        FUN_00520088(local_1c,local_30,&local_14);
        FUN_00436da4(local_30);
        FUN_00404cfc();
        piVar13 = piStack_12c;
      }
    }
    else {
      FUN_0051fd30(local_1c,local_30,&local_14);
      FUN_00436da4(local_30);
      FUN_00404cfc();
      piVar13 = piStack_12c;
    }
  }
  piStack_12c = piVar13;
  piVar13 = piStack_12c;
  *in_FS_OFFSET = iStack_134;
  piStack_12c = (int *)&LAB_0051f067;
  piStack_130 = (int *)0x51f057;
  FUN_00405300(&local_3c,2,piVar13);
  piStack_130 = (int *)0x51f05f;
  FUN_004052dc(&local_28);
  return;
}

