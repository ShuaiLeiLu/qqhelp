// rea decompile_all
// name: FUN_004a3200
// address: 0x4a3200
// body: available
// range: 0x4a3200-0x4a327d inclusive
// range: 0x4a32a6-0x4a44b4 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a3200(undefined4 *param_1,int *param_2,undefined4 param_3)

{
  int *piVar1;
  byte bVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  undefined4 local_58;
  uint local_54;
  uint local_50;
  uint local_4c;
  byte *local_48;
  uint local_44;
  uint local_40;
  uint local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  int local_28;
  int local_24;
  int local_20;
  uint local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  int local_8;
  
  local_48 = (byte *)*param_2;
  local_44 = param_2[1];
  local_50 = param_1[8];
  local_4c = param_1[7];
  local_40 = param_1[0xc];
  if (local_40 < (uint)param_1[0xb]) {
    local_3c = (param_1[0xb] - local_40) - 1;
  }
  else {
    local_3c = param_1[10] - local_40;
  }
  local_58 = param_3;
  do {
    switch(*param_1) {
    case 0:
      for (; local_4c < 3; local_4c = local_4c + 8) {
        if (local_44 == 0) {
          param_1[8] = local_50;
          param_1[7] = local_4c;
          param_2[1] = 0;
          param_2[2] = (int)(local_48 + (param_2[2] - *param_2));
          *param_2 = (int)local_48;
          param_1[0xc] = local_40;
          FUN_004a52a4(param_1,param_2,local_58);
          return;
        }
        local_58 = 0;
        local_44 = local_44 - 1;
        local_50 = local_50 | (uint)*local_48 << ((byte)local_4c & 0x1f);
        local_48 = local_48 + 1;
      }
      param_1[6] = local_50 & 1;
      uVar5 = (local_50 & 7) >> 1;
      if (uVar5 == 0) {
        uVar5 = local_4c - 3 & 7;
        local_50 = (local_50 >> 3) >> (sbyte)uVar5;
        local_4c = (local_4c - 3) - uVar5;
        *param_1 = 1;
      }
      else if (uVar5 == 1) {
        FUN_0049fc1c(&local_38,&local_34,&local_30,&local_2c);
        uVar4 = FUN_004a4548(local_38,local_34,local_30,param_2,local_2c);
        param_1[3] = uVar4;
        if (param_1[3] == 0) {
          param_1[8] = local_50;
          param_1[7] = local_4c;
          param_2[1] = local_44;
          param_2[2] = (int)(local_48 + (param_2[2] - *param_2));
          *param_2 = (int)local_48;
          param_1[0xc] = local_40;
          FUN_004a52a4(param_1,param_2,0xfffffffc);
          return;
        }
        param_1[1] = 0;
        param_1[2] = 0;
        local_50 = local_50 >> 3;
        local_4c = local_4c - 3;
        *param_1 = 6;
      }
      else if (uVar5 == 2) {
        local_50 = local_50 >> 3;
        local_4c = local_4c - 3;
        *param_1 = 3;
      }
      else if (uVar5 == 3) {
        *param_1 = 9;
        param_2[6] = (int)s_invalid_block_type_007778fc;
        param_1[8] = local_50 >> 3;
        param_1[7] = local_4c - 3;
        param_2[1] = local_44;
        param_2[2] = (int)(local_48 + (param_2[2] - *param_2));
        *param_2 = (int)local_48;
        param_1[0xc] = local_40;
        FUN_004a52a4(param_1,param_2,0xfffffffd);
        return;
      }
      break;
    case 1:
      for (; local_4c < 0x20; local_4c = local_4c + 8) {
        if (local_44 == 0) {
          param_1[8] = local_50;
          param_1[7] = local_4c;
          param_2[1] = 0;
          param_2[2] = (int)(local_48 + (param_2[2] - *param_2));
          *param_2 = (int)local_48;
          param_1[0xc] = local_40;
          FUN_004a52a4(param_1,param_2,local_58);
          return;
        }
        local_58 = 0;
        local_44 = local_44 - 1;
        local_50 = local_50 | (uint)*local_48 << ((byte)local_4c & 0x1f);
        local_48 = local_48 + 1;
      }
      if ((local_50 & 0xffff) != ~local_50 >> 0x10) {
        *param_1 = 9;
        param_2[6] = (int)s_invalid_stored_block_lengths_0077790f;
        param_1[8] = local_50;
        param_1[7] = local_4c;
        param_2[1] = local_44;
        param_2[2] = (int)(local_48 + (param_2[2] - *param_2));
        *param_2 = (int)local_48;
        param_1[0xc] = local_40;
        FUN_004a52a4(param_1,param_2,0xfffffffd);
        return;
      }
      param_1[1] = local_50 & 0xffff;
      local_4c = 0;
      local_50 = 0;
      if (param_1[1] == 0) {
        uVar4 = 7;
        if (param_1[6] == 0) {
          uVar4 = 0;
        }
      }
      else {
        uVar4 = 2;
      }
      *param_1 = uVar4;
      break;
    case 2:
      if (local_44 == 0) {
        param_1[8] = local_50;
        param_1[7] = local_4c;
        param_2[1] = 0;
        param_2[2] = (int)(local_48 + (param_2[2] - *param_2));
        *param_2 = (int)local_48;
        param_1[0xc] = local_40;
        FUN_004a52a4(param_1,param_2,local_58);
        return;
      }
      if (local_3c == 0) {
        if ((local_40 == param_1[10]) && (param_1[0xb] != param_1[9])) {
          local_40 = param_1[9];
          if (local_40 < (uint)param_1[0xb]) {
            local_3c = (param_1[0xb] - local_40) - 1;
          }
          else {
            local_3c = param_1[10] - local_40;
          }
        }
        if (local_3c == 0) {
          param_1[0xc] = local_40;
          uVar4 = FUN_004a52a4(param_1,param_2,local_58);
          local_40 = param_1[0xc];
          if (local_40 < (uint)param_1[0xb]) {
            local_3c = (param_1[0xb] - local_40) - 1;
          }
          else {
            local_3c = param_1[10] - local_40;
          }
          if ((local_40 == param_1[10]) && (param_1[0xb] != param_1[9])) {
            local_40 = param_1[9];
            if (local_40 < (uint)param_1[0xb]) {
              local_3c = (param_1[0xb] - local_40) - 1;
            }
            else {
              local_3c = param_1[10] - local_40;
            }
          }
          if (local_3c == 0) {
            param_1[8] = local_50;
            param_1[7] = local_4c;
            param_2[1] = local_44;
            param_2[2] = (int)(local_48 + (param_2[2] - *param_2));
            *param_2 = (int)local_48;
            param_1[0xc] = local_40;
            FUN_004a52a4(param_1,param_2,uVar4);
            return;
          }
        }
      }
      local_58 = 0;
      local_54 = param_1[1];
      if (local_44 < local_54) {
        local_54 = local_44;
      }
      if (local_3c < local_54) {
        local_54 = local_3c;
      }
      FUN_0049c9e4();
      local_48 = local_48 + local_54;
      local_44 = local_44 - local_54;
      local_40 = local_40 + local_54;
      local_3c = local_3c - local_54;
      piVar1 = param_1 + 1;
      *piVar1 = *piVar1 - local_54;
      if (*piVar1 == 0) {
        uVar4 = 7;
        if (param_1[6] == 0) {
          uVar4 = 0;
        }
        *param_1 = uVar4;
      }
      break;
    case 3:
      for (; local_4c < 0xe; local_4c = local_4c + 8) {
        if (local_44 == 0) {
          param_1[8] = local_50;
          param_1[7] = local_4c;
          param_2[1] = 0;
          param_2[2] = (int)(local_48 + (param_2[2] - *param_2));
          *param_2 = (int)local_48;
          param_1[0xc] = local_40;
          FUN_004a52a4(param_1,param_2,local_58);
          return;
        }
        local_58 = 0;
        local_44 = local_44 - 1;
        local_50 = local_50 | (uint)*local_48 << ((byte)local_4c & 0x1f);
        local_48 = local_48 + 1;
      }
      uVar5 = local_50 & 0x3fff;
      param_1[1] = uVar5;
      if ((0x1d < (local_50 & 0x1f)) || (0x1d < (uVar5 >> 5 & 0x1f))) {
        *param_1 = 9;
        param_2[6] = (int)s_too_many_length_or_distance_symb_0077792c;
        param_1[8] = local_50;
        param_1[7] = local_4c;
        param_2[1] = local_44;
        param_2[2] = (int)(local_48 + (param_2[2] - *param_2));
        *param_2 = (int)local_48;
        param_1[0xc] = local_40;
        FUN_004a52a4(param_1,param_2,0xfffffffd);
        return;
      }
      local_54 = (local_50 & 0x1f) + (uVar5 >> 5 & 0x1f) + 0x102;
      if (local_54 < 0x13) {
        local_54 = 0x13;
      }
      iVar3 = (*(code *)param_2[8])(param_2[10],local_54,4);
      param_1[3] = iVar3;
      if (iVar3 == 0) {
        param_1[8] = local_50;
        param_1[7] = local_4c;
        param_2[1] = local_44;
        param_2[2] = (int)(local_48 + (param_2[2] - *param_2));
        *param_2 = (int)local_48;
        param_1[0xc] = local_40;
        FUN_004a52a4(param_1,param_2,0xfffffffc);
        return;
      }
      local_50 = local_50 >> 0xe;
      local_4c = local_4c - 0xe;
      param_1[2] = 0;
      *param_1 = 4;
    case 4:
      while ((uint)param_1[2] < ((uint)param_1[1] >> 10) + 4) {
        for (; local_4c < 3; local_4c = local_4c + 8) {
          if (local_44 == 0) {
            param_1[8] = local_50;
            param_1[7] = local_4c;
            param_2[1] = 0;
            param_2[2] = (int)(local_48 + (param_2[2] - *param_2));
            *param_2 = (int)local_48;
            param_1[0xc] = local_40;
            FUN_004a52a4(param_1,param_2,local_58);
            return;
          }
          local_58 = 0;
          local_44 = local_44 - 1;
          local_50 = local_50 | (uint)*local_48 << ((byte)local_4c & 0x1f);
          local_48 = local_48 + 1;
        }
        iVar3 = param_1[2];
        param_1[2] = param_1[2] + 1;
        *(uint *)(param_1[3] + *(int *)(&DAT_007778b0 + iVar3 * 4) * 4) = local_50 & 7;
        local_50 = local_50 >> 3;
        local_4c = local_4c - 3;
      }
      while ((uint)param_1[2] < 0x13) {
        iVar3 = param_1[2];
        param_1[2] = param_1[2] + 1;
        *(undefined4 *)(param_1[3] + *(int *)(&DAT_007778b0 + iVar3 * 4) * 4) = 0;
      }
      param_1[4] = 7;
      iVar3 = FUN_0049fa78(param_1[3],param_1 + 4,param_1 + 5,param_2);
      if (iVar3 != 0) {
        if (iVar3 == -3) {
          *param_1 = 9;
        }
        param_1[8] = local_50;
        param_1[7] = local_4c;
        param_2[1] = local_44;
        param_2[2] = (int)(local_48 + (param_2[2] - *param_2));
        *param_2 = (int)local_48;
        param_1[0xc] = local_40;
        FUN_004a52a4(param_1,param_2,iVar3);
        return;
      }
      param_1[2] = 0;
      *param_1 = 5;
    case 5:
      while ((uint)param_1[2] < (param_1[1] & 0x1f) + ((uint)param_1[1] >> 5 & 0x1f) + 0x102) {
        for (; local_4c < (uint)param_1[4]; local_4c = local_4c + 8) {
          if (local_44 == 0) {
            param_1[8] = local_50;
            param_1[7] = local_4c;
            param_2[1] = 0;
            param_2[2] = (int)(local_48 + (param_2[2] - *param_2));
            *param_2 = (int)local_48;
            param_1[0xc] = local_40;
            FUN_004a52a4(param_1,param_2,local_58);
            return;
          }
          local_58 = 0;
          local_44 = local_44 - 1;
          local_50 = local_50 | (uint)*local_48 << ((byte)local_4c & 0x1f);
          local_48 = local_48 + 1;
        }
        local_28 = (*(uint *)(&DAT_007779a0 + param_1[4] * 4) & local_50) * 8 + param_1[5];
        bVar2 = *(byte *)(local_28 + 1);
        uVar5 = (uint)bVar2;
        local_1c = *(uint *)(local_28 + 4);
        if (local_1c < 0x10) {
          local_50 = local_50 >> (bVar2 & 0x1f);
          local_4c = local_4c - uVar5;
          iVar3 = param_1[2];
          param_1[2] = param_1[2] + 1;
          *(uint *)(param_1[3] + iVar3 * 4) = local_1c;
        }
        else {
          if (local_1c == 0x12) {
            local_24 = 7;
          }
          else {
            local_24 = local_1c - 0xe;
          }
          local_20 = 0xb;
          if (local_1c != 0x12) {
            local_20 = 3;
          }
          for (; local_4c < uVar5 + local_24; local_4c = local_4c + 8) {
            if (local_44 == 0) {
              param_1[8] = local_50;
              param_1[7] = local_4c;
              param_2[1] = 0;
              param_2[2] = (int)(local_48 + (param_2[2] - *param_2));
              *param_2 = (int)local_48;
              param_1[0xc] = local_40;
              FUN_004a52a4(param_1,param_2,local_58);
              return;
            }
            local_58 = 0;
            local_44 = local_44 - 1;
            local_50 = local_50 | (uint)*local_48 << ((byte)local_4c & 0x1f);
            local_48 = local_48 + 1;
          }
          local_50 = local_50 >> (bVar2 & 0x1f);
          local_20 = local_20 + (*(uint *)(&DAT_007779a0 + local_24 * 4) & local_50);
          local_50 = local_50 >> ((byte)local_24 & 0x1f);
          local_4c = (local_4c - uVar5) - local_24;
          local_24 = param_1[2];
          if (((param_1[1] & 0x1f) + ((uint)param_1[1] >> 5 & 0x1f) + 0x102 <
               (uint)(local_24 + local_20)) || ((local_1c == 0x10 && (local_24 == 0)))) {
            *param_1 = 9;
            param_2[6] = (int)s_invalid_bit_length_repeat_00777950;
            param_1[8] = local_50;
            param_1[7] = local_4c;
            param_2[1] = local_44;
            param_2[2] = (int)(local_48 + (param_2[2] - *param_2));
            *param_2 = (int)local_48;
            param_1[0xc] = local_40;
            FUN_004a52a4(param_1,param_2,0xfffffffd);
            return;
          }
          if (local_1c == 0x10) {
            local_1c = *(uint *)(param_1[3] + -4 + local_24 * 4);
          }
          else {
            local_1c = 0;
          }
          do {
            *(uint *)(param_1[3] + local_24 * 4) = local_1c;
            local_24 = local_24 + 1;
            local_20 = local_20 + -1;
          } while (local_20 != 0);
          param_1[2] = local_24;
          local_20 = 0;
        }
      }
      FUN_0049fde4(param_1[5],param_2);
      param_1[5] = 0;
      local_18 = 9;
      local_14 = 6;
      iVar3 = FUN_0049faec((param_1[1] & 0x1f) + 0x101,((uint)param_1[1] >> 5 & 0x1f) + 1,param_1[3]
                           ,param_2,&local_c,&local_10,&local_14,&local_18);
      if (iVar3 != 0) {
        if (iVar3 == -3) {
          *param_1 = 9;
        }
        param_1[8] = local_50;
        param_1[7] = local_4c;
        param_2[1] = local_44;
        param_2[2] = (int)(local_48 + (param_2[2] - *param_2));
        *param_2 = (int)local_48;
        param_1[0xc] = local_40;
        FUN_004a52a4(param_1,param_2,iVar3);
        return;
      }
      local_8 = FUN_004a4548(local_18,local_14,local_10,param_2,local_c);
      if (local_8 == 0) {
        FUN_0049fde4(local_c,param_2);
        FUN_0049fde4(local_10,param_2);
        param_1[8] = local_50;
        param_1[7] = local_4c;
        param_2[1] = local_44;
        param_2[2] = (int)(local_48 + (param_2[2] - *param_2));
        *param_2 = (int)local_48;
        param_1[0xc] = local_40;
        FUN_004a52a4(param_1,param_2,0xfffffffc);
        return;
      }
      (*(code *)param_2[9])(param_2[10],param_1[3]);
      param_1[3] = local_8;
      param_1[1] = local_10;
      param_1[2] = local_c;
      *param_1 = 6;
    case 6:
      param_1[8] = local_50;
      param_1[7] = local_4c;
      param_2[1] = local_44;
      param_2[2] = (int)(local_48 + (param_2[2] - *param_2));
      *param_2 = (int)local_48;
      param_1[0xc] = local_40;
      iVar3 = FUN_004a45ac(param_1,param_2,local_58);
      if (iVar3 != 1) {
        FUN_004a52a4(param_1,param_2,iVar3);
        return;
      }
      local_58 = 0;
      FUN_004a5284(param_1[3],param_2);
      FUN_0049fde4(param_1[2],param_2);
      FUN_0049fde4(param_1[1],param_2);
      local_48 = (byte *)*param_2;
      local_44 = param_2[1];
      local_50 = param_1[8];
      local_4c = param_1[7];
      local_40 = param_1[0xc];
      if (local_40 < (uint)param_1[0xb]) {
        local_3c = (param_1[0xb] - local_40) - 1;
      }
      else {
        local_3c = param_1[10] - local_40;
      }
      if (param_1[6] != 0) {
        if (7 < local_4c) {
          local_4c = local_4c - 8;
          local_44 = local_44 + 1;
          local_48 = local_48 + -1;
        }
        *param_1 = 7;
switchD_004a3277_caseD_7:
        param_1[0xc] = local_40;
        uVar4 = FUN_004a52a4(param_1,param_2,local_58);
        local_40 = param_1[0xc];
        if (param_1[0xb] != param_1[0xc]) {
          param_1[8] = local_50;
          param_1[7] = local_4c;
          param_2[1] = local_44;
          param_2[2] = (int)(local_48 + (param_2[2] - *param_2));
          *param_2 = (int)local_48;
          param_1[0xc] = local_40;
          FUN_004a52a4(param_1,param_2,uVar4);
          return;
        }
        *param_1 = 8;
        goto switchD_004a3277_caseD_8;
      }
      *param_1 = 0;
      break;
    case 7:
      goto switchD_004a3277_caseD_7;
    case 8:
switchD_004a3277_caseD_8:
      param_1[8] = local_50;
      param_1[7] = local_4c;
      param_2[1] = local_44;
      param_2[2] = (int)(local_48 + (param_2[2] - *param_2));
      *param_2 = (int)local_48;
      param_1[0xc] = local_40;
      FUN_004a52a4(param_1,param_2,1);
      return;
    case 9:
      param_1[8] = local_50;
      param_1[7] = local_4c;
      param_2[1] = local_44;
      param_2[2] = (int)(local_48 + (param_2[2] - *param_2));
      *param_2 = (int)local_48;
      param_1[0xc] = local_40;
      FUN_004a52a4(param_1,param_2,0xfffffffd);
      return;
    default:
      param_1[8] = local_50;
      param_1[7] = local_4c;
      param_2[1] = local_44;
      param_2[2] = (int)(local_48 + (param_2[2] - *param_2));
      *param_2 = (int)local_48;
      param_1[0xc] = local_40;
      FUN_004a52a4(param_1,param_2,0xfffffffe);
      return;
    }
  } while( true );
}

