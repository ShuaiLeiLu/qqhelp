// rea decompile_all
// name: FUN_004a7eec
// address: 0x4a7eec
// body: available
// range: 0x4a7eec-0x4a80e9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a7eec(char *param_1,char *param_2,undefined1 *param_3,uint param_4,uint param_5,
                 uint param_6)

{
  uint *puVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  int extraout_EDX;
  int iVar8;
  int iVar9;
  int local_2c;
  uint local_28;
  uint local_1c;
  uint local_18;
  uint local_10;
  
  iVar2 = **(int **)(param_1 + 4);
  iVar9 = **(int **)(param_2 + 4);
  local_10 = FUN_0043da8c(param_6,iVar2 + iVar9);
  FUN_00406a34(param_3 + 4,PTR_DAT_004a5cf0,1,local_10 + 1);
  if (0 < (int)local_10) {
    iVar8 = 1;
    local_28 = local_10;
    do {
      iVar3 = *(int *)(param_3 + 4);
      *(undefined4 *)(iVar3 + iVar8 * 8) = 0;
      *(undefined4 *)(iVar3 + 4 + iVar8 * 8) = 0;
      iVar8 = iVar8 + 1;
      local_28 = local_28 - 1;
    } while (local_28 != 0);
  }
  if (0 < iVar9) {
    iVar8 = 1;
    local_28 = iVar9;
    do {
      local_1c = 0;
      local_18 = 0;
      local_2c = FUN_0043da8c(iVar2,(param_6 - iVar8) + 1);
      if (0 < local_2c) {
        iVar9 = 1;
        do {
          uVar5 = FUN_004063fc(*(undefined4 *)(*(int *)(param_1 + 4) + iVar9 * 8),
                               *(undefined4 *)(*(int *)(param_1 + 4) + 4 + iVar9 * 8));
          puVar1 = (uint *)(*(int *)(param_3 + 4) + -8 + (iVar8 + iVar9) * 8);
          uVar4 = *puVar1;
          uVar6 = uVar4 + uVar5;
          uVar7 = uVar6 + local_1c;
          local_18 = puVar1[1] + extraout_EDX + (uint)CARRY4(uVar4,uVar5) + local_18 +
                     (uint)CARRY4(uVar6,local_1c);
          iVar3 = *(int *)(param_3 + 4);
          *(uint *)(iVar3 + -8 + (iVar8 + iVar9) * 8) = uVar7 & 0x7fffffff;
          *(undefined4 *)(iVar3 + -4 + (iVar8 + iVar9) * 8) = 0;
          local_1c = uVar7 >> 0x1f | local_18 * 2;
          local_18 = local_18 >> 0x1f;
          iVar9 = iVar9 + 1;
          local_2c = local_2c + -1;
        } while (local_2c != 0);
      }
      iVar9 = iVar2 + iVar8;
      if (iVar9 <= (int)param_6) {
        iVar3 = *(int *)(param_3 + 4);
        *(uint *)(iVar3 + iVar9 * 8) = local_1c;
        *(uint *)(iVar3 + 4 + iVar9 * 8) = local_18;
      }
      iVar8 = iVar8 + 1;
      local_28 = local_28 + -1;
    } while (local_28 != 0);
  }
  puVar1 = *(uint **)(param_3 + 4);
  *puVar1 = local_10;
  puVar1[1] = (int)local_10 >> 0x1f;
  if (local_10 == param_6) {
    puVar1 = (uint *)(*(int *)(param_3 + 4) + param_6 * 8);
    uVar4 = puVar1[1];
    iVar2 = *(int *)(param_3 + 4);
    *(uint *)(iVar2 + param_6 * 8) = *puVar1 & param_4;
    *(uint *)(iVar2 + 4 + param_6 * 8) = uVar4 & param_5;
  }
  for (; ((*(int *)(*(int *)(param_3 + 4) + 4 + local_10 * 8) == 0 &&
          (*(int *)(*(int *)(param_3 + 4) + local_10 * 8) == 0)) && (1 < (int)local_10));
      local_10 = local_10 - 1) {
  }
  uVar5 = (int)local_10 >> 0x1f;
  uVar4 = (*(uint **)(param_3 + 4))[1];
  if (uVar5 == uVar4) {
    if (**(uint **)(param_3 + 4) <= local_10) goto LAB_004a80cd;
  }
  else if ((int)uVar4 <= (int)uVar5) goto LAB_004a80cd;
  FUN_00406a34(param_3 + 4,PTR_DAT_004a5cf0,1,local_10 + 1);
  puVar1 = *(uint **)(param_3 + 4);
  *puVar1 = local_10;
  puVar1[1] = uVar5;
LAB_004a80cd:
  if (*param_1 == *param_2) {
    *param_3 = 1;
  }
  else {
    *param_3 = 0;
  }
  return;
}

