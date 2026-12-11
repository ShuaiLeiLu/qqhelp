// rea decompile_all
// name: FUN_0058fb54
// address: 0x58fb54
// body: available
// range: 0x58fb54-0x58fbe2 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0058fb54(int param_1)

{
  FUN_00405330(param_1 + 0x44,PTR_DAT_0077f3a8);
  *(undefined1 *)(param_1 + 0x48) = DAT_0077f3ac;
  *(undefined1 *)(param_1 + 0x49) = PTR_LAB_0077f3bc._0_1_;
  *(undefined1 *)(param_1 + 0x60) = PTR_LAB_0077f3c0._0_1_;
  *(undefined1 *)(param_1 + 0x61) = PTR_LAB_00408cff_1_0077f3c4._0_1_;
  *(undefined1 *)(param_1 + 0x4a) = DAT_0077f3b0;
  *(undefined4 *)(param_1 + 0x4c) = DAT_0077f3b4;
  FUN_00405330(param_1 + 0x68,PTR_DAT_0077f3c8);
  *(undefined1 *)(param_1 + 0x6c) = PTR_LAB_00408d01_1_0077f3cc._0_1_;
  *(undefined4 *)(param_1 + 0x74) = DAT_0077f3d0;
  *(undefined1 *)(param_1 + 0x79) = PTR_LAB_00408cff_1_0077f3dc._0_1_;
  *(undefined1 *)(param_1 + 0x7a) = PTR_LAB_0077f3e0._0_1_;
  *(undefined1 *)(param_1 + 0x78) = PTR_LAB_00408d01_1_0077f3d8._0_1_;
  FUN_00405330(param_1 + 0x7c,PTR_s_00000000000000000000000000000000_0077f3a0);
  *(undefined1 *)(param_1 + 0x7b) = DAT_0077f3a4;
  return;
}

