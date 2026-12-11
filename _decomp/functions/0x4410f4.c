// rea decompile_all
// name: FUN_004410f4
// address: 0x4410f4
// body: available
// range: 0x4410f4-0x441254 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004410f4(void)

{
  HMODULE hModule;
  
  hModule = GetModuleHandleA(s_comctl32_dll_00441258);
  if (hModule != (HMODULE)0x0) {
    DAT_0078ad30 = GetProcAddress(hModule,s_InitializeFlatSB_00441268);
    _DAT_0078ad34 = GetProcAddress(hModule,s_UninitializeFlatSB_0044127c);
    _DAT_0078ad28 = GetProcAddress(hModule,s_FlatSB_GetScrollProp_00441290);
    DAT_0078ad2c = GetProcAddress(hModule,s_FlatSB_SetScrollProp_004412a8);
    _DAT_0078ad04 = GetProcAddress(hModule,s_FlatSB_EnableScrollBar_004412c0);
    if (_DAT_0078ad04 == (FARPROC)0x0) {
      _DAT_0078ad04 = (FARPROC)&DAT_00408618;
    }
    _DAT_0078ad08 = GetProcAddress(hModule,s_FlatSB_ShowScrollBar_004412d8);
    if (_DAT_0078ad08 == (FARPROC)0x0) {
      _DAT_0078ad08 = (FARPROC)&DAT_00408a68;
    }
    _DAT_0078ad0c = GetProcAddress(hModule,s_FlatSB_GetScrollRange_004412f0);
    if (_DAT_0078ad0c == (FARPROC)0x0) {
      _DAT_0078ad0c = (FARPROC)&DAT_004087a8;
    }
    _DAT_0078ad10 = GetProcAddress(hModule,s_FlatSB_GetScrollInfo_00441308);
    if (_DAT_0078ad10 == (FARPROC)0x0) {
      _DAT_0078ad10 = GetScrollInfo;
    }
    DAT_0078ad14 = GetProcAddress(hModule,s_FlatSB_GetScrollPos_00441320);
    if (DAT_0078ad14 == (FARPROC)0x0) {
      DAT_0078ad14 = GetScrollPos;
    }
    DAT_0078ad18 = GetProcAddress(hModule,s_FlatSB_SetScrollPos_00441334);
    if (DAT_0078ad18 == (FARPROC)0x0) {
      DAT_0078ad18 = SetScrollPos;
    }
    DAT_0078ad1c = GetProcAddress(hModule,s_FlatSB_SetScrollInfo_00441348);
    if (DAT_0078ad1c == (FARPROC)0x0) {
      DAT_0078ad1c = SetScrollInfo;
    }
    _DAT_0078ad20 = GetProcAddress(hModule,s_FlatSB_SetScrollRange_00441360);
    if (_DAT_0078ad20 == (FARPROC)0x0) {
      _DAT_0078ad20 = SetScrollRange;
    }
  }
  return;
}

