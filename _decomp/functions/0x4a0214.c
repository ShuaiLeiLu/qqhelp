// rea decompile_all
// name: FUN_004a0214
// address: 0x4a0214
// body: available
// range: 0x4a0214-0x4a02d8 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a0214(int param_1)

{
  int local_10;
  undefined2 *local_c;
  undefined2 *local_8;
  undefined2 *local_4;
  
  local_10 = 0;
  local_c = (undefined2 *)(param_1 + 0x86);
  do {
    *local_c = 0;
    local_10 = local_10 + 1;
    local_c = local_c + 2;
  } while (local_10 < 0x11e);
  local_10 = 0;
  local_8 = (undefined2 *)(param_1 + 0x97a);
  do {
    *local_8 = 0;
    local_10 = local_10 + 1;
    local_8 = local_8 + 2;
  } while (local_10 < 0x1e);
  local_10 = 0;
  local_4 = (undefined2 *)(param_1 + 0xa6e);
  do {
    *local_4 = 0;
    local_10 = local_10 + 1;
    local_4 = local_4 + 2;
  } while (local_10 < 0x13);
  *(undefined2 *)(param_1 + 0x486) = 1;
  *(undefined4 *)(param_1 + 0x169b) = 0;
  *(undefined4 *)(param_1 + 0x1697) = 0;
  *(undefined4 *)(param_1 + 0x16a3) = 0;
  *(undefined4 *)(param_1 + 0x168f) = 0;
  return;
}

