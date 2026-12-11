// rea decompile_all
// name: FUN_0059ed90
// address: 0x59ed90
// body: available
// range: 0x59ed90-0x59ee80 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0059ed90(void)

{
  if (DAT_0077f798 == 0) {
    DAT_0077f798 = FUN_0041440c(s_IdnDL_dll_0059ee8c,0x8000);
    if (DAT_0077f798 != 0) {
      _DAT_0077f778 = FUN_00597548(DAT_0077f798,s_DownlevelGetLocaleScripts_0059eea0);
      _DAT_0077f77c = FUN_00597548(DAT_0077f798,s_DownlevelGetStringScripts_0059eec4);
      _DAT_0077f780 = FUN_00597548(DAT_0077f798,s_DownlevelVerifyScripts_0059eee8);
    }
  }
  if (DAT_0077f79c == 0) {
    DAT_0077f79c = FUN_0041440c(s_Normaliz_dll_0059ef08,0x8000);
    if (DAT_0077f79c != 0) {
      DAT_0077f78c = FUN_00597548(DAT_0077f79c,s_IdnToUnicode_0059ef20);
      _DAT_0077f790 = FUN_00597548(DAT_0077f79c,s_IdnToNameprepUnicode_0059ef38);
      DAT_0077f794 = FUN_00597548(DAT_0077f79c,s_IdnToAscii_0059ef58);
      _DAT_0077f784 = FUN_00597548(DAT_0077f79c,s_IsNormalizedString_0059ef6c);
      _DAT_0077f788 = FUN_00597548(DAT_0077f79c,s_NormalizeString_0059ef88);
    }
  }
  return;
}

