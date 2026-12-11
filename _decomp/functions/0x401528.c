// rea decompile_all
// name: FUN_00401528
// address: 0x401528
// body: available
// range: 0x401528-0x4015ab inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_00401528(void)

{
  int *piVar1;
  undefined4 *puVar2;
  int iVar3;
  
  if (DAT_007885e8 == (undefined4 *)0x0) {
    puVar2 = LocalAlloc(0,0x644);
    if (puVar2 == (undefined4 *)0x0) {
      return (undefined4 *)0x0;
    }
    *puVar2 = DAT_007885e4;
    iVar3 = 0;
    DAT_007885e4 = puVar2;
    do {
      piVar1 = puVar2 + iVar3 * 4 + 1;
      *piVar1 = (int)DAT_007885e8;
      iVar3 = iVar3 + 1;
      DAT_007885e8 = piVar1;
    } while (iVar3 != 100);
  }
  puVar2 = DAT_007885e8;
  DAT_007885e8 = (int *)*DAT_007885e8;
  return puVar2;
}

