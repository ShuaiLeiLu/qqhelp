// rea decompile_all
// name: FUN_00528d84
// address: 0x528d84
// body: available
// range: 0x528d84-0x52a094 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00528d84(undefined4 param_1,int *param_2,undefined4 param_3,int param_4,int *param_5)

{
  int iVar1;
  uint uVar2;
  HDC pHVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  HDC pHVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  undefined1 *puVar13;
  int *piVar14;
  undefined4 uVar15;
  undefined *puVar16;
  DWORD DVar17;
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
  
  if ((((param_4 != 0) || ((*(ushort *)((int)param_5 + 0x22) & 2) != 2)) &&
      (local_c = param_3, local_8 = param_1, iVar1 = FUN_0055aa54(param_2,0), 1 < iVar1)) &&
     ((iVar1 = FUN_0055aa68(param_2,0), 1 < iVar1 && (param_5[10] != 0)))) {
    iVar12 = (int)(short)param_5[0xb];
    local_2c = (int)*(short *)((int)param_5 + 0x2e);
    local_30 = (int)(short)param_5[0xc];
    local_34 = (int)*(short *)((int)param_5 + 0x32);
    iVar1 = FUN_0055aa54(param_2,0);
    if (iVar1 < local_30 + iVar12) {
      iVar1 = FUN_0055aa54(param_2,0);
      local_14 = (local_30 + iVar12) - iVar1;
      local_10 = (int)local_14 >> 1;
      if (local_10 < 0) {
        local_10 = local_10 + (uint)((local_14 & 1) != 0);
      }
      iVar12 = iVar12 - local_10;
      local_30 = local_30 - local_10;
      uVar2 = local_14 & 0x80000001;
      if ((int)uVar2 < 0) {
        uVar2 = (uVar2 - 1 | 0xfffffffe) + 1;
      }
      if (0 < (int)uVar2) {
        local_30 = local_30 + -1;
      }
      if (iVar12 < 0) {
        iVar12 = 0;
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
    if (param_4 < (short)param_5[7]) {
      local_3c = param_4;
    }
    else {
      local_3c = (short)param_5[7] + -1;
    }
    local_20 = FUN_004b5f40(param_5);
    local_24 = FUN_004b5f78(param_5);
    if (*(short *)((int)param_5 + 0x1e) == 0) {
      local_28 = 0;
    }
    else {
      local_28 = local_24;
    }
    if ((*(ushort *)((int)param_5 + 0x22) & 1) == 1) {
      local_3d = '\x01';
      iVar1 = 3;
      FUN_0043b8dc(local_8);
      pHVar3 = (HDC)FUN_00436ed0();
      SetStretchBltMode(pHVar3,iVar1);
    }
    else {
      local_3d = '\0';
    }
    local_18 = (local_20 - iVar12) - local_30;
    if ((-1 < local_18) && (local_1c = (local_24 - local_2c) - local_34, -1 < local_1c)) {
      local_20 = local_20 * local_3c;
      if (*param_5 == 0) {
        local_38 = *(int *)(param_5[10] + 0x7a80);
      }
      else {
        local_38 = *param_5;
      }
      if (*(short *)((int)param_5 + 0x1e) == 0) {
        iVar1 = param_2[1];
        FUN_00407b64(param_5[3] + local_20,param_5[4],param_5[3] + local_20 + iVar12 + -1,local_50,
                     param_5[4] + local_2c + -1);
        FUN_0051547c(local_8,local_38,*param_2,1,local_c,0xff00ff,local_50,iVar1);
        local_14 = param_2[1] + local_2c;
        if (local_3d == '\0') {
          if (0 < local_1c) {
            for (; (int)local_14 < (param_2[3] - local_1c) - local_34;
                local_14 = local_14 + local_1c) {
              DVar17 = 0xcc0020;
              iVar5 = param_5[4] + local_2c;
              iVar6 = param_5[3] + local_20;
              FUN_0043b8dc(local_38);
              pHVar3 = (HDC)FUN_00436ed0();
              iVar1 = *param_2;
              uVar2 = local_14;
              iVar10 = iVar12;
              iVar4 = local_1c;
              FUN_0043b8dc(local_8);
              pHVar7 = (HDC)FUN_00436ed0();
              BitBlt(pHVar7,iVar1,uVar2,iVar10,iVar4,pHVar3,iVar6,iVar5,DVar17);
            }
          }
          if ((int)local_14 < param_2[3] - local_34) {
            DVar17 = 0xcc0020;
            iVar4 = param_5[4] + local_2c;
            iVar5 = param_5[3] + local_20;
            FUN_0043b8dc(local_38);
            pHVar3 = (HDC)FUN_00436ed0();
            iVar6 = (param_2[3] - local_34) - local_14;
            iVar1 = *param_2;
            uVar2 = local_14;
            iVar10 = iVar12;
            FUN_0043b8dc(local_8);
            pHVar7 = (HDC)FUN_00436ed0();
            BitBlt(pHVar7,iVar1,uVar2,iVar10,iVar6,pHVar3,iVar5,iVar4,DVar17);
          }
        }
        else {
          DVar17 = 0xcc0020;
          iVar6 = param_5[4] + local_2c;
          iVar8 = param_5[3] + local_20;
          iVar4 = iVar12;
          iVar5 = local_1c;
          FUN_0043b8dc(local_38);
          pHVar3 = (HDC)FUN_00436ed0();
          iVar11 = (param_2[3] - local_34) - local_14;
          iVar1 = *param_2;
          uVar2 = local_14;
          iVar10 = iVar12;
          FUN_0043b8dc(local_8);
          pHVar7 = (HDC)FUN_00436ed0();
          StretchBlt(pHVar7,iVar1,uVar2,iVar10,iVar11,pHVar3,iVar8,iVar6,iVar4,iVar5,DVar17);
        }
        local_10 = *param_2 + iVar12;
        if (local_3d == '\0') {
          if (0 < local_18) {
            for (; local_10 < (param_2[2] - local_18) - local_30; local_10 = local_10 + local_18) {
              DVar17 = 0xcc0020;
              iVar1 = param_5[4];
              iVar8 = param_5[3] + local_20 + iVar12;
              FUN_0043b8dc(local_38);
              pHVar3 = (HDC)FUN_00436ed0();
              iVar10 = param_2[1];
              iVar4 = local_10;
              iVar5 = local_18;
              iVar6 = local_2c;
              FUN_0043b8dc(local_8);
              pHVar7 = (HDC)FUN_00436ed0();
              BitBlt(pHVar7,iVar4,iVar10,iVar5,iVar6,pHVar3,iVar8,iVar1,DVar17);
            }
          }
          if (local_10 < param_2[2] - local_30) {
            DVar17 = 0xcc0020;
            iVar1 = param_5[4];
            iVar6 = param_5[3] + local_20 + iVar12;
            FUN_0043b8dc(local_38);
            pHVar3 = (HDC)FUN_00436ed0();
            iVar8 = (param_2[2] - local_30) - local_10;
            iVar10 = param_2[1];
            iVar4 = local_10;
            iVar5 = local_2c;
            FUN_0043b8dc(local_8);
            pHVar7 = (HDC)FUN_00436ed0();
            BitBlt(pHVar7,iVar4,iVar10,iVar8,iVar5,pHVar3,iVar6,iVar1,DVar17);
          }
        }
        else {
          DVar17 = 0xcc0020;
          iVar1 = param_5[4];
          iVar11 = param_5[3] + local_20 + iVar12;
          iVar6 = local_18;
          iVar8 = local_2c;
          FUN_0043b8dc(local_38);
          pHVar3 = (HDC)FUN_00436ed0();
          iVar9 = (param_2[2] - local_30) - local_10;
          iVar10 = param_2[1];
          iVar4 = local_10;
          iVar5 = local_2c;
          FUN_0043b8dc(local_8);
          pHVar7 = (HDC)FUN_00436ed0();
          StretchBlt(pHVar7,iVar4,iVar10,iVar9,iVar5,pHVar3,iVar11,iVar1,iVar6,iVar8,DVar17);
        }
        iVar1 = param_2[3] - local_34;
        FUN_00407b64(param_5[3] + local_20,param_5[6] - local_34,param_5[3] + local_20 + iVar12 + -1
                     ,local_50,param_5[6] + -1);
        FUN_0051547c(local_8,local_38,*param_2,1,local_c,0xff00ff,local_50,iVar1);
        local_10 = *param_2 + iVar12;
        if (local_3d == '\0') {
          if (0 < local_18) {
            for (; local_10 < (param_2[2] - local_18) - local_30; local_10 = local_10 + local_18) {
              DVar17 = 0xcc0020;
              iVar5 = param_5[6] - local_34;
              iVar6 = param_5[3] + local_20 + iVar12;
              FUN_0043b8dc(local_38);
              pHVar3 = (HDC)FUN_00436ed0();
              iVar8 = param_2[3] - local_34;
              iVar1 = local_10;
              iVar10 = local_18;
              iVar4 = local_34;
              FUN_0043b8dc(local_8);
              pHVar7 = (HDC)FUN_00436ed0();
              BitBlt(pHVar7,iVar1,iVar8,iVar10,iVar4,pHVar3,iVar6,iVar5,DVar17);
            }
          }
          if (local_10 < param_2[2] - local_30) {
            DVar17 = 0xcc0020;
            iVar4 = param_5[6] - local_34;
            iVar5 = param_5[3] + local_20 + iVar12;
            FUN_0043b8dc(local_38);
            pHVar3 = (HDC)FUN_00436ed0();
            iVar6 = (param_2[2] - local_30) - local_10;
            iVar8 = param_2[3] - local_34;
            iVar1 = local_10;
            iVar10 = local_34;
            FUN_0043b8dc(local_8);
            pHVar7 = (HDC)FUN_00436ed0();
            BitBlt(pHVar7,iVar1,iVar8,iVar6,iVar10,pHVar3,iVar5,iVar4,DVar17);
          }
        }
        else {
          DVar17 = 0xcc0020;
          iVar6 = param_5[6] - local_34;
          iVar8 = param_5[3] + local_20 + iVar12;
          iVar4 = local_18;
          iVar5 = local_34;
          FUN_0043b8dc(local_38);
          pHVar3 = (HDC)FUN_00436ed0();
          iVar11 = (param_2[2] - local_30) - local_10;
          iVar9 = param_2[3] - local_34;
          iVar1 = local_10;
          iVar10 = local_34;
          FUN_0043b8dc(local_8);
          pHVar7 = (HDC)FUN_00436ed0();
          StretchBlt(pHVar7,iVar1,iVar9,iVar11,iVar10,pHVar3,iVar8,iVar6,iVar4,iVar5,DVar17);
        }
        iVar1 = param_2[3] - local_34;
        FUN_00407b64(param_5[3] + local_20 + local_18 + iVar12,param_5[6] - local_34,
                     param_5[3] + local_20 + local_18 + iVar12 + local_30 + -1,local_50,
                     param_5[6] + -1);
        FUN_0051547c(local_8,local_38,param_2[2] - local_30,1,local_c,0xff00ff,local_50,iVar1);
        iVar1 = param_2[1];
        FUN_00407b64(param_5[3] + local_20 + local_18 + iVar12,param_5[4],
                     param_5[3] + local_20 + local_18 + iVar12 + local_30 + -1,local_50,
                     param_5[4] + local_2c + -1);
        FUN_0051547c(local_8,local_38,param_2[2] - local_30,1,local_c,0xff00ff,local_50,iVar1);
        local_14 = param_2[1] + local_2c;
        if (local_3d == '\0') {
          if (0 < local_1c) {
            for (; (int)local_14 < (param_2[3] - local_1c) - local_34;
                local_14 = local_14 + local_1c) {
              DVar17 = 0xcc0020;
              iVar4 = param_5[4] + local_2c;
              iVar5 = param_5[3] + local_20 + iVar12 + local_18;
              FUN_0043b8dc(local_38);
              pHVar3 = (HDC)FUN_00436ed0();
              iVar6 = param_2[2] - local_30;
              uVar2 = local_14;
              iVar1 = local_30;
              iVar10 = local_1c;
              FUN_0043b8dc(local_8);
              pHVar7 = (HDC)FUN_00436ed0();
              BitBlt(pHVar7,iVar6,uVar2,iVar1,iVar10,pHVar3,iVar5,iVar4,DVar17);
            }
          }
          if ((int)local_14 < param_2[3] - local_34) {
            DVar17 = 0xcc0020;
            iVar10 = param_5[4] + local_2c;
            iVar4 = param_5[3] + local_20 + local_18 + iVar12;
            FUN_0043b8dc(local_38);
            pHVar3 = (HDC)FUN_00436ed0();
            iVar5 = (param_2[3] - local_34) - local_14;
            iVar6 = param_2[2] - local_30;
            uVar2 = local_14;
            iVar1 = local_30;
            FUN_0043b8dc(local_8);
            pHVar7 = (HDC)FUN_00436ed0();
            BitBlt(pHVar7,iVar6,uVar2,iVar1,iVar5,pHVar3,iVar4,iVar10,DVar17);
          }
        }
        else {
          DVar17 = 0xcc0020;
          iVar5 = param_5[4] + local_2c;
          iVar6 = param_5[3] + local_20 + iVar12 + local_18;
          iVar10 = local_30;
          iVar4 = local_1c;
          FUN_0043b8dc(local_38);
          pHVar3 = (HDC)FUN_00436ed0();
          iVar8 = (param_2[3] - local_34) - local_14;
          iVar11 = param_2[2] - local_30;
          uVar2 = local_14;
          iVar1 = local_30;
          FUN_0043b8dc(local_8);
          pHVar7 = (HDC)FUN_00436ed0();
          StretchBlt(pHVar7,iVar11,uVar2,iVar1,iVar8,pHVar3,iVar6,iVar5,iVar10,iVar4,DVar17);
        }
        if ((*(ushort *)((int)param_5 + 0x22) & 4) == 4) {
          if (local_3d == '\0') {
            local_14 = param_2[1] + local_2c;
            if (0 < local_1c) {
              for (; (int)local_14 < (param_2[3] - local_1c) - local_34;
                  local_14 = local_14 + local_1c) {
                local_10 = *param_2 + iVar12;
                if (0 < local_18) {
                  for (; local_10 < (param_2[2] - local_18) - local_30;
                      local_10 = local_10 + local_18) {
                    DVar17 = 0xcc0020;
                    iVar5 = param_5[4] + local_2c;
                    iVar6 = param_5[3] + local_20 + iVar12;
                    FUN_0043b8dc(local_38);
                    pHVar3 = (HDC)FUN_00436ed0();
                    iVar1 = local_10;
                    uVar2 = local_14;
                    iVar10 = local_18;
                    iVar4 = local_1c;
                    FUN_0043b8dc(local_8);
                    pHVar7 = (HDC)FUN_00436ed0();
                    BitBlt(pHVar7,iVar1,uVar2,iVar10,iVar4,pHVar3,iVar6,iVar5,DVar17);
                  }
                }
                if (local_10 < param_2[2] - local_30) {
                  DVar17 = 0xcc0020;
                  iVar10 = param_5[4] + local_2c;
                  iVar4 = param_5[3] + local_20 + iVar12;
                  FUN_0043b8dc(local_38);
                  pHVar3 = (HDC)FUN_00436ed0();
                  iVar5 = (param_2[3] - local_34) - local_14;
                  iVar6 = (param_2[2] - local_30) - local_10;
                  iVar1 = local_10;
                  uVar2 = local_14;
                  FUN_0043b8dc(local_8);
                  pHVar7 = (HDC)FUN_00436ed0();
                  BitBlt(pHVar7,iVar1,uVar2,iVar6,iVar5,pHVar3,iVar4,iVar10,DVar17);
                }
              }
            }
            local_10 = *param_2 + iVar12;
            if ((int)local_14 < param_2[3] - local_34) {
              if (0 < local_18) {
                for (; local_10 < (param_2[2] - local_18) - local_30; local_10 = local_10 + local_18
                    ) {
                  DVar17 = 0xcc0020;
                  iVar4 = param_5[4] + local_2c;
                  iVar5 = param_5[3] + local_20 + iVar12;
                  FUN_0043b8dc(local_38);
                  pHVar3 = (HDC)FUN_00436ed0();
                  iVar6 = (param_2[3] - local_34) - local_14;
                  iVar1 = local_10;
                  uVar2 = local_14;
                  iVar10 = local_18;
                  FUN_0043b8dc(local_8);
                  pHVar7 = (HDC)FUN_00436ed0();
                  BitBlt(pHVar7,iVar1,uVar2,iVar10,iVar6,pHVar3,iVar5,iVar4,DVar17);
                }
              }
              if (local_10 < param_2[2] - local_30) {
                DVar17 = 0xcc0020;
                iVar10 = param_5[4] + local_2c;
                iVar12 = iVar12 + param_5[3] + local_20;
                FUN_0043b8dc(local_38);
                pHVar3 = (HDC)FUN_00436ed0();
                iVar4 = (param_2[3] - local_34) - local_14;
                iVar5 = (param_2[2] - local_30) - local_10;
                iVar1 = local_10;
                uVar2 = local_14;
                FUN_0043b8dc(local_8);
                pHVar7 = (HDC)FUN_00436ed0();
                BitBlt(pHVar7,iVar1,uVar2,iVar5,iVar4,pHVar3,iVar12,iVar10,DVar17);
              }
            }
          }
          else {
            local_14 = param_2[1] + local_2c;
            local_10 = *param_2 + iVar12;
            DVar17 = 0xcc0020;
            iVar5 = param_5[4] + local_2c;
            iVar12 = iVar12 + param_5[3] + local_20;
            iVar10 = local_18;
            iVar4 = local_1c;
            FUN_0043b8dc(local_38);
            pHVar3 = (HDC)FUN_00436ed0();
            iVar6 = (param_2[3] - local_34) - local_14;
            iVar8 = (param_2[2] - local_30) - local_10;
            iVar1 = local_10;
            uVar2 = local_14;
            FUN_0043b8dc(local_8);
            pHVar7 = (HDC)FUN_00436ed0();
            StretchBlt(pHVar7,iVar1,uVar2,iVar8,iVar6,pHVar3,iVar12,iVar5,iVar10,iVar4,DVar17);
          }
        }
      }
      else {
        piVar14 = param_5;
        uVar15 = local_c;
        iVar1 = local_38;
        FUN_00407b64(param_5[3] + local_20,param_5[4],param_5[3] + local_20 + iVar12,local_50,
                     param_5[4] + local_2c);
        puVar13 = local_50;
        FUN_00407b64(*param_2,param_2[1],*param_2 + iVar12,local_60,param_2[1] + local_2c);
        FUN_005255dc(local_60,puVar13,local_8,piVar14,uVar15,iVar1);
        local_14 = param_2[1] + local_2c;
        if (local_3d == '\0') {
          for (; (int)local_14 < (param_2[3] - local_1c) - local_34; local_14 = local_14 + local_1c)
          {
            piVar14 = param_5;
            puVar16 = PTR_DAT_00786d20;
            iVar1 = local_38;
            FUN_00407b64(param_5[3] + local_20,param_5[4] + local_2c,param_5[3] + local_20 + iVar12,
                         local_50,param_5[4] + local_1c + local_2c);
            puVar13 = local_50;
            FUN_00407b64(*param_2,local_14,*param_2 + iVar12,local_60,local_14 + local_1c);
            FUN_005255dc(local_60,puVar13,local_8,piVar14,puVar16,iVar1);
          }
          if ((int)local_14 < param_2[3] - local_34) {
            piVar14 = param_5;
            puVar16 = PTR_DAT_00786d20;
            iVar1 = local_38;
            FUN_00407b64(param_5[3] + local_20,param_5[4] + local_2c,param_5[3] + local_20 + iVar12,
                         local_50,param_5[4] + local_2c + local_1c);
            puVar13 = local_50;
            FUN_00407b64(*param_2,local_14,*param_2 + iVar12,local_60,param_2[3] - local_34);
            FUN_005255dc(local_60,puVar13,local_8,piVar14,puVar16,iVar1);
          }
        }
        else {
          FUN_00526784(*param_2,local_14,iVar12,0,local_28,local_38,local_8,local_1c,iVar12,
                       param_5[4] + local_2c,param_5[3] + local_20,
                       (param_2[3] - local_34) - local_14);
        }
        local_10 = *param_2 + iVar12;
        if (local_3d == '\0') {
          for (; local_10 < (param_2[2] - local_18) - local_30; local_10 = local_10 + local_18) {
            piVar14 = param_5;
            puVar16 = PTR_DAT_00786d20;
            iVar1 = local_38;
            FUN_00407b64(param_5[3] + local_20 + iVar12,param_5[4],
                         param_5[3] + local_20 + local_18 + iVar12,local_50,param_5[4] + local_2c);
            puVar13 = local_50;
            FUN_00407b64(local_10,param_2[1],local_10 + local_18,local_60,param_2[1] + local_2c);
            FUN_005255dc(local_60,puVar13,local_8,piVar14,puVar16,iVar1);
          }
          if (local_10 < param_2[2] - local_30) {
            piVar14 = param_5;
            puVar16 = PTR_DAT_00786d20;
            iVar1 = local_38;
            FUN_00407b64(param_5[3] + local_20 + iVar12,param_5[4],
                         param_5[3] + local_20 + local_18 + iVar12,local_50,param_5[4] + local_2c);
            puVar13 = local_50;
            FUN_00407b64(local_10,param_2[1],param_2[2] - local_30,local_60,param_2[1] + local_2c);
            FUN_005255dc(local_60,puVar13,local_8,piVar14,puVar16,iVar1);
          }
        }
        else {
          FUN_00526784(local_10,param_2[1],(param_2[2] - local_30) - local_10,0,local_28,local_38,
                       local_8,local_2c,local_18,param_5[4],param_5[3] + local_20 + iVar12,local_2c)
          ;
        }
        piVar14 = param_5;
        uVar15 = local_c;
        iVar1 = local_38;
        FUN_00407b64(param_5[3] + local_20,(param_5[4] + local_24) - local_34,
                     param_5[3] + local_20 + iVar12,local_50,param_5[4] + local_24);
        puVar13 = local_50;
        FUN_00407b64(*param_2,param_2[3] - local_34,*param_2 + iVar12,local_60,param_2[3]);
        FUN_005255dc(local_60,puVar13,local_8,piVar14,uVar15,iVar1);
        local_10 = *param_2 + iVar12;
        if (local_3d == '\0') {
          for (; local_10 < (param_2[2] - local_18) - local_30; local_10 = local_10 + local_18) {
            piVar14 = param_5;
            puVar16 = PTR_DAT_00786d20;
            iVar1 = local_38;
            FUN_00407b64(param_5[3] + local_20 + iVar12,(param_5[4] + local_24) - local_34,
                         param_5[3] + local_20 + local_18 + iVar12,local_50,param_5[4] + local_24);
            puVar13 = local_50;
            FUN_00407b64(local_10,param_2[3] - local_34,local_10 + local_18,local_60,param_2[3]);
            FUN_005255dc(local_60,puVar13,local_8,piVar14,puVar16,iVar1);
          }
          if (local_10 < param_2[2] - local_30) {
            piVar14 = param_5;
            puVar16 = PTR_DAT_00786d20;
            iVar1 = local_38;
            FUN_00407b64(param_5[3] + local_20 + iVar12,(param_5[4] + local_24) - local_34,
                         param_5[3] + local_20 + local_18 + iVar12,local_50,param_5[4] + local_24);
            puVar13 = local_50;
            FUN_00407b64(local_10,param_2[3] - local_34,param_2[2] - local_30,local_60,param_2[3]);
            FUN_005255dc(local_60,puVar13,local_8,piVar14,puVar16,iVar1);
          }
        }
        else {
          FUN_00526784(local_10,param_2[3] - local_34,(param_2[2] - local_30) - local_10,0,local_28,
                       local_38,local_8,local_34,local_18,(param_5[4] + local_24) - local_34,
                       param_5[3] + local_20 + iVar12,local_34);
        }
        piVar14 = param_5;
        uVar15 = local_c;
        iVar1 = local_38;
        FUN_00407b64(param_5[3] + local_20 + local_18 + iVar12,(param_5[4] + local_24) - local_34,
                     param_5[3] + local_20 + local_18 + iVar12 + local_30,local_50,
                     param_5[4] + local_24);
        puVar13 = local_50;
        FUN_00407b64(param_2[2] - local_30,param_2[3] - local_34,param_2[2],local_60,param_2[3]);
        FUN_005255dc(local_60,puVar13,local_8,piVar14,uVar15,iVar1);
        piVar14 = param_5;
        uVar15 = local_c;
        iVar1 = local_38;
        FUN_00407b64(param_5[3] + local_20 + local_18 + iVar12,param_5[4],
                     param_5[3] + local_20 + local_18 + iVar12 + local_30,local_50,
                     param_5[4] + local_2c);
        puVar13 = local_50;
        FUN_00407b64(param_2[2] - local_30,param_2[1],param_2[2],local_60,param_2[1] + local_2c);
        FUN_005255dc(local_60,puVar13,local_8,piVar14,uVar15,iVar1);
        local_14 = param_2[1] + local_2c;
        if (local_3d == '\0') {
          for (; (int)local_14 < (param_2[3] - local_1c) - local_34; local_14 = local_14 + local_1c)
          {
            piVar14 = param_5;
            puVar16 = PTR_DAT_00786d20;
            iVar1 = local_38;
            FUN_00407b64(param_5[3] + local_20 + local_18 + iVar12,param_5[4] + local_2c,
                         param_5[3] + local_20 + local_18 + iVar12 + local_30,local_50,
                         param_5[4] + local_1c + local_2c);
            puVar13 = local_50;
            FUN_00407b64(param_2[2] - local_30,local_14,param_2[2],local_60,local_14 + local_1c);
            FUN_005255dc(local_60,puVar13,local_8,piVar14,puVar16,iVar1);
          }
          if ((int)local_14 < param_2[3] - local_34) {
            piVar14 = param_5;
            puVar16 = PTR_DAT_00786d20;
            iVar1 = local_38;
            FUN_00407b64(param_5[3] + local_20 + local_18 + iVar12,param_5[4] + local_2c,
                         param_5[3] + local_20 + local_18 + iVar12 + local_30,local_50,
                         param_5[4] + local_1c + local_2c);
            puVar13 = local_50;
            FUN_00407b64(param_2[2] - local_30,local_14,param_2[2],local_60,param_2[3] - local_34);
            FUN_005255dc(local_60,puVar13,local_8,piVar14,puVar16,iVar1);
          }
        }
        else {
          FUN_00526784(param_2[2] - local_30,local_14,local_30,0,local_28,local_38,local_8,local_1c,
                       local_30,param_5[4] + local_2c,param_5[3] + local_20 + iVar12 + local_18,
                       (param_2[3] - local_34) - local_14);
        }
        if ((*(ushort *)((int)param_5 + 0x22) & 4) == 4) {
          if (local_3d == '\0') {
            for (local_14 = param_2[1] + local_2c;
                (int)local_14 < (param_2[3] - local_1c) - local_34; local_14 = local_14 + local_1c)
            {
              for (local_10 = *param_2 + iVar12; local_10 < (param_2[2] - local_18) - local_30;
                  local_10 = local_10 + local_18) {
                piVar14 = param_5;
                puVar16 = PTR_DAT_00786d20;
                iVar1 = local_38;
                FUN_00407b64(param_5[3] + local_20 + iVar12,param_5[4] + local_2c,
                             param_5[3] + local_20 + local_18 + iVar12,local_50,
                             param_5[4] + local_1c + local_2c);
                puVar13 = local_50;
                FUN_00407b64(local_10,local_14,local_10 + local_18,local_60,local_14 + local_1c);
                FUN_005255dc(local_60,puVar13,local_8,piVar14,puVar16,iVar1);
              }
              if (local_10 < param_2[2] - local_30) {
                piVar14 = param_5;
                puVar16 = PTR_DAT_00786d20;
                iVar1 = local_38;
                FUN_00407b64(param_5[3] + local_20 + iVar12,param_5[4] + local_2c,
                             param_5[3] + local_20 + local_18 + iVar12,local_50,
                             param_5[4] + local_1c + local_2c);
                puVar13 = local_50;
                FUN_00407b64(local_10,local_14,param_2[2] - local_30,local_60,local_14 + local_1c);
                FUN_005255dc(local_60,puVar13,local_8,piVar14,puVar16,iVar1);
              }
            }
            local_10 = *param_2 + iVar12;
            if ((int)local_14 < param_2[3] - local_34) {
              for (; local_10 < (param_2[2] - local_18) - local_30; local_10 = local_10 + local_18)
              {
                piVar14 = param_5;
                puVar16 = PTR_DAT_00786d20;
                iVar1 = local_38;
                FUN_00407b64(param_5[3] + local_20 + iVar12,param_5[4] + local_2c,
                             param_5[3] + local_20 + local_18 + iVar12,local_50,
                             param_5[4] + local_1c + local_2c);
                puVar13 = local_50;
                FUN_00407b64(local_10,local_14,local_10 + local_18,local_60,param_2[3] - local_34);
                FUN_005255dc(local_60,puVar13,local_8,piVar14,puVar16,iVar1);
              }
              if (local_10 < param_2[2] - local_30) {
                puVar16 = PTR_DAT_00786d20;
                iVar1 = local_38;
                FUN_00407b64(param_5[3] + local_20 + iVar12,param_5[4] + local_2c,
                             param_5[3] + local_20 + local_18 + iVar12,local_50,
                             param_5[4] + local_1c + local_2c);
                puVar13 = local_50;
                FUN_00407b64(local_10,local_14,param_2[2] - local_30,local_60,param_2[3] - local_34)
                ;
                FUN_005255dc(local_60,puVar13,local_8,param_5,puVar16,iVar1);
              }
            }
          }
          else {
            local_14 = param_2[1] + local_2c;
            local_10 = *param_2 + iVar12;
            FUN_00526784(local_10,local_14,(param_2[2] - local_30) - local_10,1,local_28,local_38,
                         local_8,local_1c,local_18,param_5[4] + local_2c,
                         iVar12 + param_5[3] + local_20,(param_2[3] - local_34) - local_14);
          }
        }
      }
    }
  }
  return;
}

