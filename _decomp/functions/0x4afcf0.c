// rea decompile_all
// name: FUN_004afcf0
// address: 0x4afcf0
// body: available
// range: 0x4afcf0-0x4afd8e inclusive
// range: 0x4b1077-0x4b1080 inclusive
// range: 0x4b11aa-0x4b11b1 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_004afcf0(int *param_1,int param_2)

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
  byte *pbVar13;
  uint uVar14;
  uint uVar15;
  undefined1 *local_3c;
  uint local_38;
  uint local_34;
  uint local_2c;
  uint uStack_28;
  undefined4 uStack_24;
  int local_18;
  undefined1 uStack_14;
  undefined1 uStack_13;
  undefined1 uStack_12;
  undefined1 uStack_11;
  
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
  pbVar13 = (byte *)*param_1;
  local_34 = piVar4[0xe];
  uVar14 = piVar4[0xf];
  local_18 = 0;
  uVar9 = uVar5;
  local_2c = local_38;
  do {
    uVar15 = uVar9;
    switch(*piVar4) {
    case 0:
      uVar15 = uVar9;
      if (piVar4[2] == 0) {
        *piVar4 = 0xc;
      }
      else {
        for (; uVar14 < 0x10; uVar14 = uVar14 + 8) {
          uVar9 = 0;
          if (uVar15 == 0) goto LAB_004b1081;
          bVar2 = *pbVar13;
          pbVar13 = pbVar13 + 1;
          local_34 = local_34 + ((uint)bVar2 << ((byte)uVar14 & 0x1f));
          uVar15 = uVar15 - 1;
        }
        uVar9 = uVar15;
        if (((*(byte *)(piVar4 + 2) & 2) == 0) || (local_34 != 0x8b1f)) {
          piVar4[4] = 0;
          if (piVar4[8] != 0) {
            *(undefined4 *)(piVar4[8] + 0x30) = 0xffffffff;
          }
          if (((*(byte *)(piVar4 + 2) & 1) == 0) ||
             (((local_34 & 0xff) * 0x100 + (local_34 >> 8)) % 0x1f != 0)) {
            param_1[6] = (int)s_incorrect_header_check_00778584;
            *piVar4 = 0x1b;
          }
          else if ((local_34 & 0xf) == 8) {
            local_34 = local_34 >> 4;
            uVar14 = uVar14 - 4;
            uVar15 = (local_34 & 0xf) + 8;
            if ((uint)piVar4[9] < uVar15) {
              param_1[6] = (int)s_invalid_window_size_007785b6;
              *piVar4 = 0x1b;
            }
            else {
              piVar4[5] = 1 << (sbyte)uVar15;
              iVar10 = FUN_004b1eb4(0,0,0);
              piVar4[6] = iVar10;
              param_1[0xc] = iVar10;
              if ((local_34 & 0x200) == 0) {
                iVar10 = 0xb;
              }
              else {
                iVar10 = 9;
              }
              *piVar4 = iVar10;
              local_34 = 0;
              uVar14 = 0;
            }
          }
          else {
            param_1[6] = (int)s_unknown_compression_method_0077859b;
            *piVar4 = 0x1b;
          }
        }
        else {
          iVar10 = FUN_004b21c4(0,0,0);
          piVar4[6] = iVar10;
          uStack_14 = 0x1f;
          uStack_13 = 0x8b;
          iVar10 = FUN_004b21c4(piVar4[6],&uStack_14,2);
          piVar4[6] = iVar10;
          local_34 = 0;
          uVar14 = 0;
          *piVar4 = 1;
        }
      }
      break;
    case 1:
      for (; uVar14 < 0x10; uVar14 = uVar14 + 8) {
        uVar9 = 0;
        if (uVar15 == 0) goto LAB_004b1081;
        bVar2 = *pbVar13;
        pbVar13 = pbVar13 + 1;
        local_34 = local_34 + ((uint)bVar2 << ((byte)uVar14 & 0x1f));
        uVar15 = uVar15 - 1;
      }
      piVar4[4] = local_34;
      uVar9 = uVar15;
      if ((local_34 & 0xff) != 8) {
        param_1[6] = (int)s_unknown_compression_method_0077859b;
        *piVar4 = 0x1b;
        break;
      }
      if ((*(byte *)((int)piVar4 + 0x11) & 0xe0) != 0) {
        param_1[6] = (int)s_unknown_header_flags_set_007785ca;
        *piVar4 = 0x1b;
        break;
      }
      if (piVar4[8] != 0) {
        *(uint *)piVar4[8] = local_34 >> 8 & 1;
      }
      if ((*(byte *)((int)piVar4 + 0x11) & 2) != 0) {
        uStack_14 = (undefined1)local_34;
        uStack_13 = (undefined1)(local_34 >> 8);
        iVar10 = FUN_004b21c4(piVar4[6],&uStack_14,2);
        piVar4[6] = iVar10;
      }
      uVar14 = 0;
      local_34 = 0;
      *piVar4 = 2;
    case 2:
      for (; uVar14 < 0x20; uVar14 = uVar14 + 8) {
        uVar9 = 0;
        if (uVar15 == 0) goto LAB_004b1081;
        bVar2 = *pbVar13;
        pbVar13 = pbVar13 + 1;
        local_34 = local_34 + ((uint)bVar2 << ((byte)uVar14 & 0x1f));
        uVar15 = uVar15 - 1;
      }
      if (piVar4[8] != 0) {
        *(uint *)(piVar4[8] + 4) = local_34;
      }
      if ((*(byte *)((int)piVar4 + 0x11) & 2) != 0) {
        uStack_14 = (undefined1)local_34;
        uStack_13 = (undefined1)(local_34 >> 8);
        uStack_12 = (undefined1)(local_34 >> 0x10);
        uStack_11 = (undefined1)(local_34 >> 0x18);
        iVar10 = FUN_004b21c4(piVar4[6],&uStack_14,4);
        piVar4[6] = iVar10;
      }
      uVar14 = 0;
      local_34 = 0;
      *piVar4 = 3;
code_r0x004b00b9:
      for (; uVar14 < 0x10; uVar14 = uVar14 + 8) {
        uVar9 = 0;
        if (uVar15 == 0) goto LAB_004b1081;
        bVar2 = *pbVar13;
        pbVar13 = pbVar13 + 1;
        local_34 = local_34 + ((uint)bVar2 << ((byte)uVar14 & 0x1f));
        uVar15 = uVar15 - 1;
      }
      if (piVar4[8] != 0) {
        *(uint *)(piVar4[8] + 8) = local_34 & 0xff;
        *(uint *)(piVar4[8] + 0xc) = local_34 >> 8;
      }
      if ((*(byte *)((int)piVar4 + 0x11) & 2) != 0) {
        uStack_14 = (undefined1)local_34;
        uStack_13 = (undefined1)(local_34 >> 8);
        iVar10 = FUN_004b21c4(piVar4[6],&uStack_14,2);
        piVar4[6] = iVar10;
      }
      uVar14 = 0;
      local_34 = 0;
      *piVar4 = 4;
code_r0x004b013b:
      if ((*(byte *)((int)piVar4 + 0x11) & 4) == 0) {
        if (piVar4[8] != 0) {
          *(undefined4 *)(piVar4[8] + 0x10) = 0;
        }
      }
      else {
        for (; uVar14 < 0x10; uVar14 = uVar14 + 8) {
          uVar9 = 0;
          if (uVar15 == 0) goto LAB_004b1081;
          bVar2 = *pbVar13;
          pbVar13 = pbVar13 + 1;
          local_34 = local_34 + ((uint)bVar2 << ((byte)uVar14 & 0x1f));
          uVar15 = uVar15 - 1;
        }
        piVar4[0x10] = local_34;
        if (piVar4[8] != 0) {
          *(uint *)(piVar4[8] + 0x14) = local_34;
        }
        if ((*(byte *)((int)piVar4 + 0x11) & 2) != 0) {
          uStack_14 = (undefined1)local_34;
          uStack_13 = (undefined1)(local_34 >> 8);
          iVar10 = FUN_004b21c4(piVar4[6],&uStack_14,2);
          piVar4[6] = iVar10;
        }
        uVar14 = 0;
        local_34 = 0;
      }
      *piVar4 = 5;
      uVar9 = uVar15;
code_r0x004b01c7:
      if ((*(byte *)((int)piVar4 + 0x11) & 4) != 0) {
        uStack_28 = piVar4[0x10];
        if (uVar9 < (uint)piVar4[0x10]) {
          uStack_28 = uVar9;
        }
        if (uStack_28 != 0) {
          if ((piVar4[8] != 0) && (*(int *)(piVar4[8] + 0x10) != 0)) {
            FUN_004af620();
          }
          if ((*(byte *)((int)piVar4 + 0x11) & 2) != 0) {
            iVar10 = FUN_004b21c4(piVar4[6],pbVar13,uStack_28);
            piVar4[6] = iVar10;
          }
          uVar9 = uVar9 - uStack_28;
          pbVar13 = pbVar13 + uStack_28;
          piVar4[0x10] = piVar4[0x10] - uStack_28;
        }
        if (piVar4[0x10] != 0) goto LAB_004b1081;
      }
      piVar4[0x10] = 0;
      *piVar4 = 6;
code_r0x004b0275:
      if ((*(byte *)((int)piVar4 + 0x11) & 8) == 0) {
        if (piVar4[8] != 0) {
          *(undefined4 *)(piVar4[8] + 0x1c) = 0;
        }
      }
      else {
        if (uVar9 == 0) goto LAB_004b1081;
        uStack_28 = 0;
        do {
          bVar2 = pbVar13[uStack_28];
          uStack_28 = uStack_28 + 1;
          iVar10 = piVar4[8];
          if (((iVar10 != 0) && (*(int *)(iVar10 + 0x1c) != 0)) &&
             ((uint)piVar4[0x10] < *(uint *)(iVar10 + 0x20))) {
            iVar1 = piVar4[0x10];
            piVar4[0x10] = piVar4[0x10] + 1;
            *(byte *)(*(int *)(iVar10 + 0x1c) + iVar1) = bVar2;
          }
        } while ((bVar2 != 0) && (uStack_28 < uVar9));
        if ((*(byte *)((int)piVar4 + 0x11) & 2) != 0) {
          iVar10 = FUN_004b21c4(piVar4[6],pbVar13,uStack_28);
          piVar4[6] = iVar10;
        }
        uVar9 = uVar9 - uStack_28;
        pbVar13 = pbVar13 + uStack_28;
        if (bVar2 != 0) goto LAB_004b1081;
      }
      piVar4[0x10] = 0;
      *piVar4 = 7;
code_r0x004b0312:
      if ((*(byte *)((int)piVar4 + 0x11) & 0x10) == 0) {
        if (piVar4[8] != 0) {
          *(undefined4 *)(piVar4[8] + 0x24) = 0;
        }
      }
      else {
        if (uVar9 == 0) goto LAB_004b1081;
        uStack_28 = 0;
        do {
          bVar2 = pbVar13[uStack_28];
          uStack_28 = uStack_28 + 1;
          iVar10 = piVar4[8];
          if (((iVar10 != 0) && (*(int *)(iVar10 + 0x24) != 0)) &&
             ((uint)piVar4[0x10] < *(uint *)(iVar10 + 0x28))) {
            iVar1 = piVar4[0x10];
            piVar4[0x10] = piVar4[0x10] + 1;
            *(byte *)(*(int *)(iVar10 + 0x24) + iVar1) = bVar2;
          }
        } while ((bVar2 != 0) && (uStack_28 < uVar9));
        if ((*(byte *)((int)piVar4 + 0x11) & 2) != 0) {
          iVar10 = FUN_004b21c4(piVar4[6],pbVar13,uStack_28);
          piVar4[6] = iVar10;
        }
        uVar9 = uVar9 - uStack_28;
        pbVar13 = pbVar13 + uStack_28;
        if (bVar2 != 0) goto LAB_004b1081;
      }
      *piVar4 = 8;
      uVar15 = uVar9;
code_r0x004b03aa:
      if ((*(byte *)((int)piVar4 + 0x11) & 2) != 0) {
        for (; uVar14 < 0x10; uVar14 = uVar14 + 8) {
          uVar9 = 0;
          if (uVar15 == 0) goto LAB_004b1081;
          bVar2 = *pbVar13;
          pbVar13 = pbVar13 + 1;
          local_34 = local_34 + ((uint)bVar2 << ((byte)uVar14 & 0x1f));
          uVar15 = uVar15 - 1;
        }
        if ((piVar4[6] & 0xffffU) != local_34) {
          param_1[6] = (int)s_header_crc_mismatch_007785e3;
          *piVar4 = 0x1b;
          uVar9 = uVar15;
          break;
        }
        uVar14 = 0;
        local_34 = 0;
      }
      if (piVar4[8] != 0) {
        *(uint *)(piVar4[8] + 0x2c) = piVar4[4] >> 9 & 1;
        *(undefined4 *)(piVar4[8] + 0x30) = 1;
      }
      iVar10 = FUN_004b21c4(0,0,0);
      piVar4[6] = iVar10;
      param_1[0xc] = iVar10;
      *piVar4 = 0xb;
      uVar9 = uVar15;
      break;
    case 3:
      goto code_r0x004b00b9;
    case 4:
      goto code_r0x004b013b;
    case 5:
      goto code_r0x004b01c7;
    case 6:
      goto code_r0x004b0275;
    case 7:
      goto code_r0x004b0312;
    case 8:
      goto code_r0x004b03aa;
    case 9:
      for (; uVar14 < 0x20; uVar14 = uVar14 + 8) {
        uVar9 = 0;
        if (uVar15 == 0) goto LAB_004b1081;
        bVar2 = *pbVar13;
        pbVar13 = pbVar13 + 1;
        local_34 = local_34 + ((uint)bVar2 << ((byte)uVar14 & 0x1f));
        uVar15 = uVar15 - 1;
      }
      iVar10 = (local_34 >> 0x18) + (local_34 >> 8 & 0xff00) + (local_34 & 0xff00) * 0x100 +
               local_34 * 0x1000000;
      piVar4[6] = iVar10;
      param_1[0xc] = iVar10;
      local_34 = 0;
      *piVar4 = 10;
      uVar14 = 0;
    case 10:
      if (piVar4[3] == 0) {
        param_1[3] = (int)local_3c;
        param_1[4] = local_38;
        *param_1 = (int)pbVar13;
        param_1[1] = uVar15;
        piVar4[0xe] = local_34;
        piVar4[0xf] = uVar14;
        return 2;
      }
      iVar10 = FUN_004b1eb4(0,0,0);
      piVar4[6] = iVar10;
      param_1[0xc] = iVar10;
      *piVar4 = 0xb;
      uVar9 = uVar15;
code_r0x004b0504:
      if (param_2 == 5) goto LAB_004b1081;
LAB_004b050f:
      uVar15 = uVar9;
      if (piVar4[1] == 0) {
        for (; uVar14 < 3; uVar14 = uVar14 + 8) {
          uVar9 = 0;
          if (uVar15 == 0) goto LAB_004b1081;
          bVar2 = *pbVar13;
          pbVar13 = pbVar13 + 1;
          local_34 = local_34 + ((uint)bVar2 << ((byte)uVar14 & 0x1f));
          uVar15 = uVar15 - 1;
        }
        piVar4[1] = local_34 & 1;
        uVar9 = local_34 >> 1 & 3;
        if (uVar9 == 0) {
          *piVar4 = 0xd;
        }
        else if (uVar9 == 1) {
          FUN_004afbcc(piVar4);
          *piVar4 = 0x12;
        }
        else if (uVar9 == 2) {
          *piVar4 = 0xf;
        }
        else if (uVar9 == 3) {
          param_1[6] = (int)s_invalid_block_type_007785f7;
          *piVar4 = 0x1b;
        }
        local_34 = local_34 >> 3;
        uVar14 = uVar14 - 3;
        uVar9 = uVar15;
      }
      else {
        local_34 = local_34 >> ((byte)uVar14 & 7);
        uVar14 = uVar14 - (uVar14 & 7);
        *piVar4 = 0x18;
      }
      break;
    case 0xb:
      goto code_r0x004b0504;
    case 0xc:
      goto LAB_004b050f;
    case 0xd:
      local_34 = local_34 >> (sbyte)(uVar14 & 7);
      uVar15 = uVar9;
      for (uVar14 = uVar14 - (uVar14 & 7); uVar14 < 0x20; uVar14 = uVar14 + 8) {
        uVar9 = 0;
        if (uVar15 == 0) goto LAB_004b1081;
        bVar2 = *pbVar13;
        pbVar13 = pbVar13 + 1;
        local_34 = local_34 + ((uint)bVar2 << ((byte)uVar14 & 0x1f));
        uVar15 = uVar15 - 1;
      }
      uVar9 = uVar15;
      if ((local_34 & 0xffff) == (local_34 >> 0x10 ^ 0xffff)) {
        piVar4[0x10] = local_34 & 0xffff;
        local_34 = 0;
        uVar14 = 0;
        *piVar4 = 0xe;
        goto code_r0x004b0626;
      }
      param_1[6] = (int)s_invalid_stored_block_lengths_0077860a;
      *piVar4 = 0x1b;
      break;
    case 0xe:
code_r0x004b0626:
      uStack_28 = piVar4[0x10];
      if (uStack_28 == 0) {
        *piVar4 = 0xb;
      }
      else {
        if (uVar9 < uStack_28) {
          uStack_28 = uVar9;
        }
        if (local_38 < uStack_28) {
          uStack_28 = local_38;
        }
        if (uStack_28 == 0) goto LAB_004b1081;
        FUN_004af620();
        pbVar13 = pbVar13 + uStack_28;
        local_38 = local_38 - uStack_28;
        local_3c = local_3c + uStack_28;
        piVar4[0x10] = piVar4[0x10] - uStack_28;
        uVar9 = uVar9 - uStack_28;
      }
      break;
    case 0xf:
      uVar15 = uVar9;
      for (; uVar14 < 0xe; uVar14 = uVar14 + 8) {
        uVar9 = 0;
        if (uVar15 == 0) goto LAB_004b1081;
        bVar2 = *pbVar13;
        pbVar13 = pbVar13 + 1;
        local_34 = local_34 + ((uint)bVar2 << ((byte)uVar14 & 0x1f));
        uVar15 = uVar15 - 1;
      }
      uVar14 = uVar14 - 0xe;
      piVar4[0x18] = (local_34 & 0x1f) + 0x101;
      piVar4[0x19] = (local_34 >> 5 & 0x1f) + 1;
      piVar4[0x17] = (local_34 >> 10 & 0xf) + 4;
      local_34 = local_34 >> 0xe;
      uVar9 = uVar15;
      if (((uint)piVar4[0x18] < 0x11f) && ((uint)piVar4[0x19] < 0x1f)) {
        piVar4[0x1a] = 0;
        *piVar4 = 0x10;
        goto code_r0x004b077a;
      }
      param_1[6] = (int)s_too_many_length_or_distance_symb_00778627;
      *piVar4 = 0x1b;
      break;
    case 0x10:
code_r0x004b077a:
      while (uVar15 = uVar9, (uint)piVar4[0x1a] < (uint)piVar4[0x17]) {
        for (; uVar14 < 3; uVar14 = uVar14 + 8) {
          uVar9 = 0;
          if (uVar15 == 0) goto LAB_004b1081;
          bVar2 = *pbVar13;
          pbVar13 = pbVar13 + 1;
          local_34 = local_34 + ((uint)bVar2 << ((byte)uVar14 & 0x1f));
          uVar15 = uVar15 - 1;
        }
        iVar10 = piVar4[0x1a];
        piVar4[0x1a] = piVar4[0x1a] + 1;
        *(ushort *)((int)piVar4 + (uint)*(ushort *)(iVar10 * 2 + 0x778558) * 2 + 0x70) =
             (ushort)local_34 & 7;
        local_34 = local_34 >> 3;
        uVar14 = uVar14 - 3;
        uVar9 = uVar15;
      }
      while ((uint)piVar4[0x1a] < 0x13) {
        iVar10 = piVar4[0x1a];
        piVar4[0x1a] = piVar4[0x1a] + 1;
        *(undefined2 *)((int)piVar4 + (uint)*(ushort *)(iVar10 * 2 + 0x778558) * 2 + 0x70) = 0;
      }
      piVar4[0x1b] = (int)(piVar4 + 0x14c);
      piVar4[0x13] = (int)(piVar4 + 0x14c);
      piVar4[0x15] = 7;
      local_18 = FUN_004b1550(0,piVar4 + 0x1c,0x13,piVar4 + 0xbc,piVar4 + 0x15,piVar4 + 0x1b);
      if (local_18 == 0) {
        piVar4[0x1a] = 0;
        *piVar4 = 0x11;
code_r0x004b0a07:
        while ((uint)piVar4[0x1a] < (uint)(piVar4[0x18] + piVar4[0x19])) {
          while( true ) {
            uVar6 = *(undefined4 *)
                     (piVar4[0x13] + ((1 << ((byte)piVar4[0x15] & 0x1f)) - 1U & local_34) * 4);
            uStack_24._1_1_ = (byte)((uint)uVar6 >> 8);
            if (uStack_24._1_1_ <= uVar14) break;
            if (uVar9 == 0) goto LAB_004b1081;
            bVar2 = *pbVar13;
            pbVar13 = pbVar13 + 1;
            local_34 = local_34 + ((uint)bVar2 << ((byte)uVar14 & 0x1f));
            uVar9 = uVar9 - 1;
            uVar14 = uVar14 + 8;
          }
          uStack_24._2_2_ = (ushort)((uint)uVar6 >> 0x10);
          if (uStack_24._2_2_ < 0x10) {
            for (; uVar14 < uStack_24._1_1_; uVar14 = uVar14 + 8) {
              if (uVar9 == 0) goto LAB_004b1081;
              bVar2 = *pbVar13;
              pbVar13 = pbVar13 + 1;
              local_34 = local_34 + ((uint)bVar2 << ((byte)uVar14 & 0x1f));
              uVar9 = uVar9 - 1;
            }
            local_34 = local_34 >> (uStack_24._1_1_ & 0x1f);
            iVar10 = piVar4[0x1a];
            uVar14 = uVar14 - uStack_24._1_1_;
            piVar4[0x1a] = piVar4[0x1a] + 1;
            *(ushort *)((int)piVar4 + iVar10 * 2 + 0x70) = uStack_24._2_2_;
          }
          else {
            if (uStack_24._2_2_ == 0x10) {
              for (; uVar14 < uStack_24._1_1_ + 2; uVar14 = uVar14 + 8) {
                if (uVar9 == 0) goto LAB_004b1081;
                bVar2 = *pbVar13;
                pbVar13 = pbVar13 + 1;
                local_34 = local_34 + ((uint)bVar2 << ((byte)uVar14 & 0x1f));
                uVar9 = uVar9 - 1;
              }
              local_34 = local_34 >> (uStack_24._1_1_ & 0x1f);
              uVar14 = uVar14 - uStack_24._1_1_;
              if (piVar4[0x1a] == 0) {
                param_1[6] = (int)s_invalid_bit_length_repeat_00778664;
                *piVar4 = 0x1b;
                break;
              }
              uVar3 = *(undefined2 *)((int)piVar4 + piVar4[0x1a] * 2 + 0x6e);
              uStack_28 = (local_34 & 3) + 3;
              local_34 = local_34 >> 2;
              uVar14 = uVar14 - 2;
            }
            else if (uStack_24._2_2_ == 0x11) {
              for (; uVar14 < uStack_24._1_1_ + 3; uVar14 = uVar14 + 8) {
                if (uVar9 == 0) goto LAB_004b1081;
                bVar2 = *pbVar13;
                pbVar13 = pbVar13 + 1;
                local_34 = local_34 + ((uint)bVar2 << ((byte)uVar14 & 0x1f));
                uVar9 = uVar9 - 1;
              }
              local_34 = local_34 >> (uStack_24._1_1_ & 0x1f);
              uVar3 = 0;
              uStack_28 = (local_34 & 7) + 3;
              local_34 = local_34 >> 3;
              uVar14 = (uVar14 - uStack_24._1_1_) - 3;
            }
            else {
              for (; uVar14 < uStack_24._1_1_ + 7; uVar14 = uVar14 + 8) {
                if (uVar9 == 0) goto LAB_004b1081;
                bVar2 = *pbVar13;
                pbVar13 = pbVar13 + 1;
                local_34 = local_34 + ((uint)bVar2 << ((byte)uVar14 & 0x1f));
                uVar9 = uVar9 - 1;
              }
              local_34 = local_34 >> (uStack_24._1_1_ & 0x1f);
              uVar3 = 0;
              uStack_28 = (local_34 & 0x7f) + 0xb;
              local_34 = local_34 >> 7;
              uVar14 = (uVar14 - uStack_24._1_1_) - 7;
            }
            if ((uint)(piVar4[0x18] + piVar4[0x19]) < piVar4[0x1a] + uStack_28) {
              param_1[6] = (int)s_invalid_bit_length_repeat_00778664;
              *piVar4 = 0x1b;
              break;
            }
            while (uStack_28 != 0) {
              iVar10 = piVar4[0x1a];
              piVar4[0x1a] = piVar4[0x1a] + 1;
              *(undefined2 *)((int)piVar4 + iVar10 * 2 + 0x70) = uVar3;
              uStack_28 = uStack_28 + -1;
            }
          }
        }
        if (*piVar4 != 0x1b) {
          piVar4[0x1b] = (int)(piVar4 + 0x14c);
          piVar4[0x13] = piVar4[0x1b];
          piVar4[0x15] = 9;
          local_18 = FUN_004b1550(1,piVar4 + 0x1c,piVar4[0x18],piVar4 + 0xbc,piVar4 + 0x15,
                                  piVar4 + 0x1b);
          if (local_18 == 0) {
            piVar4[0x14] = piVar4[0x1b];
            piVar4[0x16] = 6;
            local_18 = FUN_004b1550(2,(int)piVar4 + piVar4[0x18] * 2 + 0x70,piVar4[0x19],
                                    piVar4 + 0xbc,piVar4 + 0x16,piVar4 + 0x1b);
            if (local_18 == 0) {
              *piVar4 = 0x12;
code_r0x004b0acd:
              if ((uVar9 < 6) || (local_38 < 0x102)) {
                while( true ) {
                  uVar15 = *(uint *)(piVar4[0x13] +
                                    ((1 << ((byte)piVar4[0x15] & 0x1f)) - 1U & local_34) * 4);
                  uStack_24._1_1_ = (byte)(uVar15 >> 8);
                  if (uStack_24._1_1_ <= uVar14) break;
                  if (uVar9 == 0) goto LAB_004b1081;
                  bVar2 = *pbVar13;
                  pbVar13 = pbVar13 + 1;
                  local_34 = local_34 + ((uint)bVar2 << ((byte)uVar14 & 0x1f));
                  uVar9 = uVar9 - 1;
                  uVar14 = uVar14 + 8;
                }
                uStack_24._0_1_ = (char)uVar15;
                if (((char)uStack_24 != '\0') && ((uVar15 & 0xf0) == 0)) {
                  for (; uVar7 = *(uint *)(piVar4[0x13] +
                                          ((((1 << (uStack_24._1_1_ + (char)uStack_24 & 0x1f)) - 1U
                                            & local_34) >> (uStack_24._1_1_ & 0x1f)) +
                                          (uVar15 >> 0x10)) * 4),
                      uVar14 < (uint)uStack_24._1_1_ + (uVar7 >> 8 & 0xff); uVar14 = uVar14 + 8) {
                    if (uVar9 == 0) goto LAB_004b1081;
                    bVar2 = *pbVar13;
                    pbVar13 = pbVar13 + 1;
                    local_34 = local_34 + ((uint)bVar2 << ((byte)uVar14 & 0x1f));
                    uVar9 = uVar9 - 1;
                  }
                  local_34 = local_34 >> (uStack_24._1_1_ & 0x1f);
                  uVar14 = uVar14 - uStack_24._1_1_;
                  uVar15 = uVar7;
                }
                uStack_24 = uVar15;
                local_34 = local_34 >> (uStack_24._1_1_ & 0x1f);
                piVar4[0x10] = uStack_24 >> 0x10;
                uVar14 = uVar14 - uStack_24._1_1_;
                if ((char)uStack_24 == '\0') {
                  *piVar4 = 0x17;
                }
                else if ((uStack_24 & 0x20) == 0) {
                  if ((uStack_24 & 0x40) == 0) {
                    piVar4[0x12] = uStack_24 & 0xf;
                    *piVar4 = 0x13;
code_r0x004b0c6d:
                    if (piVar4[0x12] != 0) {
                      for (; uVar14 < (uint)piVar4[0x12]; uVar14 = uVar14 + 8) {
                        if (uVar9 == 0) goto LAB_004b1081;
                        bVar2 = *pbVar13;
                        pbVar13 = pbVar13 + 1;
                        local_34 = local_34 + ((uint)bVar2 << ((byte)uVar14 & 0x1f));
                        uVar9 = uVar9 - 1;
                      }
                      piVar4[0x10] = piVar4[0x10] +
                                     ((1 << ((byte)piVar4[0x12] & 0x1f)) - 1U & local_34);
                      local_34 = local_34 >> ((byte)piVar4[0x12] & 0x1f);
                      uVar14 = uVar14 - piVar4[0x12];
                    }
                    *piVar4 = 0x14;
code_r0x004b0cb6:
                    while( true ) {
                      uVar15 = *(uint *)(piVar4[0x14] +
                                        ((1 << ((byte)piVar4[0x16] & 0x1f)) - 1U & local_34) * 4);
                      uStack_24._1_1_ = (byte)(uVar15 >> 8);
                      if (uStack_24._1_1_ <= uVar14) break;
                      if (uVar9 == 0) goto LAB_004b1081;
                      bVar2 = *pbVar13;
                      pbVar13 = pbVar13 + 1;
                      local_34 = local_34 + ((uint)bVar2 << ((byte)uVar14 & 0x1f));
                      uVar9 = uVar9 - 1;
                      uVar14 = uVar14 + 8;
                    }
                    uStack_24._0_1_ = (char)uVar15;
                    if ((uVar15 & 0xf0) == 0) {
                      for (; uVar7 = *(uint *)(piVar4[0x14] +
                                              ((((1 << (uStack_24._1_1_ + (char)uStack_24 & 0x1f)) -
                                                 1U & local_34) >> (uStack_24._1_1_ & 0x1f)) +
                                              (uVar15 >> 0x10)) * 4),
                          uVar14 < (uint)uStack_24._1_1_ + (uVar7 >> 8 & 0xff); uVar14 = uVar14 + 8)
                      {
                        if (uVar9 == 0) goto LAB_004b1081;
                        bVar2 = *pbVar13;
                        pbVar13 = pbVar13 + 1;
                        local_34 = local_34 + ((uint)bVar2 << ((byte)uVar14 & 0x1f));
                        uVar9 = uVar9 - 1;
                      }
                      local_34 = local_34 >> (uStack_24._1_1_ & 0x1f);
                      uVar14 = uVar14 - uStack_24._1_1_;
                      uVar15 = uVar7;
                    }
                    uStack_24 = uVar15;
                    local_34 = local_34 >> (uStack_24._1_1_ & 0x1f);
                    uVar14 = uVar14 - uStack_24._1_1_;
                    if ((uStack_24 & 0x40) == 0) {
                      piVar4[0x11] = uStack_24 >> 0x10;
                      piVar4[0x12] = uStack_24 & 0xf;
                      *piVar4 = 0x15;
code_r0x004b0db9:
                      if (piVar4[0x12] != 0) {
                        for (; uVar14 < (uint)piVar4[0x12]; uVar14 = uVar14 + 8) {
                          if (uVar9 == 0) goto LAB_004b1081;
                          bVar2 = *pbVar13;
                          pbVar13 = pbVar13 + 1;
                          local_34 = local_34 + ((uint)bVar2 << ((byte)uVar14 & 0x1f));
                          uVar9 = uVar9 - 1;
                        }
                        piVar4[0x11] = piVar4[0x11] +
                                       ((1 << ((byte)piVar4[0x12] & 0x1f)) - 1U & local_34);
                        local_34 = local_34 >> ((byte)piVar4[0x12] & 0x1f);
                        uVar14 = uVar14 - piVar4[0x12];
                      }
                      if ((piVar4[0xb] + local_2c) - local_38 < (uint)piVar4[0x11]) {
                        param_1[6] = (int)s_invalid_distance_too_far_back_007786e2;
                        *piVar4 = 0x1b;
                      }
                      else {
                        *piVar4 = 0x16;
code_r0x004b0e27:
                        if (local_38 == 0) goto LAB_004b1081;
                        if (local_2c - local_38 < (uint)piVar4[0x11]) {
                          uStack_28 = piVar4[0x11] - (local_2c - local_38);
                          uVar15 = piVar4[0xc];
                          if (uVar15 < uStack_28) {
                            uStack_28 = uStack_28 - uVar15;
                            puVar8 = (undefined1 *)((piVar4[10] - uStack_28) + piVar4[0xd]);
                          }
                          else {
                            puVar8 = (undefined1 *)((uVar15 - uStack_28) + piVar4[0xd]);
                          }
                          if ((uint)piVar4[0x10] < uStack_28) {
                            uStack_28 = piVar4[0x10];
                          }
                        }
                        else {
                          uStack_28 = piVar4[0x10];
                          puVar8 = local_3c + -piVar4[0x11];
                        }
                        if (local_38 < uStack_28) {
                          uStack_28 = local_38;
                        }
                        local_38 = local_38 - uStack_28;
                        piVar4[0x10] = piVar4[0x10] - uStack_28;
                        do {
                          *local_3c = *puVar8;
                          puVar8 = puVar8 + 1;
                          local_3c = local_3c + 1;
                          uStack_28 = uStack_28 - 1;
                        } while (uStack_28 != 0);
                        if (piVar4[0x10] == 0) {
                          *piVar4 = 0x12;
                        }
                      }
                    }
                    else {
                      param_1[6] = (int)s_invalid_distance_code_007786cc;
                      *piVar4 = 0x1b;
                    }
                  }
                  else {
                    param_1[6] = (int)s_invalid_literal_length_code_007786b0;
                    *piVar4 = 0x1b;
                  }
                }
                else {
                  *piVar4 = 0xb;
                }
              }
              else {
                param_1[3] = (int)local_3c;
                param_1[4] = local_38;
                *param_1 = (int)pbVar13;
                param_1[1] = uVar9;
                piVar4[0xe] = local_34;
                piVar4[0xf] = uVar14;
                FUN_004b19c0(param_1,local_2c);
                local_3c = (undefined1 *)param_1[3];
                local_38 = param_1[4];
                pbVar13 = (byte *)*param_1;
                local_34 = piVar4[0xe];
                uVar14 = piVar4[0xf];
                uVar9 = param_1[1];
              }
            }
            else {
              param_1[6] = (int)s_invalid_distances_set_0077869a;
              *piVar4 = 0x1b;
            }
          }
          else {
            param_1[6] = (int)s_invalid_literal_lengths_set_0077867e;
            *piVar4 = 0x1b;
          }
        }
      }
      else {
        param_1[6] = (int)s_invalid_code_lengths_set_0077864b;
        *piVar4 = 0x1b;
      }
      break;
    case 0x11:
      goto code_r0x004b0a07;
    case 0x12:
      goto code_r0x004b0acd;
    case 0x13:
      goto code_r0x004b0c6d;
    case 0x14:
      goto code_r0x004b0cb6;
    case 0x15:
      goto code_r0x004b0db9;
    case 0x16:
      goto code_r0x004b0e27;
    case 0x17:
      if (local_38 == 0) goto LAB_004b1081;
      *local_3c = (char)piVar4[0x10];
      local_3c = local_3c + 1;
      local_38 = local_38 - 1;
      *piVar4 = 0x12;
      break;
    case 0x18:
      if (piVar4[2] != 0) {
        for (; uVar14 < 0x20; uVar14 = uVar14 + 8) {
          uVar9 = 0;
          if (uVar15 == 0) goto LAB_004b1081;
          bVar2 = *pbVar13;
          pbVar13 = pbVar13 + 1;
          local_34 = local_34 + ((uint)bVar2 << ((byte)uVar14 & 0x1f));
          uVar15 = uVar15 - 1;
        }
        iVar10 = local_2c - local_38;
        param_1[5] = param_1[5] + iVar10;
        piVar4[7] = piVar4[7] + iVar10;
        if (iVar10 != 0) {
          if (piVar4[4] == 0) {
            iVar10 = FUN_004b1eb4(piVar4[6],(int)local_3c - iVar10,iVar10);
          }
          else {
            iVar10 = FUN_004b21c4(piVar4[6],(int)local_3c - iVar10,iVar10);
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
          param_1[6] = (int)s_incorrect_data_check_00778700;
          *piVar4 = 0x1b;
          uVar9 = uVar15;
          break;
        }
        uVar14 = 0;
        local_34 = 0;
      }
      *piVar4 = 0x19;
      goto code_r0x004b0ffe;
    case 0x19:
code_r0x004b0ffe:
      if ((piVar4[2] == 0) || (piVar4[4] == 0)) {
code_r0x004b1053:
        *piVar4 = 0x1a;
        uVar9 = uVar15;
        goto code_r0x004b1059;
      }
      for (; uVar14 < 0x20; uVar14 = uVar14 + 8) {
        uVar9 = 0;
        if (uVar15 == 0) goto LAB_004b1081;
        bVar2 = *pbVar13;
        pbVar13 = pbVar13 + 1;
        local_34 = local_34 + ((uint)bVar2 << ((byte)uVar14 & 0x1f));
        uVar15 = uVar15 - 1;
      }
      if (piVar4[7] == local_34) {
        uVar14 = 0;
        local_34 = 0;
        goto code_r0x004b1053;
      }
      param_1[6] = (int)s_incorrect_length_check_00778715;
      *piVar4 = 0x1b;
      uVar9 = uVar15;
      break;
    case 0x1a:
code_r0x004b1059:
      local_18 = 1;
LAB_004b1081:
      param_1[3] = (int)local_3c;
      param_1[4] = local_38;
      *param_1 = (int)pbVar13;
      param_1[1] = uVar9;
      piVar4[0xe] = local_34;
      piVar4[0xf] = uVar14;
      if (((piVar4[10] != 0) || ((*piVar4 < 0x18 && (param_1[4] != local_2c)))) &&
         (iVar10 = FUN_004afbec(param_1,local_2c), iVar10 != 0)) {
        *piVar4 = 0x1c;
        return -4;
      }
      iVar10 = uVar5 - param_1[1];
      iVar1 = local_2c - param_1[4];
      param_1[2] = param_1[2] + iVar10;
      param_1[5] = param_1[5] + iVar1;
      piVar4[7] = piVar4[7] + iVar1;
      if ((piVar4[2] != 0) && (iVar1 != 0)) {
        if (piVar4[4] == 0) {
          iVar11 = FUN_004b1eb4(piVar4[6],param_1[3] - iVar1,iVar1);
        }
        else {
          iVar11 = FUN_004b21c4(piVar4[6],param_1[3] - iVar1,iVar1);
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
        iVar12 = 0x80;
      }
      else {
        iVar12 = 0;
      }
      param_1[0xb] = iVar11 + piVar4[0xf] + iVar12;
      if ((((iVar10 == 0) && (iVar1 == 0)) || (param_2 == 4)) && (local_18 == 0)) {
        local_18 = -5;
      }
      return local_18;
    case 0x1b:
      local_18 = -3;
      goto LAB_004b1081;
    case 0x1c:
      return -4;
    default:
      return -2;
    }
  } while( true );
}

