// rea decompile_all
// name: FUN_004a45ac
// address: 0x4a45ac
// body: available
// range: 0x4a45ac-0x4a4633 inclusive
// range: 0x4a465c-0x4a5281 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a45ac(int param_1,int *param_2,int param_3)

{
  byte bVar1;
  undefined4 *puVar2;
  uint uVar3;
  byte *pbVar4;
  undefined4 uVar5;
  int local_30;
  uint local_20;
  uint local_1c;
  byte *local_18;
  uint local_14;
  undefined1 *local_10;
  uint local_c;
  undefined1 *local_8;
  
  puVar2 = *(undefined4 **)(param_1 + 0xc);
  local_18 = (byte *)*param_2;
  local_14 = param_2[1];
  local_20 = *(uint *)(param_1 + 0x20);
  local_1c = *(uint *)(param_1 + 0x1c);
  local_10 = *(undefined1 **)(param_1 + 0x30);
  if (local_10 < *(undefined1 **)(param_1 + 0x2c)) {
    local_c = (*(int *)(param_1 + 0x2c) - (int)local_10) - 1;
  }
  else {
    local_c = *(int *)(param_1 + 0x28) - (int)local_10;
  }
  local_30 = param_3;
LAB_004a461e:
  do {
    switch(*puVar2) {
    case 0:
      if ((0x101 < local_c) && (9 < local_14)) {
        *(uint *)(param_1 + 0x20) = local_20;
        *(uint *)(param_1 + 0x1c) = local_1c;
        param_2[1] = local_14;
        param_2[2] = (int)(local_18 + (param_2[2] - *param_2));
        *param_2 = (int)local_18;
        *(undefined1 **)(param_1 + 0x30) = local_10;
        local_30 = FUN_004a5470(*(undefined1 *)(puVar2 + 4),*(undefined1 *)((int)puVar2 + 0x11),
                                *(undefined4 *)((int)puVar2 + 0x12),param_2,param_1,
                                *(undefined4 *)((int)puVar2 + 0x16));
        local_18 = (byte *)*param_2;
        local_14 = param_2[1];
        local_20 = *(uint *)(param_1 + 0x20);
        local_1c = *(uint *)(param_1 + 0x1c);
        local_10 = *(undefined1 **)(param_1 + 0x30);
        if (local_10 < *(undefined1 **)(param_1 + 0x2c)) {
          local_c = (*(int *)(param_1 + 0x2c) - (int)local_10) - 1;
        }
        else {
          local_c = *(int *)(param_1 + 0x28) - (int)local_10;
        }
        if (local_30 != 0) {
          uVar5 = 7;
          if (local_30 != 1) {
            uVar5 = 9;
          }
          *puVar2 = uVar5;
          break;
        }
      }
      puVar2[3] = (uint)*(byte *)(puVar2 + 4);
      puVar2[2] = *(undefined4 *)((int)puVar2 + 0x12);
      *puVar2 = 1;
    case 1:
      for (; local_1c < (uint)puVar2[3]; local_1c = local_1c + 8) {
        if (local_14 == 0) {
          *(uint *)(param_1 + 0x20) = local_20;
          *(uint *)(param_1 + 0x1c) = local_1c;
          param_2[1] = 0;
          param_2[2] = (int)(local_18 + (param_2[2] - *param_2));
          *param_2 = (int)local_18;
          *(undefined1 **)(param_1 + 0x30) = local_10;
          FUN_004a52a4(param_1,param_2,local_30);
          return;
        }
        local_30 = 0;
        local_14 = local_14 - 1;
        local_20 = local_20 | (uint)*local_18 << ((byte)local_1c & 0x1f);
        local_18 = local_18 + 1;
      }
      pbVar4 = (byte *)(puVar2[2] + (*(uint *)(&DAT_007779a0 + puVar2[3] * 4) & local_20) * 8);
      local_20 = local_20 >> (pbVar4[1] & 0x1f);
      local_1c = local_1c - pbVar4[1];
      bVar1 = *pbVar4;
      uVar3 = (uint)bVar1;
      if (uVar3 == 0) {
        puVar2[2] = *(undefined4 *)(pbVar4 + 4);
        *puVar2 = 6;
      }
      else if ((bVar1 & 0x10) == 0) {
        if ((bVar1 & 0x40) == 0) {
          puVar2[3] = uVar3;
          puVar2[2] = *(undefined4 *)(pbVar4 + 4);
        }
        else {
          if ((bVar1 & 0x20) == 0) {
            *puVar2 = 9;
            param_2[6] = (int)s_invalid_literal_length_code_0077796c;
            *(uint *)(param_1 + 0x20) = local_20;
            *(uint *)(param_1 + 0x1c) = local_1c;
            param_2[1] = local_14;
            param_2[2] = (int)(local_18 + (param_2[2] - *param_2));
            *param_2 = (int)local_18;
            *(undefined1 **)(param_1 + 0x30) = local_10;
            FUN_004a52a4(param_1,param_2,0xfffffffd);
            return;
          }
          *puVar2 = 7;
        }
      }
      else {
        puVar2[2] = uVar3 & 0xf;
        puVar2[1] = *(undefined4 *)(pbVar4 + 4);
        *puVar2 = 2;
      }
      break;
    case 2:
      uVar3 = puVar2[2];
      for (; local_1c < uVar3; local_1c = local_1c + 8) {
        if (local_14 == 0) {
          *(uint *)(param_1 + 0x20) = local_20;
          *(uint *)(param_1 + 0x1c) = local_1c;
          param_2[1] = 0;
          param_2[2] = (int)(local_18 + (param_2[2] - *param_2));
          *param_2 = (int)local_18;
          *(undefined1 **)(param_1 + 0x30) = local_10;
          FUN_004a52a4(param_1,param_2,local_30);
          return;
        }
        local_30 = 0;
        local_14 = local_14 - 1;
        local_20 = local_20 | (uint)*local_18 << ((byte)local_1c & 0x1f);
        local_18 = local_18 + 1;
      }
      puVar2[1] = puVar2[1] + (*(uint *)(&DAT_007779a0 + uVar3 * 4) & local_20);
      local_20 = local_20 >> ((byte)uVar3 & 0x1f);
      local_1c = local_1c - uVar3;
      puVar2[3] = (uint)*(byte *)((int)puVar2 + 0x11);
      puVar2[2] = *(undefined4 *)((int)puVar2 + 0x16);
      *puVar2 = 3;
    case 3:
      for (; local_1c < (uint)puVar2[3]; local_1c = local_1c + 8) {
        if (local_14 == 0) {
          *(uint *)(param_1 + 0x20) = local_20;
          *(uint *)(param_1 + 0x1c) = local_1c;
          param_2[1] = 0;
          param_2[2] = (int)(local_18 + (param_2[2] - *param_2));
          *param_2 = (int)local_18;
          *(undefined1 **)(param_1 + 0x30) = local_10;
          FUN_004a52a4(param_1,param_2,local_30);
          return;
        }
        local_30 = 0;
        local_14 = local_14 - 1;
        local_20 = local_20 | (uint)*local_18 << ((byte)local_1c & 0x1f);
        local_18 = local_18 + 1;
      }
      pbVar4 = (byte *)(puVar2[2] + (*(uint *)(&DAT_007779a0 + puVar2[3] * 4) & local_20) * 8);
      local_20 = local_20 >> (pbVar4[1] & 0x1f);
      local_1c = local_1c - pbVar4[1];
      bVar1 = *pbVar4;
      if ((bVar1 & 0x10) == 0) {
        if ((bVar1 & 0x40) != 0) {
          *puVar2 = 9;
          param_2[6] = (int)s_invalid_distance_code_00777988;
          *(uint *)(param_1 + 0x20) = local_20;
          *(uint *)(param_1 + 0x1c) = local_1c;
          param_2[1] = local_14;
          param_2[2] = (int)(local_18 + (param_2[2] - *param_2));
          *param_2 = (int)local_18;
          *(undefined1 **)(param_1 + 0x30) = local_10;
          FUN_004a52a4(param_1,param_2,0xfffffffd);
          return;
        }
        puVar2[3] = (uint)bVar1;
        puVar2[2] = *(undefined4 *)(pbVar4 + 4);
      }
      else {
        puVar2[2] = bVar1 & 0xf;
        puVar2[3] = *(undefined4 *)(pbVar4 + 4);
        *puVar2 = 4;
      }
      break;
    case 4:
      uVar3 = puVar2[2];
      for (; local_1c < uVar3; local_1c = local_1c + 8) {
        if (local_14 == 0) {
          *(uint *)(param_1 + 0x20) = local_20;
          *(uint *)(param_1 + 0x1c) = local_1c;
          param_2[1] = 0;
          param_2[2] = (int)(local_18 + (param_2[2] - *param_2));
          *param_2 = (int)local_18;
          *(undefined1 **)(param_1 + 0x30) = local_10;
          FUN_004a52a4(param_1,param_2,local_30);
          return;
        }
        local_30 = 0;
        local_14 = local_14 - 1;
        local_20 = local_20 | (uint)*local_18 << ((byte)local_1c & 0x1f);
        local_18 = local_18 + 1;
      }
      puVar2[3] = puVar2[3] + (*(uint *)(&DAT_007779a0 + uVar3 * 4) & local_20);
      local_20 = local_20 >> ((byte)uVar3 & 0x1f);
      local_1c = local_1c - uVar3;
      *puVar2 = 5;
    case 5:
      local_8 = local_10 + -puVar2[3];
      if ((uint)((int)local_10 - *(int *)(param_1 + 0x24)) < (uint)puVar2[3]) {
        local_8 = (undefined1 *)
                  (*(int *)(param_1 + 0x28) -
                  (puVar2[3] - ((int)local_10 - *(int *)(param_1 + 0x24))));
      }
      while (puVar2[1] != 0) {
        if (local_c == 0) {
          if ((local_10 == *(undefined1 **)(param_1 + 0x28)) &&
             (*(int *)(param_1 + 0x2c) != *(int *)(param_1 + 0x24))) {
            local_10 = *(undefined1 **)(param_1 + 0x24);
            if (local_10 < *(undefined1 **)(param_1 + 0x2c)) {
              local_c = (*(int *)(param_1 + 0x2c) - (int)local_10) - 1;
            }
            else {
              local_c = *(int *)(param_1 + 0x28) - (int)local_10;
            }
          }
          if (local_c == 0) {
            *(undefined1 **)(param_1 + 0x30) = local_10;
            uVar5 = FUN_004a52a4(param_1,param_2,local_30);
            local_10 = *(undefined1 **)(param_1 + 0x30);
            if (local_10 < *(undefined1 **)(param_1 + 0x2c)) {
              local_c = (*(int *)(param_1 + 0x2c) - (int)local_10) - 1;
            }
            else {
              local_c = *(int *)(param_1 + 0x28) - (int)local_10;
            }
            if ((local_10 == *(undefined1 **)(param_1 + 0x28)) &&
               (*(int *)(param_1 + 0x2c) != *(int *)(param_1 + 0x24))) {
              local_10 = *(undefined1 **)(param_1 + 0x24);
              if (local_10 < *(undefined1 **)(param_1 + 0x2c)) {
                local_c = (*(int *)(param_1 + 0x2c) - (int)local_10) - 1;
              }
              else {
                local_c = *(int *)(param_1 + 0x28) - (int)local_10;
              }
            }
            if (local_c == 0) {
              *(uint *)(param_1 + 0x20) = local_20;
              *(uint *)(param_1 + 0x1c) = local_1c;
              param_2[1] = local_14;
              param_2[2] = (int)(local_18 + (param_2[2] - *param_2));
              *param_2 = (int)local_18;
              *(undefined1 **)(param_1 + 0x30) = local_10;
              FUN_004a52a4(param_1,param_2,uVar5);
              return;
            }
          }
        }
        local_30 = 0;
        *local_10 = *local_8;
        local_8 = local_8 + 1;
        local_10 = local_10 + 1;
        local_c = local_c - 1;
        if (local_8 == *(undefined1 **)(param_1 + 0x28)) {
          local_8 = *(undefined1 **)(param_1 + 0x24);
        }
        puVar2[1] = puVar2[1] + -1;
      }
      *puVar2 = 0;
      break;
    case 6:
      goto switchD_004a462d_caseD_6;
    case 7:
      *(undefined1 **)(param_1 + 0x30) = local_10;
      uVar5 = FUN_004a52a4(param_1,param_2,local_30);
      local_10 = *(undefined1 **)(param_1 + 0x30);
      if (*(int *)(param_1 + 0x2c) == *(int *)(param_1 + 0x30)) {
        *puVar2 = 8;
switchD_004a462d_caseD_8:
        *(uint *)(param_1 + 0x20) = local_20;
        *(uint *)(param_1 + 0x1c) = local_1c;
        param_2[1] = local_14;
        param_2[2] = (int)(local_18 + (param_2[2] - *param_2));
        *param_2 = (int)local_18;
        *(undefined1 **)(param_1 + 0x30) = local_10;
        FUN_004a52a4(param_1,param_2,1);
      }
      else {
        *(uint *)(param_1 + 0x20) = local_20;
        *(uint *)(param_1 + 0x1c) = local_1c;
        param_2[1] = local_14;
        param_2[2] = (int)(local_18 + (param_2[2] - *param_2));
        *param_2 = (int)local_18;
        *(undefined1 **)(param_1 + 0x30) = local_10;
        FUN_004a52a4(param_1,param_2,uVar5);
      }
      return;
    case 8:
      goto switchD_004a462d_caseD_8;
    case 9:
      *(uint *)(param_1 + 0x20) = local_20;
      *(uint *)(param_1 + 0x1c) = local_1c;
      param_2[1] = local_14;
      param_2[2] = (int)(local_18 + (param_2[2] - *param_2));
      *param_2 = (int)local_18;
      *(undefined1 **)(param_1 + 0x30) = local_10;
      FUN_004a52a4(param_1,param_2,0xfffffffd);
      return;
    default:
      *(uint *)(param_1 + 0x20) = local_20;
      *(uint *)(param_1 + 0x1c) = local_1c;
      param_2[1] = local_14;
      param_2[2] = (int)(local_18 + (param_2[2] - *param_2));
      *param_2 = (int)local_18;
      *(undefined1 **)(param_1 + 0x30) = local_10;
      FUN_004a52a4(param_1,param_2,0xfffffffe);
      return;
    }
  } while( true );
switchD_004a462d_caseD_6:
  if (local_c == 0) {
    if ((local_10 == *(undefined1 **)(param_1 + 0x28)) &&
       (*(int *)(param_1 + 0x2c) != *(int *)(param_1 + 0x24))) {
      local_10 = *(undefined1 **)(param_1 + 0x24);
      if (local_10 < *(undefined1 **)(param_1 + 0x2c)) {
        local_c = (*(int *)(param_1 + 0x2c) - (int)local_10) - 1;
      }
      else {
        local_c = *(int *)(param_1 + 0x28) - (int)local_10;
      }
    }
    if (local_c == 0) {
      *(undefined1 **)(param_1 + 0x30) = local_10;
      uVar5 = FUN_004a52a4(param_1,param_2,local_30);
      local_10 = *(undefined1 **)(param_1 + 0x30);
      if (local_10 < *(undefined1 **)(param_1 + 0x2c)) {
        local_c = (*(int *)(param_1 + 0x2c) - (int)local_10) - 1;
      }
      else {
        local_c = *(int *)(param_1 + 0x28) - (int)local_10;
      }
      if ((local_10 == *(undefined1 **)(param_1 + 0x28)) &&
         (*(int *)(param_1 + 0x2c) != *(int *)(param_1 + 0x24))) {
        local_10 = *(undefined1 **)(param_1 + 0x24);
        if (local_10 < *(undefined1 **)(param_1 + 0x2c)) {
          local_c = (*(int *)(param_1 + 0x2c) - (int)local_10) - 1;
        }
        else {
          local_c = *(int *)(param_1 + 0x28) - (int)local_10;
        }
      }
      if (local_c == 0) {
        *(uint *)(param_1 + 0x20) = local_20;
        *(uint *)(param_1 + 0x1c) = local_1c;
        param_2[1] = local_14;
        param_2[2] = (int)(local_18 + (param_2[2] - *param_2));
        *param_2 = (int)local_18;
        *(undefined1 **)(param_1 + 0x30) = local_10;
        FUN_004a52a4(param_1,param_2,uVar5);
        return;
      }
    }
  }
  local_30 = 0;
  *local_10 = *(undefined1 *)(puVar2 + 2);
  local_10 = local_10 + 1;
  local_c = local_c - 1;
  *puVar2 = 0;
  goto LAB_004a461e;
}

