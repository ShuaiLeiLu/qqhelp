// rea decompile_all
// name: FUN_004a713c
// address: 0x4a713c
// body: available
// range: 0x4a713c-0x4a7351 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a713c(int param_1,undefined1 *param_2)

{
  uint *puVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  int extraout_EDX;
  uint uVar8;
  int extraout_EDX_00;
  int iVar9;
  int iVar10;
  int local_30;
  uint local_28;
  int *local_24;
  int local_18;
  int local_14;
  
  iVar2 = **(int **)(param_1 + 4);
  local_30 = iVar2 * 2;
  FUN_00406a34(param_2 + 4,PTR_DAT_004a5cf0,1,local_30 + 1);
  local_24 = *(int **)(param_2 + 4);
  *local_24 = local_30;
  local_24[1] = local_30 >> 0x1f;
  if (0 < local_30) {
    iVar9 = 1;
    local_18 = local_30;
    do {
      iVar10 = *(int *)(param_2 + 4);
      *(undefined4 *)(iVar10 + iVar9 * 8) = 0;
      *(undefined4 *)(iVar10 + 4 + iVar9 * 8) = 0;
      iVar9 = iVar9 + 1;
      local_18 = local_18 + -1;
    } while (local_18 != 0);
  }
  if (0 < iVar2) {
    iVar9 = 1;
    local_18 = iVar2;
    do {
      uVar5 = FUN_004063fc(*(undefined4 *)(*(int *)(param_1 + 4) + iVar9 * 8),
                           *(undefined4 *)(*(int *)(param_1 + 4) + 4 + iVar9 * 8),local_24,
                           *(undefined4 *)(*(int *)(param_1 + 4) + iVar9 * 8),
                           *(undefined4 *)(*(int *)(param_1 + 4) + 4 + iVar9 * 8));
      uVar8 = *(uint *)(*(int *)(param_2 + 4) + -8 + iVar9 * 0x10);
      uVar6 = uVar8 + uVar5;
      uVar8 = *(int *)(*(int *)(param_2 + 4) + -4 + iVar9 * 0x10) + extraout_EDX +
              (uint)CARRY4(uVar8,uVar5);
      iVar10 = *(int *)(param_2 + 4);
      *(uint *)(iVar10 + -8 + iVar9 * 0x10) = uVar6 & 0x7fffffff;
      *(undefined4 *)(iVar10 + -4 + iVar9 * 0x10) = 0;
      local_28 = uVar6 >> 0x1f | uVar8 * 2;
      local_24 = (int *)(uVar8 >> 0x1f);
      iVar10 = iVar9 + 1;
      if (iVar10 <= iVar2) {
        local_14 = (iVar2 - iVar10) + 1;
        do {
          FUN_004063fc(2,0);
          uVar5 = FUN_004063fc();
          puVar1 = (uint *)(*(int *)(param_2 + 4) + -8 + (iVar10 + iVar9) * 8);
          uVar8 = *puVar1;
          uVar6 = uVar8 + uVar5;
          uVar7 = uVar6 + local_28;
          uVar8 = (int)local_24 +
                  (uint)CARRY4(uVar6,local_28) +
                  puVar1[1] + extraout_EDX_00 + (uint)CARRY4(uVar8,uVar5);
          iVar3 = *(int *)(param_2 + 4);
          *(uint *)(iVar3 + -8 + (iVar10 + iVar9) * 8) = uVar7 & 0x7fffffff;
          *(undefined4 *)(iVar3 + -4 + (iVar10 + iVar9) * 8) = 0;
          local_28 = uVar7 >> 0x1f | uVar8 * 2;
          local_24 = (int *)(uVar8 >> 0x1f);
          iVar10 = iVar10 + 1;
          local_14 = local_14 + -1;
        } while (local_14 != 0);
      }
      iVar10 = *(int *)(param_2 + 4);
      *(uint *)(iVar10 + (iVar2 + iVar9) * 8) = local_28;
      *(int **)(iVar10 + 4 + (iVar2 + iVar9) * 8) = local_24;
      iVar9 = iVar9 + 1;
      local_18 = local_18 + -1;
    } while (local_18 != 0);
  }
  *param_2 = 1;
  while( true ) {
    if (((*(int *)(*(int *)(param_2 + 4) + 4 + local_30 * 8) != 0) ||
        (*(int *)(*(int *)(param_2 + 4) + local_30 * 8) != 0)) || (local_30 < 2)) break;
    local_30 = local_30 + -1;
  }
  if (local_30 < iVar2 * 2) {
    FUN_00406a34(param_2 + 4,PTR_DAT_004a5cf0,1,local_30 + 1);
    piVar4 = *(int **)(param_2 + 4);
    *piVar4 = local_30;
    piVar4[1] = local_30 >> 0x1f;
  }
  return;
}

