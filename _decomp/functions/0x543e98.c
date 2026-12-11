// rea decompile_all
// name: FUN_00543e98
// address: 0x543e98
// body: available
// range: 0x543e98-0x543f58 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00543e98(int param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  
  (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
  iVar1 = *(int *)(param_1 + 0x26c);
  if (((iVar1 != 0) && (*(int *)(iVar1 + 0x98) != 0)) &&
     (((*(byte *)(*(int *)(param_1 + 0x264) + 0x228) & 1) != 0) !=
      (bool)*(char *)(*(int *)(iVar1 + 0x98) + 0x3e))) {
    FUN_00547738(iVar1,0);
    FUN_005319fc(param_1);
    return;
  }
  if ((((*(int *)(param_2 + 4) == -0x14) && ((*(uint *)(param_1 + 0x244) & 0x80) != 0x80)) &&
      (((*(uint *)(param_1 + 0x244) & 0x100) != 0x100 &&
       (((*(uint *)(param_1 + 0x244) & 0x400) != 0x400 &&
        (uVar2 = (*(uint **)(param_2 + 8))[1] & 0x80000,
        uVar2 != (**(uint **)(param_2 + 8) & 0x80000))))))) && (*(int *)(param_1 + 0x280) != 0)) {
    FUN_0054afdc(*(undefined4 *)(param_1 + 0x280),CONCAT31((int3)(uVar2 >> 8),1),0xff);
  }
  return;
}

