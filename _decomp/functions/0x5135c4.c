// rea decompile_all
// name: FUN_005135c4
// address: 0x5135c4
// body: available
// range: 0x5135c4-0x514cb4 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_005135c4(int *param_1,int *param_2,int *param_3,char param_4,int param_5,uint param_6,
                 char param_7,undefined4 *param_8,int *param_9)

{
  byte *pbVar1;
  byte bVar2;
  char cVar3;
  byte bVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  int extraout_EDX_03;
  int extraout_EDX_04;
  int extraout_EDX_05;
  int extraout_EDX_06;
  int extraout_EDX_07;
  int extraout_EDX_08;
  int extraout_EDX_09;
  int extraout_EDX_10;
  int extraout_EDX_11;
  int extraout_EDX_12;
  int extraout_EDX_13;
  int iVar11;
  int local_a0;
  int local_9c;
  int iStack_98;
  int local_94;
  int local_90;
  int local_8c;
  int iStack_88;
  int local_84;
  undefined1 *local_80;
  byte *local_7c;
  byte *local_78;
  undefined1 *local_74;
  byte *local_70;
  undefined1 *local_6c;
  byte *local_68;
  byte *local_64;
  undefined1 *local_60;
  byte *local_5c;
  int local_58;
  double local_54;
  double local_4c;
  double local_44;
  byte local_3a;
  undefined1 local_39;
  undefined4 local_38;
  undefined4 local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  int *local_8;
  
  local_a0 = *param_2;
  local_9c = param_2[1];
  iStack_98 = param_2[2];
  local_94 = param_2[3];
  local_90 = *param_1;
  local_8c = param_1[1];
  iStack_88 = param_1[2];
  local_84 = param_1[3];
  if (param_9 != (int *)0x0) {
    local_8 = param_3;
    FUN_0043c8ec(param_9,7);
    uVar5 = FUN_0055aa68(&local_a0,1);
    uVar6 = FUN_0055aa68(&local_90,1);
    local_2c = FUN_0043da8c(uVar6,uVar5);
    iVar7 = (**(code **)(*local_8 + 0x20))();
    local_2c = FUN_0043da8c(local_2c,iVar7 - local_8c);
    iVar7 = (**(code **)(*param_9 + 0x20))();
    local_2c = FUN_0043da8c(local_2c,iVar7 - local_9c);
    local_2c = local_2c + -1;
    if (-1 < local_2c) {
      uVar5 = FUN_0055aa54(&local_a0,1);
      uVar6 = FUN_0055aa54(&local_90,1);
      local_30 = FUN_0043da8c(uVar6,uVar5);
      iVar7 = (**(code **)(*local_8 + 0x2c))();
      local_30 = FUN_0043da8c(local_30,iVar7 - local_90);
      iVar7 = (**(code **)(*param_9 + 0x2c))();
      local_30 = FUN_0043da8c(local_30,iVar7 - local_a0);
      if (-1 < local_30) {
        if (local_90 < local_a0) {
          if (local_90 < 0) {
            local_a0 = local_a0 - local_90;
            local_30 = local_30 + local_90;
            local_90 = 0;
            iVar7 = (**(code **)(*param_9 + 0x2c))();
            local_30 = FUN_0043da8c(local_30,iVar7 - local_a0);
            local_30 = local_30 + -1;
          }
          else if (local_a0 < 0) {
            local_90 = local_90 - local_a0;
            local_30 = local_30 + local_a0;
            local_a0 = 0;
            iVar7 = (**(code **)(*local_8 + 0x2c))();
            local_30 = FUN_0043da8c(local_30,iVar7 - local_90);
            local_30 = local_30 + -1;
          }
        }
        if (local_8c < local_9c) {
          if (local_8c < 0) {
            local_9c = local_9c - local_8c;
            local_2c = local_2c + local_8c;
            local_8c = 0;
            iVar7 = (**(code **)(*param_9 + 0x20))();
            local_2c = FUN_0043da8c(local_2c,iVar7 - local_9c);
            local_2c = local_2c + -1;
          }
          else if (local_9c < 0) {
            local_8c = local_8c - local_9c;
            local_2c = local_2c + local_9c;
            local_9c = 0;
            iVar7 = (**(code **)(*local_8 + 0x20))();
            local_2c = FUN_0043da8c(local_2c,iVar7 - local_8c);
            local_2c = local_2c + -1;
          }
        }
        iVar7 = (**(code **)(*local_8 + 0x2c))();
        local_30 = FUN_0043da8c(local_30,iVar7 - local_90);
        iVar7 = (**(code **)(*param_9 + 0x2c))();
        local_30 = FUN_0043da8c(local_30,iVar7 - local_a0);
        local_30 = local_30 + -1;
        (**(code **)(*param_9 + 100))();
        cVar3 = FUN_0050b4d0(param_9,&local_10,&local_20);
        if ((cVar3 != '\0') && (cVar3 = FUN_0050b4d0(local_8,&local_c,&local_1c), cVar3 != '\0')) {
          if (param_6 == 0x1fffffff) {
            if (param_5 == 0) {
              if (*(char *)(param_8 + 8) == '\0') {
                if (-1 < local_2c) {
                  local_58 = local_2c + 1;
                  local_28 = 0;
                  do {
                    local_18 = (local_9c + local_28) * local_20 + local_10;
                    local_14 = (local_8c + local_28) * local_1c + local_c;
                    if (-1 < local_30) {
                      iVar11 = local_30 + 1;
                      iVar7 = local_a0;
                      iVar9 = local_90;
                      do {
                        local_78 = (byte *)(local_14 + iVar9 * 4);
                        local_78[2] = (byte)(((uint)*(byte *)(local_18 + 2 + iVar7 * 4) -
                                             (uint)local_78[2]) *
                                             (uint)*(byte *)(local_18 + 3 + iVar7 * 4) +
                                             (uint)local_78[2] * 0x100 >> 8);
                        local_78[1] = (byte)(((uint)*(byte *)(local_18 + 1 + iVar7 * 4) -
                                             (uint)local_78[1]) *
                                             (uint)*(byte *)(local_18 + 3 + iVar7 * 4) +
                                             (uint)local_78[1] * 0x100 >> 8);
                        *local_78 = (byte)(((uint)*(byte *)(local_18 + iVar7 * 4) - (uint)*local_78)
                                           * (uint)*(byte *)(local_18 + 3 + iVar7 * 4) +
                                           (uint)*local_78 * 0x100 >> 8);
                        bVar4 = FUN_0043db50(*(undefined1 *)(local_14 + 3 + iVar9 * 4),
                                             *(undefined1 *)(local_18 + 3 + iVar7 * 4));
                        local_78[3] = bVar4;
                        iVar9 = iVar9 + 1;
                        iVar7 = iVar7 + 1;
                        iVar11 = iVar11 + -1;
                      } while (iVar11 != 0);
                    }
                    local_28 = local_28 + 1;
                    local_58 = local_58 + -1;
                  } while (local_58 != 0);
                  local_58 = 0;
                }
              }
              else if (-1 < local_2c) {
                local_58 = local_2c + 1;
                local_28 = 0;
                do {
                  local_18 = (local_9c + local_28) * local_20 + local_10;
                  local_14 = (local_8c + local_28) * local_1c + local_c;
                  if (-1 < local_30) {
                    iVar11 = local_30 + 1;
                    local_24 = 0;
                    iVar7 = local_a0;
                    iVar9 = local_90;
                    do {
                      local_38 = *(uint *)(local_18 + iVar7 * 4);
                      if (local_38 == 0xff00ff) {
                        if (param_7 == '\0') goto LAB_00514b04;
                        iVar10 = (**(code **)(*(int *)*param_8 + 0x20))();
                        if (param_8[2] + local_8c + local_28 < iVar10) {
                          iVar10 = (**(code **)(*(int *)*param_8 + 0x2c))();
                          if ((iVar10 <= param_8[1] + iVar9) ||
                             (param_8[2] + local_8c + local_28 < 0)) break;
                          if (-1 < param_8[1] + iVar9) {
                            uVar5 = FUN_0043b8dc(*param_8);
                            uVar5 = FUN_00436e38(uVar5,param_8[1] + local_90 + local_24,
                                                 param_8[2] + local_8c + local_28);
                            local_80 = (undefined1 *)(local_14 + iVar9 * 4);
                            local_34._0_1_ = (char)uVar5;
                            local_80[2] = (char)local_34;
                            local_34._1_1_ = (char)((uint)uVar5 >> 8);
                            local_80[1] = local_34._1_1_;
                            local_34._2_1_ = (char)((uint)uVar5 >> 0x10);
                            *local_80 = local_34._2_1_;
                            local_34 = uVar5;
                            goto LAB_00514b04;
                          }
                        }
                      }
                      else {
                        local_7c = (byte *)(local_14 + iVar9 * 4);
                        local_7c[2] = (byte)(((uint)*(byte *)(local_18 + 2 + iVar7 * 4) -
                                             (uint)local_7c[2]) *
                                             (uint)*(byte *)(local_18 + 3 + iVar7 * 4) +
                                             (uint)local_7c[2] * 0x100 >> 8);
                        local_7c[1] = (byte)(((uint)*(byte *)(local_18 + 1 + iVar7 * 4) -
                                             (uint)local_7c[1]) *
                                             (uint)*(byte *)(local_18 + 3 + iVar7 * 4) +
                                             (uint)local_7c[1] * 0x100 >> 8);
                        *local_7c = (byte)(((uint)*(byte *)(local_18 + iVar7 * 4) - (uint)*local_7c)
                                           * (uint)*(byte *)(local_18 + 3 + iVar7 * 4) +
                                           (uint)*local_7c * 0x100 >> 8);
                        bVar4 = FUN_0043db50(*(undefined1 *)(local_14 + 3 + iVar9 * 4),
                                             *(undefined1 *)(local_18 + 3 + iVar7 * 4));
                        local_7c[3] = bVar4;
LAB_00514b04:
                        iVar9 = iVar9 + 1;
                        iVar7 = iVar7 + 1;
                      }
                      local_24 = local_24 + 1;
                      iVar11 = iVar11 + -1;
                    } while (iVar11 != 0);
                  }
                  local_28 = local_28 + 1;
                  local_58 = local_58 + -1;
                } while (local_58 != 0);
              }
            }
            else if (*(char *)(param_8 + 8) == '\0') {
              if (-1 < local_2c) {
                local_58 = local_2c + 1;
                local_28 = 0;
                do {
                  local_18 = (local_9c + local_28) * local_20 + local_10;
                  local_14 = (local_8c + local_28) * local_1c + local_c;
                  if (-1 < local_30) {
                    iVar7 = local_30 + 1;
                    local_24 = 0;
                    do {
                      local_38 = *(uint *)(local_18 + (local_a0 + local_24) * 4);
                      uVar8 = (int)((local_38 >> 0x18) * (100 - param_5)) / 100;
                      local_3a = (byte)uVar8;
                      pbVar1 = (byte *)(local_14 + (local_90 + local_24) * 4);
                      pbVar1[2] = (byte)(((local_38 >> 0x10 & 0xff) - (uint)pbVar1[2]) *
                                         (uVar8 & 0xff) + (uint)pbVar1[2] * 0x100 >> 8);
                      pbVar1[1] = (byte)(((local_38 >> 8 & 0xff) - (uint)pbVar1[1]) * (uVar8 & 0xff)
                                         + (uint)pbVar1[1] * 0x100 >> 8);
                      *pbVar1 = (byte)(((local_38 & 0xff) - (uint)*pbVar1) * (uVar8 & 0xff) +
                                       (uint)*pbVar1 * 0x100 >> 8);
                      local_24 = local_24 + 1;
                      iVar7 = iVar7 + -1;
                    } while (iVar7 != 0);
                  }
                  local_28 = local_28 + 1;
                  local_58 = local_58 + -1;
                } while (local_58 != 0);
                local_58 = 0;
              }
            }
            else if (-1 < local_2c) {
              local_58 = local_2c + 1;
              local_28 = 0;
              do {
                local_18 = (local_9c + local_28) * local_20 + local_10;
                local_14 = (local_8c + local_28) * local_1c + local_c;
                if (-1 < local_30) {
                  iVar11 = local_30 + 1;
                  iVar7 = local_a0;
                  iVar9 = local_90;
                  do {
                    local_38 = *(uint *)(local_18 + iVar7 * 4);
                    if (local_38 == 0xff00ff) {
                      if (param_7 == '\0') goto LAB_005147ea;
                      iVar10 = (**(code **)(*(int *)*param_8 + 0x20))();
                      if (param_8[2] + local_8c + local_28 < iVar10) {
                        iVar10 = (**(code **)(*(int *)*param_8 + 0x2c))();
                        if ((iVar10 <= param_8[1] + iVar9) || (param_8[2] + local_8c + local_28 < 0)
                           ) break;
                        if (-1 < param_8[1] + iVar9) {
                          uVar5 = FUN_0043b8dc(*param_8);
                          uVar5 = FUN_00436e38(uVar5,param_8[1] + iVar9,
                                               param_8[2] + local_8c + local_28);
                          local_74 = (undefined1 *)(local_14 + iVar9 * 4);
                          local_34._0_1_ = (char)uVar5;
                          local_74[2] = (char)local_34;
                          local_34._1_1_ = (char)((uint)uVar5 >> 8);
                          local_74[1] = local_34._1_1_;
                          local_34._2_1_ = (char)((uint)uVar5 >> 0x10);
                          *local_74 = local_34._2_1_;
                          local_34 = uVar5;
                          goto LAB_005147ea;
                        }
                      }
                    }
                    else {
                      uVar8 = (int)((local_38 >> 0x18) * (100 - param_5)) / 100;
                      local_3a = (byte)uVar8;
                      pbVar1 = (byte *)(local_14 + iVar9 * 4);
                      pbVar1[2] = (byte)(((local_38 >> 0x10 & 0xff) - (uint)pbVar1[2]) *
                                         (uVar8 & 0xff) + (uint)pbVar1[2] * 0x100 >> 8);
                      pbVar1[1] = (byte)(((local_38 >> 8 & 0xff) - (uint)pbVar1[1]) * (uVar8 & 0xff)
                                         + (uint)pbVar1[1] * 0x100 >> 8);
                      *pbVar1 = (byte)(((local_38 & 0xff) - (uint)*pbVar1) * (uVar8 & 0xff) +
                                       (uint)*pbVar1 * 0x100 >> 8);
LAB_005147ea:
                      iVar9 = iVar9 + 1;
                      iVar7 = iVar7 + 1;
                    }
                    iVar11 = iVar11 + -1;
                  } while (iVar11 != 0);
                }
                local_28 = local_28 + 1;
                local_58 = local_58 + -1;
              } while (local_58 != 0);
              local_58 = 0;
            }
            if (param_4 != '\0') {
              iVar7 = (**(code **)(*local_8 + 0x20))();
              iVar7 = iVar7 - local_84;
              uVar8 = (**(code **)(*param_9 + 0x20))();
              iVar9 = (int)uVar8 >> 1;
              if (iVar9 < 0) {
                iVar9 = iVar9 + (uint)((uVar8 & 1) != 0);
              }
              local_2c = FUN_0043da8c(iVar9 + -1,iVar7 + -1);
              iVar7 = (**(code **)(*param_9 + 0x20))();
              local_34 = (uint)(byte)(0xff / (longlong)iVar7) << 0x18;
              local_34 = CONCAT31(local_34._1_3_,0xff);
              if (0 < local_2c) {
                local_58 = local_2c;
                local_28 = 1;
                do {
                  if (-1 < local_30) {
                    iVar11 = local_30 + 1;
                    iVar7 = local_a0;
                    iVar9 = local_90;
                    do {
                      uVar8 = *(uint *)(((local_94 - local_28) + -1) * local_20 + local_10 +
                                       iVar7 * 4);
                      if (uVar8 != 0xff00ff) {
                        local_38._3_1_ = (byte)(uVar8 >> 0x18);
                        if (param_5 == 0) {
                          local_3a = (byte)(((int)((uint)local_38._3_1_ * (local_2c - local_28)) /
                                            local_2c) * (local_34 & 0xff) >> 9);
                        }
                        else {
                          local_3a = (byte)((int)((((int)((uint)local_38._3_1_ *
                                                         (local_2c - local_28)) / local_2c) *
                                                   (local_34 & 0xff) >> 9) * (100 - param_5)) / 100)
                          ;
                        }
                        pbVar1 = (byte *)((local_84 + local_28) * local_1c + local_c + iVar9 * 4);
                        pbVar1[2] = (byte)(((uVar8 >> 0x10 & 0xff) - (uint)pbVar1[2]) *
                                           (uint)local_3a + (uint)pbVar1[2] * 0x100 >> 8);
                        pbVar1[1] = (byte)(((uVar8 >> 8 & 0xff) - (uint)pbVar1[1]) * (uint)local_3a
                                           + (uint)pbVar1[1] * 0x100 >> 8);
                        *pbVar1 = (byte)(((uVar8 & 0xff) - (uint)*pbVar1) * (uint)local_3a +
                                         (uint)*pbVar1 * 0x100 >> 8);
                      }
                      iVar9 = iVar9 + 1;
                      iVar7 = iVar7 + 1;
                      iVar11 = iVar11 + -1;
                    } while (iVar11 != 0);
                  }
                  cVar3 = (char)local_34 - local_34._3_1_;
                  local_34 = CONCAT31(local_34._1_3_,cVar3);
                  local_28 = local_28 + 1;
                  local_58 = local_58 + -1;
                } while (local_58 != 0);
              }
            }
          }
          else {
            local_34 = param_6;
            local_3a = FUN_0043db50(param_6 & 0xff,param_6 >> 8 & 0xff);
            cVar3 = FUN_0043db50(local_34 >> 0x10 & 0xff,local_3a);
            uVar8 = local_34;
            local_3a = -1 - cVar3;
            bVar4 = local_34._1_1_ + local_3a;
            local_34._0_2_ = CONCAT11(bVar4,(char)local_34 + local_3a);
            local_34._2_1_ = SUB41(uVar8,2);
            bVar2 = local_34._2_1_ + local_3a;
            local_34._3_1_ = SUB41(uVar8,3);
            local_34._0_3_ = CONCAT12(bVar2,(ushort)local_34);
            local_44 = (double)((float)((ushort)local_34 & 0xff) / _DAT_00514cb8);
            local_4c = (double)((float)bVar4 / _DAT_00514cb8);
            local_54 = (double)((float)bVar2 / _DAT_00514cb8);
            if (param_5 == 0) {
              if (*(char *)(param_8 + 8) == '\0') {
                if (-1 < local_2c) {
                  local_58 = local_2c + 1;
                  local_28 = 0;
                  do {
                    local_18 = (local_9c + local_28) * local_20 + local_10;
                    local_14 = (local_8c + local_28) * local_1c + local_c;
                    if (-1 < local_30) {
                      iVar11 = local_30 + 1;
                      iVar7 = local_a0;
                      iVar9 = local_90;
                      do {
                        local_38 = *(uint *)(local_18 + iVar7 * 4);
                        local_39 = (undefined1)
                                   (((local_38 >> 0x10 & 0xff) + (local_38 >> 8 & 0xff) +
                                    (local_38 & 0xff)) / 3);
                        local_64 = (byte *)(local_14 + iVar9 * 4);
                        FUN_00403500();
                        uVar8 = FUN_0043da94();
                        iVar10 = FUN_004063fc(uVar8 - local_64[2],
                                              extraout_EDX_05 - (uint)(uVar8 < local_64[2]));
                        local_64[2] = (byte)((uint)local_64[2] * 0x100 + iVar10 >> 8);
                        FUN_00403500();
                        uVar8 = FUN_0043da94();
                        iVar10 = FUN_004063fc(uVar8 - local_64[1],
                                              extraout_EDX_06 - (uint)(uVar8 < local_64[1]));
                        local_64[1] = (byte)((uint)local_64[1] * 0x100 + iVar10 >> 8);
                        FUN_00403500();
                        uVar8 = FUN_0043da94();
                        iVar10 = FUN_004063fc(uVar8 - *local_64,
                                              extraout_EDX_07 - (uint)(uVar8 < *local_64));
                        *local_64 = (byte)((uint)*local_64 * 0x100 + iVar10 >> 8);
                        iVar9 = iVar9 + 1;
                        iVar7 = iVar7 + 1;
                        iVar11 = iVar11 + -1;
                      } while (iVar11 != 0);
                    }
                    local_28 = local_28 + 1;
                    local_58 = local_58 + -1;
                  } while (local_58 != 0);
                  local_58 = 0;
                }
              }
              else if (-1 < local_2c) {
                local_58 = local_2c + 1;
                local_28 = 0;
                do {
                  local_18 = (local_9c + local_28) * local_20 + local_10;
                  local_14 = (local_8c + local_28) * local_1c + local_c;
                  if (-1 < local_30) {
                    iVar11 = local_30 + 1;
                    local_24 = 0;
                    iVar7 = local_a0;
                    iVar9 = local_90;
                    do {
                      local_38 = *(uint *)(local_18 + iVar7 * 4);
                      local_39 = (undefined1)
                                 (((local_38 >> 0x10 & 0xff) + (local_38 >> 8 & 0xff) +
                                  (local_38 & 0xff)) / 3);
                      if (local_38 == 0xff00ff) {
                        if (param_7 == '\0') goto LAB_00514271;
                        iVar10 = (**(code **)(*(int *)*param_8 + 0x20))();
                        if (param_8[2] + local_8c + local_28 < iVar10) {
                          iVar10 = (**(code **)(*(int *)*param_8 + 0x2c))();
                          if ((iVar10 <= param_8[1] + iVar9) ||
                             (param_8[2] + local_8c + local_28 < 0)) break;
                          if (-1 < param_8[1] + iVar9) {
                            uVar5 = FUN_0043b8dc(*param_8);
                            uVar5 = FUN_00436e38(uVar5,param_8[1] + local_90 + local_24,
                                                 param_8[2] + local_8c + local_28);
                            local_6c = (undefined1 *)(local_14 + iVar9 * 4);
                            local_34._0_1_ = (char)uVar5;
                            local_6c[2] = (char)local_34;
                            local_34._1_1_ = (char)((uint)uVar5 >> 8);
                            local_6c[1] = local_34._1_1_;
                            local_34._2_1_ = (char)((uint)uVar5 >> 0x10);
                            *local_6c = local_34._2_1_;
                            local_34 = uVar5;
                            goto LAB_00514271;
                          }
                        }
                      }
                      else {
                        local_68 = (byte *)(local_14 + iVar9 * 4);
                        FUN_00403500();
                        uVar8 = FUN_0043da94();
                        iVar10 = FUN_004063fc(uVar8 - local_68[2],
                                              extraout_EDX_08 - (uint)(uVar8 < local_68[2]));
                        local_68[2] = (byte)((uint)local_68[2] * 0x100 + iVar10 >> 8);
                        FUN_00403500();
                        uVar8 = FUN_0043da94();
                        iVar10 = FUN_004063fc(uVar8 - local_68[1],
                                              extraout_EDX_09 - (uint)(uVar8 < local_68[1]));
                        local_68[1] = (byte)((uint)local_68[1] * 0x100 + iVar10 >> 8);
                        FUN_00403500();
                        uVar8 = FUN_0043da94();
                        iVar10 = FUN_004063fc(uVar8 - *local_68,
                                              extraout_EDX_10 - (uint)(uVar8 < *local_68));
                        *local_68 = (byte)((uint)*local_68 * 0x100 + iVar10 >> 8);
LAB_00514271:
                        iVar9 = iVar9 + 1;
                        iVar7 = iVar7 + 1;
                      }
                      local_24 = local_24 + 1;
                      iVar11 = iVar11 + -1;
                    } while (iVar11 != 0);
                  }
                  local_28 = local_28 + 1;
                  local_58 = local_58 + -1;
                } while (local_58 != 0);
              }
            }
            else if (*(char *)(param_8 + 8) == '\0') {
              if (-1 < local_2c) {
                local_58 = local_2c + 1;
                local_28 = 0;
                do {
                  local_18 = (local_9c + local_28) * local_20 + local_10;
                  local_14 = (local_8c + local_28) * local_1c + local_c;
                  if (-1 < local_30) {
                    iVar7 = local_30 + 1;
                    local_24 = 0;
                    do {
                      local_38 = *(uint *)(local_18 + (local_a0 + local_24) * 4);
                      local_3a = (byte)((int)((local_38 >> 0x18) * (100 - param_5)) / 100);
                      local_39 = (undefined1)
                                 (((local_38 >> 0x10 & 0xff) + (local_38 >> 8 & 0xff) +
                                  (local_38 & 0xff)) / 3);
                      pbVar1 = (byte *)(local_14 + (local_90 + local_24) * 4);
                      FUN_00403500();
                      uVar8 = FUN_0043da94();
                      iVar9 = FUN_004063fc(uVar8 - pbVar1[2],
                                           extraout_EDX - (uint)(uVar8 < pbVar1[2]));
                      pbVar1[2] = (byte)((uint)pbVar1[2] * 0x100 + iVar9 >> 8);
                      FUN_00403500();
                      uVar8 = FUN_0043da94();
                      iVar9 = FUN_004063fc(uVar8 - pbVar1[1],
                                           extraout_EDX_00 - (uint)(uVar8 < pbVar1[1]));
                      pbVar1[1] = (byte)((uint)pbVar1[1] * 0x100 + iVar9 >> 8);
                      FUN_00403500();
                      uVar8 = FUN_0043da94();
                      iVar9 = FUN_004063fc(uVar8 - *pbVar1,extraout_EDX_01 - (uint)(uVar8 < *pbVar1)
                                          );
                      *pbVar1 = (byte)((uint)*pbVar1 * 0x100 + iVar9 >> 8);
                      local_24 = local_24 + 1;
                      iVar7 = iVar7 + -1;
                    } while (iVar7 != 0);
                  }
                  local_28 = local_28 + 1;
                  local_58 = local_58 + -1;
                } while (local_58 != 0);
                local_58 = 0;
              }
            }
            else if (-1 < local_2c) {
              local_58 = local_2c + 1;
              local_28 = 0;
              do {
                local_18 = (local_9c + local_28) * local_20 + local_10;
                local_14 = (local_8c + local_28) * local_1c + local_c;
                if (-1 < local_30) {
                  iVar11 = local_30 + 1;
                  iVar7 = local_a0;
                  iVar9 = local_90;
                  do {
                    local_38 = *(uint *)(local_18 + iVar7 * 4);
                    if (local_38 == 0xff00ff) {
                      if (param_7 == '\0') goto LAB_00513dbe;
                      iVar10 = (**(code **)(*(int *)*param_8 + 0x20))();
                      if (param_8[2] + local_8c + local_28 < iVar10) {
                        iVar10 = (**(code **)(*(int *)*param_8 + 0x2c))();
                        if ((iVar10 <= param_8[1] + iVar9) || (param_8[2] + local_8c + local_28 < 0)
                           ) break;
                        if (-1 < param_8[1] + iVar9) {
                          uVar5 = FUN_0043b8dc(*param_8);
                          uVar5 = FUN_00436e38(uVar5,param_8[1] + iVar9,
                                               param_8[2] + local_8c + local_28);
                          local_60 = (undefined1 *)(local_14 + iVar9 * 4);
                          local_34._0_1_ = (char)uVar5;
                          local_60[2] = (char)local_34;
                          local_34._1_1_ = (char)((uint)uVar5 >> 8);
                          local_60[1] = local_34._1_1_;
                          local_34._2_1_ = (char)((uint)uVar5 >> 0x10);
                          *local_60 = local_34._2_1_;
                          local_34 = uVar5;
                          goto LAB_00513dbe;
                        }
                      }
                    }
                    else {
                      local_3a = (byte)((int)((local_38 >> 0x18) * (100 - param_5)) / 100);
                      local_39 = (undefined1)
                                 (((local_38 >> 0x10 & 0xff) + (local_38 >> 8 & 0xff) +
                                  (local_38 & 0xff)) / 3);
                      local_5c = (byte *)(local_14 + iVar9 * 4);
                      FUN_00403500();
                      uVar8 = FUN_0043da94();
                      iVar10 = FUN_004063fc(uVar8 - local_5c[2],
                                            extraout_EDX_02 - (uint)(uVar8 < local_5c[2]));
                      local_5c[2] = (byte)((uint)local_5c[2] * 0x100 + iVar10 >> 8);
                      FUN_00403500();
                      uVar8 = FUN_0043da94();
                      iVar10 = FUN_004063fc(uVar8 - local_5c[1],
                                            extraout_EDX_03 - (uint)(uVar8 < local_5c[1]));
                      local_5c[1] = (byte)((uint)local_5c[1] * 0x100 + iVar10 >> 8);
                      FUN_00403500();
                      uVar8 = FUN_0043da94();
                      iVar10 = FUN_004063fc(uVar8 - *local_5c,
                                            extraout_EDX_04 - (uint)(uVar8 < *local_5c));
                      *local_5c = (byte)((uint)*local_5c * 0x100 + iVar10 >> 8);
LAB_00513dbe:
                      iVar9 = iVar9 + 1;
                      iVar7 = iVar7 + 1;
                    }
                    iVar11 = iVar11 + -1;
                  } while (iVar11 != 0);
                }
                local_28 = local_28 + 1;
                local_58 = local_58 + -1;
              } while (local_58 != 0);
              local_58 = 0;
            }
            if (param_4 != '\0') {
              iVar7 = (**(code **)(*local_8 + 0x20))();
              iVar7 = iVar7 - local_84;
              uVar8 = (**(code **)(*param_9 + 0x20))();
              iVar9 = (int)uVar8 >> 1;
              if (iVar9 < 0) {
                iVar9 = iVar9 + (uint)((uVar8 & 1) != 0);
              }
              local_2c = FUN_0043da8c(iVar9 + -1,iVar7 + -1);
              uVar8 = (**(code **)(*param_9 + 0x20))();
              iVar7 = (int)uVar8 >> 1;
              if (iVar7 < 0) {
                iVar7 = iVar7 + (uint)((uVar8 & 1) != 0);
              }
              local_34 = CONCAT13((char)(0xff / (longlong)iVar7),(undefined3)local_34);
              local_34 = CONCAT31(local_34._1_3_,0xff);
              if (0 < local_2c) {
                local_58 = local_2c;
                local_28 = 1;
                do {
                  local_18 = ((local_94 - local_28) + -1) * local_20 + local_10;
                  local_14 = (local_84 + local_28) * local_1c + local_c;
                  if (-1 < local_30) {
                    iVar11 = local_30 + 1;
                    iVar7 = local_a0;
                    iVar9 = local_90;
                    do {
                      uVar8 = *(uint *)(local_18 + iVar7 * 4);
                      if (uVar8 != 0xff00ff) {
                        local_38._3_1_ = (byte)(uVar8 >> 0x18);
                        if (param_5 == 0) {
                          local_3a = (byte)(((int)((uint)local_38._3_1_ * (local_2c - local_28)) /
                                            local_2c) * (local_34 & 0xff) >> 9);
                        }
                        else {
                          local_3a = (byte)((int)((((int)((uint)local_38._3_1_ *
                                                         (local_2c - local_28)) / local_2c) *
                                                   (local_34 & 0xff) >> 9) * (100 - param_5)) / 100)
                          ;
                        }
                        local_39 = (undefined1)
                                   (((uVar8 >> 0x10 & 0xff) + (uVar8 >> 8 & 0xff) + (uVar8 & 0xff))
                                   / 3);
                        local_70 = (byte *)(local_14 + iVar9 * 4);
                        local_38 = uVar8;
                        FUN_00403500();
                        uVar8 = FUN_0043da94();
                        iVar10 = FUN_004063fc(uVar8 - local_70[2],
                                              extraout_EDX_11 - (uint)(uVar8 < local_70[2]));
                        local_70[2] = (byte)((uint)local_70[2] * 0x100 + iVar10 >> 8);
                        FUN_00403500();
                        uVar8 = FUN_0043da94();
                        iVar10 = FUN_004063fc(uVar8 - local_70[1],
                                              extraout_EDX_12 - (uint)(uVar8 < local_70[1]));
                        local_70[1] = (byte)((uint)local_70[1] * 0x100 + iVar10 >> 8);
                        FUN_00403500();
                        uVar8 = FUN_0043da94();
                        iVar10 = FUN_004063fc(uVar8 - *local_70,
                                              extraout_EDX_13 - (uint)(uVar8 < *local_70));
                        *local_70 = (byte)((uint)*local_70 * 0x100 + iVar10 >> 8);
                      }
                      iVar9 = iVar9 + 1;
                      iVar7 = iVar7 + 1;
                      iVar11 = iVar11 + -1;
                    } while (iVar11 != 0);
                  }
                  cVar3 = (char)local_34 - local_34._3_1_;
                  local_34 = CONCAT31(local_34._1_3_,cVar3);
                  local_28 = local_28 + 1;
                  local_58 = local_58 + -1;
                } while (local_58 != 0);
              }
            }
          }
        }
      }
    }
  }
  return;
}

