// rea decompile_all
// name: FUN_00638730
// address: 0x638730
// body: available
// range: 0x638730-0x638785 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00638730(undefined4 param_1,undefined4 param_2,undefined4 param_3,uint param_4,int param_5,
                 uint param_6,int param_7,uint param_8,int param_9)

{
  if (param_9 == param_7) {
    if (param_8 < param_6) goto LAB_0063875d;
  }
  else if (param_9 < param_7) goto LAB_0063875d;
  if (param_9 == param_5) {
    if (param_8 <= param_4) {
      return;
    }
  }
  else if (param_9 <= param_5) {
    return;
  }
LAB_0063875d:
  FUN_00638110(param_1,param_9,param_1,(float10)CONCAT44(param_5,param_4),
               (float10)CONCAT44(param_7,param_6),(float10)CONCAT44(param_9,param_8));
  return;
}

