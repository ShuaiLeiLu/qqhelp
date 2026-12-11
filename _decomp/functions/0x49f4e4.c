// rea decompile_all
// name: FUN_0049f4e4
// address: 0x49f4e4
// body: available
// range: 0x49f4e4-0x49fa77 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4
FUN_0049f4e4(int *param_1,uint param_2,uint param_3,int param_4,uint *param_5,int *param_6,
            int param_7,int param_8)

{
  undefined3 uVar1;
  uint *puVar2;
  undefined1 uVar3;
  undefined4 uVar4;
  uint uVar5;
  uint uVar6;
  uint local_5a0 [16];
  uint local_560 [288];
  uint local_e0 [15];
  uint local_a4 [16];
  uint *local_64;
  uint *local_60;
  uint *local_5c;
  uint *local_58;
  uint *local_54;
  uint local_50;
  int local_4c;
  uint *local_48;
  int local_44;
  undefined4 local_40;
  uint local_3c;
  uint local_38;
  uint *local_34;
  uint local_30;
  uint local_2c;
  uint local_28;
  uint local_24;
  int local_20;
  uint local_1c;
  uint local_18;
  uint local_14;
  uint local_10;
  uint local_c;
  int *local_8;
  
  local_10 = param_3;
  local_c = param_2;
  local_8 = param_1;
  local_a4[0] = 0;
  local_a4[1] = 0;
  local_a4[2] = 0;
  local_a4[3] = 0;
  local_a4[4] = 0;
  local_a4[5] = 0;
  local_a4[6] = 0;
  local_a4[7] = 0;
  local_a4[8] = 0;
  local_a4[9] = 0;
  local_a4[10] = 0;
  local_a4[0xb] = 0;
  local_a4[0xc] = 0;
  local_a4[0xd] = 0;
  local_a4[0xe] = 0;
  local_a4[0xf] = 0;
  local_34 = (uint *)param_1;
  local_24 = param_2;
  do {
    local_a4[*local_34] = local_a4[*local_34] + 1;
    local_34 = local_34 + 1;
    local_24 = local_24 - 1;
  } while (local_24 != 0);
  if (local_a4[0] == local_c) {
    *param_6 = 0;
    uVar4 = 0;
    *param_5 = 0;
  }
  else {
    local_30 = *param_5;
    local_28 = 1;
    local_54 = local_a4 + 1;
    do {
      if (*local_54 != 0) break;
      local_28 = local_28 + 1;
      local_54 = local_54 + 1;
    } while (local_28 < 0x10);
    local_2c = local_28;
    if (*param_5 < local_28) {
      local_30 = local_28;
    }
    local_24 = 0xf;
    local_58 = local_a4 + 0xf;
    do {
      if (*local_58 != 0) break;
      local_24 = local_24 - 1;
      local_58 = local_58 + -1;
    } while (local_24 != 0);
    local_1c = local_24;
    if (local_24 < local_30) {
      local_30 = local_24;
    }
    *param_5 = local_30;
    local_4c = 1 << ((byte)local_28 & 0x1f);
    local_5c = local_a4 + local_28;
    while (local_28 < local_24) {
      uVar6 = *local_5c;
      if ((int)(local_4c - uVar6) < 0) {
        return 0xfffffffd;
      }
      local_5c = local_5c + 1;
      local_28 = local_28 + 1;
      local_4c = (local_4c - uVar6) * 2;
    }
    local_4c = local_4c - local_a4[local_24];
    if (local_4c < 0) {
      uVar4 = 0xfffffffd;
    }
    else {
      local_a4[local_24] = local_a4[local_24] + local_4c;
      local_28 = 0;
      local_5a0[1] = 0;
      local_34 = local_a4 + 1;
      local_48 = local_5a0 + 2;
      while (local_24 = local_24 - 1, local_24 != 0) {
        local_28 = local_28 + *local_34;
        local_34 = local_34 + 1;
        *local_48 = local_28;
        local_48 = local_48 + 1;
      }
      local_34 = (uint *)local_8;
      local_24 = 0;
      do {
        puVar2 = local_34;
        local_34 = local_34 + 1;
        local_28 = *puVar2;
        if (local_28 != 0) {
          uVar6 = local_5a0[local_28];
          local_5a0[local_28] = local_5a0[local_28] + 1;
          local_560[uVar6] = local_24;
        }
        local_24 = local_24 + 1;
      } while (local_24 < local_c);
      local_34 = local_560;
      local_24 = 0;
      local_5a0[0] = 0;
      local_20 = -1;
      local_44 = -local_30;
      local_e0[0] = 0;
      local_38 = 0;
      local_50 = 0;
      local_5c = local_a4 + local_2c;
      if ((int)local_2c <= (int)local_1c) {
        do {
          local_14 = *local_5c;
          while (local_14 != 0) {
            local_64 = local_5a0 + local_20;
            local_60 = local_e0 + local_20;
            local_14 = local_14 - 1;
            while ((int)(local_44 + local_30) < (int)local_2c) {
              local_20 = local_20 + 1;
              local_64 = local_64 + 1;
              local_60 = local_60 + 1;
              local_44 = local_44 + local_30;
              uVar6 = local_1c - local_44;
              if (local_30 < uVar6) {
                uVar6 = local_30;
              }
              local_28 = local_2c - local_44;
              local_18 = 1 << ((byte)local_28 & 0x1f);
              if (local_14 + 1 < local_18) {
                local_18 = local_18 - (local_14 + 1);
                local_48 = local_a4 + local_2c;
                if (local_28 < uVar6) {
                  while (local_28 = local_28 + 1, local_28 < uVar6) {
                    local_18 = local_18 * 2;
                    local_48 = local_48 + 1;
                    if (local_18 <= *local_48) break;
                    local_18 = local_18 - *local_48;
                  }
                }
              }
              local_50 = 1 << ((byte)local_28 & 0x1f);
              local_38 = (**(code **)(param_4 + 0x20))
                                   (*(undefined4 *)(param_4 + 0x28),local_50 + 1,8);
              if (local_38 == 0) {
                if (local_20 != 0) {
                  FUN_0049fde4(local_e0[0],param_4);
                }
                return 0xfffffffc;
              }
              *param_6 = local_38 + 8;
              param_6 = (int *)(local_38 + 4);
              *param_6 = 0;
              local_38 = local_38 + 8;
              *local_60 = local_38;
              if (local_20 != 0) {
                *local_64 = local_24;
                local_40 = CONCAT31(CONCAT21(local_40._2_2_,(char)local_30),(undefined1)local_28);
                local_3c = local_38;
                uVar5 = local_24 >> ((char)local_44 - (char)local_30 & 0x1fU);
                uVar6 = local_60[-1];
                *(undefined4 *)(uVar6 + uVar5 * 8) = local_40;
                *(uint *)(uVar6 + 4 + uVar5 * 8) = local_38;
              }
            }
            uVar1 = CONCAT21(local_40._2_2_,(char)local_2c - (byte)local_44);
            if (local_34 < local_560 + local_c) {
              if (*local_34 < local_10) {
                uVar3 = 0;
                if (0xff < *local_34) {
                  uVar3 = 0x60;
                }
                local_40 = CONCAT31(uVar1,uVar3);
                local_3c = *local_34;
                local_34 = local_34 + 1;
              }
              else {
                local_40 = CONCAT31(uVar1,*(char *)(param_7 + (*local_34 - local_10) * 4) + 'P');
                local_3c = *(uint *)(param_8 + (*local_34 - local_10) * 4);
                local_34 = local_34 + 1;
              }
            }
            else {
              local_40 = CONCAT31(uVar1,0xc0);
            }
            for (uVar6 = local_24 >> ((byte)local_44 & 0x1f); uVar6 < local_50;
                uVar6 = uVar6 + (1 << ((char)local_2c - (byte)local_44 & 0x1f))) {
              *(undefined4 *)(local_38 + uVar6 * 8) = local_40;
              *(uint *)(local_38 + 4 + uVar6 * 8) = local_3c;
            }
            local_28 = 1 << ((char)local_2c - 1U & 0x1f);
            while ((local_24 & local_28) != 0) {
              local_24 = local_24 ^ local_28;
              local_28 = local_28 >> 1;
            }
            local_24 = local_24 ^ local_28;
            for (local_64 = local_5a0 + local_20;
                ((1 << ((byte)local_44 & 0x1f)) - 1U & local_24) != *local_64;
                local_64 = local_64 + -1) {
              local_20 = local_20 + -1;
              local_44 = local_44 - local_30;
            }
          }
          local_2c = local_2c + 1;
          local_5c = local_5c + 1;
        } while ((int)local_2c <= (int)local_1c);
      }
      uVar4 = 0xfffffffb;
      if ((local_4c == 0) || (local_1c == 1)) {
        uVar4 = 0;
      }
    }
  }
  return uVar4;
}

