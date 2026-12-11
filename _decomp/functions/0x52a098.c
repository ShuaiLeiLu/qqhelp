// rea decompile_all
// name: FUN_0052a098
// address: 0x52a098
// body: available
// range: 0x52a098-0x52b2ac inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x52a0e4 (push 0x52b2ad followed by fs-segment stack chaining); handler 0x52b2ad lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0052a098(undefined4 param_1,int *param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 *param_5,int param_6,int *param_7)

{
  uint uVar1;
  HDC pHVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  HDC pHVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int *piVar13;
  undefined4 *in_FS_OFFSET;
  undefined1 *puVar14;
  undefined4 uVar15;
  undefined4 uVar16;
  undefined *puVar17;
  int iVar18;
  DWORD DVar19;
  undefined4 uStack_cc;
  undefined1 *puStack_c8;
  undefined1 *puStack_c4;
  undefined1 local_b4 [16];
  undefined1 local_a4 [16];
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  int local_84 [4];
  int local_74;
  int local_6c;
  short local_68;
  short local_66;
  ushort local_62;
  int local_5c;
  short local_58;
  short local_56;
  short local_54;
  short local_52;
  char local_49;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  uint local_14;
  int local_10;
  undefined4 local_c;
  int local_8;
  
  local_94 = *param_5;
  local_90 = param_5[1];
  local_8c = param_5[2];
  local_88 = param_5[3];
  piVar13 = local_84;
  for (iVar11 = 0xe; iVar11 != 0; iVar11 = iVar11 + -1) {
    *piVar13 = *param_7;
    param_7 = param_7 + 1;
    piVar13 = piVar13 + 1;
  }
  puStack_c4 = (undefined1 *)0x52a0d9;
  local_c = param_3;
  local_8 = param_1;
  FUN_0040604c(local_84,PTR_DAT_004b5dc4);
  puStack_c8 = &LAB_0052b2ad;
  uStack_cc = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_cc;
  if ((((param_6 != 0) || (puStack_c4 = (undefined1 *)(local_84 + 0x20), (local_62 & 2) != 2)) &&
      (puStack_c4 = (undefined1 *)(local_84 + 0x20), iVar11 = FUN_0055aa54(param_2,0), 1 < iVar11))
     && ((iVar11 = FUN_0055aa68(param_2,0), 1 < iVar11 && (local_5c != 0)))) {
    iVar12 = (int)local_58;
    local_28 = (int)local_56;
    local_2c = (int)local_54;
    local_30 = (int)local_52;
    iVar11 = FUN_0055aa54(param_2,0);
    if (iVar11 < local_2c + iVar12) {
      iVar11 = FUN_0055aa54(param_2,0);
      local_14 = (local_2c + iVar12) - iVar11;
      local_10 = (int)local_14 >> 1;
      if (local_10 < 0) {
        local_10 = local_10 + (uint)((local_14 & 1) != 0);
      }
      iVar12 = iVar12 - local_10;
      local_2c = local_2c - local_10;
      uVar1 = local_14 & 0x80000001;
      if ((int)uVar1 < 0) {
        uVar1 = (uVar1 - 1 | 0xfffffffe) + 1;
      }
      if (0 < (int)uVar1) {
        local_2c = local_2c + -1;
      }
      if (iVar12 < 0) {
        iVar12 = 0;
      }
      if (local_2c < 0) {
        local_2c = 0;
      }
    }
    iVar11 = FUN_0055aa68(param_2,0);
    if (iVar11 < local_28 + local_30) {
      iVar11 = FUN_0055aa68(param_2,0);
      local_14 = (local_28 + local_30) - iVar11;
      local_10 = (int)local_14 >> 1;
      if (local_10 < 0) {
        local_10 = local_10 + (uint)((local_14 & 1) != 0);
      }
      local_28 = local_28 - local_10;
      local_30 = local_30 - local_10;
      uVar1 = local_14 & 0x80000001;
      if ((int)uVar1 < 0) {
        uVar1 = (uVar1 - 1 | 0xfffffffe) + 1;
      }
      if (0 < (int)uVar1) {
        local_30 = local_30 + -1;
      }
      if (local_28 < 0) {
        local_28 = 0;
      }
      if (local_30 < 0) {
        local_30 = 0;
      }
    }
    if (param_6 < local_68) {
      local_48 = param_6;
    }
    else {
      local_48 = local_68 + -1;
    }
    iVar11 = FUN_004b5f40(local_84);
    local_20 = FUN_004b5f78(local_84);
    if (local_66 == 0) {
      local_24 = 0;
    }
    else {
      local_24 = local_20;
    }
    if ((local_62 & 1) == 1) {
      local_49 = '\x01';
      iVar18 = 3;
      FUN_0043b8dc(local_8);
      pHVar2 = (HDC)FUN_00436ed0();
      SetStretchBltMode(pHVar2,iVar18);
    }
    else {
      local_49 = '\0';
    }
    local_18 = (iVar11 - iVar12) - local_2c;
    if ((-1 < local_18) && (local_1c = (local_20 - local_28) - local_30, -1 < local_1c)) {
      iVar11 = iVar11 * local_48;
      if (local_84[0] == 0) {
        local_44 = *(int *)(local_5c + 0x7a80);
      }
      else {
        local_44 = local_84[0];
      }
      local_38 = FUN_0043da8c(local_28,local_90);
      local_34 = FUN_0043da8c(iVar12,local_94);
      local_3c = FUN_0043da8c(local_2c,local_8c);
      local_40 = FUN_0043da8c(local_30,local_88);
      if (local_66 == 0) {
        iVar18 = param_2[1];
        FUN_00407b64(local_84[3] + iVar11,local_74,local_84[3] + iVar11 + iVar12 + -1,local_a4,
                     local_74 + local_28 + -1);
        FUN_0051547c(local_8,local_44,*param_2,1,local_c,0xff00ff,local_a4,iVar18);
        local_14 = param_2[1] + local_28;
        if (local_49 == '\0') {
          if (0 < local_1c) {
            for (; (int)local_14 < (param_2[3] - local_1c) - local_30;
                local_14 = local_14 + local_1c) {
              DVar19 = 0xcc0020;
              iVar4 = local_74 + local_28;
              iVar5 = local_84[3] + iVar11;
              FUN_0043b8dc(local_44);
              pHVar2 = (HDC)FUN_00436ed0();
              iVar18 = *param_2;
              uVar1 = local_14;
              iVar9 = iVar12;
              iVar3 = local_1c;
              FUN_0043b8dc(local_8);
              pHVar6 = (HDC)FUN_00436ed0();
              BitBlt(pHVar6,iVar18,uVar1,iVar9,iVar3,pHVar2,iVar5,iVar4,DVar19);
            }
          }
          if ((int)local_14 < param_2[3] - local_30) {
            DVar19 = 0xcc0020;
            iVar3 = local_74 + local_28;
            iVar4 = local_84[3] + iVar11;
            FUN_0043b8dc(local_44);
            pHVar2 = (HDC)FUN_00436ed0();
            iVar5 = (param_2[3] - local_30) - local_14;
            iVar18 = *param_2;
            uVar1 = local_14;
            iVar9 = iVar12;
            FUN_0043b8dc(local_8);
            pHVar6 = (HDC)FUN_00436ed0();
            BitBlt(pHVar6,iVar18,uVar1,iVar9,iVar5,pHVar2,iVar4,iVar3,DVar19);
          }
        }
        else {
          DVar19 = 0xcc0020;
          iVar5 = local_74 + local_28;
          iVar7 = local_84[3] + iVar11;
          iVar3 = iVar12;
          iVar4 = local_1c;
          FUN_0043b8dc(local_44);
          pHVar2 = (HDC)FUN_00436ed0();
          iVar10 = (param_2[3] - local_30) - local_14;
          iVar18 = *param_2;
          uVar1 = local_14;
          iVar9 = iVar12;
          FUN_0043b8dc(local_8);
          pHVar6 = (HDC)FUN_00436ed0();
          StretchBlt(pHVar6,iVar18,uVar1,iVar9,iVar10,pHVar2,iVar7,iVar5,iVar3,iVar4,DVar19);
        }
        local_10 = *param_2 + iVar12;
        if (local_49 == '\0') {
          if (0 < local_18) {
            for (; local_10 < (param_2[2] - local_18) - local_2c; local_10 = local_10 + local_18) {
              DVar19 = 0xcc0020;
              iVar7 = local_84[3] + iVar11 + iVar12;
              iVar5 = local_74;
              FUN_0043b8dc(local_44);
              pHVar2 = (HDC)FUN_00436ed0();
              iVar18 = param_2[1];
              iVar9 = local_10;
              iVar3 = local_18;
              iVar4 = local_28;
              FUN_0043b8dc(local_8);
              pHVar6 = (HDC)FUN_00436ed0();
              BitBlt(pHVar6,iVar9,iVar18,iVar3,iVar4,pHVar2,iVar7,iVar5,DVar19);
            }
          }
          if (local_10 < param_2[2] - local_2c) {
            DVar19 = 0xcc0020;
            iVar5 = local_84[3] + iVar11 + iVar12;
            iVar4 = local_74;
            FUN_0043b8dc(local_44);
            pHVar2 = (HDC)FUN_00436ed0();
            iVar7 = (param_2[2] - local_2c) - local_10;
            iVar18 = param_2[1];
            iVar9 = local_10;
            iVar3 = local_28;
            FUN_0043b8dc(local_8);
            pHVar6 = (HDC)FUN_00436ed0();
            BitBlt(pHVar6,iVar9,iVar18,iVar7,iVar3,pHVar2,iVar5,iVar4,DVar19);
          }
        }
        else {
          DVar19 = 0xcc0020;
          iVar10 = local_84[3] + iVar11 + iVar12;
          iVar4 = local_74;
          iVar5 = local_18;
          iVar7 = local_28;
          FUN_0043b8dc(local_44);
          pHVar2 = (HDC)FUN_00436ed0();
          iVar8 = (param_2[2] - local_2c) - local_10;
          iVar18 = param_2[1];
          iVar9 = local_10;
          iVar3 = local_28;
          FUN_0043b8dc(local_8);
          pHVar6 = (HDC)FUN_00436ed0();
          StretchBlt(pHVar6,iVar9,iVar18,iVar8,iVar3,pHVar2,iVar10,iVar4,iVar5,iVar7,DVar19);
        }
        iVar18 = param_2[3] - local_30;
        FUN_00407b64(local_84[3] + iVar11,local_6c - local_30,local_84[3] + iVar11 + iVar12 + -1,
                     local_a4,local_6c + -1);
        FUN_0051547c(local_8,local_44,*param_2,1,local_c,0xff00ff,local_a4,iVar18);
        local_10 = *param_2 + iVar12;
        if (local_49 == '\0') {
          if (0 < local_18) {
            for (; local_10 < (param_2[2] - local_18) - local_2c; local_10 = local_10 + local_18) {
              DVar19 = 0xcc0020;
              iVar4 = local_6c - local_30;
              iVar5 = local_84[3] + iVar11 + iVar12;
              FUN_0043b8dc(local_44);
              pHVar2 = (HDC)FUN_00436ed0();
              iVar7 = param_2[3] - local_30;
              iVar18 = local_10;
              iVar9 = local_18;
              iVar3 = local_30;
              FUN_0043b8dc(local_8);
              pHVar6 = (HDC)FUN_00436ed0();
              BitBlt(pHVar6,iVar18,iVar7,iVar9,iVar3,pHVar2,iVar5,iVar4,DVar19);
            }
          }
          if (local_10 < param_2[2] - local_2c) {
            DVar19 = 0xcc0020;
            iVar3 = local_6c - local_30;
            iVar4 = local_84[3] + iVar11 + iVar12;
            FUN_0043b8dc(local_44);
            pHVar2 = (HDC)FUN_00436ed0();
            iVar5 = (param_2[2] - local_2c) - local_10;
            iVar7 = param_2[3] - local_30;
            iVar18 = local_10;
            iVar9 = local_30;
            FUN_0043b8dc(local_8);
            pHVar6 = (HDC)FUN_00436ed0();
            BitBlt(pHVar6,iVar18,iVar7,iVar5,iVar9,pHVar2,iVar4,iVar3,DVar19);
          }
        }
        else {
          DVar19 = 0xcc0020;
          iVar5 = local_6c - local_30;
          iVar7 = local_84[3] + iVar11 + iVar12;
          iVar3 = local_18;
          iVar4 = local_30;
          FUN_0043b8dc(local_44);
          pHVar2 = (HDC)FUN_00436ed0();
          iVar10 = (param_2[2] - local_2c) - local_10;
          iVar8 = param_2[3] - local_30;
          iVar18 = local_10;
          iVar9 = local_30;
          FUN_0043b8dc(local_8);
          pHVar6 = (HDC)FUN_00436ed0();
          StretchBlt(pHVar6,iVar18,iVar8,iVar10,iVar9,pHVar2,iVar7,iVar5,iVar3,iVar4,DVar19);
        }
        iVar18 = param_2[3] - local_30;
        FUN_00407b64(local_84[3] + iVar11 + local_18 + iVar12,local_6c - local_30,
                     local_84[3] + iVar11 + local_18 + iVar12 + local_2c + -1,local_a4,local_6c + -1
                    );
        FUN_0051547c(local_8,local_44,param_2[2] - local_2c,1,local_c,0xff00ff,local_a4,iVar18);
        iVar18 = param_2[1];
        FUN_00407b64(local_84[3] + iVar11 + local_18 + iVar12,local_74,
                     local_84[3] + iVar11 + local_18 + iVar12 + local_2c + -1,local_a4,
                     local_74 + local_28 + -1);
        FUN_0051547c(local_8,local_44,param_2[2] - local_2c,1,local_c,0xff00ff,local_a4,iVar18);
        local_14 = param_2[1] + local_28;
        if (local_49 == '\0') {
          if (0 < local_1c) {
            for (; (int)local_14 < (param_2[3] - local_1c) - local_30;
                local_14 = local_14 + local_1c) {
              DVar19 = 0xcc0020;
              iVar3 = local_74 + local_28;
              iVar4 = local_84[3] + iVar11 + iVar12 + local_18;
              FUN_0043b8dc(local_44);
              pHVar2 = (HDC)FUN_00436ed0();
              iVar5 = param_2[2] - local_2c;
              uVar1 = local_14;
              iVar18 = local_2c;
              iVar9 = local_1c;
              FUN_0043b8dc(local_8);
              pHVar6 = (HDC)FUN_00436ed0();
              BitBlt(pHVar6,iVar5,uVar1,iVar18,iVar9,pHVar2,iVar4,iVar3,DVar19);
            }
          }
          if ((int)local_14 < param_2[3] - local_30) {
            DVar19 = 0xcc0020;
            iVar9 = local_74 + local_28;
            iVar3 = local_84[3] + iVar11 + local_18 + iVar12;
            FUN_0043b8dc(local_44);
            pHVar2 = (HDC)FUN_00436ed0();
            iVar4 = (param_2[3] - local_30) - local_14;
            iVar5 = param_2[2] - local_2c;
            uVar1 = local_14;
            iVar18 = local_2c;
            FUN_0043b8dc(local_8);
            pHVar6 = (HDC)FUN_00436ed0();
            BitBlt(pHVar6,iVar5,uVar1,iVar18,iVar4,pHVar2,iVar3,iVar9,DVar19);
          }
        }
        else {
          DVar19 = 0xcc0020;
          iVar4 = local_74 + local_28;
          iVar5 = local_84[3] + iVar11 + iVar12 + local_18;
          iVar9 = local_2c;
          iVar3 = local_1c;
          FUN_0043b8dc(local_44);
          pHVar2 = (HDC)FUN_00436ed0();
          iVar7 = (param_2[3] - local_30) - local_14;
          iVar10 = param_2[2] - local_2c;
          uVar1 = local_14;
          iVar18 = local_2c;
          FUN_0043b8dc(local_8);
          pHVar6 = (HDC)FUN_00436ed0();
          StretchBlt(pHVar6,iVar10,uVar1,iVar18,iVar7,pHVar2,iVar5,iVar4,iVar9,iVar3,DVar19);
        }
        if ((local_62 & 4) == 4) {
          if (local_49 == '\0') {
            local_14 = param_2[1] + local_28;
            if (0 < local_1c) {
              for (; (int)local_14 < (param_2[3] - local_1c) - local_30;
                  local_14 = local_14 + local_1c) {
                local_10 = *param_2 + iVar12;
                if (0 < local_18) {
                  for (; local_10 < (param_2[2] - local_18) - local_2c;
                      local_10 = local_10 + local_18) {
                    DVar19 = 0xcc0020;
                    iVar4 = local_74 + local_28;
                    iVar5 = local_84[3] + iVar11 + iVar12;
                    FUN_0043b8dc(local_44);
                    pHVar2 = (HDC)FUN_00436ed0();
                    iVar18 = local_10;
                    uVar1 = local_14;
                    iVar9 = local_18;
                    iVar3 = local_1c;
                    FUN_0043b8dc(local_8);
                    pHVar6 = (HDC)FUN_00436ed0();
                    BitBlt(pHVar6,iVar18,uVar1,iVar9,iVar3,pHVar2,iVar5,iVar4,DVar19);
                  }
                }
                if (local_10 < param_2[2] - local_2c) {
                  DVar19 = 0xcc0020;
                  iVar9 = local_74 + local_28;
                  iVar3 = local_84[3] + iVar11 + iVar12;
                  FUN_0043b8dc(local_44);
                  pHVar2 = (HDC)FUN_00436ed0();
                  iVar4 = (param_2[3] - local_30) - local_14;
                  iVar5 = (param_2[2] - local_2c) - local_10;
                  iVar18 = local_10;
                  uVar1 = local_14;
                  FUN_0043b8dc(local_8);
                  pHVar6 = (HDC)FUN_00436ed0();
                  BitBlt(pHVar6,iVar18,uVar1,iVar5,iVar4,pHVar2,iVar3,iVar9,DVar19);
                }
              }
            }
            local_10 = *param_2 + iVar12;
            if ((int)local_14 < param_2[3] - local_30) {
              if (0 < local_18) {
                for (; local_10 < (param_2[2] - local_18) - local_2c; local_10 = local_10 + local_18
                    ) {
                  DVar19 = 0xcc0020;
                  iVar3 = local_74 + local_28;
                  iVar4 = local_84[3] + iVar11 + iVar12;
                  FUN_0043b8dc(local_44);
                  pHVar2 = (HDC)FUN_00436ed0();
                  iVar5 = (param_2[3] - local_30) - local_14;
                  iVar18 = local_10;
                  uVar1 = local_14;
                  iVar9 = local_18;
                  FUN_0043b8dc(local_8);
                  pHVar6 = (HDC)FUN_00436ed0();
                  BitBlt(pHVar6,iVar18,uVar1,iVar9,iVar5,pHVar2,iVar4,iVar3,DVar19);
                }
              }
              if (local_10 < param_2[2] - local_2c) {
                DVar19 = 0xcc0020;
                iVar18 = local_74 + local_28;
                iVar12 = iVar12 + iVar11 + local_84[3];
                FUN_0043b8dc(local_44);
                pHVar2 = (HDC)FUN_00436ed0();
                iVar9 = (param_2[3] - local_30) - local_14;
                iVar3 = (param_2[2] - local_2c) - local_10;
                iVar11 = local_10;
                uVar1 = local_14;
                FUN_0043b8dc(local_8);
                pHVar6 = (HDC)FUN_00436ed0();
                BitBlt(pHVar6,iVar11,uVar1,iVar3,iVar9,pHVar2,iVar12,iVar18,DVar19);
              }
            }
          }
          else {
            local_14 = param_2[1] + local_28;
            local_10 = *param_2 + iVar12;
            DVar19 = 0xcc0020;
            iVar3 = local_74 + local_28;
            iVar12 = iVar12 + iVar11 + local_84[3];
            iVar18 = local_18;
            iVar9 = local_1c;
            FUN_0043b8dc(local_44);
            pHVar2 = (HDC)FUN_00436ed0();
            iVar4 = (param_2[3] - local_30) - local_14;
            iVar5 = (param_2[2] - local_2c) - local_10;
            iVar11 = local_10;
            uVar1 = local_14;
            FUN_0043b8dc(local_8);
            pHVar6 = (HDC)FUN_00436ed0();
            StretchBlt(pHVar6,iVar11,uVar1,iVar5,iVar4,pHVar2,iVar12,iVar3,iVar18,iVar9,DVar19);
          }
        }
      }
      else {
        piVar13 = local_84;
        uVar15 = param_4;
        uVar16 = local_c;
        iVar18 = local_44;
        FUN_00407b64(local_84[3] + iVar11,local_74,local_84[3] + iVar11 + iVar12,local_a4,
                     local_74 + local_28);
        puVar14 = local_a4;
        FUN_00407b64(*param_2,param_2[1],*param_2 + iVar12,local_b4,param_2[1] + local_28);
        FUN_00525a44(local_b4,puVar14,local_8,uVar15,piVar13,uVar16,iVar18);
        local_14 = param_2[1] + local_28;
        if (local_49 == '\0') {
          for (; (int)local_14 < (param_2[3] - local_1c) - local_30; local_14 = local_14 + local_1c)
          {
            piVar13 = local_84;
            uVar15 = param_4;
            puVar17 = PTR_DAT_00786d20;
            iVar18 = local_44;
            FUN_00407b64(local_84[3] + iVar11,local_74 + local_28,local_84[3] + iVar11 + local_34,
                         local_a4,local_74 + local_1c + local_28);
            puVar14 = local_a4;
            FUN_00407b64(*param_2,local_14,*param_2 + local_34,local_b4,local_14 + local_1c);
            FUN_00525a44(local_b4,puVar14,local_8,uVar15,piVar13,puVar17,iVar18);
          }
          if ((int)local_14 < param_2[3] - local_30) {
            piVar13 = local_84;
            uVar15 = param_4;
            puVar17 = PTR_DAT_00786d20;
            iVar18 = local_44;
            FUN_00407b64(local_84[3] + iVar11,local_74 + local_28,local_84[3] + iVar11 + local_34,
                         local_a4,local_74 + local_28 + local_1c);
            puVar14 = local_a4;
            FUN_00407b64(*param_2,local_14,*param_2 + local_34,local_b4,param_2[3] - local_30);
            FUN_00525a44(local_b4,puVar14,local_8,uVar15,piVar13,puVar17,iVar18);
          }
        }
        else {
          FUN_00526eb8(*param_2,local_14,local_34,0,param_4,local_24,local_44,local_8,local_1c,
                       local_34,local_74 + local_28,local_84[3] + iVar11,
                       (param_2[3] - local_30) - local_14);
        }
        local_10 = *param_2 + iVar12;
        if (local_49 == '\0') {
          for (; local_10 < (param_2[2] - local_18) - local_2c; local_10 = local_10 + local_18) {
            piVar13 = local_84;
            uVar15 = param_4;
            puVar17 = PTR_DAT_00786d20;
            iVar18 = local_44;
            FUN_00407b64(local_84[3] + iVar11 + iVar12,local_74,
                         local_84[3] + iVar11 + local_18 + iVar12,local_a4,local_74 + local_38);
            puVar14 = local_a4;
            FUN_00407b64(local_10,param_2[1],local_10 + local_18,local_b4,param_2[1] + local_38);
            FUN_00525a44(local_b4,puVar14,local_8,uVar15,piVar13,puVar17,iVar18);
          }
          if (local_10 < param_2[2] - local_2c) {
            piVar13 = local_84;
            uVar15 = param_4;
            puVar17 = PTR_DAT_00786d20;
            iVar18 = local_44;
            FUN_00407b64(local_84[3] + iVar11 + iVar12,local_74,
                         local_84[3] + iVar11 + local_18 + iVar12,local_a4,local_74 + local_38);
            puVar14 = local_a4;
            FUN_00407b64(local_10,param_2[1],param_2[2] - local_2c,local_b4,param_2[1] + local_38);
            FUN_00525a44(local_b4,puVar14,local_8,uVar15,piVar13,puVar17,iVar18);
          }
        }
        else {
          FUN_00526eb8(local_10,param_2[1],(param_2[2] - local_2c) - local_10,0,param_4,local_24,
                       local_44,local_8,local_38,local_18,local_74,local_84[3] + iVar11 + iVar12,
                       local_38);
        }
        piVar13 = local_84;
        uVar15 = param_4;
        uVar16 = local_c;
        iVar18 = local_44;
        FUN_00407b64(local_84[3] + iVar11,(local_74 + local_20) - local_30,
                     local_84[3] + iVar11 + iVar12,local_a4,local_74 + local_20);
        puVar14 = local_a4;
        FUN_00407b64(*param_2,param_2[3] - local_30,*param_2 + iVar12,local_b4,param_2[3]);
        FUN_00525a44(local_b4,puVar14,local_8,uVar15,piVar13,uVar16,iVar18);
        local_10 = *param_2 + iVar12;
        if (local_49 == '\0') {
          for (; local_10 < (param_2[2] - local_18) - local_2c; local_10 = local_10 + local_18) {
            piVar13 = local_84;
            uVar15 = param_4;
            puVar17 = PTR_DAT_00786d20;
            iVar18 = local_44;
            FUN_00407b64(local_84[3] + iVar11 + iVar12,(local_74 + local_20) - local_40,
                         local_84[3] + iVar11 + local_18 + iVar12,local_a4,local_74 + local_20);
            puVar14 = local_a4;
            FUN_00407b64(local_10,param_2[3] - local_40,local_10 + local_18,local_b4,param_2[3]);
            FUN_00525a44(local_b4,puVar14,local_8,uVar15,piVar13,puVar17,iVar18);
          }
          if (local_10 < param_2[2] - local_2c) {
            piVar13 = local_84;
            uVar15 = param_4;
            puVar17 = PTR_DAT_00786d20;
            iVar18 = local_44;
            FUN_00407b64(local_84[3] + iVar11 + iVar12,(local_74 + local_20) - local_40,
                         local_84[3] + iVar11 + local_18 + iVar12,local_a4,local_74 + local_20);
            puVar14 = local_a4;
            FUN_00407b64(local_10,param_2[3] - local_40,param_2[2] - local_2c,local_b4,param_2[3]);
            FUN_00525a44(local_b4,puVar14,local_8,uVar15,piVar13,puVar17,iVar18);
          }
        }
        else {
          FUN_00526eb8(local_10,param_2[3] - local_40,(param_2[2] - local_2c) - local_10,0,param_4,
                       local_24,local_44,local_8,local_40,local_18,(local_74 + local_20) - local_40,
                       local_84[3] + iVar11 + iVar12,local_40);
        }
        piVar13 = local_84;
        uVar15 = param_4;
        uVar16 = local_c;
        iVar18 = local_44;
        FUN_00407b64(local_84[3] + iVar11 + local_18 + iVar12,(local_74 + local_20) - local_30,
                     local_84[3] + iVar11 + local_18 + iVar12 + local_2c,local_a4,
                     local_74 + local_20);
        puVar14 = local_a4;
        FUN_00407b64(param_2[2] - local_2c,param_2[3] - local_30,param_2[2],local_b4,param_2[3]);
        FUN_00525a44(local_b4,puVar14,local_8,uVar15,piVar13,uVar16,iVar18);
        piVar13 = local_84;
        uVar15 = param_4;
        uVar16 = local_c;
        iVar18 = local_44;
        FUN_00407b64(local_84[3] + iVar11 + local_18 + iVar12,local_74,
                     local_84[3] + iVar11 + local_18 + iVar12 + local_2c,local_a4,
                     local_74 + local_28);
        puVar14 = local_a4;
        FUN_00407b64(param_2[2] - local_2c,param_2[1],param_2[2],local_b4,param_2[1] + local_28);
        FUN_00525a44(local_b4,puVar14,local_8,uVar15,piVar13,uVar16,iVar18);
        local_14 = param_2[1] + local_28;
        if (local_49 == '\0') {
          for (; (int)local_14 < (param_2[3] - local_1c) - local_30; local_14 = local_14 + local_1c)
          {
            piVar13 = local_84;
            uVar15 = param_4;
            puVar17 = PTR_DAT_00786d20;
            iVar18 = local_44;
            FUN_00407b64((local_84[3] + iVar11 + local_18 + iVar12 + local_2c) - local_3c,
                         local_74 + local_28,local_84[3] + iVar11 + local_18 + iVar12 + local_2c,
                         local_a4,local_74 + local_1c + local_28);
            puVar14 = local_a4;
            FUN_00407b64(param_2[2] - local_3c,local_14,param_2[2],local_b4,local_14 + local_1c);
            FUN_00525a44(local_b4,puVar14,local_8,uVar15,piVar13,puVar17,iVar18);
          }
          if ((int)local_14 < param_2[3] - local_30) {
            piVar13 = local_84;
            puVar17 = PTR_DAT_00786d20;
            iVar18 = local_44;
            FUN_00407b64((local_84[3] + iVar11 + local_18 + iVar12 + local_2c) - local_3c,
                         local_74 + local_28,local_84[3] + iVar11 + local_18 + iVar12 + local_2c,
                         local_a4,local_74 + local_1c + local_28);
            puVar14 = local_a4;
            FUN_00407b64(param_2[2] - local_3c,local_14,param_2[2],local_b4,param_2[3] - local_30);
            FUN_00525a44(local_b4,puVar14,local_8,param_4,piVar13,puVar17,iVar18);
          }
        }
        else {
          FUN_00526eb8(param_2[2] - local_3c,local_14,local_3c,0,param_4,local_24,local_44,local_8,
                       local_1c,local_3c,local_74 + local_28,
                       (iVar12 + iVar11 + local_84[3] + local_18 + local_2c) - local_3c,
                       (param_2[3] - local_30) - local_14);
        }
      }
    }
  }
  puVar14 = puStack_c4;
  *in_FS_OFFSET = uStack_cc;
  puStack_c4 = &LAB_0052b2b4;
  puStack_c8 = (undefined1 *)0x52b2ac;
  FUN_00405f08(local_84,PTR_DAT_004b5dc4,puVar14);
  return;
}

