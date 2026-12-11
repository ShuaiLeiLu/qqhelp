// rea decompile_all
// name: FUN_005eeaa0
// address: 0x5eeaa0
// body: available
// range: 0x5eeaa0-0x5eeb46 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005eeaa0(int param_1)

{
  BYTE BVar1;
  LOGPALETTE *pLVar2;
  int iVar3;
  uint uVar4;
  LOGPALETTE local_40c [128];
  
  local_40c[0].palVersion = 0x300;
  local_40c[0].palNumEntries = *(ushort *)(param_1 + 0x84);
  if (*(int *)(param_1 + 0x2c) == 1) {
    uVar4 = (uint)local_40c[0].palNumEntries;
    if (-1 < (int)(uVar4 - 1)) {
      iVar3 = 0;
      pLVar2 = local_40c;
      do {
        BVar1 = *(BYTE *)(**(int **)(param_1 + 0x88) + iVar3);
        pLVar2->palPalEntry[0].peRed = BVar1;
        pLVar2->palPalEntry[0].peGreen = BVar1;
        pLVar2->palPalEntry[0].peBlue = BVar1;
        pLVar2->palPalEntry[0].peFlags = '\0';
        iVar3 = iVar3 + 1;
        uVar4 = uVar4 - 1;
        pLVar2 = (LOGPALETTE *)pLVar2->palPalEntry;
      } while (uVar4 != 0);
    }
  }
  else {
    uVar4 = (uint)local_40c[0].palNumEntries;
    if (-1 < (int)(uVar4 - 1)) {
      iVar3 = 0;
      pLVar2 = local_40c;
      do {
        pLVar2->palPalEntry[0].peRed = *(BYTE *)(*(int *)(*(int *)(param_1 + 0x88) + 8) + iVar3);
        pLVar2->palPalEntry[0].peGreen = *(BYTE *)(*(int *)(*(int *)(param_1 + 0x88) + 4) + iVar3);
        pLVar2->palPalEntry[0].peBlue = *(BYTE *)(**(int **)(param_1 + 0x88) + iVar3);
        pLVar2->palPalEntry[0].peFlags = '\0';
        iVar3 = iVar3 + 1;
        uVar4 = uVar4 - 1;
        pLVar2 = (LOGPALETTE *)pLVar2->palPalEntry;
      } while (uVar4 != 0);
    }
  }
  CreatePalette(local_40c);
  return;
}

