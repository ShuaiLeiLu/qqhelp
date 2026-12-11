// rea decompile_all
// name: FUN_00523da0
// address: 0x523da0
// body: available
// range: 0x523da0-0x525158 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00523da0(undefined4 param_1,int *param_2,undefined4 param_3,char param_4,int param_5,
                 int *param_6)

{
  int iVar1;
  uint uVar2;
  HDC pHVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  HDC pHVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  undefined1 *puVar14;
  int *piVar15;
  undefined4 uVar16;
  undefined *puVar17;
  DWORD DVar18;
  undefined1 local_60 [16];
  undefined1 local_50 [19];
  char local_3d;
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
  undefined4 local_8;
  
  if ((((param_5 != 0) || ((*(ushort *)((int)param_6 + 0x22) & 2) != 2)) &&
      (local_c = param_3, local_8 = param_1, iVar1 = FUN_0055aa54(param_2,0), 1 < iVar1)) &&
     ((iVar1 = FUN_0055aa68(param_2,0), 1 < iVar1 && (param_6[10] != 0)))) {
    iVar13 = (int)(short)param_6[0xb];
    local_2c = (int)*(short *)((int)param_6 + 0x2e);
    local_30 = (int)(short)param_6[0xc];
    local_34 = (int)*(short *)((int)param_6 + 0x32);
    iVar1 = FUN_0055aa54(param_2,0);
    if (iVar1 < local_30 + iVar13) {
      iVar1 = FUN_0055aa54(param_2,0);
      local_14 = (local_30 + iVar13) - iVar1;
      local_10 = (int)local_14 >> 1;
      if (local_10 < 0) {
        local_10 = local_10 + (uint)((local_14 & 1) != 0);
      }
      iVar13 = iVar13 - local_10;
      local_30 = local_30 - local_10;
      uVar2 = local_14 & 0x80000001;
      if ((int)uVar2 < 0) {
        uVar2 = (uVar2 - 1 | 0xfffffffe) + 1;
      }
      if (0 < (int)uVar2) {
        local_30 = local_30 + -1;
      }
      if (iVar13 < 0) {
        iVar13 = 0;
      }
      if (local_30 < 0) {
        local_30 = 0;
      }
    }
    iVar1 = FUN_0055aa68(param_2,0);
    if (iVar1 < local_2c + local_34) {
      iVar1 = FUN_0055aa68(param_2,0);
      local_14 = (local_2c + local_34) - iVar1;
      local_10 = (int)local_14 >> 1;
      if (local_10 < 0) {
        local_10 = local_10 + (uint)((local_14 & 1) != 0);
      }
      local_2c = local_2c - local_10;
      local_34 = local_34 - local_10;
      uVar2 = local_14 & 0x80000001;
      if ((int)uVar2 < 0) {
        uVar2 = (uVar2 - 1 | 0xfffffffe) + 1;
      }
      if (0 < (int)uVar2) {
        local_34 = local_34 + -1;
      }
      if (local_2c < 0) {
        local_2c = 0;
      }
      if (local_34 < 0) {
        local_34 = 0;
      }
    }
    if (param_5 < (short)param_6[7]) {
      local_3c = param_5;
    }
    else {
      local_3c = (short)param_6[7] + -1;
    }
    local_20 = FUN_004b5f40(param_6);
    local_24 = FUN_004b5f78(param_6);
    if (*(short *)((int)param_6 + 0x1e) == 0) {
      local_28 = 0;
    }
    else {
      local_28 = local_24;
    }
    if ((*(ushort *)((int)param_6 + 0x22) & 1) == 1) {
      local_3d = '\x01';
      iVar1 = 3;
      FUN_0043b8dc(local_8);
      pHVar3 = (HDC)FUN_00436ed0();
      SetStretchBltMode(pHVar3,iVar1);
    }
    else {
      local_3d = '\0';
    }
    local_18 = (local_20 - iVar13) - local_30;
    if ((-1 < local_18) && (local_1c = (local_24 - local_2c) - local_34, -1 < local_1c)) {
      local_20 = local_20 * local_3c;
      if (*param_6 == 0) {
        local_38 = *(int *)(param_6[10] + 0x7a80);
      }
      else {
        local_38 = *param_6;
      }
      if (*(short *)((int)param_6 + 0x1e) == 0) {
        iVar1 = param_2[1];
        FUN_00407b64(param_6[3] + local_20,param_6[4],param_6[3] + local_20 + iVar13 + -1,local_50,
                     param_6[4] + local_2c + -1);
        if ((param_4 == '\0') || (param_6[0xd] < 1)) {
          uVar4 = 0;
        }
        else {
          uVar4 = 1;
        }
        FUN_0051547c(local_8,local_38,*param_2,uVar4,local_c,0xff00ff,local_50,iVar1);
        local_14 = param_2[1] + local_2c;
        if (local_3d == '\0') {
          if (0 < local_1c) {
            for (; (int)local_14 < (param_2[3] - local_1c) - local_34;
                local_14 = local_14 + local_1c) {
              DVar18 = 0xcc0020;
              iVar6 = param_6[4] + local_2c;
              iVar7 = param_6[3] + local_20;
              FUN_0043b8dc(local_38);
              pHVar3 = (HDC)FUN_00436ed0();
              iVar1 = *param_2;
              uVar2 = local_14;
              iVar11 = iVar13;
              iVar5 = local_1c;
              FUN_0043b8dc(local_8);
              pHVar8 = (HDC)FUN_00436ed0();
              BitBlt(pHVar8,iVar1,uVar2,iVar11,iVar5,pHVar3,iVar7,iVar6,DVar18);
            }
          }
          if ((int)local_14 < param_2[3] - local_34) {
            DVar18 = 0xcc0020;
            iVar5 = param_6[4] + local_2c;
            iVar6 = param_6[3] + local_20;
            FUN_0043b8dc(local_38);
            pHVar3 = (HDC)FUN_00436ed0();
            iVar7 = (param_2[3] - local_34) - local_14;
            iVar1 = *param_2;
            uVar2 = local_14;
            iVar11 = iVar13;
            FUN_0043b8dc(local_8);
            pHVar8 = (HDC)FUN_00436ed0();
            BitBlt(pHVar8,iVar1,uVar2,iVar11,iVar7,pHVar3,iVar6,iVar5,DVar18);
          }
        }
        else {
          DVar18 = 0xcc0020;
          iVar7 = param_6[4] + local_2c;
          iVar9 = param_6[3] + local_20;
          iVar5 = iVar13;
          iVar6 = local_1c;
          FUN_0043b8dc(local_38);
          pHVar3 = (HDC)FUN_00436ed0();
          iVar12 = (param_2[3] - local_34) - local_14;
          iVar1 = *param_2;
          uVar2 = local_14;
          iVar11 = iVar13;
          FUN_0043b8dc(local_8);
          pHVar8 = (HDC)FUN_00436ed0();
          StretchBlt(pHVar8,iVar1,uVar2,iVar11,iVar12,pHVar3,iVar9,iVar7,iVar5,iVar6,DVar18);
        }
        local_10 = *param_2 + iVar13;
        if (local_3d == '\0') {
          if (0 < local_18) {
            for (; local_10 < (param_2[2] - local_18) - local_30; local_10 = local_10 + local_18) {
              DVar18 = 0xcc0020;
              iVar1 = param_6[4];
              iVar9 = param_6[3] + local_20 + iVar13;
              FUN_0043b8dc(local_38);
              pHVar3 = (HDC)FUN_00436ed0();
              iVar11 = param_2[1];
              iVar5 = local_10;
              iVar6 = local_18;
              iVar7 = local_2c;
              FUN_0043b8dc(local_8);
              pHVar8 = (HDC)FUN_00436ed0();
              BitBlt(pHVar8,iVar5,iVar11,iVar6,iVar7,pHVar3,iVar9,iVar1,DVar18);
            }
          }
          if (local_10 < param_2[2] - local_30) {
            DVar18 = 0xcc0020;
            iVar1 = param_6[4];
            iVar7 = param_6[3] + local_20 + iVar13;
            FUN_0043b8dc(local_38);
            pHVar3 = (HDC)FUN_00436ed0();
            iVar9 = (param_2[2] - local_30) - local_10;
            iVar11 = param_2[1];
            iVar5 = local_10;
            iVar6 = local_2c;
            FUN_0043b8dc(local_8);
            pHVar8 = (HDC)FUN_00436ed0();
            BitBlt(pHVar8,iVar5,iVar11,iVar9,iVar6,pHVar3,iVar7,iVar1,DVar18);
          }
        }
        else {
          DVar18 = 0xcc0020;
          iVar1 = param_6[4];
          iVar12 = param_6[3] + local_20 + iVar13;
          iVar7 = local_18;
          iVar9 = local_2c;
          FUN_0043b8dc(local_38);
          pHVar3 = (HDC)FUN_00436ed0();
          iVar10 = (param_2[2] - local_30) - local_10;
          iVar11 = param_2[1];
          iVar5 = local_10;
          iVar6 = local_2c;
          FUN_0043b8dc(local_8);
          pHVar8 = (HDC)FUN_00436ed0();
          StretchBlt(pHVar8,iVar5,iVar11,iVar10,iVar6,pHVar3,iVar12,iVar1,iVar7,iVar9,DVar18);
        }
        iVar1 = param_2[3] - local_34;
        FUN_00407b64(param_6[3] + local_20,param_6[6] - local_34,param_6[3] + local_20 + iVar13 + -1
                     ,local_50,param_6[6] + -1);
        if ((param_4 == '\0') || (param_6[0xd] < 1)) {
          uVar4 = 0;
        }
        else {
          uVar4 = 1;
        }
        FUN_0051547c(local_8,local_38,*param_2,uVar4,local_c,0xff00ff,local_50,iVar1);
        local_10 = *param_2 + iVar13;
        if (local_3d == '\0') {
          if (0 < local_18) {
            for (; local_10 < (param_2[2] - local_18) - local_30; local_10 = local_10 + local_18) {
              DVar18 = 0xcc0020;
              iVar6 = param_6[6] - local_34;
              iVar7 = param_6[3] + local_20 + iVar13;
              FUN_0043b8dc(local_38);
              pHVar3 = (HDC)FUN_00436ed0();
              iVar9 = param_2[3] - local_34;
              iVar1 = local_10;
              iVar11 = local_18;
              iVar5 = local_34;
              FUN_0043b8dc(local_8);
              pHVar8 = (HDC)FUN_00436ed0();
              BitBlt(pHVar8,iVar1,iVar9,iVar11,iVar5,pHVar3,iVar7,iVar6,DVar18);
            }
          }
          if (local_10 < param_2[2] - local_30) {
            DVar18 = 0xcc0020;
            iVar5 = param_6[6] - local_34;
            iVar6 = param_6[3] + local_20 + iVar13;
            FUN_0043b8dc(local_38);
            pHVar3 = (HDC)FUN_00436ed0();
            iVar7 = (param_2[2] - local_30) - local_10;
            iVar9 = param_2[3] - local_34;
            iVar1 = local_10;
            iVar11 = local_34;
            FUN_0043b8dc(local_8);
            pHVar8 = (HDC)FUN_00436ed0();
            BitBlt(pHVar8,iVar1,iVar9,iVar7,iVar11,pHVar3,iVar6,iVar5,DVar18);
          }
        }
        else {
          DVar18 = 0xcc0020;
          iVar7 = param_6[6] - local_34;
          iVar9 = param_6[3] + local_20 + iVar13;
          iVar5 = local_18;
          iVar6 = local_34;
          FUN_0043b8dc(local_38);
          pHVar3 = (HDC)FUN_00436ed0();
          iVar12 = (param_2[2] - local_30) - local_10;
          iVar10 = param_2[3] - local_34;
          iVar1 = local_10;
          iVar11 = local_34;
          FUN_0043b8dc(local_8);
          pHVar8 = (HDC)FUN_00436ed0();
          StretchBlt(pHVar8,iVar1,iVar10,iVar12,iVar11,pHVar3,iVar9,iVar7,iVar5,iVar6,DVar18);
        }
        iVar1 = param_2[3] - local_34;
        FUN_00407b64(param_6[3] + local_20 + local_18 + iVar13,param_6[6] - local_34,
                     param_6[3] + local_20 + local_18 + iVar13 + local_30 + -1,local_50,
                     param_6[6] + -1);
        if ((param_4 == '\0') || (param_6[0xd] < 1)) {
          uVar4 = 0;
        }
        else {
          uVar4 = 1;
        }
        FUN_0051547c(local_8,local_38,param_2[2] - local_30,uVar4,local_c,0xff00ff,local_50,iVar1);
        iVar1 = param_2[1];
        FUN_00407b64(param_6[3] + local_20 + local_18 + iVar13,param_6[4],
                     param_6[3] + local_20 + local_18 + iVar13 + local_30 + -1,local_50,
                     param_6[4] + local_2c + -1);
        if ((param_4 == '\0') || (param_6[0xd] < 1)) {
          uVar4 = 0;
        }
        else {
          uVar4 = 1;
        }
        FUN_0051547c(local_8,local_38,param_2[2] - local_30,uVar4,local_c,0xff00ff,local_50,iVar1);
        local_14 = param_2[1] + local_2c;
        if (local_3d == '\0') {
          if (0 < local_1c) {
            for (; (int)local_14 < (param_2[3] - local_1c) - local_34;
                local_14 = local_14 + local_1c) {
              DVar18 = 0xcc0020;
              iVar5 = param_6[4] + local_2c;
              iVar6 = param_6[3] + local_20 + iVar13 + local_18;
              FUN_0043b8dc(local_38);
              pHVar3 = (HDC)FUN_00436ed0();
              iVar7 = param_2[2] - local_30;
              uVar2 = local_14;
              iVar1 = local_30;
              iVar11 = local_1c;
              FUN_0043b8dc(local_8);
              pHVar8 = (HDC)FUN_00436ed0();
              BitBlt(pHVar8,iVar7,uVar2,iVar1,iVar11,pHVar3,iVar6,iVar5,DVar18);
            }
          }
          if ((int)local_14 < param_2[3] - local_34) {
            DVar18 = 0xcc0020;
            iVar11 = param_6[4] + local_2c;
            iVar5 = param_6[3] + local_20 + local_18 + iVar13;
            FUN_0043b8dc(local_38);
            pHVar3 = (HDC)FUN_00436ed0();
            iVar6 = (param_2[3] - local_34) - local_14;
            iVar7 = param_2[2] - local_30;
            uVar2 = local_14;
            iVar1 = local_30;
            FUN_0043b8dc(local_8);
            pHVar8 = (HDC)FUN_00436ed0();
            BitBlt(pHVar8,iVar7,uVar2,iVar1,iVar6,pHVar3,iVar5,iVar11,DVar18);
          }
        }
        else {
          DVar18 = 0xcc0020;
          iVar6 = param_6[4] + local_2c;
          iVar7 = param_6[3] + local_20 + iVar13 + local_18;
          iVar11 = local_30;
          iVar5 = local_1c;
          FUN_0043b8dc(local_38);
          pHVar3 = (HDC)FUN_00436ed0();
          iVar9 = (param_2[3] - local_34) - local_14;
          iVar12 = param_2[2] - local_30;
          uVar2 = local_14;
          iVar1 = local_30;
          FUN_0043b8dc(local_8);
          pHVar8 = (HDC)FUN_00436ed0();
          StretchBlt(pHVar8,iVar12,uVar2,iVar1,iVar9,pHVar3,iVar7,iVar6,iVar11,iVar5,DVar18);
        }
        if ((*(ushort *)((int)param_6 + 0x22) & 4) == 4) {
          if (local_3d == '\0') {
            local_14 = param_2[1] + local_2c;
            if (0 < local_1c) {
              for (; (int)local_14 < (param_2[3] - local_1c) - local_34;
                  local_14 = local_14 + local_1c) {
                local_10 = *param_2 + iVar13;
                if (0 < local_18) {
                  for (; local_10 < (param_2[2] - local_18) - local_30;
                      local_10 = local_10 + local_18) {
                    DVar18 = 0xcc0020;
                    iVar6 = param_6[4] + local_2c;
                    iVar7 = param_6[3] + local_20 + iVar13;
                    FUN_0043b8dc(local_38);
                    pHVar3 = (HDC)FUN_00436ed0();
                    iVar1 = local_10;
                    uVar2 = local_14;
                    iVar11 = local_18;
                    iVar5 = local_1c;
                    FUN_0043b8dc(local_8);
                    pHVar8 = (HDC)FUN_00436ed0();
                    BitBlt(pHVar8,iVar1,uVar2,iVar11,iVar5,pHVar3,iVar7,iVar6,DVar18);
                  }
                }
                if (local_10 < param_2[2] - local_30) {
                  DVar18 = 0xcc0020;
                  iVar11 = param_6[4] + local_2c;
                  iVar5 = param_6[3] + local_20 + iVar13;
                  FUN_0043b8dc(local_38);
                  pHVar3 = (HDC)FUN_00436ed0();
                  iVar6 = (param_2[3] - local_34) - local_14;
                  iVar7 = (param_2[2] - local_30) - local_10;
                  iVar1 = local_10;
                  uVar2 = local_14;
                  FUN_0043b8dc(local_8);
                  pHVar8 = (HDC)FUN_00436ed0();
                  BitBlt(pHVar8,iVar1,uVar2,iVar7,iVar6,pHVar3,iVar5,iVar11,DVar18);
                }
              }
            }
            local_10 = *param_2 + iVar13;
            if ((int)local_14 < param_2[3] - local_34) {
              if (0 < local_18) {
                for (; local_10 < (param_2[2] - local_18) - local_30; local_10 = local_10 + local_18
                    ) {
                  DVar18 = 0xcc0020;
                  iVar5 = param_6[4] + local_2c;
                  iVar6 = param_6[3] + local_20 + iVar13;
                  FUN_0043b8dc(local_38);
                  pHVar3 = (HDC)FUN_00436ed0();
                  iVar7 = (param_2[3] - local_34) - local_14;
                  iVar1 = local_10;
                  uVar2 = local_14;
                  iVar11 = local_18;
                  FUN_0043b8dc(local_8);
                  pHVar8 = (HDC)FUN_00436ed0();
                  BitBlt(pHVar8,iVar1,uVar2,iVar11,iVar7,pHVar3,iVar6,iVar5,DVar18);
                }
              }
              if (local_10 < param_2[2] - local_30) {
                DVar18 = 0xcc0020;
                iVar11 = param_6[4] + local_2c;
                iVar13 = iVar13 + param_6[3] + local_20;
                FUN_0043b8dc(local_38);
                pHVar3 = (HDC)FUN_00436ed0();
                iVar5 = (param_2[3] - local_34) - local_14;
                iVar6 = (param_2[2] - local_30) - local_10;
                iVar1 = local_10;
                uVar2 = local_14;
                FUN_0043b8dc(local_8);
                pHVar8 = (HDC)FUN_00436ed0();
                BitBlt(pHVar8,iVar1,uVar2,iVar6,iVar5,pHVar3,iVar13,iVar11,DVar18);
              }
            }
          }
          else {
            local_14 = param_2[1] + local_2c;
            local_10 = *param_2 + iVar13;
            DVar18 = 0xcc0020;
            iVar6 = param_6[4] + local_2c;
            iVar13 = iVar13 + param_6[3] + local_20;
            iVar11 = local_18;
            iVar5 = local_1c;
            FUN_0043b8dc(local_38);
            pHVar3 = (HDC)FUN_00436ed0();
            iVar7 = (param_2[3] - local_34) - local_14;
            iVar9 = (param_2[2] - local_30) - local_10;
            iVar1 = local_10;
            uVar2 = local_14;
            FUN_0043b8dc(local_8);
            pHVar8 = (HDC)FUN_00436ed0();
            StretchBlt(pHVar8,iVar1,uVar2,iVar9,iVar7,pHVar3,iVar13,iVar6,iVar11,iVar5,DVar18);
          }
        }
      }
      else {
        if ((param_4 == '\0') || (param_6[0xd] < 1)) {
          uVar4 = 0;
        }
        else {
          uVar4 = 1;
        }
        piVar15 = param_6;
        uVar16 = local_c;
        iVar1 = local_38;
        FUN_00407b64(param_6[3] + local_20,param_6[4],param_6[3] + local_20 + iVar13,local_50,
                     param_6[4] + local_2c);
        puVar14 = local_50;
        FUN_00407b64(*param_2,param_2[1],*param_2 + iVar13,local_60,param_2[1] + local_2c);
        FUN_00514cbc(local_60,puVar14,local_8,piVar15,uVar4,uVar16,iVar1);
        local_14 = param_2[1] + local_2c;
        if (local_3d == '\0') {
          for (; (int)local_14 < (param_2[3] - local_1c) - local_34; local_14 = local_14 + local_1c)
          {
            uVar4 = 0;
            piVar15 = param_6;
            puVar17 = PTR_DAT_00786d20;
            iVar1 = local_38;
            FUN_00407b64(param_6[3] + local_20,param_6[4] + local_2c,param_6[3] + local_20 + iVar13,
                         local_50,param_6[4] + local_1c + local_2c);
            puVar14 = local_50;
            FUN_00407b64(*param_2,local_14,*param_2 + iVar13,local_60,local_14 + local_1c);
            FUN_00514cbc(local_60,puVar14,local_8,piVar15,uVar4,puVar17,iVar1);
          }
          if ((int)local_14 < param_2[3] - local_34) {
            uVar4 = 0;
            piVar15 = param_6;
            puVar17 = PTR_DAT_00786d20;
            iVar1 = local_38;
            FUN_00407b64(param_6[3] + local_20,param_6[4] + local_2c,param_6[3] + local_20 + iVar13,
                         local_50,param_6[4] + local_2c + local_1c);
            puVar14 = local_50;
            FUN_00407b64(*param_2,local_14,*param_2 + iVar13,local_60,param_2[3] - local_34);
            FUN_00514cbc(local_60,puVar14,local_8,piVar15,uVar4,puVar17,iVar1);
          }
        }
        else {
          FUN_00526110(*param_2,local_14,iVar13,0,local_28,local_38,local_8,local_1c,iVar13,
                       param_6[4] + local_2c,param_6[3] + local_20,
                       (param_2[3] - local_34) - local_14);
        }
        local_10 = *param_2 + iVar13;
        if (local_3d == '\0') {
          for (; local_10 < (param_2[2] - local_18) - local_30; local_10 = local_10 + local_18) {
            uVar4 = 0;
            piVar15 = param_6;
            puVar17 = PTR_DAT_00786d20;
            iVar1 = local_38;
            FUN_00407b64(param_6[3] + local_20 + iVar13,param_6[4],
                         param_6[3] + local_20 + local_18 + iVar13,local_50,param_6[4] + local_2c);
            puVar14 = local_50;
            FUN_00407b64(local_10,param_2[1],local_10 + local_18,local_60,param_2[1] + local_2c);
            FUN_00514cbc(local_60,puVar14,local_8,piVar15,uVar4,puVar17,iVar1);
          }
          if (local_10 < param_2[2] - local_30) {
            uVar4 = 0;
            piVar15 = param_6;
            puVar17 = PTR_DAT_00786d20;
            iVar1 = local_38;
            FUN_00407b64(param_6[3] + local_20 + iVar13,param_6[4],
                         param_6[3] + local_20 + local_18 + iVar13,local_50,param_6[4] + local_2c);
            puVar14 = local_50;
            FUN_00407b64(local_10,param_2[1],param_2[2] - local_30,local_60,param_2[1] + local_2c);
            FUN_00514cbc(local_60,puVar14,local_8,piVar15,uVar4,puVar17,iVar1);
          }
        }
        else {
          FUN_00526110(local_10,param_2[1],(param_2[2] - local_30) - local_10,0,local_28,local_38,
                       local_8,local_2c,local_18,param_6[4],param_6[3] + local_20 + iVar13,local_2c)
          ;
        }
        if ((param_4 == '\0') || (param_6[0xd] < 1)) {
          uVar4 = 0;
        }
        else {
          uVar4 = 1;
        }
        piVar15 = param_6;
        uVar16 = local_c;
        iVar1 = local_38;
        FUN_00407b64(param_6[3] + local_20,(param_6[4] + local_24) - local_34,
                     param_6[3] + local_20 + iVar13,local_50,param_6[4] + local_24);
        puVar14 = local_50;
        FUN_00407b64(*param_2,param_2[3] - local_34,*param_2 + iVar13,local_60,param_2[3]);
        FUN_00514cbc(local_60,puVar14,local_8,piVar15,uVar4,uVar16,iVar1);
        local_10 = *param_2 + iVar13;
        if (local_3d == '\0') {
          for (; local_10 < (param_2[2] - local_18) - local_30; local_10 = local_10 + local_18) {
            uVar4 = 0;
            piVar15 = param_6;
            puVar17 = PTR_DAT_00786d20;
            iVar1 = local_38;
            FUN_00407b64(param_6[3] + local_20 + iVar13,(param_6[4] + local_24) - local_34,
                         param_6[3] + local_20 + local_18 + iVar13,local_50,param_6[4] + local_24);
            puVar14 = local_50;
            FUN_00407b64(local_10,param_2[3] - local_34,local_10 + local_18,local_60,param_2[3]);
            FUN_00514cbc(local_60,puVar14,local_8,piVar15,uVar4,puVar17,iVar1);
          }
          if (local_10 < param_2[2] - local_30) {
            uVar4 = 0;
            piVar15 = param_6;
            puVar17 = PTR_DAT_00786d20;
            iVar1 = local_38;
            FUN_00407b64(param_6[3] + local_20 + iVar13,(param_6[4] + local_24) - local_34,
                         param_6[3] + local_20 + local_18 + iVar13,local_50,param_6[4] + local_24);
            puVar14 = local_50;
            FUN_00407b64(local_10,param_2[3] - local_34,param_2[2] - local_30,local_60,param_2[3]);
            FUN_00514cbc(local_60,puVar14,local_8,piVar15,uVar4,puVar17,iVar1);
          }
        }
        else {
          FUN_00526110(local_10,param_2[3] - local_34,(param_2[2] - local_30) - local_10,0,local_28,
                       local_38,local_8,local_34,local_18,(param_6[4] + local_24) - local_34,
                       param_6[3] + local_20 + iVar13,local_34);
        }
        if ((param_4 == '\0') || (param_6[0xd] < 1)) {
          uVar4 = 0;
        }
        else {
          uVar4 = 1;
        }
        piVar15 = param_6;
        uVar16 = local_c;
        iVar1 = local_38;
        FUN_00407b64(param_6[3] + local_20 + local_18 + iVar13,(param_6[4] + local_24) - local_34,
                     param_6[3] + local_20 + local_18 + iVar13 + local_30,local_50,
                     param_6[4] + local_24);
        puVar14 = local_50;
        FUN_00407b64(param_2[2] - local_30,param_2[3] - local_34,param_2[2],local_60,param_2[3]);
        FUN_00514cbc(local_60,puVar14,local_8,piVar15,uVar4,uVar16,iVar1);
        if ((param_4 == '\0') || (param_6[0xd] < 1)) {
          uVar4 = 0;
        }
        else {
          uVar4 = 1;
        }
        piVar15 = param_6;
        uVar16 = local_c;
        iVar1 = local_38;
        FUN_00407b64(param_6[3] + local_20 + local_18 + iVar13,param_6[4],
                     param_6[3] + local_20 + local_18 + iVar13 + local_30,local_50,
                     param_6[4] + local_2c);
        puVar14 = local_50;
        FUN_00407b64(param_2[2] - local_30,param_2[1],param_2[2],local_60,param_2[1] + local_2c);
        FUN_00514cbc(local_60,puVar14,local_8,piVar15,uVar4,uVar16,iVar1);
        local_14 = param_2[1] + local_2c;
        if (local_3d == '\0') {
          for (; (int)local_14 < (param_2[3] - local_1c) - local_34; local_14 = local_14 + local_1c)
          {
            uVar4 = 0;
            piVar15 = param_6;
            puVar17 = PTR_DAT_00786d20;
            iVar1 = local_38;
            FUN_00407b64(param_6[3] + local_20 + local_18 + iVar13,param_6[4] + local_2c,
                         param_6[3] + local_20 + local_18 + iVar13 + local_30,local_50,
                         param_6[4] + local_1c + local_2c);
            puVar14 = local_50;
            FUN_00407b64(param_2[2] - local_30,local_14,param_2[2],local_60,local_14 + local_1c);
            FUN_00514cbc(local_60,puVar14,local_8,piVar15,uVar4,puVar17,iVar1);
          }
          if ((int)local_14 < param_2[3] - local_34) {
            uVar4 = 0;
            piVar15 = param_6;
            puVar17 = PTR_DAT_00786d20;
            iVar1 = local_38;
            FUN_00407b64(param_6[3] + local_20 + local_18 + iVar13,param_6[4] + local_2c,
                         param_6[3] + local_20 + local_18 + iVar13 + local_30,local_50,
                         param_6[4] + local_1c + local_2c);
            puVar14 = local_50;
            FUN_00407b64(param_2[2] - local_30,local_14,param_2[2],local_60,param_2[3] - local_34);
            FUN_00514cbc(local_60,puVar14,local_8,piVar15,uVar4,puVar17,iVar1);
          }
        }
        else {
          FUN_00526110(param_2[2] - local_30,local_14,local_30,0,local_28,local_38,local_8,local_1c,
                       local_30,param_6[4] + local_2c,param_6[3] + local_20 + iVar13 + local_18,
                       (param_2[3] - local_34) - local_14);
        }
        if ((*(ushort *)((int)param_6 + 0x22) & 4) == 4) {
          if (local_3d == '\0') {
            for (local_14 = param_2[1] + local_2c;
                (int)local_14 < (param_2[3] - local_1c) - local_34; local_14 = local_14 + local_1c)
            {
              for (local_10 = *param_2 + iVar13; local_10 < (param_2[2] - local_18) - local_30;
                  local_10 = local_10 + local_18) {
                uVar4 = 0;
                piVar15 = param_6;
                puVar17 = PTR_DAT_00786d20;
                iVar1 = local_38;
                FUN_00407b64(param_6[3] + local_20 + iVar13,param_6[4] + local_2c,
                             param_6[3] + local_20 + local_18 + iVar13,local_50,
                             param_6[4] + local_1c + local_2c);
                puVar14 = local_50;
                FUN_00407b64(local_10,local_14,local_10 + local_18,local_60,local_14 + local_1c);
                FUN_00514cbc(local_60,puVar14,local_8,piVar15,uVar4,puVar17,iVar1);
              }
              if (local_10 < param_2[2] - local_30) {
                uVar4 = 0;
                piVar15 = param_6;
                puVar17 = PTR_DAT_00786d20;
                iVar1 = local_38;
                FUN_00407b64(param_6[3] + local_20 + iVar13,param_6[4] + local_2c,
                             param_6[3] + local_20 + local_18 + iVar13,local_50,
                             param_6[4] + local_1c + local_2c);
                puVar14 = local_50;
                FUN_00407b64(local_10,local_14,param_2[2] - local_30,local_60,local_14 + local_1c);
                FUN_00514cbc(local_60,puVar14,local_8,piVar15,uVar4,puVar17,iVar1);
              }
            }
            local_10 = *param_2 + iVar13;
            if ((int)local_14 < param_2[3] - local_34) {
              for (; local_10 < (param_2[2] - local_18) - local_30; local_10 = local_10 + local_18)
              {
                uVar4 = 0;
                piVar15 = param_6;
                puVar17 = PTR_DAT_00786d20;
                iVar1 = local_38;
                FUN_00407b64(param_6[3] + local_20 + iVar13,param_6[4] + local_2c,
                             param_6[3] + local_20 + local_18 + iVar13,local_50,
                             param_6[4] + local_1c + local_2c);
                puVar14 = local_50;
                FUN_00407b64(local_10,local_14,local_10 + local_18,local_60,param_2[3] - local_34);
                FUN_00514cbc(local_60,puVar14,local_8,piVar15,uVar4,puVar17,iVar1);
              }
              if (local_10 < param_2[2] - local_30) {
                uVar4 = 0;
                puVar17 = PTR_DAT_00786d20;
                iVar1 = local_38;
                FUN_00407b64(param_6[3] + local_20 + iVar13,param_6[4] + local_2c,
                             param_6[3] + local_20 + local_18 + iVar13,local_50,
                             param_6[4] + local_1c + local_2c);
                puVar14 = local_50;
                FUN_00407b64(local_10,local_14,param_2[2] - local_30,local_60,param_2[3] - local_34)
                ;
                FUN_00514cbc(local_60,puVar14,local_8,param_6,uVar4,puVar17,iVar1);
              }
            }
          }
          else {
            local_14 = param_2[1] + local_2c;
            local_10 = *param_2 + iVar13;
            FUN_00526110(local_10,local_14,(param_2[2] - local_30) - local_10,1,local_28,local_38,
                         local_8,local_1c,local_18,param_6[4] + local_2c,
                         iVar13 + param_6[3] + local_20,(param_2[3] - local_34) - local_14);
          }
        }
      }
    }
  }
  return;
}

