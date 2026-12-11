// rea decompile_all
// name: FUN_00418264
// address: 0x418264
// body: available
// range: 0x418264-0x418333 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00418264(void)

{
  DAT_0078ab34 = 0;
  if ((_DAT_0078ab30 & 0x100) == 0) {
    if ((_DAT_0078ab30 & 0x80) == 0) {
      if ((~_DAT_0078ab30 & _DAT_00418334) == 0) {
        DAT_0078ab34 = 2;
      }
    }
    else {
      DAT_0078ab34 = 3;
    }
  }
  else {
    DAT_0078ab34 = 5;
  }
  if (DAT_0078ab1c == '\x01') {
    if (DAT_0078ab24 == '\x0f') {
      if (((DAT_0078ab26 == '\v') || (DAT_0078ab26 == '\x03')) && ((_DAT_0078ab30 & 0x200) != 0)) {
        DAT_0078ab34 = 0xd;
      }
      else {
        DAT_0078ab34 = 0xc;
      }
    }
  }
  else if (DAT_0078ab1c == '\x04') {
    if (DAT_0078ab24 == '\x06') {
      if (DAT_0078ab25 == 0xd) {
        DAT_0078ab34 = 8;
      }
      else if (DAT_0078ab25 == 0xe) {
        DAT_0078ab34 = 9;
      }
    }
    else if (DAT_0078ab24 == '\x0f') {
      if (DAT_0078ab25 < 3) {
        DAT_0078ab34 = 10;
      }
      else if (DAT_0078ab25 == 6) {
        DAT_0078ab34 = 0xb;
        return;
      }
    }
  }
  return;
}

