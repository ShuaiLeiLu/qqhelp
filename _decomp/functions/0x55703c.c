// rea decompile_all
// name: FUN_0055703c
// address: 0x55703c
// body: available
// range: 0x55703c-0x5588d7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x557068 (push 0x5588d8 followed by fs-segment stack chaining); handler 0x5588d8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0055703c(int param_1,undefined4 param_2,int param_3,char *param_4,byte param_5,
                 ushort param_6)

{
  char cVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  HDC pHVar6;
  uint uVar7;
  HWND pHVar8;
  COLORREF CVar9;
  HDC pHVar10;
  int iVar11;
  undefined4 *in_FS_OFFSET;
  byte bVar12;
  int aiStackY_1891 [1495];
  LONG LVar13;
  LONG LVar14;
  int iVar15;
  undefined1 *puVar16;
  int *piVar17;
  undefined1 *puVar18;
  tagRECT *ptVar19;
  undefined4 *puVar20;
  int iVar21;
  int iVar22;
  int y1;
  int **ppiVar23;
  undefined4 uVar24;
  undefined4 uVar25;
  DWORD DVar26;
  RECT *pRVar27;
  undefined4 uStack_110;
  undefined1 *puStack_10c;
  undefined1 *puStack_108;
  undefined4 local_f8;
  undefined1 local_f4 [4];
  int local_f0;
  undefined1 local_e4 [8];
  int *local_dc;
  int local_d8;
  int local_d4;
  undefined4 local_d0;
  undefined1 local_bc;
  int local_b5;
  int local_b1 [7];
  int local_95;
  int local_91;
  int local_8d;
  int local_89;
  int local_85;
  int local_81;
  int local_7d;
  tagRECT local_75;
  int local_65;
  int local_61 [3];
  RECT local_55;
  undefined1 local_45;
  undefined1 local_44;
  char local_43;
  char local_42;
  undefined1 local_41;
  undefined4 local_40;
  uint local_3c;
  int local_35 [2];
  char local_2d;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int *local_10;
  int local_c;
  undefined4 local_8;
  
  bVar12 = 0;
  puStack_108 = (undefined1 *)((int)local_35 + 0x31);
  local_f8 = 0;
  local_c = 0;
  local_40 = 0;
  puStack_10c = &LAB_005588d8;
  uStack_110 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_110;
  puVar16 = (undefined1 *)((int)local_35 + 0x31);
  local_8 = param_3;
  if (((((*(byte *)(param_1 + 0x1c) & 0x10) == 0) &&
       (uVar2 = FUN_0043697c(*(undefined4 *)(param_1 + 0x210)), puVar16 = puStack_108,
       (char)uVar2 != '\0')) &&
      ((*(char *)(param_1 + 0x399) == '\0' || (*(short *)(param_1 + 0x3a2) == 0)))) &&
     (((*(short *)(param_1 + 0x3b2) == 0 ||
       (uVar2 = CONCAT22((short)((uint)uVar2 >> 0x10),param_6),
       (**(code **)(param_1 + 0x3b0))
                 (*(undefined4 *)(param_1 + 0x3b4),param_2,local_8,param_4,
                  CONCAT31((int3)((uint)uVar2 >> 8),param_5),uVar2), puVar16 = puStack_108,
       *param_4 != '\0')) && (puVar16 = puStack_108, param_5 < 2)))) {
    cVar1 = FUN_00496078(local_8,3);
    if ((cVar1 == '\0') ||
       ((*(char *)(param_1 + 0x238) != '\0' && (cVar1 = FUN_004045b4(param_1), cVar1 == '\0')))) {
      local_42 = '\0';
    }
    else {
      local_42 = '\x01';
    }
    local_18 = 0;
    local_24 = 0;
    local_dc = (int *)0x0;
    local_bc = 0;
    local_d0 = *(undefined4 *)(param_1 + 0x70);
    local_2d = *(char *)(param_1 + 0x215);
    local_10 = (int *)0x0;
    local_3c = 0x964;
    cVar1 = FUN_0045a80c(param_1);
    if (cVar1 != '\0') {
      local_3c = local_3c | 0x20000;
    }
    local_43 = '\0';
    uVar24 = 0;
    uVar2 = FUN_004963cc(local_8);
    uVar3 = FUN_00460b1c(param_1);
    iVar4 = FUN_0043e4c8(uVar3,uVar2,local_b1 + 3,uVar24);
    puVar16 = puStack_108;
    if (((iVar4 != 0) && (local_b1[3] != -0x7fffffdd)) &&
       (cVar1 = FUN_00407c0c(local_b1 + 3), puVar16 = puStack_108, cVar1 == '\0')) {
      local_20 = 0;
      iVar4 = FUN_00429bc8(*(undefined4 *)(param_1 + 0x23c));
      if (0 < iVar4) {
        uVar2 = FUN_00429bc8(*(undefined4 *)(param_1 + 0x23c));
        FUN_00406a34(&local_c,PTR_LAB_00557018,1,uVar2);
        uVar2 = FUN_00429bc8(*(undefined4 *)(param_1 + 0x23c));
        FUN_0043e3c8(*(undefined4 *)(param_1 + 0x37c),uVar2,local_c);
        iVar4 = FUN_00429bc8(*(undefined4 *)(param_1 + 0x23c));
        if (-1 < iVar4 + -1) {
          iVar11 = 0;
          do {
            if (*(int *)(local_c + iVar11 * 4) == 0) {
              local_20 = iVar11;
              break;
            }
            iVar11 = iVar11 + 1;
            iVar4 = iVar4 + -1;
          } while (iVar4 != 0);
        }
      }
      if (local_2d == '\x03') {
        uVar2 = FUN_00460b1c(param_1);
        local_2c = FUN_0043e5cc(uVar2,0);
        iVar4 = FUN_00558938(param_1,local_20);
        local_28 = iVar4 + local_b1[3];
      }
      else {
        local_2c = 0;
        local_28 = 0;
      }
      if (local_42 == '\0') {
        iVar4 = -1;
        cVar1 = FUN_00559494(param_1,local_8,local_b1 + 3);
        if (cVar1 != '\0') {
          local_43 = '\x01';
          local_42 = '\x01';
          iVar4 = *(int *)(param_1 + 0x3ec);
        }
      }
      else {
        iVar4 = *(int *)(param_1 + 0x3ec);
      }
      if ((local_2d == '\x03') && (*(char *)(param_1 + 0x27a) != '\0')) {
        local_65 = local_b1[3];
        local_61[(uint)bVar12 * -2] = local_b1[(uint)bVar12 * -2 + 4];
        local_61[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1] =
             local_b1[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 5];
        (local_61 + (uint)bVar12 * -2 + (uint)bVar12 * -2 + 1)[(uint)bVar12 * -2 + 1] =
             (local_b1 + (uint)bVar12 * -2 + (uint)bVar12 * -2 + 5)[(uint)bVar12 * -2 + 1];
        cVar1 = FUN_00407c0c(&local_65);
        puVar16 = puStack_108;
        if (cVar1 != '\0') goto LAB_005588a9;
        local_3c = local_3c | 0x8000;
        if (local_42 == '\0') {
          local_75.left = local_65;
          local_b1[(uint)bVar12 * -2 + 0x10] = local_61[(uint)bVar12 * -2];
          local_b1[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 0x11] =
               local_61[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1];
          (local_b1 + (uint)bVar12 * -2 + (uint)bVar12 * -2 + 0x11)[(uint)bVar12 * -2 + 1] =
               (local_61 + (uint)bVar12 * -2 + (uint)bVar12 * -2 + 1)[(uint)bVar12 * -2 + 1];
          local_14 = *(int *)(param_1 + 0x210);
          uVar2 = FUN_00436524(*(undefined4 *)(*(int *)(param_1 + 0x210) + 0x14));
          uVar3 = FUN_00436ed0(local_14);
          FUN_00510860(uVar3,&local_65,uVar2);
          iVar11 = 1;
          pHVar10 = (HDC)FUN_00436ed0(local_14);
          SetBkMode(pHVar10,iVar11);
        }
        else {
          uVar2 = FUN_0055aa68(&local_65,0);
          uVar3 = FUN_0055aa54(&local_65,0);
          local_10 = (int *)FUN_00515d88(uVar3,uVar2);
          if (*(char *)(param_1 + 0x277) == '\0') {
            uVar2 = (**(code **)(*local_10 + 0x20))();
            ptVar19 = &local_75;
            uVar3 = (**(code **)(*local_10 + 0x2c))();
            FUN_00407b64(0,0,uVar3,ptVar19,uVar2);
          }
          else {
            iVar11 = (**(code **)(*local_10 + 0x20))();
            iVar11 = iVar11 + -1;
            ptVar19 = &local_75;
            iVar5 = (**(code **)(*local_10 + 0x2c))();
            FUN_00407b64(0,0,iVar5 + -1,ptVar19,iVar11);
          }
          if (iVar4 < 0) {
            uVar2 = FUN_00436524(*(undefined4 *)(*(int *)(param_1 + 0x210) + 0x14));
            FUN_0043b8dc(local_10);
            uVar3 = FUN_00436ed0();
            FUN_00510860(uVar3,&local_75,uVar2);
          }
          else {
            uVar2 = 1;
            cVar1 = FUN_004045b4(param_1);
            if ((cVar1 == '\0') && ((param_6 & 0x10) == 0)) {
              uVar3 = 0;
            }
            else {
              uVar3 = 1;
            }
            ptVar19 = &local_75;
            FUN_00407b80(local_65,local_61[0],local_e4,ptVar19,uVar3,uVar2);
            puVar16 = local_e4;
            piVar17 = local_10;
            uVar24 = FUN_0056d940(*(undefined4 *)(param_1 + 0x38c));
            FUN_0050e9fc(iVar4,s_SELECTION_005588f0,&local_dc,0xffffffff,0xffffffff,uVar24,piVar17,
                         puVar16,ptVar19,uVar3,uVar2);
            iVar11 = FUN_0043b8dc(local_10);
            FUN_00436648(*(undefined4 *)(iVar11 + 0x14),1);
            if (local_43 != '\0') {
              local_55.left = local_65;
              local_61[(uint)bVar12 * -2 + 4] = local_61[(uint)bVar12 * -2];
              local_61[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 5] =
                   local_61[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1];
              (local_61 + (uint)bVar12 * -2 + (uint)bVar12 * -2 + 5)[(uint)bVar12 * -2 + 1] =
                   (local_61 + (uint)bVar12 * -2 + (uint)bVar12 * -2 + 1)[(uint)bVar12 * -2 + 1];
              if (*(char *)(param_1 + 0x214) != '\0') {
                FUN_00407c24(&local_55,2,2);
              }
              FUN_005128fc(local_10,0,0,0xff00ff,0x9999999a,0x3fe99999,&local_55,
                           *(undefined4 *)(*(int *)(param_1 + 0x38c) + 0x4c));
            }
          }
          uVar2 = FUN_0043b8dc(local_10);
          FUN_00436dcc(uVar2,*(undefined4 *)(*(int *)(param_1 + 0x210) + 0xc));
          local_14 = FUN_0043b8dc(local_10);
        }
        if (*(int *)(param_1 + 0x220) == 0) {
          if (*(char *)(param_1 + 0x274) == '\0') {
            local_24 = 0;
          }
          else {
            cVar1 = FUN_00495eec(local_8);
            local_45 = cVar1 != '\0';
            uVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x38c));
            local_24 = FUN_0050b948(uVar2,(byte)PTR_LAB_0077aef4);
            local_24 = local_24 + 2;
            if (local_42 == '\0') {
              local_55.left = (int)(0x13U - local_24) >> 1;
              if (local_55.left < 0) {
                local_55.left = local_55.left + (uint)((0x13U - local_24 & 1) != 0);
              }
              local_55.left = local_28 + local_65 + local_55.left;
            }
            else {
              local_55.left = (int)(0x13U - local_24) >> 1;
              if (local_55.left < 0) {
                local_55.left = local_55.left + (uint)((0x13U - local_24 & 1) != 0);
              }
              local_55.left = local_55.left + local_28;
            }
            local_55.right = local_55.left + local_24;
            local_55.top = local_61[0];
            local_55.bottom = local_61[2];
            local_d8 = local_55.left;
            local_d4 = local_61[0];
            if (local_10 == (int *)0x0) {
              local_10 = (int *)FUN_00515d88(local_24,local_61[2] - local_61[0]);
              uVar2 = (**(code **)(*local_10 + 0x20))();
              puVar16 = local_f4;
              uVar3 = (**(code **)(*local_10 + 0x2c))();
              FUN_00407b64(0,0,uVar3,puVar16,uVar2);
              puVar16 = local_f4;
              uVar2 = FUN_00436524(*(undefined4 *)(*(int *)(param_1 + 0x210) + 0x14));
              FUN_0043b8dc(local_10);
              uVar3 = FUN_00436ed0();
              FUN_00510860(uVar3,puVar16,uVar2);
              local_d0 = FUN_00436524(*(undefined4 *)(*(int *)(param_1 + 0x210) + 0x14));
              ppiVar23 = &local_dc;
              piVar17 = local_10;
              uVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x38c));
              uVar7 = (uint)(byte)PTR_LAB_0077aef4;
              uVar3 = (**(code **)(*local_10 + 0x20))();
              puVar16 = local_f4;
              uVar24 = (**(code **)(*local_10 + 0x2c))();
              FUN_00407b64(0,0,uVar24,puVar16,uVar3);
              FUN_0050bae0(local_f4,local_45,1,uVar7,uVar2,ppiVar23,piVar17);
              DVar26 = 0xcc0020;
              iVar21 = 0;
              iVar22 = 0;
              FUN_0043b8dc(local_10);
              pHVar10 = (HDC)FUN_00436ed0();
              iVar11 = (**(code **)(*local_10 + 0x20))();
              iVar5 = (**(code **)(*local_10 + 0x2c))();
              LVar13 = local_55.left;
              LVar14 = local_55.top;
              pHVar6 = (HDC)FUN_00436ed0(*(undefined4 *)(param_1 + 0x210));
              BitBlt(pHVar6,LVar13,LVar14,iVar5,iVar11,pHVar10,iVar22,iVar21,DVar26);
              FUN_00414340(&local_10);
            }
            else {
              if (local_42 == '\0') {
                uVar2 = FUN_00436524(*(undefined4 *)(*(int *)(param_1 + 0x210) + 0x14));
                FUN_0043b8dc(local_10);
                uVar3 = FUN_00436ed0();
                FUN_00510860(uVar3,&local_55,uVar2);
              }
              else {
                local_dc = local_10;
                local_bc = 1;
              }
              ppiVar23 = &local_dc;
              piVar17 = local_10;
              uVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x38c));
              FUN_0050bae0(&local_55,local_45,1,(byte)PTR_LAB_0077aef4,uVar2,ppiVar23,piVar17);
            }
          }
        }
        else {
          iVar11 = *(int *)(local_8 + 0x20);
          if ((-1 < iVar11) &&
             (iVar5 = FUN_00467978(*(undefined4 *)(param_1 + 0x220)), iVar11 < iVar5)) {
            local_d8 = local_28 + 2;
            local_24 = *(int *)(*(int *)(param_1 + 0x220) + 0x34) + 2;
            local_55.right = local_d8 + local_24;
            local_55.top = local_61[0];
            local_55.bottom = local_61[2];
            local_d4 = local_61[0];
            local_55.left = local_d8;
            if (local_10 == (int *)0x0) {
              if (-1 < *(int *)(local_8 + 0x20)) {
                local_10 = (int *)FUN_00515d88(local_24,local_61[2] - local_61[0]);
                uVar2 = (**(code **)(*local_10 + 0x20))();
                puVar16 = local_f4;
                uVar3 = (**(code **)(*local_10 + 0x2c))();
                FUN_00407b64(0,0,uVar3,puVar16,uVar2);
                puVar16 = local_f4;
                uVar2 = FUN_00436524(*(undefined4 *)(*(int *)(param_1 + 0x210) + 0x14));
                FUN_0043b8dc(local_10);
                uVar3 = FUN_00436ed0();
                FUN_00510860(uVar3,puVar16,uVar2);
                uVar25 = 0;
                uVar2 = *(undefined4 *)(local_8 + 0x20);
                uVar24 = 1;
                uVar3 = FUN_0043b8dc(local_10);
                FUN_00467e90(*(undefined4 *)(param_1 + 0x220),uVar3,0,uVar24,uVar2,uVar25);
                DVar26 = 0xcc0020;
                iVar21 = 0;
                iVar22 = 0;
                FUN_0043b8dc(local_10);
                pHVar10 = (HDC)FUN_00436ed0();
                iVar11 = (**(code **)(*local_10 + 0x20))();
                iVar5 = (**(code **)(*local_10 + 0x2c))();
                LVar13 = local_55.left;
                LVar14 = local_55.top;
                pHVar6 = (HDC)FUN_00436ed0(*(undefined4 *)(param_1 + 0x210));
                BitBlt(pHVar6,LVar13,LVar14,iVar5,iVar11,pHVar10,iVar22,iVar21,DVar26);
                FUN_00414340(&local_10);
              }
            }
            else {
              if (local_42 == '\0') {
                uVar2 = FUN_00436524(*(undefined4 *)(*(int *)(param_1 + 0x210) + 0x14));
                FUN_0043b8dc(local_10);
                uVar3 = FUN_00436ed0();
                FUN_00510860(uVar3,&local_55,uVar2);
              }
              if (-1 < *(int *)(local_8 + 0x20)) {
                uVar25 = 0;
                uVar2 = *(undefined4 *)(local_8 + 0x20);
                uVar24 = 1;
                uVar3 = FUN_0043b8dc(local_10);
                FUN_00467e90(*(undefined4 *)(param_1 + 0x220),uVar3,2,uVar24,uVar2,uVar25);
              }
            }
          }
        }
        if (*(int *)(param_1 + 0x21c) == 0) {
          if (local_42 == '\0') {
            iVar11 = local_28 + local_24 + local_65;
            FUN_00407b64(iVar11,0,iVar11,local_b1 + 0xb,0);
          }
          else {
            FUN_00407b64(local_28 + local_24,0,local_28 + local_24,local_b1 + 0xb,0);
          }
        }
        else {
          FUN_004963e8(local_8,1,local_b1 + 0xb);
          iVar11 = *(int *)(local_8 + 0x10);
          if ((-1 < iVar11) &&
             (iVar5 = FUN_00467978(*(undefined4 *)(param_1 + 0x21c)), iVar11 < iVar5)) {
            iVar11 = FUN_0055aa68(local_b1 + 0xb,0);
            uVar7 = iVar11 - *(int *)(*(int *)(param_1 + 0x21c) + 0x30);
            iVar11 = (int)uVar7 >> 1;
            if (iVar11 < 0) {
              iVar11 = iVar11 + (uint)((uVar7 & 1) != 0);
            }
            local_81 = local_81 + iVar11;
            iVar11 = FUN_0055aa54(local_b1 + 0xb,0);
            uVar7 = iVar11 - *(int *)(*(int *)(param_1 + 0x21c) + 0x34);
            iVar11 = (int)uVar7 >> 1;
            if (iVar11 < 0) {
              iVar11 = iVar11 + (uint)((uVar7 & 1) != 0);
            }
            local_85 = local_85 + iVar11;
            if (local_42 != '\0') {
              FUN_00407c24(local_b1 + 0xb,-local_65,-local_61[0]);
            }
            FUN_00467eb4(*(undefined4 *)(param_1 + 0x21c),local_14,local_85,1,0,2,
                         *(undefined4 *)(local_8 + 0x10),local_81);
          }
        }
        local_55.left = local_7d + 1;
        pHVar8 = GetCapture();
        if (pHVar8 == *(HWND *)(param_1 + 0x37c)) {
          local_55.right = local_28 + local_2c + -2;
        }
        else if (local_2c == -1) {
          local_55.right = local_61[1];
        }
        else {
          local_55.right = local_28 + local_2c;
        }
        local_55.top = local_75.top;
        local_55.bottom = local_75.bottom;
        cVar1 = FUN_00407c0c(&local_55);
        if (cVar1 == '\0') {
          local_55.left = local_55.left + 1;
          if ((iVar4 == -1) || (*(char *)(*(int *)(param_1 + 0x38c) + 0xc) != '\0')) {
            if (*(char *)(*(int *)(param_1 + 0x38c) + 0xc) == '\0') {
              CVar9 = FUN_004358a0(*(undefined4 *)(*(int *)(local_14 + 0xc) + 0x18));
              pHVar10 = (HDC)FUN_00436ed0(local_14);
              SetTextColor(pHVar10,CVar9);
              uVar7 = local_3c;
              uVar2 = FUN_00436ed0(local_14);
              FUN_00510dcc(uVar2,*(undefined4 *)(local_8 + 0x24),&local_55,uVar7);
            }
            else {
              uVar7 = local_3c;
              uVar2 = FUN_00436ed0(local_14);
              FUN_00510dcc(uVar2,*(undefined4 *)(local_8 + 0x24),&local_55,uVar7);
            }
          }
          else {
            pRVar27 = &local_55;
            uVar7 = local_3c;
            uVar2 = FUN_004045b4(param_1);
            uVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0x38c));
            uVar24 = FUN_0040579c(*(undefined4 *)(local_8 + 0x24));
            FUN_00511c24(local_14,uVar24,1,uVar3,uVar2,iVar4,uVar7,pRVar27);
          }
        }
        if ((*(char *)(param_1 + 0x277) != '\0') &&
           (iVar4 = FUN_00465474(*(undefined4 *)PTR_DAT_007875e4), iVar4 == 0)) {
          FUN_0043624c(*(undefined4 *)(local_14 + 0x10),0xff00000f);
          iVar4 = local_61[2] + -1;
          FUN_004369e4(local_14,0,iVar4);
          FUN_00436984(local_14,*(undefined4 *)(param_1 + 0x48),iVar4);
        }
        FUN_00495824(*(undefined4 *)(param_1 + 0x23c),0);
        local_24 = FUN_0049564c();
        uVar2 = FUN_00429bc8(*(undefined4 *)(param_1 + 0x23c));
        FUN_00406a34(&local_c,PTR_LAB_00557018,1,uVar2);
        uVar2 = FUN_00429bc8(*(undefined4 *)(param_1 + 0x23c));
        FUN_0043e3c8(*(undefined4 *)(param_1 + 0x37c),uVar2,local_c);
        iVar4 = FUN_00406858(local_c);
        if (-1 < iVar4 + -1) {
          iVar11 = 0;
          do {
            local_1c = *(int *)(local_c + iVar11 * 4);
            if (local_1c != 0) {
              FUN_00495824(*(undefined4 *)(param_1 + 0x23c),iVar11);
              iVar5 = FUN_0049564c();
              if (iVar5 != 0) {
                iVar5 = (**(code **)(**(int **)(local_8 + 8) + 0x14))();
                if (local_1c <= iVar5) {
                  local_41 = 1;
                  uVar2 = CONCAT22((short)((uint)(local_1c + -1) >> 0x10),param_6);
                  FUN_00558a40(param_1,param_1,local_8,local_10,&local_41,
                               CONCAT31((int3)((uint)uVar2 >> 8),param_5),uVar2,local_1c + -1);
                }
                if ((*(char *)(param_1 + 0x277) != '\0') &&
                   (iVar5 = FUN_00465474(*(undefined4 *)PTR_DAT_007875e4), iVar5 == 0)) {
                  FUN_004369e4(local_14,local_24,local_61[0]);
                  FUN_00436984(local_14,local_24,local_61[2]);
                }
                FUN_00495824(*(undefined4 *)(param_1 + 0x23c),local_1c);
                iVar5 = FUN_0049564c();
                local_24 = local_24 + iVar5;
              }
            }
            iVar11 = iVar11 + 1;
            iVar4 = iVar4 + -1;
          } while (iVar4 != 0);
        }
        if (local_10 != (int *)0x0) {
          DVar26 = 0xcc0020;
          iVar22 = 0;
          iVar5 = 0;
          FUN_0043b8dc(local_10);
          pHVar10 = (HDC)FUN_00436ed0();
          iVar4 = (**(code **)(*local_10 + 0x20))();
          iVar11 = (**(code **)(*local_10 + 0x2c))();
          BitBlt(*(HDC *)(*(int *)(param_1 + 0x210) + 4),local_65,local_61[0],iVar11,iVar4,pHVar10,
                 iVar5,iVar22,DVar26);
          FUN_00414340(&local_10);
        }
      }
      else {
        FUN_004963e8(local_8,2,&local_65);
        FUN_004963e8(local_8,0,&local_b5);
        local_14 = *(int *)(param_1 + 0x210);
        local_75.left = local_65;
        local_b1[(uint)bVar12 * -2 + 0x10] = local_61[(uint)bVar12 * -2];
        local_b1[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 0x11] =
             local_61[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1];
        (local_b1 + (uint)bVar12 * -2 + (uint)bVar12 * -2 + 0x11)[(uint)bVar12 * -2 + 1] =
             (local_61 + (uint)bVar12 * -2 + (uint)bVar12 * -2 + 1)[(uint)bVar12 * -2 + 1];
        FUN_00436904(*(undefined4 *)(param_1 + 0x210),local_b1 + 3);
        if (local_2d == '\0') {
          local_3c = local_3c & 0xfffffe9b | 0x48011;
          if (local_42 != '\0') {
            local_55.left = local_75.left;
            local_61[(uint)bVar12 * -2 + 4] = local_b1[(uint)bVar12 * -2 + 0x10];
            local_61[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 5] =
                 local_b1[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 0x11];
            (local_61 + (uint)bVar12 * -2 + (uint)bVar12 * -2 + 5)[(uint)bVar12 * -2 + 1] =
                 (local_b1 + (uint)bVar12 * -2 + (uint)bVar12 * -2 + 0x11)[(uint)bVar12 * -2 + 1];
            iVar11 = 1;
            pHVar10 = (HDC)FUN_00436ed0(*(undefined4 *)(param_1 + 0x210));
            SetBkMode(pHVar10,iVar11);
            uVar7 = local_3c | 0x400;
            uVar2 = FUN_00436ed0(*(undefined4 *)(param_1 + 0x210));
            FUN_00510dcc(uVar2,*(undefined4 *)(local_8 + 0x24),&local_55,uVar7);
            local_75.bottom = FUN_0043da8c(local_55.bottom + 2,local_75.bottom);
          }
        }
        else if (local_2d == '\x03') {
          local_3c = local_3c | 0x8000;
          local_18 = SaveDC(*(HDC *)(*(int *)(param_1 + 0x210) + 4));
          local_b5 = local_b1[3] + local_28;
          local_b1[1] = local_b5 + local_2c;
          IntersectClipRect(*(HDC *)(*(int *)(param_1 + 0x210) + 4),local_b5,local_b1[0],local_b1[1]
                            ,local_b1[2]);
        }
        if (local_42 == '\0') {
          iVar4 = -1;
        }
        else {
          local_55.left = local_75.left;
          local_61[(uint)bVar12 * -2 + 4] = local_b1[(uint)bVar12 * -2 + 0x10];
          local_61[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 5] =
               local_b1[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 0x11];
          (local_61 + (uint)bVar12 * -2 + (uint)bVar12 * -2 + 5)[(uint)bVar12 * -2 + 1] =
               (local_b1 + (uint)bVar12 * -2 + (uint)bVar12 * -2 + 0x11)[(uint)bVar12 * -2 + 1];
          if ((byte)(local_2d - 1U) < 3) {
            uVar2 = FUN_00436ed0(*(undefined4 *)(param_1 + 0x210));
            FUN_00510e4c(uVar2,*(undefined4 *)(local_8 + 0x24),local_35);
            local_55.right = FUN_0043da8c(local_55.left + local_35[0] + 5,local_75.right);
          }
          if (iVar4 < 0) {
            cVar1 = FUN_004045b4(param_1);
            if ((cVar1 == '\0') && ((param_6 & 0x10) == 0)) {
              uVar2 = 0;
            }
            else {
              uVar2 = 1;
            }
            uVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0x38c));
            uVar2 = FUN_00560698(uVar3,uVar2);
            puVar16 = local_f4;
            LVar13 = local_75.bottom;
            iVar11 = FUN_0055aa54(&local_55,0);
            uVar3 = FUN_0043da8c(local_75.right,iVar11 + local_75.left);
            FUN_00407b64(local_75.left,local_75.top,uVar3,puVar16,LVar13);
            puVar16 = local_f4;
            uVar3 = FUN_00436ed0(*(undefined4 *)(param_1 + 0x210));
            FUN_00510860(uVar3,puVar16,uVar2);
            iVar11 = 1;
            pHVar10 = (HDC)FUN_00436ed0(*(undefined4 *)(param_1 + 0x210));
            SetBkMode(pHVar10,iVar11);
          }
          else {
            if (*(int *)PTR_DAT_00786a64 < 6) {
              piVar17 = local_b1 + 7;
              LVar13 = local_75.bottom;
              iVar11 = FUN_0055aa54(&local_55,0);
              uVar2 = FUN_0043da8c(local_75.right,iVar11 + local_75.left);
              FUN_00407b64(local_75.left,local_75.top,uVar2,piVar17,LVar13);
            }
            else {
              local_95 = local_b1[3];
              local_b1[(uint)bVar12 * -2 + 8] = local_b1[(uint)bVar12 * -2 + 4];
              local_b1[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 9] =
                   local_b1[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 5];
              (local_b1 + (uint)bVar12 * -2 + (uint)bVar12 * -2 + 9)[(uint)bVar12 * -2 + 1] =
                   (local_b1 + (uint)bVar12 * -2 + (uint)bVar12 * -2 + 5)[(uint)bVar12 * -2 + 1];
              if (local_2d == '\x03') {
                local_95 = local_95 + local_28;
                local_8d = local_95 + local_2c;
              }
            }
            uVar2 = FUN_0055aa68(local_b1 + 7,0);
            uVar3 = FUN_0055aa54(local_b1 + 7,0);
            local_10 = (int *)FUN_00515d88(uVar3,uVar2);
            uVar24 = 1;
            uVar7 = FUN_004045b4(param_1);
            uVar7 = uVar7 & 0x7f;
            uVar2 = (**(code **)(*local_10 + 0x20))();
            puVar16 = local_f4;
            uVar3 = (**(code **)(*local_10 + 0x2c))();
            FUN_00407b64(0,0,uVar3,puVar16,uVar2);
            puVar16 = local_f4;
            FUN_00407b80(0,0,local_e4,puVar16,uVar7,uVar24);
            puVar18 = local_e4;
            piVar17 = local_10;
            uVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x38c));
            FUN_0050e9fc(iVar4,s_SELECTION_005588f0,&local_dc,0xffffffff,0xffffffff,uVar2,piVar17,
                         puVar18,puVar16,uVar7,uVar24);
            if (local_43 != '\0') {
              if (*(char *)(param_1 + 0x214) == '\0') {
                local_24 = 0;
              }
              else {
                local_24 = *(byte *)(param_1 + 0x1a5) + 1;
              }
              FUN_00407c24(local_b1 + 7,local_24,local_24);
              FUN_005128fc(local_10,0,0,0xff00ff,0,0x3fe00000,local_b1 + 7,
                           *(undefined4 *)(*(int *)(param_1 + 0x38c) + 0x4c));
              FUN_00407c24(local_b1 + 7,-local_24,-local_24);
            }
            DVar26 = 0xcc0020;
            y1 = 0;
            iVar15 = 0;
            FUN_0043b8dc(local_10);
            pHVar10 = (HDC)FUN_00436ed0();
            iVar22 = (**(code **)(*local_10 + 0x20))();
            iVar21 = (**(code **)(*local_10 + 0x2c))();
            iVar11 = local_95;
            iVar5 = local_91;
            pHVar6 = (HDC)FUN_00436ed0(*(undefined4 *)(param_1 + 0x210));
            BitBlt(pHVar6,iVar11,iVar5,iVar21,iVar22,pHVar10,iVar15,y1,DVar26);
            FUN_00414340(&local_10);
            iVar11 = 1;
            pHVar10 = (HDC)FUN_00436ed0(*(undefined4 *)(param_1 + 0x210));
            SetBkMode(pHVar10,iVar11);
          }
        }
        if (local_2d != '\0') {
          local_75.left = local_75.left + 1;
          InflateRect(&local_75,-1,0);
        }
        FUN_00405374(&local_40,*(undefined4 *)(local_8 + 0x24));
        if ((local_2d == '\0') && ((local_42 == '\0' || (local_43 != '\0')))) {
          uVar2 = FUN_0055aa68(&local_75,0);
          puVar20 = &local_f8;
          uVar7 = local_3c;
          uVar3 = FUN_0055aa54(&local_75,0);
          uVar24 = FUN_00436ed0(*(undefined4 *)(param_1 + 0x210));
          FUN_00556ec8(uVar24,local_40,uVar3,puVar20,uVar7,uVar2);
          FUN_00405374(&local_40,local_f8);
        }
        if ((iVar4 == -1) || (*(char *)(*(int *)(param_1 + 0x38c) + 0xc) != '\0')) {
          CVar9 = FUN_004358a0(*(undefined4 *)(*(int *)(*(int *)(param_1 + 0x210) + 0xc) + 0x18));
          pHVar10 = (HDC)FUN_00436ed0(*(undefined4 *)(param_1 + 0x210));
          SetTextColor(pHVar10,CVar9);
          uVar7 = local_3c;
          uVar2 = FUN_00436ed0(*(undefined4 *)(param_1 + 0x210));
          FUN_00510dcc(uVar2,local_40,&local_75,uVar7);
        }
        else {
          ptVar19 = &local_75;
          iVar11 = iVar4;
          uVar7 = local_3c;
          cVar1 = FUN_004045b4(param_1);
          if ((cVar1 == '\0') || (local_43 != '\0')) {
            uVar2 = 0;
          }
          else {
            uVar2 = 1;
          }
          uVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0x38c));
          uVar24 = FUN_0040579c(local_40);
          FUN_00511c24(*(undefined4 *)(param_1 + 0x210),uVar24,1,uVar3,uVar2,iVar11,uVar7,ptVar19);
          FUN_00435d60(*(undefined4 *)(*(int *)(param_1 + 0x210) + 0xc),
                       *(undefined4 *)(*(int *)(param_1 + 0x68) + 0x18));
        }
        if (((local_42 != '\0') && (cVar1 = FUN_004045b4(param_1), cVar1 != '\0')) && (iVar4 < 0)) {
          pRVar27 = &local_55;
          pHVar10 = (HDC)FUN_00436ed0(*(undefined4 *)(param_1 + 0x210));
          DrawFocusRect(pHVar10,pRVar27);
        }
        local_24 = 0;
        if (*(int *)(param_1 + 0x220) == 0) {
          if (*(char *)(param_1 + 0x274) == '\0') {
            local_8d = local_b1[3];
          }
          else {
            cVar1 = FUN_00495eec(local_8);
            local_45 = cVar1 != '\0';
            uVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x38c));
            iVar4 = FUN_0050b948(uVar2,(byte)PTR_LAB_0077aef4);
            local_24 = iVar4 + 2;
            if (local_2d == '\0') {
              if ((*(int *)(local_8 + 0x10) < 0) || (*(int *)(param_1 + 0x218) == 0)) {
                local_95 = local_b5;
                local_b1[(uint)bVar12 * -2 + 8] = local_b1[(uint)bVar12 * -2];
                local_b1[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 9] =
                     local_b1[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1];
                (local_b1 + (uint)bVar12 * -2 + (uint)bVar12 * -2 + 9)[(uint)bVar12 * -2 + 1] =
                     (local_b1 + (uint)bVar12 * -2 + (uint)bVar12 * -2 + 1)[(uint)bVar12 * -2 + 1];
                if (*(int *)PTR_DAT_00786a64 < 6) {
                  FUN_004963e8(local_8,2,local_f4);
                  local_91 = (local_f0 - local_24) + -6;
                  iVar4 = FUN_0055aa54(local_b1 + 7,0);
                  uVar7 = (iVar4 - local_24) - 2;
                  iVar4 = (int)uVar7 >> 1;
                  if (iVar4 < 0) {
                    iVar4 = iVar4 + (uint)((uVar7 & 1) != 0);
                  }
                  local_95 = (iVar4 + local_95) - local_24;
                }
                else {
                  local_91 = local_91 + 4;
                  iVar4 = FUN_0055aa54(local_b1 + 7,0);
                  uVar7 = (iVar4 - local_24) - 2;
                  iVar4 = (int)uVar7 >> 1;
                  if (iVar4 < 0) {
                    iVar4 = iVar4 + (uint)((uVar7 & 1) != 0);
                  }
                  local_95 = (iVar4 + local_95) - local_24;
                }
              }
              else {
                FUN_004963e8(local_8,1,local_b1 + 7);
                if (*(int *)PTR_DAT_00786a64 < 6) {
                  iVar4 = FUN_0055aa54(local_b1 + 7,0);
                  uVar7 = iVar4 - *(int *)(*(int *)(param_1 + 0x218) + 0x34);
                  iVar4 = (int)uVar7 >> 1;
                  if (iVar4 < 0) {
                    iVar4 = iVar4 + (uint)((uVar7 & 1) != 0);
                  }
                  local_95 = ((iVar4 + local_95) - local_24) + -2;
                  local_91 = local_89 - local_24;
                }
                else {
                  iVar4 = FUN_0055aa54(local_b1 + 7,0);
                  uVar7 = (iVar4 - *(int *)(*(int *)(param_1 + 0x218) + 0x34)) - local_24;
                  iVar4 = (int)uVar7 >> 1;
                  if (iVar4 < 0) {
                    iVar4 = iVar4 + (uint)((uVar7 & 1) != 0);
                  }
                  local_95 = local_95 + iVar4;
                  iVar4 = FUN_0055aa68(local_b1 + 7,0);
                  uVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x38c));
                  iVar11 = FUN_0050b9e0(uVar2,(byte)PTR_LAB_0077aef4);
                  uVar7 = (iVar4 - iVar11) - 2;
                  iVar4 = (int)uVar7 >> 1;
                  if (iVar4 < 0) {
                    iVar4 = iVar4 + (uint)((uVar7 & 1) != 0);
                  }
                  local_91 = local_91 + iVar4;
                }
              }
              local_89 = local_91 + local_24;
            }
            else {
              local_95 = local_b5;
              local_b1[(uint)bVar12 * -2 + 8] = local_b1[(uint)bVar12 * -2];
              local_b1[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 9] =
                   local_b1[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1];
              (local_b1 + (uint)bVar12 * -2 + (uint)bVar12 * -2 + 9)[(uint)bVar12 * -2 + 1] =
                   (local_b1 + (uint)bVar12 * -2 + (uint)bVar12 * -2 + 1)[(uint)bVar12 * -2 + 1];
              iVar4 = (int)(0x13U - local_24) >> 1;
              if (iVar4 < 0) {
                iVar4 = iVar4 + (uint)((0x13U - local_24 & 1) != 0);
              }
              local_95 = local_95 + iVar4;
            }
            local_8d = local_95 + local_24;
            local_10 = (int *)FUN_00515d88(local_24,local_89 - local_91);
            DVar26 = 0xcc0020;
            pHVar10 = *(HDC *)(*(int *)(param_1 + 0x210) + 4);
            iVar4 = local_95;
            iVar11 = local_91;
            iVar5 = (**(code **)(*local_10 + 0x20))();
            iVar22 = (**(code **)(*local_10 + 0x2c))();
            iVar15 = 0;
            iVar21 = 0;
            FUN_0043b8dc(local_10);
            pHVar6 = (HDC)FUN_00436ed0();
            BitBlt(pHVar6,iVar21,iVar15,iVar22,iVar5,pHVar10,iVar4,iVar11,DVar26);
            local_dc = local_10;
            local_bc = 1;
            local_d8 = 0;
            local_d4 = 0;
            ppiVar23 = &local_dc;
            piVar17 = local_10;
            uVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x38c));
            uVar7 = (uint)(byte)PTR_LAB_0077aef4;
            uVar3 = (**(code **)(*local_10 + 0x20))();
            puVar16 = local_f4;
            uVar24 = (**(code **)(*local_10 + 0x2c))();
            FUN_00407b64(0,0,uVar24,puVar16,uVar3);
            FUN_0050bae0(local_f4,local_45,1,uVar7,uVar2,ppiVar23,piVar17);
            DVar26 = 0xcc0020;
            iVar22 = 0;
            iVar5 = 0;
            FUN_0043b8dc(local_10);
            pHVar10 = (HDC)FUN_00436ed0();
            iVar4 = (**(code **)(*local_10 + 0x20))();
            iVar11 = (**(code **)(*local_10 + 0x2c))();
            BitBlt(*(HDC *)(*(int *)(param_1 + 0x210) + 4),local_95,local_91,iVar11,iVar4,pHVar10,
                   iVar5,iVar22,DVar26);
            FUN_00414340(&local_10);
          }
        }
        else {
          iVar4 = *(int *)(local_8 + 0x20);
          if (((-1 < iVar4) &&
              (iVar11 = FUN_00467978(*(undefined4 *)(param_1 + 0x220)), iVar4 < iVar11)) &&
             (local_2d == '\x02')) {
            local_24 = *(int *)(*(int *)(param_1 + 0x220) + 0x34) + 2;
            local_95 = local_b5;
            local_b1[(uint)bVar12 * -2 + 8] = local_b1[(uint)bVar12 * -2];
            local_b1[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 9] =
                 local_b1[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1];
            (local_b1 + (uint)bVar12 * -2 + (uint)bVar12 * -2 + 9)[(uint)bVar12 * -2 + 1] =
                 (local_b1 + (uint)bVar12 * -2 + (uint)bVar12 * -2 + 1)[(uint)bVar12 * -2 + 1];
            local_8d = local_95 + local_24;
            local_10 = (int *)FUN_00515d88(local_24,local_89 - local_91);
            DVar26 = 0xcc0020;
            pHVar10 = *(HDC *)(*(int *)(param_1 + 0x210) + 4);
            iVar4 = local_95;
            iVar11 = local_91;
            iVar5 = (**(code **)(*local_10 + 0x20))();
            iVar22 = (**(code **)(*local_10 + 0x2c))();
            iVar15 = 0;
            iVar21 = 0;
            FUN_0043b8dc(local_10);
            pHVar6 = (HDC)FUN_00436ed0();
            BitBlt(pHVar6,iVar21,iVar15,iVar22,iVar5,pHVar10,iVar4,iVar11,DVar26);
            uVar25 = 0;
            uVar2 = *(undefined4 *)(local_8 + 0x20);
            uVar24 = 1;
            uVar3 = FUN_0043b8dc(local_10);
            FUN_00467e90(*(undefined4 *)(param_1 + 0x220),uVar3,0,uVar24,uVar2,uVar25);
            DVar26 = 0xcc0020;
            iVar22 = 0;
            iVar5 = 0;
            FUN_0043b8dc(local_10);
            pHVar10 = (HDC)FUN_00436ed0();
            iVar4 = (**(code **)(*local_10 + 0x20))();
            iVar11 = (**(code **)(*local_10 + 0x2c))();
            BitBlt(*(HDC *)(*(int *)(param_1 + 0x210) + 4),local_95,local_91,iVar11,iVar4,pHVar10,
                   iVar5,iVar22,DVar26);
            FUN_00414340(&local_10);
          }
        }
        if (((-1 < *(int *)(local_8 + 0x10)) && (iVar4 = FUN_005588fc(param_1), iVar4 != 0)) &&
           (iVar11 = FUN_00467978(iVar4), *(int *)(local_8 + 0x10) < iVar11)) {
          uVar24 = 1;
          uVar2 = FUN_004963cc(local_8);
          uVar3 = FUN_00460b1c(param_1);
          iVar11 = FUN_0043e4c8(uVar3,uVar2,&local_75,uVar24);
          if ((iVar11 != 0) && (cVar1 = FUN_00407c0c(&local_75), cVar1 == '\0')) {
            if (*(int *)PTR_DAT_00786a64 < 6) {
              iVar11 = FUN_0055aa54(&local_75,0);
              uVar7 = iVar11 - *(int *)(iVar4 + 0x34);
              iVar11 = (int)uVar7 >> 1;
              if (iVar11 < 0) {
                iVar11 = iVar11 + (uint)((uVar7 & 1) != 0);
              }
              local_75.left = local_75.left + iVar11;
            }
            else if ((byte)(local_2d - 2U) < 2) {
              iVar11 = FUN_0055aa54(&local_75,0);
              uVar7 = iVar11 - *(int *)(iVar4 + 0x34);
              iVar11 = (int)uVar7 >> 1;
              if (iVar11 < 0) {
                iVar11 = iVar11 + (uint)((uVar7 & 1) != 0);
              }
              local_75.left = local_75.left + iVar11;
            }
            else {
              iVar11 = FUN_0055aa54(&local_75,0);
              uVar7 = (iVar11 - *(int *)(iVar4 + 0x34)) - local_24;
              iVar11 = (int)uVar7 >> 1;
              if (iVar11 < 0) {
                iVar11 = iVar11 + (uint)((uVar7 & 1) != 0);
              }
              local_75.left = iVar11 + local_75.left + local_24;
            }
            iVar11 = FUN_0055aa68(&local_75,0);
            uVar7 = iVar11 - *(int *)(iVar4 + 0x30);
            iVar11 = (int)uVar7 >> 1;
            if (iVar11 < 0) {
              iVar11 = iVar11 + (uint)((uVar7 & 1) != 0);
            }
            local_75.top = local_75.top + iVar11;
            if (local_42 == '\0') {
              uVar2 = FUN_00436524(*(undefined4 *)(*(int *)(param_1 + 0x210) + 0x14));
              FUN_00510860(*(undefined4 *)(*(int *)(param_1 + 0x210) + 4),&local_75,uVar2);
            }
            if ((local_42 == '\0') || (cVar1 = FUN_004045b4(param_1), cVar1 == '\0')) {
              local_44 = 2;
            }
            else {
              local_44 = 0;
            }
            FUN_00467eb4(iVar4,*(undefined4 *)(param_1 + 0x210),local_75.left,1,0,
                         CONCAT31((int3)((uint)*(undefined4 *)(local_8 + 0x10) >> 8),local_44),
                         *(undefined4 *)(local_8 + 0x10),local_75.top);
          }
        }
        if (local_2d == '\x03') {
          RestoreDC(*(HDC *)(*(int *)(param_1 + 0x210) + 4),local_18);
          local_65 = local_b5;
          local_61[(uint)bVar12 * -2] = local_b1[(uint)bVar12 * -2];
          local_61[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1] =
               local_b1[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1];
          (local_61 + (uint)bVar12 * -2 + (uint)bVar12 * -2 + 1)[(uint)bVar12 * -2 + 1] =
               (local_b1 + (uint)bVar12 * -2 + (uint)bVar12 * -2 + 1)[(uint)bVar12 * -2 + 1];
          if ((*(char *)(param_1 + 0x277) != '\0') &&
             (iVar4 = FUN_00465474(*(undefined4 *)PTR_DAT_007875e4), iVar4 == 0)) {
            FUN_0043624c(*(undefined4 *)(local_14 + 0x10),0xff00000f);
            FUN_004369e4(local_14,0,local_61[2] + -1);
            FUN_00436984(local_14,*(undefined4 *)(param_1 + 0x48),local_61[2] + -1);
            FUN_00495824(*(undefined4 *)(param_1 + 0x23c),0);
            local_24 = FUN_0049564c();
          }
          uVar2 = FUN_00429bc8(*(undefined4 *)(param_1 + 0x23c));
          FUN_00406a34(&local_c,PTR_LAB_00557018,1,uVar2);
          uVar2 = FUN_00429bc8(*(undefined4 *)(param_1 + 0x23c));
          FUN_0043e3c8(*(undefined4 *)(param_1 + 0x37c),uVar2,local_c);
          iVar4 = FUN_00406858(local_c);
          if (-1 < iVar4 + -1) {
            iVar11 = 0;
            do {
              local_1c = *(int *)(local_c + iVar11 * 4);
              if (local_1c != 0) {
                FUN_00495824(*(undefined4 *)(param_1 + 0x23c),iVar11);
                iVar5 = FUN_0049564c();
                if (iVar5 != 0) {
                  local_41 = 1;
                  uVar2 = CONCAT22((short)((uint)(local_1c + -1) >> 0x10),param_6);
                  FUN_00558a40(param_1,param_1,local_8,local_10,&local_41,
                               CONCAT31((int3)((uint)uVar2 >> 8),param_5),uVar2,local_1c + -1);
                  if ((*(char *)(param_1 + 0x277) != '\0') &&
                     (iVar5 = FUN_00465474(*(undefined4 *)PTR_DAT_007875e4), iVar5 == 0)) {
                    FUN_004369e4(local_14,local_24,local_61[0]);
                    FUN_00436984(local_14,local_24,local_61[2]);
                    FUN_00495824(*(undefined4 *)(param_1 + 0x23c),local_1c);
                    iVar5 = FUN_0049564c();
                    local_24 = local_24 + iVar5;
                  }
                }
              }
              iVar11 = iVar11 + 1;
              iVar4 = iVar4 + -1;
            } while (iVar4 != 0);
          }
        }
      }
      *param_4 = '\0';
      puVar16 = puStack_108;
    }
  }
LAB_005588a9:
  puStack_108 = puVar16;
  puVar16 = puStack_108;
  *in_FS_OFFSET = uStack_110;
  puStack_108 = &LAB_005588df;
  puStack_10c = (undefined1 *)0x5588c1;
  FUN_004052dc(&local_f8,uStack_110,puVar16);
  puStack_10c = (undefined1 *)0x5588c9;
  FUN_004052dc(&local_40);
  puStack_10c = (undefined1 *)0x5588d7;
  FUN_00406b60(&local_c,PTR_LAB_00557018);
  return;
}

