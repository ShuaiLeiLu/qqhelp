// rea decompile_all
// name: FUN_004b3f94
// address: 0x4b3f94
// body: available
// range: 0x4b3f94-0x4b402f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004b3f94(void)

{
  int in_stack_00000004;
  short *in_stack_00000008;
  int in_stack_0000000c;
  undefined4 in_stack_00000010;
  undefined1 local_108 [256];
  undefined4 local_8;
  
  if (0x40 < *(byte *)(in_stack_0000000c + 1)) {
    FUN_0041259c(PTR_DAT_004b300c,1,PTR_PTR_00786af8);
    in_stack_00000008 = (short *)FUN_00404c50();
  }
  if (*in_stack_00000008 == 9) {
    local_8 = *(undefined4 *)(in_stack_00000008 + 4);
  }
  else if (*in_stack_00000008 == 0x4009) {
    local_8 = **(undefined4 **)(in_stack_00000008 + 4);
  }
  else {
    FUN_004b3f7c();
  }
  FUN_004b3e94(local_8,in_stack_0000000c + 3 + (uint)*(byte *)(in_stack_0000000c + 1),
               *(byte *)(in_stack_0000000c + 2) + 1,local_108);
  if (in_stack_00000004 != 0) {
    FUN_0041b434(in_stack_00000004);
  }
  FUN_004b3b0c(local_8,in_stack_0000000c,local_108,in_stack_00000004,in_stack_00000010);
  return;
}

