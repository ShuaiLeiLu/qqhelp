// rea decompile_all
// name: FUN_004a0484
// address: 0x4a0484
// body: available
// range: 0x4a0484-0x4a079b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a0484(int param_1,int *param_2)

{
  int *piVar1;
  short *psVar2;
  ushort *puVar3;
  ushort uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  int iVar11;
  int local_30;
  uint local_2c;
  uint local_24;
  int local_20;
  int local_18;
  undefined2 *local_14;
  short *local_c;
  int *local_4;
  
  iVar5 = *param_2;
  iVar6 = param_2[1];
  iVar7 = *(int *)param_2[2];
  iVar8 = *(int *)(param_2[2] + 4);
  iVar9 = *(int *)(param_2[2] + 8);
  uVar10 = *(uint *)(param_2[2] + 0x10);
  local_18 = 0;
  local_24 = 0;
  local_14 = (undefined2 *)(param_1 + 0xb2e);
  do {
    *local_14 = 0;
    local_24 = local_24 + 1;
    local_14 = local_14 + 1;
  } while ((int)local_24 < 0x10);
  *(undefined2 *)(iVar5 + 2 + *(int *)(param_1 + 0xb4e + *(int *)(param_1 + 0x1446) * 4) * 4) = 0;
  local_30 = *(int *)(param_1 + 0x1446) + 1;
  piVar1 = (int *)(param_1 + 0xb4e + local_30 * 4);
  for (; local_30 < 0x23d; local_30 = local_30 + 1) {
    iVar11 = *piVar1;
    local_24 = *(ushort *)(iVar5 + 2 + (uint)*(ushort *)(iVar5 + 2 + iVar11 * 4) * 4) + 1;
    if ((int)uVar10 < (int)local_24) {
      local_18 = local_18 + 1;
      local_24 = uVar10;
    }
    *(undefined2 *)(iVar5 + 2 + iVar11 * 4) = (undefined2)local_24;
    if (iVar11 <= iVar6) {
      psVar2 = (short *)(param_1 + 0xb2e + local_24 * 2);
      *psVar2 = *psVar2 + 1;
      local_20 = 0;
      if (iVar9 <= iVar11) {
        local_20 = *(int *)(iVar8 + (iVar11 - iVar9) * 4);
      }
      uVar4 = *(ushort *)(iVar5 + iVar11 * 4);
      *(int *)(param_1 + 0x1697) = *(int *)(param_1 + 0x1697) + (uint)uVar4 * (local_24 + local_20);
      if (iVar7 != 0) {
        *(int *)(param_1 + 0x169b) =
             *(int *)(param_1 + 0x169b) +
             ((uint)*(ushort *)(iVar7 + 2 + iVar11 * 4) + local_20) * (uint)uVar4;
      }
    }
    piVar1 = piVar1 + 1;
  }
  if (local_18 != 0) {
    do {
      local_24 = uVar10 - 1;
      for (local_c = (short *)(param_1 + 0xb2e + local_24 * 2); *local_c == 0;
          local_c = local_c + -1) {
        local_24 = local_24 + -1;
      }
      psVar2 = (short *)(param_1 + 0xb2e + local_24 * 2);
      *psVar2 = *psVar2 + -1;
      psVar2 = (short *)(param_1 + 0xb30 + local_24 * 2);
      *psVar2 = *psVar2 + 2;
      psVar2 = (short *)(param_1 + 0xb2e + uVar10 * 2);
      *psVar2 = *psVar2 + -1;
      local_18 = local_18 + -2;
    } while (0 < local_18);
    puVar3 = (ushort *)(param_1 + 0xb2e + uVar10 * 2);
    for (; uVar10 != 0; uVar10 = uVar10 - 1) {
      local_2c = (uint)*puVar3;
      while (local_4 = (int *)(param_1 + 0xb4e + local_30 * 4), local_2c != 0) {
        while( true ) {
          local_30 = local_30 + -1;
          local_4 = local_4 + -1;
          iVar7 = *local_4;
          if (iVar6 < iVar7) break;
          if (*(ushort *)(iVar5 + 2 + iVar7 * 4) != uVar10) {
            *(int *)(param_1 + 0x1697) =
                 *(int *)(param_1 + 0x1697) +
                 (uVar10 - *(ushort *)(iVar5 + 2 + iVar7 * 4)) *
                 (uint)*(ushort *)(iVar5 + iVar7 * 4);
            local_24._0_2_ = (undefined2)uVar10;
            *(undefined2 *)(iVar5 + 2 + iVar7 * 4) = (undefined2)local_24;
          }
          local_2c = local_2c - 1;
          if (local_2c == 0) goto LAB_004a0784;
        }
      }
LAB_004a0784:
      puVar3 = puVar3 + -1;
    }
  }
  return;
}

