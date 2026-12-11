// rea decompile_all
// name: FUN_004c1310
// address: 0x4c1310
// body: available
// range: 0x4c1310-0x4c13e4 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004c1310(int param_1,undefined4 param_2,undefined4 param_3,float param_4,float param_5)

{
  undefined1 uVar1;
  int iVar2;
  int local_8;
  
  if (_DAT_004c13e8 < param_5) {
    *(float *)(param_1 + 0xc) = param_5;
  }
  else {
    *(undefined4 *)(param_1 + 0xc) = 0x3f800000;
  }
  if (_DAT_004c13e8 < param_4) {
    *(float *)(param_1 + 0x10) = param_4;
  }
  else {
    *(undefined4 *)(param_1 + 0x10) = 0x400ccccd;
  }
  if (*(byte *)(param_1 + 5) < 8) {
    local_8 = (1 << (*(byte *)(param_1 + 6) & 0x1f)) + -1;
  }
  else {
    local_8 = 0xff;
  }
  if (-1 < local_8) {
    local_8 = local_8 + 1;
    iVar2 = 0;
    do {
      FUN_0043da08();
      uVar1 = FUN_004034f4();
      *(undefined1 *)(param_1 + 0x14 + iVar2) = uVar1;
      iVar2 = iVar2 + 1;
      local_8 = local_8 + -1;
    } while (local_8 != 0);
  }
  return;
}

