// rea decompile_all
// name: FUN_0057d010
// address: 0x57d010
// body: available
// range: 0x57d010-0x57d0ae inclusive
// range: 0x57d12f-0x57d8e3 inclusive
// range: 0x57d8e6-0x57dce3 inclusive
// range: 0x57dce6-0x57dd5b inclusive
// range: 0x57dd5e-0x57e4b2 inclusive
// range: 0x57e4b8-0x57e5ff inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_0057d010(int *param_1,int param_2)

{
  int iVar1;
  byte bVar2;
  undefined2 uVar3;
  int *piVar4;
  uint uVar5;
  undefined4 uVar6;
  uint uVar7;
  undefined1 *puVar8;
  uint uVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  byte *pbVar14;
  uint uVar15;
  uint uVar16;
  undefined1 *local_3c;
  uint local_38;
  uint local_34;
  uint local_2c;
  uint local_28;
  undefined4 local_24;
  int local_18;
  undefined1 local_14;
  undefined1 local_13;
  undefined1 local_12;
  undefined1 local_11;
  
  if ((((param_1 == (int *)0x0) || (param_1[7] == 0)) || (param_1[3] == 0)) ||
     ((*param_1 == 0 && (param_1[1] != 0)))) {
    return -2;
  }
  piVar4 = (int *)param_1[7];
  if (*piVar4 == 0xb) {
    *piVar4 = 0xc;
  }
  local_3c = (undefined1 *)param_1[3];
  local_38 = param_1[4];
  uVar5 = param_1[1];
  local_34 = piVar4[0xe];
  pbVar14 = (byte *)*param_1;
  uVar15 = piVar4[0xf];
  local_18 = 0;
  uVar16 = uVar5;
  local_2c = local_38;
  do {
    uVar9 = uVar16;
    switch(*piVar4) {
    case 0:
      if (piVar4[2] == 0) {
        *piVar4 = 0xc;
      }
      else {
        for (; uVar15 < 0x10; uVar15 = uVar15 + 8) {
          uVar9 = 0;
          if (uVar16 == 0) goto LAB_0057e4b8;
          bVar2 = *pbVar14;
          pbVar14 = pbVar14 + 1;
          local_34 = local_34 + ((uint)bVar2 << ((byte)uVar15 & 0x1f));
          uVar16 = uVar16 - 1;
        }
        if (((*(byte *)(piVar4 + 2) & 2) != 0) && (local_34 == 0x8b1f)) {
          iVar10 = FUN_0058153c(0,0,0);
          piVar4[6] = iVar10;
          local_14 = 0x1f;
          local_13 = 0x8b;
          iVar10 = FUN_0058153c(piVar4[6],&local_14,2);
          piVar4[6] = iVar10;
          uVar15 = 0;
          local_34 = 0;
          *piVar4 = 1;
          break;
        }
        piVar4[4] = 0;
        if (piVar4[8] != 0) {
          *(undefined4 *)(piVar4[8] + 0x30) = 0xffffffff;
        }
        if (((*(byte *)(piVar4 + 2) & 1) != 0) &&
           (((local_34 & 0xff) * 0x100 + (local_34 >> 8)) % 0x1f == 0)) {
          if ((local_34 & 0xf) != 8) {
            param_1[6] = (int)s_unknown_compression_method_0077be9b;
            *piVar4 = 0x1d;
            break;
          }
          local_34 = local_34 >> 4;
          uVar15 = uVar15 - 4;
          uVar9 = (local_34 & 0xf) + 8;
          if (piVar4[9] == 0) {
            piVar4[9] = uVar9;
          }
          else if ((uint)piVar4[9] < uVar9) {
            param_1[6] = (int)s_invalid_window_size_0077beb6;
            *piVar4 = 0x1d;
            break;
          }
          piVar4[5] = 1 << (sbyte)uVar9;
          iVar10 = FUN_0058121c(0,0,0);
          piVar4[6] = iVar10;
          param_1[0xc] = iVar10;
          if ((local_34 & 0x200) == 0) {
            iVar10 = 0xb;
          }
          else {
            iVar10 = 9;
          }
          *piVar4 = iVar10;
          uVar15 = 0;
          local_34 = 0;
          break;
        }
        param_1[6] = (int)s_incorrect_header_check_0077be84;
        *piVar4 = 0x1d;
      }
      break;
    case 1:
      for (; uVar15 < 0x10; uVar15 = uVar15 + 8) {
        uVar9 = 0;
        if (uVar16 == 0) goto LAB_0057e4b8;
        bVar2 = *pbVar14;
        pbVar14 = pbVar14 + 1;
        local_34 = local_34 + ((uint)bVar2 << ((byte)uVar15 & 0x1f));
        uVar16 = uVar16 - 1;
      }
      piVar4[4] = local_34;
      if ((local_34 & 0xff) != 8) {
        param_1[6] = (int)s_unknown_compression_method_0077be9b;
        *piVar4 = 0x1d;
        break;
      }
      if ((*(byte *)((int)piVar4 + 0x11) & 0xe0) != 0) {
        param_1[6] = (int)s_unknown_header_flags_set_0077beca;
        *piVar4 = 0x1d;
        break;
      }
      if (piVar4[8] != 0) {
        *(uint *)piVar4[8] = local_34 >> 8 & 1;
      }
      if ((*(byte *)((int)piVar4 + 0x11) & 2) != 0) {
        local_14 = (undefined1)local_34;
        local_13 = (undefined1)(local_34 >> 8);
        iVar10 = FUN_0058153c(piVar4[6],&local_14,2);
        piVar4[6] = iVar10;
      }
      uVar15 = 0;
      local_34 = 0;
      *piVar4 = 2;
    case 2:
      for (; uVar15 < 0x20; uVar15 = uVar15 + 8) {
        uVar9 = 0;
        if (uVar16 == 0) goto LAB_0057e4b8;
        bVar2 = *pbVar14;
        pbVar14 = pbVar14 + 1;
        local_34 = local_34 + ((uint)bVar2 << ((byte)uVar15 & 0x1f));
        uVar16 = uVar16 - 1;
      }
      if (piVar4[8] != 0) {
        *(uint *)(piVar4[8] + 4) = local_34;
      }
      if ((*(byte *)((int)piVar4 + 0x11) & 2) != 0) {
        local_14 = (undefined1)local_34;
        local_13 = (undefined1)(local_34 >> 8);
        local_12 = (undefined1)(local_34 >> 0x10);
        local_11 = (undefined1)(local_34 >> 0x18);
        iVar10 = FUN_0058153c(piVar4[6],&local_14,4);
        piVar4[6] = iVar10;
      }
      uVar15 = 0;
      local_34 = 0;
      *piVar4 = 3;
switchD_0057d0a8_caseD_3:
      for (; uVar15 < 0x10; uVar15 = uVar15 + 8) {
        uVar9 = 0;
        if (uVar16 == 0) goto LAB_0057e4b8;
        bVar2 = *pbVar14;
        pbVar14 = pbVar14 + 1;
        local_34 = local_34 + ((uint)bVar2 << ((byte)uVar15 & 0x1f));
        uVar16 = uVar16 - 1;
      }
      if (piVar4[8] != 0) {
        *(uint *)(piVar4[8] + 8) = local_34 & 0xff;
        *(uint *)(piVar4[8] + 0xc) = local_34 >> 8;
      }
      if ((*(byte *)((int)piVar4 + 0x11) & 2) != 0) {
        local_14 = (undefined1)local_34;
        local_13 = (undefined1)(local_34 >> 8);
        iVar10 = FUN_0058153c(piVar4[6],&local_14,2);
        piVar4[6] = iVar10;
      }
      uVar15 = 0;
      local_34 = 0;
      *piVar4 = 4;
switchD_0057d0a8_caseD_4:
      if ((*(byte *)((int)piVar4 + 0x11) & 4) == 0) {
        if (piVar4[8] != 0) {
          *(undefined4 *)(piVar4[8] + 0x10) = 0;
        }
      }
      else {
        for (; uVar15 < 0x10; uVar15 = uVar15 + 8) {
          uVar9 = 0;
          if (uVar16 == 0) goto LAB_0057e4b8;
          bVar2 = *pbVar14;
          pbVar14 = pbVar14 + 1;
          local_34 = local_34 + ((uint)bVar2 << ((byte)uVar15 & 0x1f));
          uVar16 = uVar16 - 1;
        }
        piVar4[0x10] = local_34;
        if (piVar4[8] != 0) {
          *(uint *)(piVar4[8] + 0x14) = local_34;
        }
        if ((*(byte *)((int)piVar4 + 0x11) & 2) != 0) {
          local_14 = (undefined1)local_34;
          local_13 = (undefined1)(local_34 >> 8);
          iVar10 = FUN_0058153c(piVar4[6],&local_14,2);
          piVar4[6] = iVar10;
        }
        uVar15 = 0;
        local_34 = 0;
      }
      *piVar4 = 5;
      uVar9 = uVar16;
switchD_0057d0a8_caseD_5:
      if ((*(byte *)((int)piVar4 + 0x11) & 4) != 0) {
        local_28 = piVar4[0x10];
        if (uVar9 < (uint)piVar4[0x10]) {
          local_28 = uVar9;
        }
        if (local_28 != 0) {
          if ((piVar4[8] != 0) && (*(int *)(piVar4[8] + 0x10) != 0)) {
            FUN_0057ab38();
          }
          if ((*(byte *)((int)piVar4 + 0x11) & 2) != 0) {
            iVar10 = FUN_0058153c(piVar4[6],pbVar14,local_28);
            piVar4[6] = iVar10;
          }
          uVar9 = uVar9 - local_28;
          pbVar14 = pbVar14 + local_28;
          piVar4[0x10] = piVar4[0x10] - local_28;
        }
        if (piVar4[0x10] != 0) goto LAB_0057e4b8;
      }
      piVar4[0x10] = 0;
      *piVar4 = 6;
switchD_0057d0a8_caseD_6:
      if ((*(byte *)((int)piVar4 + 0x11) & 8) == 0) {
        if (piVar4[8] != 0) {
          *(undefined4 *)(piVar4[8] + 0x1c) = 0;
        }
      }
      else {
        if (uVar9 == 0) goto LAB_0057e4b8;
        local_28 = 0;
        do {
          bVar2 = pbVar14[local_28];
          local_28 = local_28 + 1;
          iVar10 = piVar4[8];
          if (((iVar10 != 0) && (*(int *)(iVar10 + 0x1c) != 0)) &&
             ((uint)piVar4[0x10] < *(uint *)(iVar10 + 0x20))) {
            iVar1 = piVar4[0x10];
            piVar4[0x10] = piVar4[0x10] + 1;
            *(byte *)(*(int *)(iVar10 + 0x1c) + iVar1) = bVar2;
          }
        } while ((bVar2 != 0) && (local_28 < uVar9));
        if ((*(byte *)((int)piVar4 + 0x11) & 2) != 0) {
          iVar10 = FUN_0058153c(piVar4[6],pbVar14,local_28);
          piVar4[6] = iVar10;
        }
        uVar9 = uVar9 - local_28;
        pbVar14 = pbVar14 + local_28;
        if (bVar2 != 0) goto LAB_0057e4b8;
      }
      piVar4[0x10] = 0;
      *piVar4 = 7;
switchD_0057d0a8_caseD_7:
      if ((*(byte *)((int)piVar4 + 0x11) & 0x10) == 0) {
        if (piVar4[8] != 0) {
          *(undefined4 *)(piVar4[8] + 0x24) = 0;
        }
      }
      else {
        if (uVar9 == 0) goto LAB_0057e4b8;
        local_28 = 0;
        do {
          bVar2 = pbVar14[local_28];
          local_28 = local_28 + 1;
          iVar10 = piVar4[8];
          if (((iVar10 != 0) && (*(int *)(iVar10 + 0x24) != 0)) &&
             ((uint)piVar4[0x10] < *(uint *)(iVar10 + 0x28))) {
            iVar1 = piVar4[0x10];
            piVar4[0x10] = piVar4[0x10] + 1;
            *(byte *)(*(int *)(iVar10 + 0x24) + iVar1) = bVar2;
          }
        } while ((bVar2 != 0) && (local_28 < uVar9));
        if ((*(byte *)((int)piVar4 + 0x11) & 2) != 0) {
          iVar10 = FUN_0058153c(piVar4[6],pbVar14,local_28);
          piVar4[6] = iVar10;
        }
        uVar9 = uVar9 - local_28;
        pbVar14 = pbVar14 + local_28;
        if (bVar2 != 0) goto LAB_0057e4b8;
      }
      *piVar4 = 8;
      uVar16 = uVar9;
switchD_0057d0a8_caseD_8:
      if ((*(byte *)((int)piVar4 + 0x11) & 2) != 0) {
        for (; uVar15 < 0x10; uVar15 = uVar15 + 8) {
          uVar9 = 0;
          if (uVar16 == 0) goto LAB_0057e4b8;
          bVar2 = *pbVar14;
          pbVar14 = pbVar14 + 1;
          local_34 = local_34 + ((uint)bVar2 << ((byte)uVar15 & 0x1f));
          uVar16 = uVar16 - 1;
        }
        if ((piVar4[6] & 0xffffU) != local_34) {
          param_1[6] = (int)s_header_crc_mismatch_0077bee3;
          *piVar4 = 0x1d;
          break;
        }
        uVar15 = 0;
        local_34 = 0;
      }
      if (piVar4[8] != 0) {
        *(uint *)(piVar4[8] + 0x2c) = piVar4[4] >> 9 & 1;
        *(undefined4 *)(piVar4[8] + 0x30) = 1;
      }
      iVar10 = FUN_0058153c(0,0,0);
      piVar4[6] = iVar10;
      param_1[0xc] = iVar10;
      *piVar4 = 0xb;
      break;
    case 3:
      goto switchD_0057d0a8_caseD_3;
    case 4:
      goto switchD_0057d0a8_caseD_4;
    case 5:
      goto switchD_0057d0a8_caseD_5;
    case 6:
      goto switchD_0057d0a8_caseD_6;
    case 7:
      goto switchD_0057d0a8_caseD_7;
    case 8:
      goto switchD_0057d0a8_caseD_8;
    case 9:
      for (; uVar15 < 0x20; uVar15 = uVar15 + 8) {
        uVar9 = 0;
        if (uVar16 == 0) goto LAB_0057e4b8;
        bVar2 = *pbVar14;
        pbVar14 = pbVar14 + 1;
        local_34 = local_34 + ((uint)bVar2 << ((byte)uVar15 & 0x1f));
        uVar16 = uVar16 - 1;
      }
      iVar10 = (local_34 >> 0x18) + (local_34 >> 8 & 0xff00) + (local_34 & 0xff00) * 0x100 +
               local_34 * 0x1000000;
      piVar4[6] = iVar10;
      param_1[0xc] = iVar10;
      uVar15 = 0;
      local_34 = 0;
      *piVar4 = 10;
    case 10:
      if (piVar4[3] == 0) {
        param_1[3] = (int)local_3c;
        param_1[4] = local_38;
        *param_1 = (int)pbVar14;
        param_1[1] = uVar16;
        piVar4[0xe] = local_34;
        piVar4[0xf] = uVar15;
        return 2;
      }
      iVar10 = FUN_0058121c(0,0,0);
      piVar4[6] = iVar10;
      param_1[0xc] = iVar10;
      *piVar4 = 0xb;
      uVar9 = uVar16;
switchD_0057d0a8_caseD_b:
      if ((param_2 == 5) || (uVar16 = uVar9, param_2 == 6)) goto LAB_0057e4b8;
switchD_0057d0a8_caseD_c:
      if (piVar4[1] == 0) {
        for (; uVar15 < 3; uVar15 = uVar15 + 8) {
          uVar9 = 0;
          if (uVar16 == 0) goto LAB_0057e4b8;
          bVar2 = *pbVar14;
          pbVar14 = pbVar14 + 1;
          local_34 = local_34 + ((uint)bVar2 << ((byte)uVar15 & 0x1f));
          uVar16 = uVar16 - 1;
        }
        piVar4[1] = local_34 & 1;
        uVar9 = local_34 >> 1 & 3;
        if (uVar9 == 0) {
          *piVar4 = 0xd;
        }
        else if (uVar9 == 1) {
          FUN_0057ceec(piVar4);
          *piVar4 = 0x13;
          if (param_2 == 6) {
            local_34 = local_34 >> 3;
            uVar15 = uVar15 - 3;
            uVar9 = uVar16;
            goto LAB_0057e4b8;
          }
        }
        else if (uVar9 == 2) {
          *piVar4 = 0x10;
        }
        else if (uVar9 == 3) {
          param_1[6] = (int)s_invalid_block_type_0077bef7;
          *piVar4 = 0x1d;
        }
        local_34 = local_34 >> 3;
        uVar15 = uVar15 - 3;
      }
      else {
        local_34 = local_34 >> ((byte)uVar15 & 7);
        uVar15 = uVar15 - (uVar15 & 7);
        *piVar4 = 0x1a;
      }
      break;
    case 0xb:
      goto switchD_0057d0a8_caseD_b;
    case 0xc:
      goto switchD_0057d0a8_caseD_c;
    case 0xd:
      local_34 = local_34 >> (sbyte)(uVar15 & 7);
      for (uVar15 = uVar15 - (uVar15 & 7); uVar15 < 0x20; uVar15 = uVar15 + 8) {
        uVar9 = 0;
        if (uVar16 == 0) goto LAB_0057e4b8;
        bVar2 = *pbVar14;
        pbVar14 = pbVar14 + 1;
        local_34 = local_34 + ((uint)bVar2 << ((byte)uVar15 & 0x1f));
        uVar16 = uVar16 - 1;
      }
      if ((local_34 & 0xffff) == (local_34 >> 0x10 ^ 0xffff)) {
        piVar4[0x10] = local_34 & 0xffff;
        uVar15 = 0;
        local_34 = 0;
        *piVar4 = 0xe;
        uVar9 = uVar16;
        if (param_2 != 6) goto switchD_0057d0a8_caseD_e;
        goto LAB_0057e4b8;
      }
      param_1[6] = (int)s_invalid_stored_block_lengths_0077bf0a;
      *piVar4 = 0x1d;
      break;
    case 0xe:
switchD_0057d0a8_caseD_e:
      *piVar4 = 0xf;
switchD_0057d0a8_caseD_f:
      local_28 = piVar4[0x10];
      if (local_28 == 0) {
        *piVar4 = 0xb;
      }
      else {
        if (uVar16 < local_28) {
          local_28 = uVar16;
        }
        if (local_38 < local_28) {
          local_28 = local_38;
        }
        uVar9 = uVar16;
        if (local_28 == 0) goto LAB_0057e4b8;
        FUN_0057ab38();
        uVar16 = uVar16 - local_28;
        pbVar14 = pbVar14 + local_28;
        local_38 = local_38 - local_28;
        local_3c = local_3c + local_28;
        piVar4[0x10] = piVar4[0x10] - local_28;
      }
      break;
    case 0xf:
      goto switchD_0057d0a8_caseD_f;
    case 0x10:
      for (; uVar15 < 0xe; uVar15 = uVar15 + 8) {
        uVar9 = 0;
        if (uVar16 == 0) goto LAB_0057e4b8;
        bVar2 = *pbVar14;
        pbVar14 = pbVar14 + 1;
        local_34 = local_34 + ((uint)bVar2 << ((byte)uVar15 & 0x1f));
        uVar16 = uVar16 - 1;
      }
      piVar4[0x18] = (local_34 & 0x1f) + 0x101;
      piVar4[0x19] = (local_34 >> 5 & 0x1f) + 1;
      piVar4[0x17] = (local_34 >> 10 & 0xf) + 4;
      local_34 = local_34 >> 0xe;
      uVar15 = uVar15 - 0xe;
      if (((uint)piVar4[0x18] < 0x11f) && ((uint)piVar4[0x19] < 0x1f)) {
        piVar4[0x1a] = 0;
        *piVar4 = 0x11;
        goto switchD_0057d0a8_caseD_11;
      }
      param_1[6] = (int)s_too_many_length_or_distance_symb_0077bf27;
      *piVar4 = 0x1d;
      break;
    case 0x11:
switchD_0057d0a8_caseD_11:
      while ((uint)piVar4[0x1a] < (uint)piVar4[0x17]) {
        for (; uVar15 < 3; uVar15 = uVar15 + 8) {
          uVar9 = 0;
          if (uVar16 == 0) goto LAB_0057e4b8;
          bVar2 = *pbVar14;
          pbVar14 = pbVar14 + 1;
          local_34 = local_34 + ((uint)bVar2 << ((byte)uVar15 & 0x1f));
          uVar16 = uVar16 - 1;
        }
        iVar10 = piVar4[0x1a];
        piVar4[0x1a] = piVar4[0x1a] + 1;
        *(ushort *)((int)piVar4 + (uint)*(ushort *)(&DAT_0077be58 + iVar10 * 2) * 2 + 0x70) =
             (ushort)local_34 & 7;
        local_34 = local_34 >> 3;
        uVar15 = uVar15 - 3;
      }
      while ((uint)piVar4[0x1a] < 0x13) {
        iVar10 = piVar4[0x1a];
        piVar4[0x1a] = piVar4[0x1a] + 1;
        *(undefined2 *)((int)piVar4 + (uint)*(ushort *)(&DAT_0077be58 + iVar10 * 2) * 2 + 0x70) = 0;
      }
      piVar4[0x1b] = (int)(piVar4 + 0x14c);
      piVar4[0x13] = piVar4[0x1b];
      piVar4[0x15] = 7;
      local_18 = FUN_0057ea0c(0,piVar4 + 0x1c,0x13,piVar4 + 0xbc,piVar4 + 0x15,piVar4 + 0x1b);
      if (local_18 == 0) {
        piVar4[0x1a] = 0;
        *piVar4 = 0x12;
switchD_0057d0a8_caseD_12:
        while ((uint)piVar4[0x1a] < (uint)(piVar4[0x18] + piVar4[0x19])) {
          while( true ) {
            uVar6 = *(undefined4 *)
                     (piVar4[0x13] + ((1 << ((byte)piVar4[0x15] & 0x1f)) - 1U & local_34) * 4);
            local_24._1_1_ = (byte)((uint)uVar6 >> 8);
            if (local_24._1_1_ <= uVar15) break;
            uVar9 = uVar16;
            if (uVar16 == 0) goto LAB_0057e4b8;
            bVar2 = *pbVar14;
            pbVar14 = pbVar14 + 1;
            local_34 = local_34 + ((uint)bVar2 << ((byte)uVar15 & 0x1f));
            uVar16 = uVar16 - 1;
            uVar15 = uVar15 + 8;
          }
          local_24._2_2_ = (ushort)((uint)uVar6 >> 0x10);
          if (local_24._2_2_ < 0x10) {
            for (; uVar15 < local_24._1_1_; uVar15 = uVar15 + 8) {
              uVar9 = uVar16;
              if (uVar16 == 0) goto LAB_0057e4b8;
              bVar2 = *pbVar14;
              pbVar14 = pbVar14 + 1;
              local_34 = local_34 + ((uint)bVar2 << ((byte)uVar15 & 0x1f));
              uVar16 = uVar16 - 1;
            }
            local_34 = local_34 >> (local_24._1_1_ & 0x1f);
            uVar15 = uVar15 - local_24._1_1_;
            iVar10 = piVar4[0x1a];
            piVar4[0x1a] = piVar4[0x1a] + 1;
            *(ushort *)((int)piVar4 + iVar10 * 2 + 0x70) = local_24._2_2_;
          }
          else {
            if (local_24._2_2_ == 0x10) {
              for (; uVar15 < local_24._1_1_ + 2; uVar15 = uVar15 + 8) {
                uVar9 = uVar16;
                if (uVar16 == 0) goto LAB_0057e4b8;
                bVar2 = *pbVar14;
                pbVar14 = pbVar14 + 1;
                local_34 = local_34 + ((uint)bVar2 << ((byte)uVar15 & 0x1f));
                uVar16 = uVar16 - 1;
              }
              local_34 = local_34 >> (local_24._1_1_ & 0x1f);
              uVar15 = uVar15 - local_24._1_1_;
              if (piVar4[0x1a] == 0) {
                param_1[6] = (int)s_invalid_bit_length_repeat_0077bf64;
                *piVar4 = 0x1d;
                break;
              }
              uVar3 = *(undefined2 *)((int)piVar4 + piVar4[0x1a] * 2 + 0x6e);
              local_28 = (local_34 & 3) + 3;
              local_34 = local_34 >> 2;
              uVar15 = uVar15 - 2;
            }
            else if (local_24._2_2_ == 0x11) {
              for (; uVar15 < local_24._1_1_ + 3; uVar15 = uVar15 + 8) {
                uVar9 = uVar16;
                if (uVar16 == 0) goto LAB_0057e4b8;
                bVar2 = *pbVar14;
                pbVar14 = pbVar14 + 1;
                local_34 = local_34 + ((uint)bVar2 << ((byte)uVar15 & 0x1f));
                uVar16 = uVar16 - 1;
              }
              local_34 = local_34 >> (local_24._1_1_ & 0x1f);
              uVar3 = 0;
              local_28 = (local_34 & 7) + 3;
              local_34 = local_34 >> 3;
              uVar15 = (uVar15 - local_24._1_1_) - 3;
            }
            else {
              for (; uVar15 < local_24._1_1_ + 7; uVar15 = uVar15 + 8) {
                uVar9 = uVar16;
                if (uVar16 == 0) goto LAB_0057e4b8;
                bVar2 = *pbVar14;
                pbVar14 = pbVar14 + 1;
                local_34 = local_34 + ((uint)bVar2 << ((byte)uVar15 & 0x1f));
                uVar16 = uVar16 - 1;
              }
              local_34 = local_34 >> (local_24._1_1_ & 0x1f);
              uVar3 = 0;
              local_28 = (local_34 & 0x7f) + 0xb;
              local_34 = local_34 >> 7;
              uVar15 = (uVar15 - local_24._1_1_) - 7;
            }
            if ((uint)(piVar4[0x18] + piVar4[0x19]) < piVar4[0x1a] + local_28) {
              param_1[6] = (int)s_invalid_bit_length_repeat_0077bf64;
              *piVar4 = 0x1d;
              break;
            }
            while (local_28 != 0) {
              iVar10 = piVar4[0x1a];
              piVar4[0x1a] = piVar4[0x1a] + 1;
              *(undefined2 *)((int)piVar4 + iVar10 * 2 + 0x70) = uVar3;
              local_28 = local_28 + -1;
            }
          }
        }
        if (*piVar4 != 0x1d) {
          if ((short)piVar4[0x9c] == 0) {
            param_1[6] = (int)s_invalid_code____missing_end_of_b_0077bf7e;
            *piVar4 = 0x1d;
          }
          else {
            piVar4[0x1b] = (int)(piVar4 + 0x14c);
            piVar4[0x13] = piVar4[0x1b];
            piVar4[0x15] = 9;
            local_18 = FUN_0057ea0c(1,piVar4 + 0x1c,piVar4[0x18],piVar4 + 0xbc,piVar4 + 0x15,
                                    piVar4 + 0x1b);
            if (local_18 == 0) {
              piVar4[0x14] = piVar4[0x1b];
              piVar4[0x16] = 6;
              local_18 = FUN_0057ea0c(2,(int)piVar4 + piVar4[0x18] * 2 + 0x70,piVar4[0x19],
                                      piVar4 + 0xbc,piVar4 + 0x16,piVar4 + 0x1b);
              if (local_18 == 0) {
                *piVar4 = 0x13;
                uVar9 = uVar16;
                if (param_2 == 6) goto LAB_0057e4b8;
switchD_0057d0a8_caseD_13:
                *piVar4 = 0x14;
switchD_0057d0a8_caseD_14:
                if ((5 < uVar16) && (0x101 < local_38)) {
                  param_1[3] = (int)local_3c;
                  param_1[4] = local_38;
                  *param_1 = (int)pbVar14;
                  param_1[1] = uVar16;
                  piVar4[0xe] = local_34;
                  piVar4[0xf] = uVar15;
                  FUN_0057eea4(param_1,local_2c);
                  local_3c = (undefined1 *)param_1[3];
                  local_38 = param_1[4];
                  pbVar14 = (byte *)*param_1;
                  uVar16 = param_1[1];
                  local_34 = piVar4[0xe];
                  uVar15 = piVar4[0xf];
                  if (*piVar4 == 0xb) {
                    piVar4[0x6f1] = -1;
                  }
                  break;
                }
                piVar4[0x6f1] = 0;
                while( true ) {
                  uVar7 = *(uint *)(piVar4[0x13] +
                                   ((1 << ((byte)piVar4[0x15] & 0x1f)) - 1U & local_34) * 4);
                  local_24._1_1_ = (byte)(uVar7 >> 8);
                  if (local_24._1_1_ <= uVar15) break;
                  uVar9 = uVar16;
                  if (uVar16 == 0) goto LAB_0057e4b8;
                  bVar2 = *pbVar14;
                  pbVar14 = pbVar14 + 1;
                  local_34 = local_34 + ((uint)bVar2 << ((byte)uVar15 & 0x1f));
                  uVar16 = uVar16 - 1;
                  uVar15 = uVar15 + 8;
                }
                local_24._0_1_ = (char)uVar7;
                if (((char)local_24 != '\0') && ((uVar7 & 0xf0) == 0)) {
                  for (; uVar9 = *(uint *)(piVar4[0x13] +
                                          ((((1 << (local_24._1_1_ + (char)local_24 & 0x1f)) - 1U &
                                            local_34) >> (local_24._1_1_ & 0x1f)) + (uVar7 >> 0x10))
                                          * 4), uVar15 < (uint)local_24._1_1_ + (uVar9 >> 8 & 0xff);
                      uVar15 = uVar15 + 8) {
                    uVar9 = uVar16;
                    if (uVar16 == 0) goto LAB_0057e4b8;
                    bVar2 = *pbVar14;
                    pbVar14 = pbVar14 + 1;
                    local_34 = local_34 + ((uint)bVar2 << ((byte)uVar15 & 0x1f));
                    uVar16 = uVar16 - 1;
                  }
                  local_34 = local_34 >> (local_24._1_1_ & 0x1f);
                  uVar15 = uVar15 - local_24._1_1_;
                  piVar4[0x6f1] = piVar4[0x6f1] + (uint)local_24._1_1_;
                  uVar7 = uVar9;
                }
                local_24 = uVar7;
                local_34 = local_34 >> (local_24._1_1_ & 0x1f);
                uVar15 = uVar15 - local_24._1_1_;
                piVar4[0x6f1] = piVar4[0x6f1] + (uint)local_24._1_1_;
                piVar4[0x10] = local_24 >> 0x10;
                if ((char)local_24 == '\0') {
                  *piVar4 = 0x19;
                }
                else if ((local_24 & 0x20) == 0) {
                  if ((local_24 & 0x40) == 0) {
                    piVar4[0x12] = local_24 & 0xf;
                    *piVar4 = 0x15;
switchD_0057d0a8_caseD_15:
                    if (piVar4[0x12] != 0) {
                      for (; uVar15 < (uint)piVar4[0x12]; uVar15 = uVar15 + 8) {
                        uVar9 = uVar16;
                        if (uVar16 == 0) goto LAB_0057e4b8;
                        bVar2 = *pbVar14;
                        pbVar14 = pbVar14 + 1;
                        local_34 = local_34 + ((uint)bVar2 << ((byte)uVar15 & 0x1f));
                        uVar16 = uVar16 - 1;
                      }
                      piVar4[0x10] = piVar4[0x10] +
                                     ((1 << ((byte)piVar4[0x12] & 0x1f)) - 1U & local_34);
                      local_34 = local_34 >> ((byte)piVar4[0x12] & 0x1f);
                      uVar15 = uVar15 - piVar4[0x12];
                      piVar4[0x6f1] = piVar4[0x6f1] + piVar4[0x12];
                    }
                    piVar4[0x6f2] = piVar4[0x10];
                    *piVar4 = 0x16;
switchD_0057d0a8_caseD_16:
                    while( true ) {
                      uVar7 = *(uint *)(piVar4[0x14] +
                                       ((1 << ((byte)piVar4[0x16] & 0x1f)) - 1U & local_34) * 4);
                      local_24._1_1_ = (byte)(uVar7 >> 8);
                      if (local_24._1_1_ <= uVar15) break;
                      uVar9 = uVar16;
                      if (uVar16 == 0) goto LAB_0057e4b8;
                      bVar2 = *pbVar14;
                      pbVar14 = pbVar14 + 1;
                      local_34 = local_34 + ((uint)bVar2 << ((byte)uVar15 & 0x1f));
                      uVar16 = uVar16 - 1;
                      uVar15 = uVar15 + 8;
                    }
                    local_24._0_1_ = (char)uVar7;
                    if ((uVar7 & 0xf0) == 0) {
                      for (; uVar9 = *(uint *)(piVar4[0x14] +
                                              ((((1 << (local_24._1_1_ + (char)local_24 & 0x1f)) -
                                                 1U & local_34) >> (local_24._1_1_ & 0x1f)) +
                                              (uVar7 >> 0x10)) * 4),
                          uVar15 < (uint)local_24._1_1_ + (uVar9 >> 8 & 0xff); uVar15 = uVar15 + 8)
                      {
                        uVar9 = uVar16;
                        if (uVar16 == 0) goto LAB_0057e4b8;
                        bVar2 = *pbVar14;
                        pbVar14 = pbVar14 + 1;
                        local_34 = local_34 + ((uint)bVar2 << ((byte)uVar15 & 0x1f));
                        uVar16 = uVar16 - 1;
                      }
                      local_34 = local_34 >> (local_24._1_1_ & 0x1f);
                      uVar15 = uVar15 - local_24._1_1_;
                      piVar4[0x6f1] = piVar4[0x6f1] + (uint)local_24._1_1_;
                      uVar7 = uVar9;
                    }
                    local_24 = uVar7;
                    local_34 = local_34 >> (local_24._1_1_ & 0x1f);
                    uVar15 = uVar15 - local_24._1_1_;
                    piVar4[0x6f1] = piVar4[0x6f1] + (uint)local_24._1_1_;
                    if ((local_24 & 0x40) != 0) {
                      param_1[6] = (int)s_invalid_distance_code_0077bff1;
                      *piVar4 = 0x1d;
                      break;
                    }
                    piVar4[0x11] = local_24 >> 0x10;
                    piVar4[0x12] = local_24 & 0xf;
                    *piVar4 = 0x17;
switchD_0057d0a8_caseD_17:
                    if (piVar4[0x12] != 0) {
                      for (; uVar15 < (uint)piVar4[0x12]; uVar15 = uVar15 + 8) {
                        uVar9 = uVar16;
                        if (uVar16 == 0) goto LAB_0057e4b8;
                        bVar2 = *pbVar14;
                        pbVar14 = pbVar14 + 1;
                        local_34 = local_34 + ((uint)bVar2 << ((byte)uVar15 & 0x1f));
                        uVar16 = uVar16 - 1;
                      }
                      piVar4[0x11] = piVar4[0x11] +
                                     ((1 << ((byte)piVar4[0x12] & 0x1f)) - 1U & local_34);
                      local_34 = local_34 >> ((byte)piVar4[0x12] & 0x1f);
                      uVar15 = uVar15 - piVar4[0x12];
                      piVar4[0x6f1] = piVar4[0x6f1] + piVar4[0x12];
                    }
                    *piVar4 = 0x18;
switchD_0057d0a8_caseD_18:
                    uVar9 = uVar16;
                    if (local_38 == 0) goto LAB_0057e4b8;
                    if (local_2c - local_38 < (uint)piVar4[0x11]) {
                      local_28 = piVar4[0x11] - (local_2c - local_38);
                      if (((uint)piVar4[0xb] < local_28) && (piVar4[0x6f0] != 0)) {
                        param_1[6] = (int)s_invalid_distance_too_far_back_0077c007;
                        *piVar4 = 0x1d;
                        break;
                      }
                      uVar9 = piVar4[0xc];
                      if (uVar9 < local_28) {
                        local_28 = local_28 - uVar9;
                        puVar8 = (undefined1 *)((piVar4[10] - local_28) + piVar4[0xd]);
                      }
                      else {
                        puVar8 = (undefined1 *)((uVar9 - local_28) + piVar4[0xd]);
                      }
                      if ((uint)piVar4[0x10] < local_28) {
                        local_28 = piVar4[0x10];
                      }
                    }
                    else {
                      local_28 = piVar4[0x10];
                      puVar8 = local_3c + -piVar4[0x11];
                    }
                    if (local_38 < local_28) {
                      local_28 = local_38;
                    }
                    local_38 = local_38 - local_28;
                    piVar4[0x10] = piVar4[0x10] - local_28;
                    do {
                      *local_3c = *puVar8;
                      puVar8 = puVar8 + 1;
                      local_3c = local_3c + 1;
                      local_28 = local_28 - 1;
                    } while (local_28 != 0);
                    if (piVar4[0x10] == 0) {
                      *piVar4 = 0x14;
                    }
                    break;
                  }
                  param_1[6] = (int)s_invalid_literal_length_code_0077bfd5;
                  *piVar4 = 0x1d;
                }
                else {
                  piVar4[0x6f1] = -1;
                  *piVar4 = 0xb;
                }
              }
              else {
                param_1[6] = (int)s_invalid_distances_set_0077bfbf;
                *piVar4 = 0x1d;
              }
            }
            else {
              param_1[6] = (int)s_invalid_literal_lengths_set_0077bfa3;
              *piVar4 = 0x1d;
            }
          }
        }
      }
      else {
        param_1[6] = (int)s_invalid_code_lengths_set_0077bf4b;
        *piVar4 = 0x1d;
      }
      break;
    case 0x12:
      goto switchD_0057d0a8_caseD_12;
    case 0x13:
      goto switchD_0057d0a8_caseD_13;
    case 0x14:
      goto switchD_0057d0a8_caseD_14;
    case 0x15:
      goto switchD_0057d0a8_caseD_15;
    case 0x16:
      goto switchD_0057d0a8_caseD_16;
    case 0x17:
      goto switchD_0057d0a8_caseD_17;
    case 0x18:
      goto switchD_0057d0a8_caseD_18;
    case 0x19:
      if (local_38 == 0) goto LAB_0057e4b8;
      *local_3c = (char)piVar4[0x10];
      local_3c = local_3c + 1;
      local_38 = local_38 - 1;
      *piVar4 = 0x14;
      break;
    case 0x1a:
      if (piVar4[2] != 0) {
        for (; uVar15 < 0x20; uVar15 = uVar15 + 8) {
          uVar9 = 0;
          if (uVar16 == 0) goto LAB_0057e4b8;
          bVar2 = *pbVar14;
          pbVar14 = pbVar14 + 1;
          local_34 = local_34 + ((uint)bVar2 << ((byte)uVar15 & 0x1f));
          uVar16 = uVar16 - 1;
        }
        iVar10 = local_2c - local_38;
        param_1[5] = param_1[5] + iVar10;
        piVar4[7] = piVar4[7] + iVar10;
        if (iVar10 != 0) {
          if (piVar4[4] == 0) {
            iVar10 = FUN_0058121c(piVar4[6],(int)local_3c - iVar10,iVar10);
          }
          else {
            iVar10 = FUN_0058153c(piVar4[6],(int)local_3c - iVar10,iVar10);
          }
          piVar4[6] = iVar10;
          param_1[0xc] = iVar10;
        }
        local_2c = local_38;
        if (piVar4[4] == 0) {
          uVar9 = (local_34 >> 0x18) + (local_34 >> 8 & 0xff00) + (local_34 & 0xff00) * 0x100 +
                  local_34 * 0x1000000;
        }
        else {
          uVar9 = local_34;
        }
        if (uVar9 != piVar4[6]) {
          param_1[6] = (int)s_incorrect_data_check_0077c025;
          *piVar4 = 0x1d;
          break;
        }
        uVar15 = 0;
        local_34 = 0;
      }
      *piVar4 = 0x1b;
      goto switchD_0057d0a8_caseD_1b;
    case 0x1b:
switchD_0057d0a8_caseD_1b:
      if ((piVar4[2] == 0) || (piVar4[4] == 0)) {
LAB_0057e485:
        *piVar4 = 0x1c;
        goto switchD_0057d0a8_caseD_1c;
      }
      for (; uVar15 < 0x20; uVar15 = uVar15 + 8) {
        uVar9 = 0;
        if (uVar16 == 0) goto LAB_0057e4b8;
        bVar2 = *pbVar14;
        pbVar14 = pbVar14 + 1;
        local_34 = local_34 + ((uint)bVar2 << ((byte)uVar15 & 0x1f));
        uVar16 = uVar16 - 1;
      }
      if (piVar4[7] == local_34) {
        uVar15 = 0;
        local_34 = 0;
        goto LAB_0057e485;
      }
      param_1[6] = (int)s_incorrect_length_check_0077c03a;
      *piVar4 = 0x1d;
      break;
    case 0x1c:
switchD_0057d0a8_caseD_1c:
      local_18 = 1;
      uVar9 = uVar16;
LAB_0057e4b8:
      param_1[3] = (int)local_3c;
      param_1[4] = local_38;
      *param_1 = (int)pbVar14;
      param_1[1] = uVar9;
      piVar4[0xe] = local_34;
      piVar4[0xf] = uVar15;
      if (((piVar4[10] != 0) || ((*piVar4 < 0x1a && (param_1[4] != local_2c)))) &&
         (iVar10 = FUN_0057cf0c(param_1,local_2c), iVar10 != 0)) {
        *piVar4 = 0x1e;
        return -4;
      }
      iVar10 = uVar5 - param_1[1];
      iVar1 = local_2c - param_1[4];
      param_1[2] = param_1[2] + iVar10;
      param_1[5] = param_1[5] + iVar1;
      piVar4[7] = piVar4[7] + iVar1;
      if ((piVar4[2] != 0) && (iVar1 != 0)) {
        if (piVar4[4] == 0) {
          iVar11 = FUN_0058121c(piVar4[6],param_1[3] - iVar1,iVar1);
        }
        else {
          iVar11 = FUN_0058153c(piVar4[6],param_1[3] - iVar1,iVar1);
        }
        piVar4[6] = iVar11;
        param_1[0xc] = iVar11;
      }
      if (piVar4[1] == 0) {
        iVar11 = 0;
      }
      else {
        iVar11 = 0x40;
      }
      if (*piVar4 == 0xb) {
        iVar13 = 0x80;
      }
      else {
        iVar13 = 0;
      }
      if ((*piVar4 == 0x13) || (*piVar4 == 0xe)) {
        iVar12 = 0x100;
      }
      else {
        iVar12 = 0;
      }
      param_1[0xb] = iVar11 + piVar4[0xf] + iVar13 + iVar12;
      if ((((iVar10 == 0) && (iVar1 == 0)) || (param_2 == 4)) && (local_18 == 0)) {
        local_18 = -5;
      }
      return local_18;
    case 0x1d:
      local_18 = -3;
      goto LAB_0057e4b8;
    case 0x1e:
      return -4;
    default:
      return -2;
    }
  } while( true );
}

