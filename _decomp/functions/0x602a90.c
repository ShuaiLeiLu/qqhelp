// rea decompile_all
// name: FUN_00602a90
// address: 0x602a90
// body: available
// range: 0x602a90-0x602c8e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00602a90(int param_1,int *param_2)

{
  ushort *puVar1;
  ushort uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int *piVar7;
  undefined2 *puVar8;
  short *psVar9;
  int iVar10;
  uint uVar11;
  int iVar12;
  uint uVar13;
  int local_24;
  int local_20;
  int local_18;
  
  iVar3 = param_2[1];
  iVar4 = *param_2;
  piVar7 = (int *)param_2[2];
  iVar12 = *piVar7;
  iVar5 = piVar7[1];
  iVar6 = piVar7[2];
  uVar13 = piVar7[4];
  local_18 = 0;
  iVar10 = 0;
  puVar8 = (undefined2 *)(param_1 + 0xb34);
  do {
    *puVar8 = 0;
    iVar10 = iVar10 + 1;
    puVar8 = puVar8 + 1;
  } while (iVar10 < 0x10);
  *(undefined2 *)(iVar4 + 2 + *(int *)(param_1 + 0xb54 + *(int *)(param_1 + 0x144c) * 4) * 4) = 0;
  local_24 = *(int *)(param_1 + 0x144c) + 1;
  piVar7 = (int *)(param_1 + 0xb54 + local_24 * 4);
  for (; local_24 < 0x23d; local_24 = local_24 + 1) {
    iVar10 = *piVar7;
    uVar11 = *(ushort *)(iVar4 + 2 + (uint)*(ushort *)(iVar4 + 2 + iVar10 * 4) * 4) + 1;
    if ((int)uVar13 < (int)uVar11) {
      local_18 = local_18 + 1;
      uVar11 = uVar13;
    }
    *(short *)(iVar4 + 2 + iVar10 * 4) = (short)uVar11;
    if (iVar10 <= iVar3) {
      psVar9 = (short *)(param_1 + 0xb34 + uVar11 * 2);
      *psVar9 = *psVar9 + 1;
      local_20 = 0;
      if (iVar6 <= iVar10) {
        local_20 = *(int *)(iVar5 + (iVar10 - iVar6) * 4);
      }
      uVar2 = *(ushort *)(iVar4 + iVar10 * 4);
      *(int *)(param_1 + 0x16a0) = *(int *)(param_1 + 0x16a0) + (uint)uVar2 * (uVar11 + local_20);
      if (iVar12 != 0) {
        *(int *)(param_1 + 0x16a4) =
             *(int *)(param_1 + 0x16a4) +
             ((uint)*(ushort *)(iVar12 + 2 + iVar10 * 4) + local_20) * (uint)uVar2;
      }
    }
    piVar7 = piVar7 + 1;
  }
  if (local_18 != 0) {
    do {
      iVar12 = uVar13 - 1;
      for (psVar9 = (short *)(param_1 + 0xb34 + iVar12 * 2); *psVar9 == 0; psVar9 = psVar9 + -1) {
        iVar12 = iVar12 + -1;
      }
      psVar9 = (short *)(param_1 + 0xb34 + iVar12 * 2);
      *psVar9 = *psVar9 + -1;
      psVar9 = (short *)(param_1 + 0xb36 + iVar12 * 2);
      *psVar9 = *psVar9 + 2;
      psVar9 = (short *)(param_1 + 0xb34 + uVar13 * 2);
      *psVar9 = *psVar9 + -1;
      local_18 = local_18 + -2;
    } while (0 < local_18);
    puVar1 = (ushort *)(param_1 + 0xb34 + uVar13 * 2);
    for (; uVar13 != 0; uVar13 = uVar13 - 1) {
      uVar11 = (uint)*puVar1;
      while (piVar7 = (int *)(param_1 + 0xb54 + local_24 * 4), uVar11 != 0) {
        while( true ) {
          local_24 = local_24 + -1;
          piVar7 = piVar7 + -1;
          iVar12 = *piVar7;
          if (iVar3 < iVar12) break;
          if (*(ushort *)(iVar4 + 2 + iVar12 * 4) != uVar13) {
            *(int *)(param_1 + 0x16a0) =
                 *(int *)(param_1 + 0x16a0) +
                 (uVar13 - *(ushort *)(iVar4 + 2 + iVar12 * 4)) *
                 (uint)*(ushort *)(iVar4 + iVar12 * 4);
            *(short *)(iVar4 + 2 + iVar12 * 4) = (short)uVar13;
          }
          uVar11 = uVar11 - 1;
          if (uVar11 == 0) goto LAB_00602c7d;
        }
      }
LAB_00602c7d:
      puVar1 = puVar1 + -1;
    }
  }
  return;
}

