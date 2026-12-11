// rea decompile_all
// name: FUN_005dcab8
// address: 0x5dcab8
// body: available
// range: 0x5dcab8-0x5dcb38 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005dcab8(int param_1,undefined1 param_2)

{
  *(undefined1 *)(param_1 + 0x15) = param_2;
  if (DAT_005dcb3c == *(char *)(param_1 + 0x15)) {
    *(undefined1 *)(param_1 + 0x14) = 0;
    return;
  }
  if (DAT_005dcb40 == *(char *)(param_1 + 0x15)) {
    *(undefined1 *)(param_1 + 0x14) = 2;
  }
  else if (DAT_005dcb44 == *(char *)(param_1 + 0x15)) {
    *(undefined1 *)(param_1 + 0x14) = 3;
  }
  else if (DAT_005dcb48 == *(char *)(param_1 + 0x15)) {
    *(undefined1 *)(param_1 + 0x14) = 4;
  }
  else if (DAT_005dcb4c == *(char *)(param_1 + 0x15)) {
    *(undefined1 *)(param_1 + 0x14) = 5;
  }
  else {
    *(undefined1 *)(param_1 + 0x14) = 1;
    if (((*(byte *)(param_1 + 0x15) & 2) != 0) &&
       (*(byte *)(param_1 + 0x15) = *(byte *)(param_1 + 0x15) & 0xfd,
       DAT_005dcb50 == *(char *)(param_1 + 0x15))) {
      *(undefined1 *)(param_1 + 0x15) = DAT_005dcb54;
    }
  }
  return;
}

