// rea decompile_all
// name: FUN_005f4db4
// address: 0x5f4db4
// body: available
// range: 0x5f4db4-0x5f4ef7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005f4db4(int param_1,int *param_2,int param_3)

{
  int *piVar1;
  ushort uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  ushort *puVar7;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  
  local_28 = 0;
  local_24 = 0;
  local_20 = 0;
  local_1c = 0;
  iVar4 = *param_2;
  piVar1 = (int *)(*(int *)(*(int *)(param_1 + 0x1cc) + 0x18) + iVar4 * 4);
  for (; iVar4 <= param_2[1]; iVar4 = iVar4 + 1) {
    for (iVar6 = param_2[2]; iVar6 <= param_2[3]; iVar6 = iVar6 + 1) {
      puVar7 = (ushort *)(*piVar1 + iVar6 * 0x40 + param_2[4] * 2);
      for (iVar5 = param_2[4]; iVar5 <= param_2[5]; iVar5 = iVar5 + 1) {
        uVar2 = *puVar7;
        puVar7 = puVar7 + 1;
        uVar3 = (uint)uVar2;
        if (uVar3 != 0) {
          local_28 = local_28 + uVar3;
          local_24 = local_24 + (iVar4 * 8 + 4) * uVar3;
          local_20 = local_20 + (iVar6 * 4 + 2) * uVar3;
          local_1c = local_1c + (iVar5 * 8 + 4) * uVar3;
        }
      }
    }
    piVar1 = piVar1 + 1;
  }
  iVar4 = local_28 >> 1;
  piVar1 = *(int **)(param_1 + 0x88);
  *(char *)(*piVar1 + param_3) = (char)((iVar4 + local_24) / local_28);
  *(char *)(piVar1[1] + param_3) = (char)((iVar4 + local_20) / local_28);
  *(char *)(piVar1[2] + param_3) = (char)((iVar4 + local_1c) / local_28);
  return;
}

