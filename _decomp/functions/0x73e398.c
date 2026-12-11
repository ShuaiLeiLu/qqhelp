// rea decompile_all
// name: FUN_0073e398
// address: 0x73e398
// body: available
// range: 0x73e398-0x73e3b1 inclusive
// range: 0x73e3f2-0x73e45a inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0073e398(void)

{
  int in_stack_00000004;
  
  switch(*(undefined4 *)(in_stack_00000004 + -4)) {
  case 1:
    return 100;
  case 2:
    return 800;
  case 3:
    return 0xa8c;
  case 4:
    return 0x1900;
  case 5:
    return 0x30d4;
  case 6:
    return 0x5460;
  case 7:
    return 0x85fc;
  case 8:
    return 0xc800;
  case 9:
    return 0x11cc4;
  case 10:
    return 100000;
  case 0xb:
    return 0x207ec;
  case 0xc:
    return 0x2a300;
  case 0xd:
    return 0x35a34;
  case 0xe:
    return 0x42fe0;
  default:
    return 0x7fffffff;
  }
}

