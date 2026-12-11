// rea decompile_all
// name: FUN_0049d6d0
// address: 0x49d6d0
// body: available
// range: 0x49d6d0-0x49d781 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0049d6d0(int param_1)

{
  int *piVar1;
  uint local_4;
  
  local_4 = *(uint *)(*(int *)(param_1 + 0x1c) + 0x10);
  if (*(uint *)(param_1 + 0x10) < local_4) {
    local_4 = *(uint *)(param_1 + 0x10);
  }
  if (local_4 != 0) {
    FUN_0049c9e4();
    *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + local_4;
    piVar1 = (int *)(*(int *)(param_1 + 0x1c) + 0xc);
    *piVar1 = *piVar1 + local_4;
    *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + local_4;
    *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) - local_4;
    *(uint *)(*(int *)(param_1 + 0x1c) + 0x10) = *(int *)(*(int *)(param_1 + 0x1c) + 0x10) - local_4
    ;
    if (*(int *)(*(int *)(param_1 + 0x1c) + 0x10) == 0) {
      *(undefined4 *)(*(int *)(param_1 + 0x1c) + 0xc) =
           *(undefined4 *)(*(int *)(param_1 + 0x1c) + 8);
    }
  }
  return;
}

