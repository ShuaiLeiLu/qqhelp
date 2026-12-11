// rea decompile_all
// name: FUN_0040afac
// address: 0x40afac
// body: available
// range: 0x40afac-0x40b036 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0040afac(void)

{
  char cVar1;
  undefined4 uVar2;
  undefined1 auStack_42c [1024];
  undefined1 local_2c [12];
  int local_20;
  
  uVar2 = 0;
  if (DAT_0078a8a0 == '\0') {
    cVar1 = FUN_00402fb8();
    if (cVar1 == '\0') {
      FUN_00402c04(local_2c);
      if (local_20 == 0) {
        uVar2 = 1;
      }
      else {
        FUN_00408e40(s_Cannot_install_FastMM4___Memory_h_0040b1a4,auStack_42c);
        FUN_004093f0(s_FastMM4_cannot_install_since_mem_0040b1e0,auStack_42c);
      }
    }
    else {
      FUN_00408e40(s_Cannot_install_FastMM4___Another_0040b06c,auStack_42c);
      FUN_004093f0(s_FastMM4_cannot_be_installed_sinc_0040b0b4,auStack_42c);
    }
  }
  else {
    FUN_00408e40(s_Already_installed__0040b038,auStack_42c);
    FUN_004093f0(s_FastMM4_is_already_installed__0040b04c,auStack_42c);
  }
  return uVar2;
}

