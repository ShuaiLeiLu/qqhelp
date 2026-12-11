// rea decompile_all
// name: FUN_005f3348
// address: 0x5f3348
// body: available
// range: 0x5f3348-0x5f357d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005f3348(int param_1,int *param_2,int param_3,undefined4 *param_4)

{
  byte bVar1;
  byte bVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  byte *pbVar7;
  byte *pbVar8;
  byte *pbVar9;
  byte *pbVar10;
  undefined1 *puVar11;
  int iVar12;
  int iVar13;
  undefined1 *puVar14;
  uint uVar15;
  uint uVar16;
  int iVar17;
  int iVar18;
  
  iVar3 = *(int *)(param_1 + 0x1c4);
  iVar4 = *(int *)(param_1 + 0x144);
  iVar5 = *(int *)(iVar3 + 0x10);
  iVar6 = *(int *)(iVar3 + 0x14);
  iVar18 = *(int *)(iVar3 + 0x18);
  iVar3 = *(int *)(iVar3 + 0x1c);
  pbVar7 = *(byte **)(*param_2 + param_3 * 8);
  pbVar8 = *(byte **)(*param_2 + 4 + param_3 * 8);
  pbVar9 = *(byte **)(param_2[1] + param_3 * 4);
  pbVar10 = *(byte **)(param_2[2] + param_3 * 4);
  puVar14 = (undefined1 *)*param_4;
  puVar11 = (undefined1 *)param_4[1];
  for (uVar15 = *(uint *)(param_1 + 0x70) >> 1; uVar15 != 0; uVar15 = uVar15 - 1) {
    bVar1 = *pbVar9;
    pbVar9 = pbVar9 + 1;
    bVar2 = *pbVar10;
    pbVar10 = pbVar10 + 1;
    iVar12 = *(int *)(iVar5 + (uint)bVar2 * 4);
    iVar17 = *(int *)(iVar3 + (uint)bVar1 * 4) + *(int *)(iVar18 + (uint)bVar2 * 4) >> 0x10;
    iVar13 = *(int *)(iVar6 + (uint)bVar1 * 4);
    uVar16 = (uint)*pbVar7;
    puVar14[2] = *(undefined1 *)(iVar4 + uVar16 + iVar12);
    puVar14[1] = *(undefined1 *)(iVar4 + uVar16 + iVar17);
    *puVar14 = *(undefined1 *)(iVar4 + uVar16 + iVar13);
    uVar16 = (uint)pbVar7[1];
    pbVar7 = pbVar7 + 2;
    puVar14[5] = *(undefined1 *)(iVar4 + uVar16 + iVar12);
    puVar14[4] = *(undefined1 *)(iVar4 + uVar16 + iVar17);
    puVar14[3] = *(undefined1 *)(iVar4 + uVar16 + iVar13);
    puVar14 = puVar14 + 6;
    uVar16 = (uint)*pbVar8;
    puVar11[2] = *(undefined1 *)(iVar4 + uVar16 + iVar12);
    puVar11[1] = *(undefined1 *)(iVar4 + uVar16 + iVar17);
    *puVar11 = *(undefined1 *)(iVar4 + uVar16 + iVar13);
    uVar16 = (uint)pbVar8[1];
    pbVar8 = pbVar8 + 2;
    puVar11[5] = *(undefined1 *)(iVar4 + uVar16 + iVar12);
    puVar11[4] = *(undefined1 *)(iVar4 + uVar16 + iVar17);
    puVar11[3] = *(undefined1 *)(iVar4 + uVar16 + iVar13);
    puVar11 = puVar11 + 6;
  }
  if ((*(byte *)(param_1 + 0x70) & 1) != 0) {
    iVar5 = *(int *)(iVar5 + (uint)*pbVar10 * 4);
    iVar18 = *(int *)(iVar3 + (uint)*pbVar9 * 4) + *(int *)(iVar18 + (uint)*pbVar10 * 4) >> 0x10;
    iVar3 = *(int *)(iVar6 + (uint)*pbVar9 * 4);
    uVar15 = (uint)*pbVar7;
    puVar14[2] = *(undefined1 *)(iVar4 + uVar15 + iVar5);
    puVar14[1] = *(undefined1 *)(iVar4 + uVar15 + iVar18);
    *puVar14 = *(undefined1 *)(iVar4 + uVar15 + iVar3);
    uVar15 = (uint)*pbVar8;
    puVar11[2] = *(undefined1 *)(iVar4 + uVar15 + iVar5);
    puVar11[1] = *(undefined1 *)(iVar4 + uVar15 + iVar18);
    *puVar11 = *(undefined1 *)(iVar4 + uVar15 + iVar3);
  }
  return;
}

