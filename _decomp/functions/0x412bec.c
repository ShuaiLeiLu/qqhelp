// rea decompile_all
// name: FUN_00412bec
// address: 0x412bec
// body: available
// range: 0x412bec-0x412c6d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00412bec(void)

{
  DAT_0078a9bc = FUN_0041259c(PTR_DAT_0040bb74,1,PTR_PTR_007868ac);
  DAT_0078a9c0 = FUN_0041259c(PTR_DAT_0040bffc,1,PTR_PTR_00786fc8);
  *(undefined1 **)PTR_DAT_0078658c = &LAB_00412760;
  *(undefined1 **)PTR_DAT_00786ab4 = &LAB_00412bdc;
  *(undefined **)PTR_DAT_00786848 = PTR_DAT_0040ba38;
  *(code **)PTR_DAT_00786a44 = FUN_00412924;
  *(undefined1 **)PTR_DAT_00786ad8 = &LAB_00412b10;
  *(undefined1 **)PTR_DAT_007870a8 = &LAB_00412870;
  *(undefined1 **)PTR_DAT_00786518 = &LAB_0041288c;
  return;
}

