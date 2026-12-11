// rea decompile_all
// name: FUN_00512efc
// address: 0x512efc
// body: available
// range: 0x512efc-0x513173 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00512efc(int *param_1,int *param_2,uint param_3,int *param_4,int *param_5)

{
  byte *pbVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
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
  int local_20 [3];
  int local_14;
  int local_10;
  int local_c;
  int local_8;
  
  local_c = *param_4;
  local_8 = param_4[1];
  local_48 = *param_5;
  local_44 = param_5[1];
  local_40 = param_5[2];
  local_3c = param_5[3];
  if (local_c < 0) {
    local_48 = local_48 - local_c;
    local_c = 0;
  }
  if (local_8 < 0) {
    local_44 = local_44 - local_8;
    local_8 = 0;
  }
  if (local_48 < 0) {
    local_c = local_c - local_48;
    local_48 = 0;
    if (local_c < 0) {
      local_48 = -local_c;
      local_c = 0;
    }
  }
  if (local_44 < 0) {
    local_8 = local_8 - local_44;
    local_44 = 0;
    if (local_8 < 0) {
      local_44 = -local_8;
      local_8 = 0;
    }
  }
  if ((local_48 < local_40) && (local_44 < local_3c)) {
    iVar3 = (**(code **)(*param_1 + 0x2c))();
    if (local_c < iVar3) {
      iVar3 = (**(code **)(*param_1 + 0x20))();
      if (local_8 < iVar3) {
        iVar3 = (**(code **)(*param_2 + 0x2c))();
        if (local_48 < iVar3) {
          iVar3 = (**(code **)(*param_2 + 0x20))();
          if (local_44 < iVar3) {
            iVar3 = (**(code **)(*param_2 + 0x2c))();
            if (iVar3 < local_40) {
              local_40 = (**(code **)(*param_2 + 0x2c))();
            }
            iVar3 = (**(code **)(*param_2 + 0x20))();
            if (iVar3 <= local_3c) {
              local_3c = (**(code **)(*param_2 + 0x20))();
              local_3c = local_3c + -1;
            }
            iVar3 = FUN_0055aa54(&local_48,0);
            iVar3 = iVar3 + local_c;
            iVar4 = (**(code **)(*param_1 + 0x2c))();
            if (iVar4 <= iVar3) {
              iVar3 = (**(code **)(*param_1 + 0x2c))();
              local_40 = (iVar3 - local_c) + local_48 + -1;
            }
            iVar3 = FUN_0055aa68(&local_48,0);
            iVar3 = iVar3 + local_8;
            iVar4 = (**(code **)(*param_1 + 0x20))();
            if (iVar4 <= iVar3) {
              iVar3 = (**(code **)(*param_1 + 0x20))();
              local_3c = (iVar3 - local_8) + local_44 + -1;
            }
            local_30 = local_8;
            cVar2 = FUN_0050b4d0(param_2,&local_14,local_20);
            if (cVar2 != '\0') {
              cVar2 = FUN_0050b4d0(param_1,&local_10,&local_24);
              if (cVar2 != '\0') {
                if (local_44 <= local_3c) {
                  local_34 = (local_3c - local_44) + 1;
                  local_28 = local_44;
                  do {
                    iVar3 = local_20[0] * local_28 + local_14;
                    local_2c = local_c;
                    if (local_48 <= local_40) {
                      local_38 = (local_40 - local_48) + 1;
                      iVar4 = local_48;
                      do {
                        pbVar1 = (byte *)(local_24 * local_30 + local_10 + local_2c * 4);
                        uVar5 = param_3 & 0xff;
                        pbVar1[2] = (byte)(((uint)pbVar1[2] - (uint)*(byte *)(iVar3 + 2 + iVar4 * 4)
                                           ) * uVar5 +
                                           (uint)*(byte *)(iVar3 + 2 + iVar4 * 4) * 0x100 >> 8);
                        pbVar1[1] = (byte)(((uint)pbVar1[1] - (uint)*(byte *)(iVar3 + 1 + iVar4 * 4)
                                           ) * uVar5 +
                                           (uint)*(byte *)(iVar3 + 1 + iVar4 * 4) * 0x100 >> 8);
                        *pbVar1 = (byte)(((uint)*pbVar1 - (uint)*(byte *)(iVar3 + iVar4 * 4)) *
                                         uVar5 + (uint)*(byte *)(iVar3 + iVar4 * 4) * 0x100 >> 8);
                        local_2c = local_2c + 1;
                        iVar4 = iVar4 + 1;
                        local_38 = local_38 + -1;
                      } while (local_38 != 0);
                    }
                    local_30 = local_30 + 1;
                    local_28 = local_28 + 1;
                    local_34 = local_34 + -1;
                  } while (local_34 != 0);
                }
              }
            }
          }
        }
      }
    }
  }
  return;
}

