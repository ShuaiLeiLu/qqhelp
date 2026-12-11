// rea decompile_all
// name: FUN_005fe1d0
// address: 0x5fe1d0
// body: available
// range: 0x5fe1d0-0x5fe312 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005fe1d0(int param_1,undefined4 *param_2,int *param_3,int param_4,int param_5)

{
  byte *pbVar1;
  int iVar2;
  uint uVar3;
  byte *pbVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined1 *local_2c;
  undefined1 *local_28;
  undefined1 *local_24;
  byte *local_20;
  uint local_18;
  undefined4 *local_8;
  
  iVar2 = *(int *)(*(int *)(param_1 + 0x15c) + 8);
  uVar3 = *(uint *)(param_1 + 0x1c);
  local_8 = param_2;
  while( true ) {
    param_4 = param_4 + -1;
    if (param_4 < 0) break;
    pbVar4 = (byte *)*local_8;
    local_8 = local_8 + 1;
    local_24 = *(undefined1 **)(*param_3 + param_5 * 4);
    local_28 = *(undefined1 **)(param_3[1] + param_5 * 4);
    local_2c = *(undefined1 **)(param_3[2] + param_5 * 4);
    local_20 = *(byte **)(param_3[3] + param_5 * 4);
    param_5 = param_5 + 1;
    local_18 = 0;
    if (uVar3 != 0) {
      do {
        iVar6 = 0xff - (uint)*pbVar4;
        iVar5 = 0xff - (uint)pbVar4[1];
        iVar7 = 0xff - (uint)pbVar4[2];
        pbVar1 = pbVar4 + 3;
        pbVar4 = pbVar4 + 4;
        *local_20 = *pbVar1;
        *local_24 = (char)((uint)(*(int *)(iVar2 + iVar6 * 4) + *(int *)(iVar2 + 0x400 + iVar5 * 4)
                                 + *(int *)(iVar2 + 0x800 + iVar7 * 4)) >> 0x10);
        *local_28 = (char)((uint)(*(int *)(iVar2 + 0xc00 + iVar6 * 4) +
                                  *(int *)(iVar2 + 0x1000 + iVar5 * 4) +
                                 *(int *)(iVar2 + 0x1400 + iVar7 * 4)) >> 0x10);
        *local_2c = (char)((uint)(*(int *)(iVar2 + 0x1400 + iVar6 * 4) +
                                  *(int *)(iVar2 + 0x1800 + iVar5 * 4) +
                                 *(int *)(iVar2 + 0x1c00 + iVar7 * 4)) >> 0x10);
        local_18 = local_18 + 1;
        local_2c = local_2c + 1;
        local_28 = local_28 + 1;
        local_24 = local_24 + 1;
        local_20 = local_20 + 1;
      } while (local_18 < uVar3);
    }
  }
  return;
}

