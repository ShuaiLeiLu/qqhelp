// rea decompile_all
// name: FUN_0057a8c8
// address: 0x57a8c8
// body: available
// range: 0x57a8c8-0x57a910 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


char FUN_0057a8c8(int param_1)

{
  DWORD DVar1;
  char cVar2;
  
  if (*(char *)(param_1 + 0xd) == '\0') {
    if ((*(int *)(*(int *)(param_1 + 0x58) + 0x2c) != 0) && (*(char *)(param_1 + 0x54) == '\x03')) {
      DVar1 = GetTickCount();
      if (*(uint *)(*(int *)(param_1 + 0x58) + 0x2c) < DVar1 - *(int *)(param_1 + 100))
      goto LAB_0057a8f5;
    }
    cVar2 = '\0';
  }
  else {
LAB_0057a8f5:
    cVar2 = '\x01';
  }
  if (cVar2 != '\0') {
    FUN_0057a9dc(param_1,s_Thread_dead_0057a91c,5);
  }
  return cVar2;
}

