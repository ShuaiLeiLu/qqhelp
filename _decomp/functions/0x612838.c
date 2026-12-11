// rea decompile_all
// name: FUN_00612838
// address: 0x612838
// body: available
// range: 0x612838-0x6128ad inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


HPALETTE FUN_00612838(int param_1)

{
  BYTE *pBVar1;
  LOGPALETTE *pLVar2;
  HPALETTE pHVar3;
  int iVar4;
  int local_414;
  LOGPALETTE local_410 [128];
  
  iVar4 = *(int *)(param_1 + 8);
  if (iVar4 == 0) {
    pHVar3 = (HPALETTE)0x0;
  }
  else {
    local_410[0].palVersion = 0x300;
    local_410[0].palNumEntries = *(WORD *)(param_1 + 8);
    if (-1 < iVar4 + -1) {
      local_414 = 0;
      pLVar2 = local_410;
      do {
        pBVar1 = (BYTE *)(*(int *)(param_1 + 4) + local_414 * 3);
        pLVar2->palPalEntry[0].peRed = *pBVar1;
        pLVar2->palPalEntry[0].peGreen = pBVar1[1];
        pLVar2->palPalEntry[0].peBlue = pBVar1[2];
        pLVar2->palPalEntry[0].peFlags = '\x04';
        local_414 = local_414 + 1;
        iVar4 = iVar4 + -1;
        pLVar2 = (LOGPALETTE *)pLVar2->palPalEntry;
      } while (iVar4 != 0);
    }
    pHVar3 = CreatePalette(local_410);
  }
  return pHVar3;
}

