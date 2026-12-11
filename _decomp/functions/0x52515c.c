// rea decompile_all
// name: FUN_0052515c
// address: 0x52515c
// body: available
// range: 0x52515c-0x5255da inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int * FUN_0052515c(int *param_1,int *param_2,int *param_3,int param_4,int *param_5)

{
  byte *pbVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  int *piVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int local_54;
  int local_50;
  int iStack_4c;
  int iStack_48;
  int local_44;
  int local_40;
  int iStack_3c;
  int iStack_38;
  int local_34;
  undefined4 local_30;
  int *local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int *local_18;
  int local_14;
  int local_10;
  int local_c;
  int local_8;
  
  local_54 = *param_2;
  local_50 = param_2[1];
  iStack_4c = param_2[2];
  iStack_48 = param_2[3];
  local_44 = *param_1;
  local_40 = param_1[1];
  iStack_3c = param_1[2];
  iStack_38 = param_1[3];
  if (*(int *)(param_4 + 0x28) != 0) {
    uVar2 = FUN_0055aa68(&local_54,0);
    uVar3 = FUN_0055aa68(&local_44,0);
    uVar2 = FUN_0043da8c(uVar3,uVar2);
    iVar4 = (**(code **)(*param_3 + 0x20))();
    uVar2 = FUN_0043da8c(uVar2,iVar4 - local_40);
    iVar4 = (**(code **)(**(int **)(*(int *)(param_4 + 0x28) + 0x7a80) + 0x20))();
    iVar4 = FUN_0043da8c(uVar2,iVar4 - local_50);
    piVar5 = (int *)(iVar4 + -1);
    param_1 = piVar5;
    if (-1 < (int)piVar5) {
      uVar2 = FUN_0055aa54(&local_54,0);
      uVar3 = FUN_0055aa54(&local_44,0);
      local_2c = (int *)FUN_0043da8c(uVar3,uVar2);
      iVar4 = (**(code **)(*param_3 + 0x2c))();
      local_2c = (int *)FUN_0043da8c(local_2c,iVar4 - local_44);
      iVar4 = (**(code **)(**(int **)(*(int *)(param_4 + 0x28) + 0x7a80) + 0x2c))();
      iVar4 = FUN_0043da8c(local_2c,iVar4 - local_54);
      param_1 = (int *)(iVar4 + -1);
      if (-1 < (int)param_1) {
        local_2c = param_1;
        if (local_44 < local_54) {
          if (local_44 < 0) {
            local_54 = local_54 - local_44;
            local_2c = (int *)((int)param_1 + local_44);
            local_44 = 0;
          }
        }
        else if (local_54 < 0) {
          local_44 = local_44 - local_54;
          local_2c = (int *)((int)param_1 + local_54);
          local_54 = 0;
        }
        if (local_40 < local_50) {
          if (local_40 < 0) {
            local_50 = local_50 - local_40;
            piVar5 = (int *)((int)piVar5 + local_40);
            local_40 = 0;
          }
        }
        else if (local_50 < 0) {
          local_40 = local_40 - local_50;
          piVar5 = (int *)((int)piVar5 + local_50);
          local_50 = 0;
        }
        uVar6 = FUN_0055aa68(param_4 + 0xc,0);
        local_24 = (int)uVar6 >> 1;
        if (local_24 < 0) {
          local_24 = local_24 + (uint)((uVar6 & 1) != 0);
        }
        param_1 = (int *)FUN_0050b4d0(*(undefined4 *)(*(int *)(param_4 + 0x28) + 0x7a80),&local_8,
                                      &local_1c);
        if (((char)param_1 != '\0') &&
           (param_1 = (int *)FUN_0050b4d0(param_3,&local_c,&local_20), (char)param_1 != '\0')) {
          local_30 = FUN_005239a0(param_5[3]);
          param_1 = param_5;
          if ((char)param_5[8] == '\0') {
            if (-1 < (int)piVar5) {
              local_34 = (int)piVar5 + 1;
              local_28 = 0;
              do {
                iVar4 = (local_40 + local_28) * local_20 + local_c;
                iVar8 = (local_50 + local_28) * local_1c + local_8;
                piVar5 = (int *)((local_50 + local_24 + local_28) * local_1c + local_8);
                param_1 = piVar5;
                if (-1 < (int)local_2c) {
                  iVar10 = (int)local_2c + 1;
                  iVar9 = 0;
                  do {
                    iVar7 = local_54 + iVar9;
                    if (*(int *)(iVar8 + iVar7 * 4) == 0xff00ff) {
                      param_1 = param_5;
                      if (param_5[3] != 0xff00ff) {
                        param_1 = (int *)(local_44 + iVar9);
                        *(undefined4 *)(iVar4 + (int)param_1 * 4) = local_30;
                      }
                    }
                    else {
                      pbVar1 = (byte *)(iVar4 + (local_44 + iVar9) * 4);
                      pbVar1[2] = (byte)(((uint)pbVar1[2] - (uint)*(byte *)(iVar8 + 2 + iVar7 * 4))
                                         * (uint)*(byte *)((int)piVar5 + iVar7 * 4 + 2) +
                                         (uint)*(byte *)(iVar8 + 2 + iVar7 * 4) * 0x100 >> 8);
                      pbVar1[1] = (byte)(((uint)pbVar1[1] - (uint)*(byte *)(iVar8 + 1 + iVar7 * 4))
                                         * (uint)*(byte *)((int)piVar5 + iVar7 * 4 + 1) +
                                         (uint)*(byte *)(iVar8 + 1 + iVar7 * 4) * 0x100 >> 8);
                      param_1 = (int *)((uint)*(byte *)(iVar8 + iVar7 * 4) * 0x100);
                      *pbVar1 = (byte)((uint)(((uint)*pbVar1 - (uint)*(byte *)(iVar8 + iVar7 * 4)) *
                                              (uint)*(byte *)(piVar5 + iVar7) + (int)param_1) >> 8);
                    }
                    iVar9 = iVar9 + 1;
                    iVar10 = iVar10 + -1;
                  } while (iVar10 != 0);
                }
                local_28 = local_28 + 1;
                local_34 = local_34 + -1;
              } while (local_34 != 0);
            }
          }
          else if (-1 < (int)piVar5) {
            local_34 = (int)piVar5 + 1;
            local_28 = 0;
            do {
              local_14 = (local_40 + local_28) * local_20 + local_c;
              local_10 = (local_50 + local_28) * local_1c + local_8;
              param_1 = (int *)((local_50 + local_24 + local_28) * local_1c + local_8);
              if (-1 < (int)local_2c) {
                iVar8 = (int)local_2c + 1;
                iVar4 = 0;
                local_18 = param_1;
                do {
                  iVar9 = local_54 + iVar4;
                  if (*(int *)(local_10 + iVar9 * 4) == 0xff00ff) {
                    if (param_5[3] == 0xff00ff) {
                      param_1 = (int *)(**(code **)(*(int *)*param_5 + 0x20))();
                      if (param_5[2] + local_40 + local_28 < (int)param_1) {
                        param_1 = (int *)(**(code **)(*(int *)*param_5 + 0x2c))();
                        iVar9 = param_5[1] + local_44 + iVar4;
                        if ((int)param_1 <= iVar9) break;
                        param_1 = (int *)(param_5[2] + local_40 + local_28);
                        if ((-1 < (int)param_1) && (param_1 = param_5, -1 < iVar9)) {
                          param_1 = (int *)FUN_00522d20(*param_5,iVar9,
                                                        param_5[2] + local_40 + local_28);
                          *(int **)(local_14 + (local_44 + iVar4) * 4) = param_1;
                        }
                      }
                    }
                    else {
                      *(undefined4 *)(local_14 + (local_44 + iVar4) * 4) = local_30;
                      param_1 = (int *)(local_44 + iVar4);
                    }
                  }
                  else {
                    pbVar1 = (byte *)(local_14 + (local_44 + iVar4) * 4);
                    pbVar1[2] = (byte)(((uint)pbVar1[2] - (uint)*(byte *)(local_10 + 2 + iVar9 * 4))
                                       * (uint)*(byte *)((int)local_18 + iVar9 * 4 + 2) +
                                       (uint)*(byte *)(local_10 + 2 + iVar9 * 4) * 0x100 >> 8);
                    pbVar1[1] = (byte)(((uint)pbVar1[1] - (uint)*(byte *)(local_10 + 1 + iVar9 * 4))
                                       * (uint)*(byte *)((int)local_18 + iVar9 * 4 + 1) +
                                       (uint)*(byte *)(local_10 + 1 + iVar9 * 4) * 0x100 >> 8);
                    param_1 = (int *)((uint)*(byte *)(local_10 + iVar9 * 4) * 0x100);
                    *pbVar1 = (byte)((uint)(((uint)*pbVar1 - (uint)*(byte *)(local_10 + iVar9 * 4))
                                            * (uint)*(byte *)(local_18 + iVar9) + (int)param_1) >> 8
                                    );
                  }
                  iVar4 = iVar4 + 1;
                  iVar8 = iVar8 + -1;
                } while (iVar8 != 0);
              }
              local_28 = local_28 + 1;
              local_34 = local_34 + -1;
            } while (local_34 != 0);
          }
        }
      }
    }
  }
  return param_1;
}

