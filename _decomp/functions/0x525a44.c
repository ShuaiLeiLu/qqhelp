// rea decompile_all
// name: FUN_00525a44
// address: 0x525a44
// body: available
// range: 0x525a44-0x525eca inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00525a44(int *param_1,int *param_2,int *param_3,int param_4,int param_5,int *param_6,
                 int *param_7)

{
  byte *pbVar1;
  char cVar2;
  byte bVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  int local_6c;
  int local_68;
  int local_5c;
  int local_58;
  int local_4c;
  int local_48;
  int local_34;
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
  
  local_6c = *param_2;
  local_68 = param_2[1];
  iVar5 = param_2[2];
  local_5c = *param_1;
  local_58 = param_1[1];
  local_30 = param_1[2];
  local_48 = param_1[3] - local_58;
  if (param_2[3] - local_68 < local_48) {
    local_48 = param_2[3] - local_68;
  }
  local_8 = param_3;
  iVar4 = (**(code **)(*param_3 + 0x20))();
  if (iVar4 - local_58 < local_48) {
    local_48 = (**(code **)(*local_8 + 0x20))();
    local_48 = local_48 - local_58;
  }
  iVar4 = (**(code **)(*param_7 + 0x20))();
  if (iVar4 - local_68 < local_48) {
    local_48 = (**(code **)(*param_7 + 0x20))();
    local_48 = local_48 - local_68;
  }
  local_48 = local_48 + -1;
  if (-1 < local_48) {
    local_30 = local_30 - local_5c;
    if (iVar5 - local_6c < local_30) {
      local_30 = iVar5 - local_6c;
    }
    iVar5 = (**(code **)(*local_8 + 0x2c))();
    if (iVar5 - local_5c < local_30) {
      local_30 = (**(code **)(*local_8 + 0x2c))();
      local_30 = local_30 - local_5c;
    }
    iVar5 = (**(code **)(*param_7 + 0x2c))();
    if (iVar5 - local_6c < local_30) {
      local_30 = (**(code **)(*param_7 + 0x2c))();
      local_30 = local_30 - local_6c;
    }
    local_30 = local_30 + -1;
    if (-1 < local_30) {
      if (local_5c < local_6c) {
        if (local_5c < 0) {
          local_6c = local_6c - local_5c;
          local_30 = local_30 + local_5c;
          local_5c = 0;
        }
      }
      else if (local_6c < 0) {
        local_5c = local_5c - local_6c;
        local_30 = local_30 + local_6c;
        local_6c = 0;
      }
      if (local_58 < local_68) {
        if (local_58 < 0) {
          local_68 = local_68 - local_58;
          local_48 = local_48 + local_58;
          local_58 = 0;
        }
      }
      else if (local_68 < 0) {
        local_58 = local_58 - local_68;
        local_48 = local_48 + local_68;
        local_68 = 0;
      }
      PTR_DAT_00787748[3] = 0;
      uVar6 = *(int *)(param_5 + 0x18) - *(int *)(param_5 + 0x10);
      iVar5 = (int)uVar6 >> 1;
      if (iVar5 < 0) {
        iVar5 = iVar5 + (uint)((uVar6 & 1) != 0);
      }
      iVar4 = (**(code **)(*param_7 + 0x20))();
      iVar5 = FUN_0043da8c(local_68 + iVar5,(iVar4 - local_48) + -1);
      cVar2 = FUN_0050b4d0(param_7,&local_c,&local_24);
      if ((cVar2 != '\0') && (cVar2 = FUN_0050b4d0(local_8,&local_10,&local_28), cVar2 != '\0')) {
        if (((char)param_6[8] == '\0') || (*param_6 == 0)) {
          if (-1 < local_48) {
            local_48 = local_48 + 1;
            local_2c = 0;
            do {
              local_14 = (local_68 + local_2c) * local_24 + local_c;
              local_18 = (local_58 + local_2c) * local_28 + local_10;
              local_1c = (iVar5 + local_2c) * local_24 + local_c;
              local_34 = local_5c;
              if (-1 < local_30) {
                local_4c = local_30 + 1;
                iVar4 = local_6c;
                do {
                  uVar6 = *(uint *)(local_14 + iVar4 * 4);
                  pbVar1 = (byte *)(local_18 + local_34 * 4);
                  if (uVar6 == 0xff00ff) {
                    pbVar1[3] = 0;
                  }
                  else {
                    uVar7 = (0xff - (uint)*(byte *)(local_1c + 2 + iVar4 * 4)) * param_4 >> 8;
                    iVar8 = 0xff - uVar7;
                    pbVar1[2] = (byte)((uint)pbVar1[2] * iVar8 + (uVar6 >> 0x10 & 0xff) * uVar7 >> 8
                                      );
                    pbVar1[1] = (byte)((uint)pbVar1[1] * iVar8 + (uVar6 >> 8 & 0xff) * uVar7 >> 8);
                    *pbVar1 = (byte)((uint)*pbVar1 * iVar8 + (uVar6 & 0xff) * uVar7 >> 8);
                    if (pbVar1[3] == 0) {
                      pbVar1[3] = -*(char *)(local_1c + 2 + iVar4 * 4) - 1;
                    }
                    else if (pbVar1[3] != 0xff) {
                      bVar3 = FUN_0043db50(pbVar1[3],
                                           0xff - (uint)*(byte *)(local_1c + 2 + iVar4 * 4));
                      pbVar1[3] = bVar3;
                    }
                  }
                  local_34 = local_34 + 1;
                  iVar4 = iVar4 + 1;
                  local_4c = local_4c + -1;
                } while (local_4c != 0);
              }
              local_2c = local_2c + 1;
              local_48 = local_48 + -1;
            } while (local_48 != 0);
          }
        }
        else {
          iVar4 = (**(code **)(*(int *)*param_6 + 0x20))();
          if (iVar4 <= local_48) {
            local_48 = (**(code **)(*(int *)*param_6 + 0x20))();
            local_48 = local_48 + -1;
          }
          if (-1 < local_48) {
            local_48 = local_48 + 1;
            local_2c = 0;
            do {
              local_14 = (local_68 + local_2c) * local_24 + local_c;
              local_18 = (local_58 + local_2c) * local_28 + local_10;
              local_1c = (iVar5 + local_2c) * local_24 + local_c;
              local_20 = FUN_0043ba4c(*param_6,local_58 + local_2c + param_6[2]);
              local_34 = local_5c;
              if (-1 < local_30) {
                local_4c = local_30 + 1;
                iVar4 = local_6c;
                do {
                  uVar6 = *(uint *)(local_14 + iVar4 * 4);
                  if (uVar6 == 0xff00ff) {
                    *(undefined4 *)(local_18 + local_34 * 4) =
                         *(undefined4 *)(local_20 + (param_6[1] + local_34) * 4);
                  }
                  else {
                    pbVar1 = (byte *)(local_18 + local_34 * 4);
                    uVar7 = (0xff - (uint)*(byte *)(local_1c + 2 + iVar4 * 4)) * param_4 >> 8;
                    iVar8 = 0xff - uVar7;
                    pbVar1[2] = (byte)((uint)pbVar1[2] * iVar8 + (uVar6 >> 0x10 & 0xff) * uVar7 >> 8
                                      );
                    pbVar1[1] = (byte)((uint)pbVar1[1] * iVar8 + (uVar6 >> 8 & 0xff) * uVar7 >> 8);
                    *pbVar1 = (byte)((uint)*pbVar1 * iVar8 + (uVar6 & 0xff) * uVar7 >> 8);
                    if (pbVar1[3] == 0) {
                      pbVar1[3] = -*(char *)(local_1c + 2 + iVar4 * 4) - 1;
                    }
                    else if (pbVar1[3] != 0xff) {
                      bVar3 = FUN_0043db50(pbVar1[3],
                                           0xff - (uint)*(byte *)(local_1c + 2 + iVar4 * 4));
                      pbVar1[3] = bVar3;
                    }
                  }
                  local_34 = local_34 + 1;
                  iVar4 = iVar4 + 1;
                  local_4c = local_4c + -1;
                } while (local_4c != 0);
              }
              local_2c = local_2c + 1;
              local_48 = local_48 + -1;
            } while (local_48 != 0);
          }
        }
      }
    }
  }
  return;
}

