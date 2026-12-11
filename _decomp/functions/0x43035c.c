// rea decompile_all
// name: FUN_0043035c
// address: 0x43035c
// body: available
// range: 0x43035c-0x4303b0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0043035c(void)

{
  float10 fVar1;
  undefined2 extraout_var;
  undefined4 uVar2;
  float10 in_ST0;
  float10 in_ST1;
  int in_stack_00000004;
  
  FUN_00425020(*(undefined4 *)(in_stack_00000004 + -4),*(undefined4 *)(in_stack_00000004 + -8));
  if (*(char *)(in_stack_00000004 + -9) == '\0') {
    fVar1 = (float10)_DAT_004303b4;
    uVar2 = CONCAT31((int3)(CONCAT22((short)((uint)in_stack_00000004 >> 0x10),
                                     (ushort)(in_ST0 < fVar1) << 8 |
                                     (ushort)(NAN(in_ST0) || NAN(fVar1)) << 10 |
                                     (ushort)(in_ST0 == fVar1) << 0xe) >> 8),(in_ST0 == fVar1) != 0)
    ;
  }
  else {
    FUN_00425020(*(undefined4 *)(in_stack_00000004 + -0x10),*(undefined4 *)(in_stack_00000004 + -8))
    ;
    uVar2 = CONCAT31((int3)(CONCAT22(extraout_var,
                                     (ushort)(in_ST0 < in_ST1) << 8 |
                                     (ushort)(NAN(in_ST0) || NAN(in_ST1)) << 10 |
                                     (ushort)(in_ST0 == in_ST1) << 0xe) >> 8),
                     (in_ST0 == in_ST1) != 0);
  }
  return uVar2;
}

