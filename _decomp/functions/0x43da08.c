// rea decompile_all
// name: FUN_0043da08
// address: 0x43da08
// body: available
// range: 0x43da08-0x43da89 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0043da08(void)

{
  uint uVar1;
  uint uVar2;
  float10 fVar3;
  float10 fVar4;
  float10 in_stack_00000004;
  float10 in_stack_00000010;
  
  if (((float10)_DAT_00776924 < ABS(in_stack_00000004)) ||
     (ROUND(in_stack_00000004) != in_stack_00000004)) {
    if (in_stack_00000010 != (float10)0) {
      fVar3 = (float10)log2(in_stack_00000010);
      fVar4 = (float10)1.4426950408889634 * in_stack_00000004 * (float10)0.6931471805599453 * fVar3;
      fVar3 = ROUND(fVar4);
      fVar4 = (float10)f2xm1(fVar4 - fVar3);
      fscale((float10)1 + fVar4,fVar3);
    }
  }
  else {
    uVar2 = (int)ROUND(in_stack_00000004) >> 0x1f;
    uVar2 = ((int)ROUND(in_stack_00000004) ^ uVar2) - uVar2;
    while (uVar2 != 0) {
      do {
        uVar1 = uVar2 & 1;
        uVar2 = uVar2 >> 1;
      } while (uVar1 == 0);
    }
  }
  return;
}

