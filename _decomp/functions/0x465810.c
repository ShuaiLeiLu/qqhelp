// rea decompile_all
// name: FUN_00465810
// address: 0x465810
// body: available
// range: 0x465810-0x4658e8 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00465810(undefined4 param_1,char param_2)

{
  int iVar1;
  
  if ((PTR_DAT_00787768[0xc] != '\0') && (param_2 != '\x03')) {
    if (param_2 == '\0') {
      FUN_004657f4(param_1,0);
    }
    else {
      FUN_004657f4(param_1,1);
      if (DAT_00776e6c != 0) {
        iVar1 = (*DAT_0078aee4)();
        if (iVar1 != 0) {
          (*DAT_0078aeec)();
          if (param_2 == '\x01') {
            (*DAT_0078aef4)();
          }
          else if (param_2 == '\x02') {
            (*DAT_0078aef4)();
          }
          else {
            (*DAT_0078aef4)();
            (*DAT_0078aeec)();
          }
          (*DAT_0078aef0)();
          (*DAT_0078aee8)();
        }
      }
    }
  }
  return;
}

