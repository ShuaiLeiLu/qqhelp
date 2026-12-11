// rea decompile_all
// name: FUN_005f5bb8
// address: 0x5f5bb8
// body: available
// range: 0x5f5bb8-0x5f5cff inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005f5bb8(int param_1)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  int local_2c;
  int local_28;
  int *local_20;
  undefined4 *local_1c;
  undefined4 *local_18;
  undefined4 *local_14;
  
  iVar1 = *(int *)(param_1 + 0x1a8);
  iVar2 = *(int *)(param_1 + 0x13c);
  local_2c = 0;
  local_28 = *(int *)(param_1 + 0xd8);
  local_20 = (int *)(iVar1 + 8);
  for (; local_2c < *(int *)(param_1 + 0x24); local_2c = local_2c + 1) {
    iVar7 = (*(int *)(local_28 + 0xc) * *(int *)(local_28 + 0x24)) / *(int *)(param_1 + 0x13c);
    puVar3 = *(undefined4 **)(*(int *)(iVar1 + 0x38) + local_2c * 4);
    puVar4 = *(undefined4 **)(*(int *)(iVar1 + 0x3c) + local_2c * 4);
    puVar5 = (undefined4 *)*local_20;
    local_1c = puVar5;
    local_18 = puVar4;
    local_14 = puVar3;
    for (iVar8 = 0; iVar8 < (iVar2 + 2) * iVar7; iVar8 = iVar8 + 1) {
      uVar6 = *local_1c;
      *local_18 = uVar6;
      *local_14 = uVar6;
      local_14 = local_14 + 1;
      local_18 = local_18 + 1;
      local_1c = local_1c + 1;
    }
    for (iVar8 = 0; iVar8 < iVar7 * 2; iVar8 = iVar8 + 1) {
      puVar4[(iVar2 + -2) * iVar7 + iVar8] = puVar5[iVar7 * iVar2 + iVar8];
      puVar4[iVar7 * iVar2 + iVar8] = puVar5[(iVar2 + -2) * iVar7 + iVar8];
    }
    iVar8 = 0;
    if (0 < iVar7) {
      do {
        puVar3[iVar8 - iVar7] = *puVar3;
        iVar8 = iVar8 + 1;
      } while (iVar8 < iVar7);
    }
    local_20 = local_20 + 1;
    local_28 = local_28 + 0x54;
  }
  return;
}

