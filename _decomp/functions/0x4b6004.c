// rea decompile_all
// name: FUN_004b6004
// address: 0x4b6004
// body: available
// range: 0x4b6004-0x4b684c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004b6004(int *param_1,int *param_2,undefined4 *param_3,int param_4)

{
  char cVar1;
  undefined1 uVar2;
  BOOL BVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  RECT local_88;
  int local_78;
  int local_74;
  int local_70;
  int local_6c;
  int local_68;
  int local_64;
  int local_60;
  uint local_5c;
  int local_58;
  undefined4 local_54;
  undefined4 local_50;
  uint local_4c;
  undefined4 local_48;
  double local_44;
  double local_3c;
  double local_34;
  double local_2c;
  float local_24;
  float local_20;
  float local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  int *local_8;
  
  local_88.left = *param_2;
  local_88.top = param_2[1];
  local_88.right = param_2[2];
  local_88.bottom = param_2[3];
  local_8 = param_1;
  BVar3 = IsRectEmpty(&local_88);
  if (BVar3 == 0) {
    iVar4 = (**(code **)(*local_8 + 0x2c))();
    if (iVar4 < local_88.right) {
      local_88.right = (**(code **)(*local_8 + 0x2c))();
    }
    iVar4 = (**(code **)(*local_8 + 0x20))();
    if (iVar4 < local_88.bottom) {
      local_88.bottom = (**(code **)(*local_8 + 0x20))();
    }
    if (local_88.left < 0) {
      local_88.left = 0;
    }
    if (local_88.top < 0) {
      local_88.top = 0;
    }
    local_50 = CONCAT13(0xff,(undefined3)local_50);
    local_58 = FUN_00406858(param_3);
    local_58 = local_58 + -1;
    if (-1 < local_58) {
      iVar4 = *(int *)((int)param_3 + 9);
      if (iVar4 == 0) {
        local_54 = CONCAT13(0xff,(undefined3)local_54);
        local_68 = local_88.top + param_4;
        uVar5 = (**(code **)(*local_8 + 0x2c))();
        iVar4 = FUN_0055aa54(&local_88,0);
        local_18 = FUN_0043da8c(iVar4 + local_88.left,uVar5);
        local_18 = local_18 - local_88.left;
        cVar1 = FUN_0050b4d0(local_8,&local_c,&local_74);
        if ((cVar1 != '\0') && (-1 < local_58)) {
          local_78 = local_58 + 1;
          iVar4 = 0;
          do {
            iVar6 = iVar4 * 0x11;
            local_48 = *(uint *)((int)param_3 + iVar6);
            local_4c = *(uint *)((int)param_3 + iVar6 + 4);
            local_5c = (uint)*(byte *)((int)param_3 + iVar6 + 8);
            local_64 = local_68;
            iVar6 = FUN_0055aa68(&local_88,0);
            local_68 = (int)((iVar6 + param_4) * local_5c) / 100 + local_64;
            if (iVar4 == local_58) {
              uVar5 = (**(code **)(*local_8 + 0x20))();
              local_68 = FUN_0043da8c(local_88.bottom,uVar5);
              local_68 = local_68 + -1;
            }
            else {
              uVar5 = (**(code **)(*local_8 + 0x20))();
              iVar6 = FUN_0043da8c(local_88.bottom,uVar5);
              local_68 = FUN_0043da8c(local_68,iVar6 + -1);
            }
            if (0 < local_68 - local_64) {
              local_1c = (float)(local_48 & 0xff);
              local_20 = (float)(local_48 >> 8 & 0xff);
              local_24 = (float)(local_48 >> 0x10 & 0xff);
              if ((iVar4 == local_58) ||
                 (iVar6 = (**(code **)(*local_8 + 0x20))(), iVar6 + -1 < local_68)) {
                iVar6 = (**(code **)(*local_8 + 0x20))();
                local_68 = FUN_0043da8c(local_88.bottom + -1,iVar6 + -1);
              }
              iVar6 = local_68 - local_64;
              if (iVar6 == 0) {
                return;
              }
              if (local_48 == local_4c) {
                local_50 = CONCAT31(CONCAT21(CONCAT11(local_50._3_1_,(undefined1)local_48),
                                             local_48._1_1_),local_48._2_1_);
                if (local_64 <= local_68) {
                  iVar6 = (local_68 - local_64) + 1;
                  local_6c = local_64;
                  do {
                    local_14 = local_74 * local_6c + local_c;
                    FUN_0052842c(local_14 + local_88.left * 4,local_18,local_50);
                    local_6c = local_6c + 1;
                    iVar6 = iVar6 + -1;
                  } while (iVar6 != 0);
                }
              }
              else {
                local_2c = (double)(int)((local_4c & 0xff) - (local_48 & 0xff)) / (double)iVar6;
                local_34 = (double)(int)((local_4c >> 8 & 0xff) - (uint)local_48._1_1_) /
                           (double)iVar6;
                local_3c = (double)(int)((local_4c >> 0x10 & 0xff) - (uint)local_48._2_1_) /
                           (double)iVar6;
                if (local_64 <= local_68) {
                  iVar6 = (local_68 - local_64) + 1;
                  local_6c = local_64;
                  do {
                    uVar2 = FUN_00403500();
                    local_50._0_3_ = CONCAT12(uVar2,(undefined2)local_50);
                    uVar2 = FUN_00403500();
                    local_50._0_2_ = CONCAT11(uVar2,(undefined1)local_50);
                    uVar2 = FUN_00403500();
                    local_50 = CONCAT31(local_50._1_3_,uVar2);
                    local_14 = local_74 * local_6c + local_c;
                    FUN_0052842c(local_14 + local_88.left * 4,local_18,local_50);
                    local_1c = local_1c + (float)local_2c;
                    local_20 = local_20 + (float)local_34;
                    local_24 = local_24 + (float)local_3c;
                    local_6c = local_6c + 1;
                    iVar6 = iVar6 + -1;
                  } while (iVar6 != 0);
                }
              }
            }
            iVar4 = iVar4 + 1;
            local_78 = local_78 + -1;
          } while (local_78 != 0);
        }
      }
      else if (iVar4 == 1) {
        cVar1 = FUN_0050b4d0(local_8,&local_c,&local_74);
        if (cVar1 != '\0') {
          iVar4 = FUN_0055aa54(&local_88,0);
          local_44 = (double)((float)iVar4 / _DAT_004b6850);
          local_10 = local_74 * local_88.top + local_c;
          local_60 = local_88.left;
          if (-1 < local_58) {
            local_78 = local_58 + 1;
            iVar4 = 0;
            do {
              iVar7 = local_60;
              iVar6 = iVar4 * 0x11;
              local_48 = *(uint *)((int)param_3 + iVar6);
              local_4c = *(uint *)((int)param_3 + iVar6 + 4);
              local_5c = (uint)*(byte *)((int)param_3 + iVar6 + 8);
              local_60 = FUN_00403500();
              if (iVar4 == local_58) {
                uVar5 = (**(code **)(*local_8 + 0x2c))();
                local_60 = FUN_0043da8c(local_88.right,uVar5);
                local_60 = local_60 + -1;
              }
              else {
                uVar5 = (**(code **)(*local_8 + 0x2c))();
                iVar6 = FUN_0043da8c(local_88.right,uVar5);
                local_60 = FUN_0043da8c(local_60,iVar6 + -1);
              }
              iVar6 = local_60 - iVar7;
              if (0 < iVar6) {
                local_1c = (float)(local_48 & 0xff);
                local_20 = (float)local_48._1_1_;
                local_24 = (float)local_48._2_1_;
                local_2c = (double)(int)((local_4c & 0xff) - (local_48 & 0xff)) / (double)iVar6;
                local_34 = (double)(int)((local_4c >> 8 & 0xff) - (uint)local_48._1_1_) /
                           (double)iVar6;
                local_3c = (double)(int)((local_4c >> 0x10 & 0xff) - (uint)local_48._2_1_) /
                           (double)iVar6;
                local_18 = iVar6;
                if (iVar7 <= local_60) {
                  iVar6 = (local_60 - iVar7) + 1;
                  local_70 = iVar7;
                  do {
                    uVar2 = FUN_00403500();
                    local_50._0_3_ = CONCAT12(uVar2,(undefined2)local_50);
                    uVar2 = FUN_00403500();
                    local_50._0_2_ = CONCAT11(uVar2,(undefined1)local_50);
                    uVar2 = FUN_00403500();
                    local_50 = CONCAT31(local_50._1_3_,uVar2);
                    *(undefined4 *)(local_10 + local_70 * 4) = local_50;
                    local_1c = local_1c + (float)local_2c;
                    local_20 = local_20 + (float)local_34;
                    local_24 = local_24 + (float)local_3c;
                    local_70 = local_70 + 1;
                    iVar6 = iVar6 + -1;
                  } while (iVar6 != 0);
                }
              }
              iVar6 = FUN_0055aa54(&local_88,0);
              if (0 < iVar6) {
                iVar6 = local_88.top + 1;
                if (iVar6 <= local_88.bottom + -1) {
                  iVar7 = ((local_88.bottom + -1) - iVar6) + 1;
                  local_64 = iVar6;
                  do {
                    local_14 = local_74 * local_64 + local_c;
                    FUN_00408b14(local_14 + local_88.left * 4,local_10 + local_88.left * 4,
                                 (local_88.right - local_88.left) * 4);
                    local_64 = local_64 + 1;
                    iVar7 = iVar7 + -1;
                  } while (iVar7 != 0);
                }
              }
              iVar4 = iVar4 + 1;
              local_78 = local_78 + -1;
            } while (local_78 != 0);
          }
        }
      }
      else if (iVar4 == 2) {
        if (local_58 < 0) {
          local_54 = 0;
        }
        else {
          local_54 = *param_3;
        }
        if (0 < local_58) {
          local_54 = *(undefined4 *)((int)param_3 + 0x11);
        }
        FUN_0055aa54(&local_88,0);
        FUN_0055aa68(&local_88,0);
        if (1 < local_58) {
          local_54 = *(undefined4 *)((int)param_3 + 0x22);
        }
        if (2 < local_58) {
          local_54 = *(undefined4 *)((int)param_3 + 0x33);
        }
        if (3 < local_58) {
          local_54 = param_3[0x11];
        }
        if (DAT_0078cb00 != (code *)0x0) {
          FUN_0043b8dc(local_8);
          FUN_00436ed0();
          (*DAT_0078cb00)();
        }
      }
    }
  }
  return;
}

