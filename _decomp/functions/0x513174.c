// rea decompile_all
// name: FUN_00513174
// address: 0x513174
// body: available
// range: 0x513174-0x5135c3 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


byte * FUN_00513174(byte *param_1,int *param_2,int *param_3,char param_4,byte *param_5,int *param_6)

{
  byte bVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  byte *pbVar6;
  uint uVar7;
  int iVar8;
  int local_58;
  int local_54;
  int iStack_50;
  int iStack_4c;
  byte *local_48;
  int local_44;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  byte *local_38;
  undefined4 local_34;
  undefined4 local_30;
  byte *local_2c;
  byte *local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  int local_8;
  
  local_58 = *param_2;
  local_54 = param_2[1];
  iStack_50 = param_2[2];
  iStack_4c = param_2[3];
  local_48 = *(byte **)param_1;
  local_44 = *(int *)(param_1 + 4);
  uStack_40 = *(undefined4 *)(param_1 + 8);
  uStack_3c = *(undefined4 *)(param_1 + 0xc);
  if (param_6 != (int *)0x0) {
    uVar3 = FUN_0055aa68(&local_58,0);
    uVar4 = FUN_0055aa68(&local_48,0);
    uVar3 = FUN_0043da8c(uVar4,uVar3);
    iVar5 = (**(code **)(*param_3 + 0x20))();
    uVar3 = FUN_0043da8c(uVar3,iVar5 - local_44);
    iVar5 = (**(code **)(*param_6 + 0x20))();
    iVar5 = FUN_0043da8c(uVar3,iVar5 - local_54);
    pbVar6 = (byte *)(iVar5 + -1);
    param_1 = pbVar6;
    if (-1 < (int)pbVar6) {
      uVar3 = FUN_0055aa54(&local_58,0);
      uVar4 = FUN_0055aa54(&local_48,0);
      local_28 = (byte *)FUN_0043da8c(uVar4,uVar3);
      iVar5 = (**(code **)(*param_3 + 0x2c))();
      local_28 = (byte *)FUN_0043da8c(local_28,iVar5 - (int)local_48);
      iVar5 = (**(code **)(*param_6 + 0x2c))();
      iVar5 = FUN_0043da8c(local_28,iVar5 - local_58);
      param_1 = (byte *)(iVar5 + -1);
      if (-1 < (int)param_1) {
        local_28 = param_1;
        if ((int)local_48 < local_58) {
          if ((int)local_48 < 0) {
            local_58 = local_58 - (int)local_48;
            local_28 = param_1 + (int)local_48;
            local_48 = (byte *)0x0;
          }
        }
        else if (local_58 < 0) {
          local_48 = local_48 + -local_58;
          local_28 = param_1 + local_58;
          local_58 = 0;
        }
        if (local_44 < local_54) {
          if (local_44 < 0) {
            local_54 = local_54 - local_44;
            pbVar6 = pbVar6 + local_44;
            local_44 = 0;
          }
        }
        else if (local_54 < 0) {
          local_44 = local_44 - local_54;
          pbVar6 = pbVar6 + local_54;
          local_54 = 0;
        }
        param_1 = (byte *)FUN_0050b4d0(param_6,&local_c,&local_1c);
        if (((char)param_1 != '\0') &&
           (param_1 = (byte *)FUN_0050b4d0(param_3,&local_8,&local_18), (char)param_1 != '\0')) {
          param_1 = param_5;
          if (param_5[0x20] == 0) {
            if (-1 < (int)pbVar6) {
              local_38 = pbVar6 + 1;
              local_24 = 0;
              do {
                iVar5 = (local_54 + local_24) * local_1c + local_c;
                local_2c = local_48;
                param_1 = local_48;
                if (-1 < (int)local_28) {
                  pbVar6 = local_28 + 1;
                  iVar8 = local_58;
                  do {
                    param_1 = (byte *)((local_44 + local_24) * local_18 + local_8 +
                                      (int)local_2c * 4);
                    param_1[2] = (byte)(((uint)*(byte *)(iVar5 + 2 + iVar8 * 4) - (uint)param_1[2])
                                        * (uint)*(byte *)(iVar5 + 3 + iVar8 * 4) +
                                        (uint)param_1[2] * 0x100 >> 8);
                    param_1[1] = (byte)(((uint)*(byte *)(iVar5 + 1 + iVar8 * 4) - (uint)param_1[1])
                                        * (uint)*(byte *)(iVar5 + 3 + iVar8 * 4) +
                                        (uint)param_1[1] * 0x100 >> 8);
                    *param_1 = (byte)(((uint)*(byte *)(iVar5 + iVar8 * 4) - (uint)*param_1) *
                                      (uint)*(byte *)(iVar5 + 3 + iVar8 * 4) +
                                      (uint)*param_1 * 0x100 >> 8);
                    bVar1 = *(byte *)(iVar5 + 3 + iVar8 * 4);
                    if (bVar1 != 0) {
                      param_1[3] = param_1[3] + (char)((0xff - (uint)param_1[3]) * (uint)bVar1 >> 8)
                      ;
                    }
                    local_2c = local_2c + 1;
                    iVar8 = iVar8 + 1;
                    pbVar6 = pbVar6 + -1;
                  } while (pbVar6 != (byte *)0x0);
                }
                local_24 = local_24 + 1;
                local_38 = local_38 + -1;
              } while (local_38 != (byte *)0x0);
            }
          }
          else if (-1 < (int)pbVar6) {
            local_38 = pbVar6 + 1;
            local_24 = 0;
            do {
              local_14 = (local_54 + local_24) * local_1c + local_c;
              local_10 = (local_44 + local_24) * local_18 + local_8;
              local_2c = local_48;
              iVar5 = local_58 + -1;
              param_1 = local_48;
              if (-1 < (int)local_28) {
                pbVar6 = local_28 + 1;
                local_20 = 0;
                do {
                  iVar5 = iVar5 + 1;
                  uVar2 = *(uint *)(local_14 + iVar5 * 4);
                  if (uVar2 == 0xff00ff) {
                    param_1 = (byte *)0xff00ff;
                    if (param_4 == '\0') goto LAB_005135a2;
                    local_34 = uVar2;
                    param_1 = (byte *)(**(code **)(**(int **)param_5 + 0x20))();
                    if (*(int *)(param_5 + 8) + local_44 + local_24 < (int)param_1) {
                      param_1 = (byte *)(**(code **)(**(int **)param_5 + 0x2c))();
                      if ((((int)(local_48 + local_20 + *(int *)(param_5 + 4)) < (int)param_1) &&
                          (param_1 = (byte *)(*(int *)(param_5 + 8) + local_44 + local_24),
                          -1 < (int)param_1)) &&
                         (param_1 = param_5, -1 < (int)(local_2c + *(int *)(param_5 + 4)))) {
                        uVar3 = FUN_00522d20(*(undefined4 *)param_5,
                                             local_48 + local_20 + *(int *)(param_5 + 4),
                                             *(int *)(param_5 + 8) + local_44 + local_24);
                        param_1 = (byte *)(local_10 + (int)local_2c * 4);
                        local_30._0_1_ = (byte)uVar3;
                        param_1[2] = (byte)local_30;
                        local_30._1_1_ = (byte)((uint)uVar3 >> 8);
                        param_1[1] = local_30._1_1_;
                        local_30._2_1_ = (byte)((uint)uVar3 >> 0x10);
                        *param_1 = local_30._2_1_;
                        param_1[3] = 0xff;
                        local_30 = uVar3;
                        goto LAB_005135a2;
                      }
                    }
                  }
                  else {
                    param_1 = (byte *)(local_10 + (int)local_2c * 4);
                    local_34._3_1_ = (byte)(uVar2 >> 0x18);
                    uVar7 = (uint)local_34._3_1_;
                    param_1[2] = (byte)(((uVar2 >> 0x10 & 0xff) - (uint)param_1[2]) * uVar7 +
                                        (uint)param_1[2] * 0x100 >> 8);
                    param_1[1] = (byte)(((uVar2 >> 8 & 0xff) - (uint)param_1[1]) * uVar7 +
                                        (uint)param_1[1] * 0x100 >> 8);
                    *param_1 = (byte)(((uVar2 & 0xff) - (uint)*param_1) * uVar7 +
                                      (uint)*param_1 * 0x100 >> 8);
                    if (local_34._3_1_ != 0) {
                      param_1[3] = param_1[3] + (char)((0xff - (uint)param_1[3]) * uVar7 >> 8);
                    }
LAB_005135a2:
                    local_2c = local_2c + 1;
                  }
                  local_20 = local_20 + 1;
                  pbVar6 = pbVar6 + -1;
                } while (pbVar6 != (byte *)0x0);
              }
              local_24 = local_24 + 1;
              local_38 = local_38 + -1;
            } while (local_38 != (byte *)0x0);
          }
        }
      }
    }
  }
  return param_1;
}

