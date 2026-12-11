// rea decompile_all
// name: FUN_0060ec18
// address: 0x60ec18
// body: available
// range: 0x60ec18-0x60ecc5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0060ec18(void)

{
  char cVar1;
  PALETTEENTRY *pPVar2;
  PALETTEENTRY *pPVar3;
  PALETTEENTRY *local_370;
  char local_36a;
  char local_369;
  LOGPALETTE local_368 [108];
  
  local_368[0].palVersion = 0x300;
  local_368[0].palNumEntries = 0xd8;
  local_369 = '\0';
  local_370 = local_368[0].palPalEntry;
  do {
    local_36a = '\0';
    pPVar3 = local_370;
    do {
      cVar1 = '\0';
      pPVar2 = pPVar3;
      do {
        pPVar2->peRed = local_369 * '3';
        pPVar2->peGreen = local_36a * '3';
        pPVar2->peBlue = cVar1 * '3';
        pPVar2->peFlags = '\0';
        cVar1 = cVar1 + '\x01';
        pPVar2 = pPVar2 + 1;
      } while (cVar1 != '\x06');
      local_36a = local_36a + '\x01';
      pPVar3 = pPVar3 + 6;
    } while (local_36a != '\x06');
    local_369 = local_369 + '\x01';
    local_370 = local_370 + 0x24;
  } while (local_369 != '\x06');
  CreatePalette(local_368);
  return;
}

