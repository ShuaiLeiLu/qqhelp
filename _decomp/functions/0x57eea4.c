// rea decompile_all
// name: FUN_0057eea4
// address: 0x57eea4
// body: available
// range: 0x57eea4-0x57f27e inclusive
// range: 0x57f281-0x57f296 inclusive
// range: 0x57f299-0x57f2c5 inclusive
// range: 0x57f2c8-0x57f2db inclusive
// range: 0x57f2de-0x57f3a9 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0057eea4(int *param_1,int param_2)

{
  byte *pbVar1;
  undefined4 *puVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined1 *puVar10;
  undefined1 *puVar11;
  uint uVar12;
  byte *pbVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  undefined1 *puVar17;
  undefined1 *puVar18;
  undefined1 *puVar19;
  uint uVar20;
  uint uVar21;
  byte *local_48;
  uint local_28;
  uint local_24;
  undefined4 local_10;
  
  puVar2 = (undefined4 *)param_1[7];
  local_48 = (byte *)(*param_1 + -1);
  pbVar13 = local_48 + param_1[1] + -5;
  puVar18 = (undefined1 *)(param_1[3] + -1);
  iVar14 = (int)puVar18 - (param_2 - param_1[4]);
  puVar11 = puVar18 + param_1[4] + -0x101;
  iVar3 = puVar2[10];
  uVar4 = puVar2[0xb];
  uVar5 = puVar2[0xc];
  iVar15 = puVar2[0xd];
  local_28 = puVar2[0xe];
  local_24 = puVar2[0xf];
  iVar6 = puVar2[0x13];
  iVar7 = puVar2[0x14];
  uVar8 = puVar2[0x15];
  uVar9 = puVar2[0x16];
LAB_0057ef72:
  if (local_24 < 0xf) {
    pbVar1 = local_48 + 1;
    local_48 = local_48 + 2;
    local_28 = local_28 + ((uint)*pbVar1 << ((byte)local_24 & 0x1f)) +
               ((uint)*local_48 << ((byte)local_24 + 8 & 0x1f));
    local_24 = local_24 + 0x10;
  }
  local_10 = *(uint *)(iVar6 + (local_28 & (1 << ((byte)uVar8 & 0x1f)) - 1U) * 4);
  while( true ) {
    local_28 = local_28 >> (local_10._1_1_ & 0x1f);
    local_24 = local_24 - local_10._1_1_;
    if ((local_10 & 0xff) == 0) break;
    if ((local_10 & 0x10) != 0) {
      uVar12 = (uint)local_10._2_2_;
      uVar20 = local_10 & 0xf;
      if ((local_10 & 0xf) != 0) {
        if (local_24 < uVar20) {
          local_48 = local_48 + 1;
          local_28 = local_28 + ((uint)*local_48 << ((byte)local_24 & 0x1f));
          local_24 = local_24 + 8;
        }
        uVar12 = uVar12 + ((1 << (sbyte)uVar20) - 1U & local_28);
        local_28 = local_28 >> (sbyte)uVar20;
        local_24 = local_24 - uVar20;
      }
      if (local_24 < 0xf) {
        pbVar1 = local_48 + 1;
        local_48 = local_48 + 2;
        local_28 = local_28 + ((uint)*pbVar1 << ((byte)local_24 & 0x1f)) +
                   ((uint)*local_48 << ((byte)local_24 + 8 & 0x1f));
        local_24 = local_24 + 0x10;
      }
      local_10 = *(uint *)(iVar7 + (local_28 & (1 << ((byte)uVar9 & 0x1f)) - 1U) * 4);
      goto LAB_0057f086;
    }
    if ((local_10 & 0x40) != 0) {
      if ((local_10 & 0x20) == 0) {
        param_1[6] = (int)s_invalid_literal_length_code_0077c1b4;
        *puVar2 = 0x1d;
      }
      else {
        *puVar2 = 0xb;
      }
      goto LAB_0057f308;
    }
    local_10 = *(uint *)(iVar6 + (((1 << ((byte)local_10 & 0x1f)) - 1U & local_28) +
                                 (uint)local_10._2_2_) * 4);
  }
  puVar18[1] = local_10._2_1_;
  puVar18 = puVar18 + 1;
  goto LAB_0057f2f4;
LAB_0057f086:
  local_28 = local_28 >> (local_10._1_1_ & 0x1f);
  uVar20 = local_24 - local_10._1_1_;
  local_24 = uVar20;
  if ((local_10 & 0x10) != 0) goto code_r0x0057f0a6;
  if ((local_10 & 0x40) != 0) {
    param_1[6] = (int)s_invalid_distance_code_0077c19e;
    *puVar2 = 0x1d;
    goto LAB_0057f308;
  }
  local_10 = *(uint *)(iVar7 + (((1 << ((byte)local_10 & 0x1f)) - 1U & local_28) +
                               (uint)local_10._2_2_) * 4);
  goto LAB_0057f086;
code_r0x0057f0a6:
  uVar21 = local_10 & 0xf;
  pbVar1 = local_48;
  if (uVar20 < uVar21) {
    local_28 = local_28 + ((uint)local_48[1] << ((byte)uVar20 & 0x1f));
    local_24 = uVar20 + 8;
    pbVar1 = local_48 + 1;
    if (local_24 < uVar21) {
      local_28 = local_28 + ((uint)local_48[2] << ((byte)local_24 & 0x1f));
      local_24 = uVar20 + 0x10;
      pbVar1 = local_48 + 2;
    }
  }
  local_48 = pbVar1;
  uVar20 = (1 << (sbyte)uVar21) - 1U & local_28;
  local_28 = local_28 >> (sbyte)uVar21;
  local_24 = local_24 - uVar21;
  uVar21 = (int)puVar18 - iVar14;
  uVar20 = local_10._2_2_ + uVar20;
  if (uVar21 < uVar20) {
    uVar21 = uVar20 - uVar21;
    if ((uVar4 < uVar21) && (puVar2[0x6f0] != 0)) {
      param_1[6] = (int)s_invalid_distance_too_far_back_0077c180;
      *puVar2 = 0x1d;
LAB_0057f308:
      local_48 = local_48 + -(local_24 >> 3);
      iVar3 = local_24 + (local_24 >> 3) * -8;
      *param_1 = (int)(local_48 + 1);
      param_1[3] = (int)(puVar18 + 1);
      if (local_48 < pbVar13) {
        iVar15 = (int)pbVar13 - (int)local_48;
      }
      else {
        iVar15 = -((int)local_48 - (int)pbVar13);
      }
      param_1[1] = iVar15 + 5;
      if (puVar18 < puVar11) {
        iVar15 = (int)puVar11 - (int)puVar18;
      }
      else {
        iVar15 = -((int)puVar18 - (int)puVar11);
      }
      param_1[4] = iVar15 + 0x101;
      puVar2[0xe] = local_28 & (1 << ((byte)iVar3 & 0x1f)) - 1U;
      puVar2[0xf] = iVar3;
      return;
    }
    iVar16 = iVar15 + -1;
    puVar10 = puVar18;
    if (uVar5 == 0) {
      puVar17 = (undefined1 *)(iVar16 + (iVar3 - uVar21));
      if (uVar21 < uVar12) {
        uVar12 = uVar12 - uVar21;
        do {
          puVar18 = puVar18 + 1;
          puVar17 = puVar17 + 1;
          *puVar18 = *puVar17;
          uVar21 = uVar21 - 1;
        } while (uVar21 != 0);
        puVar17 = puVar18 + -uVar20;
        puVar10 = puVar18;
      }
    }
    else if (uVar5 < uVar21) {
      puVar17 = (undefined1 *)(iVar16 + ((iVar3 + uVar5) - uVar21));
      uVar21 = uVar21 - uVar5;
      if (uVar21 < uVar12) {
        uVar12 = uVar12 - uVar21;
        do {
          puVar18 = puVar18 + 1;
          puVar17 = puVar17 + 1;
          *puVar18 = *puVar17;
          uVar21 = uVar21 - 1;
        } while (uVar21 != 0);
        puVar17 = (undefined1 *)(iVar15 + -1);
        puVar10 = puVar18;
        if (uVar5 < uVar12) {
          uVar12 = uVar12 - uVar5;
          uVar21 = uVar5;
          do {
            puVar18 = puVar18 + 1;
            puVar17 = puVar17 + 1;
            *puVar18 = *puVar17;
            uVar21 = uVar21 - 1;
          } while (uVar21 != 0);
          puVar17 = puVar18 + -uVar20;
          puVar10 = puVar18;
        }
      }
    }
    else {
      puVar17 = (undefined1 *)(iVar16 + (uVar5 - uVar21));
      if (uVar21 < uVar12) {
        uVar12 = uVar12 - uVar21;
        do {
          puVar18 = puVar18 + 1;
          puVar17 = puVar17 + 1;
          *puVar18 = *puVar17;
          uVar21 = uVar21 - 1;
        } while (uVar21 != 0);
        puVar17 = puVar18 + -uVar20;
        puVar10 = puVar18;
      }
    }
    for (; 2 < uVar12; uVar12 = uVar12 - 3) {
      puVar18 = puVar17 + 2;
      puVar10[1] = puVar17[1];
      puVar17 = puVar17 + 3;
      puVar10[2] = *puVar18;
      puVar10[3] = *puVar17;
      puVar10 = puVar10 + 3;
    }
    puVar18 = puVar10;
    if (uVar12 != 0) {
      puVar18 = puVar10 + 1;
      *puVar18 = puVar17[1];
      if (1 < uVar12) {
        puVar18 = puVar10 + 2;
        *puVar18 = puVar17[2];
      }
    }
  }
  else {
    puVar10 = puVar18 + -uVar20;
    do {
      puVar19 = puVar18;
      puVar17 = puVar10;
      puVar19[1] = puVar17[1];
      puVar19[2] = puVar17[2];
      puVar18 = puVar19 + 3;
      uVar12 = uVar12 - 3;
      *puVar18 = puVar17[3];
      puVar10 = puVar17 + 3;
    } while (2 < uVar12);
    if (uVar12 != 0) {
      puVar18 = puVar19 + 4;
      *puVar18 = puVar17[4];
      if (1 < uVar12) {
        puVar18 = puVar19 + 5;
        *puVar18 = puVar17[5];
      }
    }
  }
LAB_0057f2f4:
  if ((pbVar13 <= local_48) || (puVar11 <= puVar18)) goto LAB_0057f308;
  goto LAB_0057ef72;
}

