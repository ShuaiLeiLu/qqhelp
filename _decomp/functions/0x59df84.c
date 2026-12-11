// rea decompile_all
// name: FUN_0059df84
// address: 0x59df84
// body: available
// range: 0x59df84-0x59e01f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_0059df84(void)

{
  undefined2 *puVar1;
  undefined4 in_stack_00000004;
  undefined4 in_stack_00000008;
  undefined2 in_stack_0000000c;
  undefined4 in_stack_00000010;
  int local_8;
  
  local_8 = FUN_0059de7c(0x20);
  if (local_8 == 0) {
    local_8 = 0;
  }
  else {
    puVar1 = (undefined2 *)FUN_0059de7c(0x10);
    if (puVar1 == (undefined2 *)0x0) {
      FUN_0059decc(local_8);
      local_8 = 0;
    }
    else {
      *puVar1 = 2;
      puVar1[1] = in_stack_0000000c;
      *(undefined4 *)(puVar1 + 2) = in_stack_00000010;
      *(undefined4 *)(local_8 + 4) = 2;
      *(undefined4 *)(local_8 + 8) = in_stack_00000004;
      *(undefined4 *)(local_8 + 0xc) = in_stack_00000008;
      *(undefined4 *)(local_8 + 0x10) = 0x10;
      *(undefined2 **)(local_8 + 0x18) = puVar1;
    }
  }
  return local_8;
}

