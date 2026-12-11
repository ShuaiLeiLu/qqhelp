// rea decompile_all
// name: FUN_00514cbc
// address: 0x514cbc
// body: available
// range: 0x514cbc-0x515361 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00514cbc(int *param_1,int *param_2,int *param_3,int param_4,char param_5,
                 undefined4 *param_6,int *param_7)

{
  byte *pbVar1;
  byte *pbVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  undefined4 uVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int local_78;
  int local_74;
  int local_68;
  int local_64;
  int local_48;
  undefined4 local_44;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  int local_8;
  
  local_78 = *param_2;
  local_74 = param_2[1];
  iVar5 = param_2[2];
  local_68 = *param_1;
  local_64 = param_1[1];
  local_2c = param_1[2];
  local_48 = param_1[3] - local_64;
  if (param_2[3] - local_74 < local_48) {
    local_48 = param_2[3] - local_74;
  }
  iVar4 = (**(code **)(*param_3 + 0x20))();
  if (iVar4 - local_64 < local_48) {
    local_48 = (**(code **)(*param_3 + 0x20))();
    local_48 = local_48 - local_64;
  }
  iVar4 = (**(code **)(*param_7 + 0x20))();
  if (iVar4 - local_74 < local_48) {
    local_48 = (**(code **)(*param_7 + 0x20))();
    local_48 = local_48 - local_74;
  }
  local_48 = local_48 + -1;
  if (-1 < local_48) {
    local_2c = local_2c - local_68;
    if (iVar5 - local_78 < local_2c) {
      local_2c = iVar5 - local_78;
    }
    iVar5 = (**(code **)(*param_3 + 0x2c))();
    if (iVar5 - local_68 < local_2c) {
      local_2c = (**(code **)(*param_3 + 0x2c))();
      local_2c = local_2c - local_68;
    }
    iVar5 = (**(code **)(*param_7 + 0x2c))();
    if (iVar5 - local_78 < local_2c) {
      local_2c = (**(code **)(*param_7 + 0x2c))();
      local_2c = local_2c - local_78;
    }
    local_2c = local_2c + -1;
    if (-1 < local_2c) {
      if (local_68 < local_78) {
        if (local_68 < 0) {
          local_78 = local_78 - local_68;
          local_2c = local_2c + local_68;
          local_68 = 0;
        }
      }
      else if (local_78 < 0) {
        local_68 = local_68 - local_78;
        local_2c = local_2c + local_78;
        local_78 = 0;
      }
      if (local_64 < local_74) {
        if (local_64 < 0) {
          local_74 = local_74 - local_64;
          local_48 = local_48 + local_64;
          local_64 = 0;
        }
      }
      else if (local_74 < 0) {
        local_64 = local_64 - local_74;
        local_48 = local_48 + local_74;
        local_74 = 0;
      }
      PTR_DAT_00787748[3] = 0;
      local_44 = CONCAT31(CONCAT21(CONCAT11(*(undefined1 *)((int)param_6 + 0xf),
                                            *(undefined1 *)(param_6 + 3)),
                                   *(undefined1 *)((int)param_6 + 0xd)),
                          *(undefined1 *)((int)param_6 + 0xe));
      uVar6 = *(int *)(param_4 + 0x18) - *(int *)(param_4 + 0x10);
      iVar5 = (int)uVar6 >> 1;
      if (iVar5 < 0) {
        iVar5 = iVar5 + (uint)((uVar6 & 1) != 0);
      }
      iVar4 = (**(code **)(*param_7 + 0x20))();
      iVar5 = FUN_0043da8c(local_74 + iVar5,(iVar4 - local_48) + -1);
      iVar4 = param_6[1] + local_68;
      cVar3 = FUN_0050b4d0(param_7,&local_8,&local_1c);
      if ((cVar3 != '\0') && (cVar3 = FUN_0050b4d0(param_3,&local_14,&local_20), cVar3 != '\0')) {
        if (*(char *)(param_6 + 8) == '\0') {
          if (param_5 == '\0') {
            if (-1 < local_48) {
              local_48 = local_48 + 1;
              local_28 = 0;
              do {
                iVar4 = (iVar5 + local_28) * local_1c + local_8;
                if (-1 < local_2c) {
                  iVar12 = local_2c + 1;
                  iVar7 = local_78;
                  iVar9 = local_68;
                  do {
                    pbVar1 = (byte *)((local_64 + local_28) * local_20 + local_14 + iVar9 * 4);
                    pbVar2 = (byte *)((local_74 + local_28) * local_1c + local_8 + iVar7 * 4);
                    if (*(int *)pbVar2 != 0xff00ff) {
                      pbVar1[2] = (byte)(((uint)pbVar1[2] - (uint)pbVar2[2]) *
                                         (uint)*(byte *)(iVar4 + 2 + iVar7 * 4) +
                                         (uint)pbVar2[2] * 0x100 >> 8);
                      pbVar1[1] = (byte)(((uint)pbVar1[1] - (uint)pbVar2[1]) *
                                         (uint)*(byte *)(iVar4 + 1 + iVar7 * 4) +
                                         (uint)pbVar2[1] * 0x100 >> 8);
                      *pbVar1 = (byte)(((uint)*pbVar1 - (uint)*pbVar2) *
                                       (uint)*(byte *)(iVar4 + iVar7 * 4) + (uint)*pbVar2 * 0x100 >>
                                      8);
                    }
                    iVar9 = iVar9 + 1;
                    iVar7 = iVar7 + 1;
                    iVar12 = iVar12 + -1;
                  } while (iVar12 != 0);
                }
                local_28 = local_28 + 1;
                local_48 = local_48 + -1;
              } while (local_48 != 0);
            }
          }
          else if (-1 < local_48) {
            local_48 = local_48 + 1;
            local_28 = 0;
            do {
              iVar4 = (local_64 + local_28) * local_20 + local_14;
              iVar7 = (iVar5 + local_28) * local_1c + local_8;
              if (-1 < local_2c) {
                iVar10 = local_2c + 1;
                iVar9 = local_78;
                iVar12 = local_68;
                do {
                  pbVar1 = (byte *)((local_74 + local_28) * local_1c + local_8 + iVar9 * 4);
                  pbVar2 = (byte *)(iVar4 + iVar12 * 4);
                  if (*(int *)pbVar1 == 0xff00ff) {
                    *(undefined4 *)(iVar4 + iVar12 * 4) = local_44;
                  }
                  else {
                    pbVar2[2] = (byte)(((uint)pbVar2[2] - (uint)pbVar1[2]) *
                                       (uint)*(byte *)(iVar7 + 2 + iVar9 * 4) +
                                       (uint)pbVar1[2] * 0x100 >> 8);
                    pbVar2[1] = (byte)(((uint)pbVar2[1] - (uint)pbVar1[1]) *
                                       (uint)*(byte *)(iVar7 + 1 + iVar9 * 4) +
                                       (uint)pbVar1[1] * 0x100 >> 8);
                    *pbVar2 = (byte)(((uint)*pbVar2 - (uint)*pbVar1) *
                                     (uint)*(byte *)(iVar7 + iVar9 * 4) + (uint)*pbVar1 * 0x100 >> 8
                                    );
                  }
                  iVar12 = iVar12 + 1;
                  iVar9 = iVar9 + 1;
                  iVar10 = iVar10 + -1;
                } while (iVar10 != 0);
              }
              local_28 = local_28 + 1;
              local_48 = local_48 + -1;
            } while (local_48 != 0);
          }
        }
        else {
          iVar7 = (**(code **)(*(int *)*param_6 + 0x20))();
          iVar9 = (**(code **)(*(int *)*param_6 + 0x2c))();
          if (param_5 == '\0') {
            if (-1 < local_48) {
              local_48 = local_48 + 1;
              local_28 = 0;
              do {
                iVar4 = (iVar5 + local_28) * local_1c + local_8;
                if (-1 < local_2c) {
                  iVar12 = local_2c + 1;
                  iVar7 = local_78;
                  iVar9 = local_68;
                  do {
                    pbVar1 = (byte *)((local_64 + local_28) * local_20 + local_14 + iVar9 * 4);
                    pbVar2 = (byte *)((local_74 + local_28) * local_1c + local_8 + iVar7 * 4);
                    pbVar1[2] = (byte)(((uint)pbVar1[2] - (uint)pbVar2[2]) *
                                       (uint)*(byte *)(iVar4 + 2 + iVar7 * 4) +
                                       (uint)pbVar2[2] * 0x100 >> 8);
                    pbVar1[1] = (byte)(((uint)pbVar1[1] - (uint)pbVar2[1]) *
                                       (uint)*(byte *)(iVar4 + 1 + iVar7 * 4) +
                                       (uint)pbVar2[1] * 0x100 >> 8);
                    *pbVar1 = (byte)(((uint)*pbVar1 - (uint)*pbVar2) *
                                     (uint)*(byte *)(iVar4 + iVar7 * 4) + (uint)*pbVar2 * 0x100 >> 8
                                    );
                    pbVar1[3] = 0xff;
                    iVar9 = iVar9 + 1;
                    iVar7 = iVar7 + 1;
                    iVar12 = iVar12 + -1;
                  } while (iVar12 != 0);
                }
                local_28 = local_28 + 1;
                local_48 = local_48 + -1;
              } while (local_48 != 0);
            }
          }
          else if (-1 < local_48) {
            local_48 = local_48 + 1;
            local_28 = 0;
            do {
              local_c = (local_74 + local_28) * local_1c + local_8;
              local_18 = (local_64 + local_28) * local_20 + local_14;
              local_10 = (iVar5 + local_28) * local_1c + local_8;
              if (-1 < local_2c) {
                iVar11 = local_2c + 1;
                local_24 = 0;
                iVar12 = local_78;
                iVar10 = local_68;
                do {
                  pbVar1 = (byte *)(local_18 + iVar10 * 4);
                  pbVar2 = (byte *)(local_c + iVar12 * 4);
                  pbVar1[3] = 0xff;
                  if (*(int *)pbVar2 == 0xff00ff) {
                    if (param_6[2] + local_64 + local_28 < iVar7) {
                      if ((iVar9 <= iVar4 + local_24) || (param_6[2] + local_64 + local_28 < 0))
                      break;
                      if (-local_24 == iVar4 || -iVar4 < local_24) {
                        uVar8 = FUN_00522d20(*param_6,iVar4 + local_24,
                                             param_6[2] + local_64 + local_28);
                        *(undefined4 *)pbVar1 = uVar8;
                        goto LAB_00515246;
                      }
                    }
                  }
                  else {
                    pbVar1[2] = (byte)(((uint)pbVar1[2] - (uint)pbVar2[2]) *
                                       (uint)*(byte *)(local_10 + 2 + iVar12 * 4) +
                                       (uint)pbVar2[2] * 0x100 >> 8);
                    pbVar1[1] = (byte)(((uint)pbVar1[1] - (uint)pbVar2[1]) *
                                       (uint)*(byte *)(local_10 + 1 + iVar12 * 4) +
                                       (uint)pbVar2[1] * 0x100 >> 8);
                    *pbVar1 = (byte)(((uint)*pbVar1 - (uint)*pbVar2) *
                                     (uint)*(byte *)(local_10 + iVar12 * 4) + (uint)*pbVar2 * 0x100
                                    >> 8);
LAB_00515246:
                    iVar10 = iVar10 + 1;
                    iVar12 = iVar12 + 1;
                  }
                  local_24 = local_24 + 1;
                  iVar11 = iVar11 + -1;
                } while (iVar11 != 0);
              }
              local_28 = local_28 + 1;
              local_48 = local_48 + -1;
            } while (local_48 != 0);
          }
        }
      }
    }
  }
  return;
}

