// rea decompile_all
// name: FUN_0055a068
// address: 0x55a068
// body: available
// range: 0x55a068-0x55a114 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0055a068(void)

{
  undefined4 uVar1;
  int iVar2;
  undefined **ppuVar3;
  bool bVar4;
  
  bVar4 = _DAT_0078cd20 == 0;
  _DAT_0078cd20 = _DAT_0078cd20 + -1;
  if (bVar4) {
    DAT_0078cd1c = FUN_004d2fc8(PTR_PTR_004d274c,1,0);
    FUN_004d4740(DAT_0078cd1c,0x30);
    FUN_004d4714(DAT_0078cd1c,0x10);
    _DAT_0078cd24 = 5;
    ppuVar3 = &PTR_DAT_0077af84;
    do {
      uVar1 = FUN_0042c5e0(PTR_PTR_00426b38,1,DAT_00788668,10,*ppuVar3);
      iVar2 = FUN_00429a58(*(undefined4 *)(DAT_0078cd1c + 0x80));
      FUN_0042c2c4(*(undefined4 *)(iVar2 + 0x1c),uVar1);
      *(undefined1 *)(iVar2 + 0xc) = 0;
      *(undefined1 *)(iVar2 + 0xd) = 7;
      FUN_004043ac(uVar1);
      ppuVar3 = ppuVar3 + 1;
      _DAT_0078cd24 = _DAT_0078cd24 + -1;
    } while (_DAT_0078cd24 != 0);
    FUN_004d3358(DAT_0078cd1c);
  }
  return;
}

