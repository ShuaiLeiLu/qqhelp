// rea decompile_all
// name: FUN_005ff814
// address: 0x5ff814
// body: available
// range: 0x5ff814-0x5ff945 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_005ff814(int *param_1,undefined4 *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  int iVar5;
  int iVar6;
  int local_24;
  int local_20;
  undefined4 *local_14;
  int *local_10;
  
  iVar1 = param_1[0x5a];
  iVar2 = param_1[0x51];
  *(undefined4 *)(iVar1 + 0x10) = *(undefined4 *)param_1[6];
  *(undefined4 *)(iVar1 + 0x14) = *(undefined4 *)(param_1[6] + 4);
  if ((param_1[0x31] != 0) && (*(int *)(iVar1 + 0x44) == 0)) {
    FUN_005ff794(iVar1,*(undefined4 *)(iVar1 + 0x48));
  }
  local_10 = param_1 + 0x44;
  local_14 = param_2;
  for (local_20 = 0; local_20 < param_1[0x43]; local_20 = local_20 + 1) {
    iVar6 = *local_10;
    iVar3 = param_1[iVar6 + 0x3d];
    iVar5 = (int)*(short *)*local_14 >> ((byte)iVar2 & 0x1f);
    local_24 = iVar5 - *(int *)(iVar1 + 0x24 + iVar6 * 4);
    *(int *)(iVar1 + 0x24 + iVar6 * 4) = iVar5;
    iVar6 = local_24;
    if (local_24 < 0) {
      iVar6 = -local_24;
      local_24 = local_24 + -1;
    }
    iVar5 = 0;
    for (; iVar6 != 0; iVar6 = iVar6 >> 1) {
      iVar5 = iVar5 + 1;
    }
    if (0xb < iVar5) {
      *(undefined4 *)(*param_1 + 0x14) = 6;
      (**(code **)*param_1)();
    }
    FUN_005ff6d8(iVar1,*(undefined4 *)(iVar3 + 0x14),iVar5);
    if (iVar5 != 0) {
      FUN_005ff61c(iVar1,local_24,iVar5);
    }
    local_10 = local_10 + 1;
    local_14 = local_14 + 1;
  }
  puVar4 = (undefined4 *)param_1[6];
  *puVar4 = *(undefined4 *)(iVar1 + 0x10);
  puVar4[1] = *(undefined4 *)(iVar1 + 0x14);
  if (param_1[0x31] != 0) {
    if (*(int *)(iVar1 + 0x44) == 0) {
      *(int *)(iVar1 + 0x44) = param_1[0x31];
      *(int *)(iVar1 + 0x48) = *(int *)(iVar1 + 0x48) + 1;
      *(uint *)(iVar1 + 0x48) = *(uint *)(iVar1 + 0x48) & 7;
    }
    *(int *)(iVar1 + 0x44) = *(int *)(iVar1 + 0x44) + -1;
  }
  return 1;
}

