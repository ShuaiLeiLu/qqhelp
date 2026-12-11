// rea decompile_all
// name: FUN_005fe03c
// address: 0x5fe03c
// body: available
// range: 0x5fe03c-0x5fe141 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005fe03c(int param_1,undefined4 *param_2,int *param_3,int param_4,int param_5)

{
  int iVar1;
  uint uVar2;
  byte *pbVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  undefined1 *local_24;
  undefined1 *local_20;
  undefined1 *local_1c;
  uint local_14;
  undefined4 *local_8;
  
  iVar1 = *(int *)(*(int *)(param_1 + 0x15c) + 8);
  uVar2 = *(uint *)(param_1 + 0x1c);
  local_8 = param_2;
  while( true ) {
    param_4 = param_4 + -1;
    if (param_4 < 0) break;
    pbVar3 = (byte *)*local_8;
    local_8 = local_8 + 1;
    local_1c = *(undefined1 **)(*param_3 + param_5 * 4);
    local_20 = *(undefined1 **)(param_3[1] + param_5 * 4);
    local_24 = *(undefined1 **)(param_3[2] + param_5 * 4);
    param_5 = param_5 + 1;
    local_14 = 0;
    if (uVar2 != 0) {
      do {
        uVar5 = (uint)pbVar3[2];
        uVar4 = (uint)pbVar3[1];
        uVar6 = (uint)*pbVar3;
        pbVar3 = pbVar3 + 3;
        *local_1c = (char)((uint)(*(int *)(iVar1 + uVar5 * 4) + *(int *)(iVar1 + 0x400 + uVar4 * 4)
                                 + *(int *)(iVar1 + 0x800 + uVar6 * 4)) >> 0x10);
        *local_20 = (char)((uint)(*(int *)(iVar1 + 0xc00 + uVar5 * 4) +
                                  *(int *)(iVar1 + 0x1000 + uVar4 * 4) +
                                 *(int *)(iVar1 + 0x1400 + uVar6 * 4)) >> 0x10);
        *local_24 = (char)((uint)(*(int *)(iVar1 + 0x1400 + uVar5 * 4) +
                                  *(int *)(iVar1 + 0x1800 + uVar4 * 4) +
                                 *(int *)(iVar1 + 0x1c00 + uVar6 * 4)) >> 0x10);
        local_14 = local_14 + 1;
        local_24 = local_24 + 1;
        local_20 = local_20 + 1;
        local_1c = local_1c + 1;
      } while (local_14 < uVar2);
    }
  }
  return;
}

