// rea decompile_all
// name: FUN_005f7bac
// address: 0x5f7bac
// body: available
// range: 0x5f7bac-0x5f7cff inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005f7bac(int param_1,int param_2,undefined4 *param_3,int *param_4)

{
  byte bVar1;
  int iVar2;
  byte *pbVar3;
  undefined1 *puVar4;
  undefined1 *puVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  undefined4 *local_30;
  int *local_2c;
  int local_24;
  int local_20;
  byte *local_14;
  
  iVar2 = *param_4;
  local_20 = 0;
  local_30 = param_3;
  while (local_20 < *(int *)(param_1 + 0x138)) {
    local_24 = 0;
    local_2c = (int *)(iVar2 + local_20 * 4);
    do {
      pbVar3 = (byte *)*local_30;
      if (local_24 == 0) {
        local_14 = (byte *)local_30[-1];
      }
      else {
        local_14 = (byte *)local_30[1];
      }
      puVar4 = (undefined1 *)*local_2c;
      local_20 = local_20 + 1;
      local_2c = local_2c + 1;
      iVar7 = (uint)*pbVar3 * 3 + (uint)*local_14;
      iVar8 = (uint)pbVar3[1] * 3 + (uint)local_14[1];
      local_14 = local_14 + 2;
      pbVar3 = pbVar3 + 2;
      *puVar4 = (char)(iVar7 * 4 + 8 >> 4);
      puVar4[1] = (char)(iVar7 * 3 + iVar8 + 7 >> 4);
      for (iVar6 = *(int *)(param_2 + 0x28) + -2; puVar5 = puVar4 + 2, iVar6 != 0;
          iVar6 = iVar6 + -1) {
        bVar1 = *local_14;
        local_14 = local_14 + 1;
        iVar9 = (uint)*pbVar3 * 3 + (uint)bVar1;
        pbVar3 = pbVar3 + 1;
        *puVar5 = (char)(iVar8 * 3 + iVar7 + 8 >> 4);
        puVar4[3] = (char)(iVar8 * 3 + iVar9 + 7 >> 4);
        iVar7 = iVar8;
        iVar8 = iVar9;
        puVar4 = puVar5;
      }
      *puVar5 = (char)(iVar8 * 3 + iVar7 + 8 >> 4);
      puVar4[3] = (char)(iVar8 * 4 + 7 >> 4);
      local_24 = local_24 + 1;
    } while (local_24 < 2);
    local_30 = local_30 + 1;
  }
  return;
}

