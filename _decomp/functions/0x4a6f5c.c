// rea decompile_all
// name: FUN_004a6f5c
// address: 0x4a6f5c
// body: available
// range: 0x4a6f5c-0x4a7139 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a6f5c(char *param_1,char *param_2,undefined1 *param_3)

{
  uint *puVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  int extraout_EDX;
  int iVar8;
  int iVar9;
  int iVar10;
  uint local_2c;
  uint local_24;
  uint local_20;
  uint local_14;
  
  iVar2 = **(int **)(param_1 + 4);
  iVar9 = **(int **)(param_2 + 4);
  local_2c = iVar2 + iVar9;
  FUN_00406a34(param_3 + 4,PTR_DAT_004a5cf0,1,local_2c + 1);
  if (0 < (int)local_2c) {
    iVar8 = 1;
    local_14 = local_2c;
    do {
      iVar10 = *(int *)(param_3 + 4);
      *(undefined4 *)(iVar10 + iVar8 * 8) = 0;
      *(undefined4 *)(iVar10 + 4 + iVar8 * 8) = 0;
      iVar8 = iVar8 + 1;
      local_14 = local_14 - 1;
    } while (local_14 != 0);
  }
  if (0 < iVar9) {
    iVar8 = 1;
    local_14 = iVar9;
    do {
      local_24 = 0;
      local_20 = 0;
      if (0 < iVar2) {
        iVar10 = 1;
        iVar9 = iVar2;
        do {
          uVar5 = FUN_004063fc(*(undefined4 *)(*(int *)(param_1 + 4) + iVar10 * 8),
                               *(undefined4 *)(*(int *)(param_1 + 4) + 4 + iVar10 * 8));
          puVar1 = (uint *)(*(int *)(param_3 + 4) + -8 + (iVar8 + iVar10) * 8);
          uVar3 = *puVar1;
          uVar6 = uVar3 + uVar5;
          uVar7 = uVar6 + local_24;
          local_20 = puVar1[1] + extraout_EDX + (uint)CARRY4(uVar3,uVar5) + local_20 +
                     (uint)CARRY4(uVar6,local_24);
          iVar4 = *(int *)(param_3 + 4);
          *(uint *)(iVar4 + -8 + (iVar8 + iVar10) * 8) = uVar7 & 0x7fffffff;
          *(undefined4 *)(iVar4 + -4 + (iVar8 + iVar10) * 8) = 0;
          local_24 = uVar7 >> 0x1f | local_20 * 2;
          local_20 = local_20 >> 0x1f;
          iVar10 = iVar10 + 1;
          iVar9 = iVar9 + -1;
        } while (iVar9 != 0);
      }
      iVar9 = *(int *)(param_3 + 4);
      *(uint *)(iVar9 + (iVar2 + iVar8) * 8) = local_24;
      *(uint *)(iVar9 + 4 + (iVar2 + iVar8) * 8) = local_20;
      iVar8 = iVar8 + 1;
      local_14 = local_14 + -1;
    } while (local_14 != 0);
  }
  puVar1 = *(uint **)(param_3 + 4);
  *puVar1 = local_2c;
  puVar1[1] = (int)local_2c >> 0x1f;
  for (; ((*(int *)(*(int *)(param_3 + 4) + 4 + local_2c * 8) == 0 &&
          (*(int *)(*(int *)(param_3 + 4) + local_2c * 8) == 0)) && (1 < (int)local_2c));
      local_2c = local_2c - 1) {
  }
  uVar5 = (int)local_2c >> 0x1f;
  uVar3 = (*(uint **)(param_3 + 4))[1];
  if (uVar5 == uVar3) {
    if (**(uint **)(param_3 + 4) <= local_2c) goto LAB_004a711d;
  }
  else if ((int)uVar3 <= (int)uVar5) goto LAB_004a711d;
  FUN_00406a34(param_3 + 4,PTR_DAT_004a5cf0,1,local_2c + 1);
  puVar1 = *(uint **)(param_3 + 4);
  *puVar1 = local_2c;
  puVar1[1] = uVar5;
LAB_004a711d:
  if (*param_1 == *param_2) {
    *param_3 = 1;
  }
  else {
    *param_3 = 0;
  }
  return;
}

