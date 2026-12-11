// rea decompile_all
// name: FUN_0062c0dc
// address: 0x62c0dc
// body: available
// range: 0x62c0dc-0x62c180 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0062c0dc(void)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  short sVar4;
  byte bVar5;
  short in_stack_00000004;
  short in_stack_00000008;
  byte *in_stack_0000000c;
  byte *in_stack_00000010;
  
  do {
    sVar4 = in_stack_00000004;
    if (in_stack_00000008 == 0) {
LAB_0062c156:
      do {
        if (sVar4 < 1) {
          return 0;
        }
        bVar1 = *in_stack_0000000c;
        in_stack_0000000c = in_stack_0000000c + 1;
        sVar4 = sVar4 + -2;
      } while (bVar1 == 0);
      return 0xffffffff;
    }
    bVar1 = *in_stack_00000010;
    bVar2 = *in_stack_0000000c;
    in_stack_0000000c = in_stack_0000000c + 1;
    if (bVar1 != bVar2) {
      bVar3 = bVar1 >> 4;
      bVar5 = bVar2 >> 4;
      if (bVar5 == bVar3) {
        if (in_stack_00000008 == 0) goto LAB_0062c156;
        bVar3 = bVar1 & 0xf;
        bVar5 = bVar2 & 0xf;
      }
      if (bVar3 < bVar5) {
        return 0xffffffff;
      }
      return 1;
    }
    sVar4 = in_stack_00000004 + -1;
    if (in_stack_00000008 == 1) goto LAB_0062c156;
    in_stack_00000008 = in_stack_00000008 + -2;
    in_stack_00000004 = in_stack_00000004 + -2;
    in_stack_00000010 = in_stack_00000010 + 1;
  } while( true );
}

