// rea decompile_all
// name: FUN_00441968
// address: 0x441968
// body: available
// range: 0x441968-0x441d1a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x441987 (push 0x441d1b followed by fs-segment stack chaining); handler 0x441d1b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00441968(void)

{
  undefined1 *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  
  puStack_10 = (undefined1 *)0x44197c;
  FUN_00441760(DAT_0078ae04);
  puStack_14 = &LAB_00441d1b;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  DAT_0078ae00 = DAT_0078ae00 + 1;
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  if (DAT_0078adfc == (HMODULE)0x0) {
    puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
    DAT_0078adfc = LoadLibraryA(s_uxtheme_dll_00441d2c);
    if (DAT_0078adfc != (HMODULE)0x0) {
      DAT_0078ad3c = GetProcAddress(DAT_0078adfc,s_OpenThemeData_00441d38);
      DAT_0078ad40 = GetProcAddress(DAT_0078adfc,s_CloseThemeData_00441d48);
      DAT_0078ad44 = GetProcAddress(DAT_0078adfc,s_DrawThemeBackground_00441d58);
      DAT_0078ad48 = GetProcAddress(DAT_0078adfc,s_DrawThemeText_00441d6c);
      DAT_0078ad4c = GetProcAddress(DAT_0078adfc,s_GetThemeBackgroundContentRect_00441d7c);
      _DAT_0078ad50 = GetProcAddress(DAT_0078adfc,s_GetThemeBackgroundContentRect_00441d7c);
      _DAT_0078ad54 = GetProcAddress(DAT_0078adfc,s_GetThemePartSize_00441d9c);
      _DAT_0078ad58 = GetProcAddress(DAT_0078adfc,s_GetThemeTextExtent_00441db0);
      _DAT_0078ad5c = GetProcAddress(DAT_0078adfc,s_GetThemeTextMetrics_00441dc4);
      _DAT_0078ad60 = GetProcAddress(DAT_0078adfc,s_GetThemeBackgroundRegion_00441dd8);
      _DAT_0078ad64 = GetProcAddress(DAT_0078adfc,s_HitTestThemeBackground_00441df4);
      DAT_0078ad68 = GetProcAddress(DAT_0078adfc,s_DrawThemeEdge_00441e0c);
      DAT_0078ad6c = GetProcAddress(DAT_0078adfc,s_DrawThemeIcon_00441e1c);
      _DAT_0078ad70 = GetProcAddress(DAT_0078adfc,s_IsThemePartDefined_00441e2c);
      DAT_0078ad74 = GetProcAddress(DAT_0078adfc,s_IsThemeBackgroundPartiallyTransp_00441e40);
      _DAT_0078ad78 = GetProcAddress(DAT_0078adfc,s_GetThemeColor_00441e68);
      _DAT_0078ad7c = GetProcAddress(DAT_0078adfc,s_GetThemeMetric_00441e78);
      _DAT_0078ad80 = GetProcAddress(DAT_0078adfc,s_GetThemeString_00441e88);
      _DAT_0078ad84 = GetProcAddress(DAT_0078adfc,s_GetThemeBool_00441e98);
      _DAT_0078ad88 = GetProcAddress(DAT_0078adfc,s_GetThemeInt_00441ea8);
      _DAT_0078ad8c = GetProcAddress(DAT_0078adfc,s_GetThemeEnumValue_00441eb4);
      _DAT_0078ad90 = GetProcAddress(DAT_0078adfc,s_GetThemePosition_00441ec8);
      _DAT_0078ad94 = GetProcAddress(DAT_0078adfc,s_GetThemeFont_00441edc);
      _DAT_0078ad98 = GetProcAddress(DAT_0078adfc,s_GetThemeRect_00441eec);
      _DAT_0078ad9c = GetProcAddress(DAT_0078adfc,s_GetThemeMargins_00441efc);
      _DAT_0078ada0 = GetProcAddress(DAT_0078adfc,s_GetThemeIntList_00441f0c);
      _DAT_0078ada4 = GetProcAddress(DAT_0078adfc,s_GetThemePropertyOrigin_00441f1c);
      DAT_0078ada8 = GetProcAddress(DAT_0078adfc,s_SetWindowTheme_00441f34);
      _DAT_0078adac = GetProcAddress(DAT_0078adfc,s_GetThemeFilename_00441f44);
      _DAT_0078adb0 = GetProcAddress(DAT_0078adfc,s_GetThemeSysColor_00441f58);
      _DAT_0078adb4 = GetProcAddress(DAT_0078adfc,s_GetThemeSysColorBrush_00441f6c);
      _DAT_0078adb8 = GetProcAddress(DAT_0078adfc,s_GetThemeSysBool_00441f84);
      _DAT_0078adbc = GetProcAddress(DAT_0078adfc,s_GetThemeSysSize_00441f94);
      _DAT_0078adc0 = GetProcAddress(DAT_0078adfc,s_GetThemeSysFont_00441fa4);
      _DAT_0078adc4 = GetProcAddress(DAT_0078adfc,s_GetThemeSysString_00441fb4);
      _DAT_0078adc8 = GetProcAddress(DAT_0078adfc,s_GetThemeSysInt_00441fc8);
      DAT_0078adcc = GetProcAddress(DAT_0078adfc,s_IsThemeActive_00441fd8);
      DAT_0078add0 = GetProcAddress(DAT_0078adfc,s_IsAppThemed_00441fe8);
      _DAT_0078add4 = GetProcAddress(DAT_0078adfc,s_GetWindowTheme_00441ff4);
      _DAT_0078add8 = GetProcAddress(DAT_0078adfc,s_EnableThemeDialogTexture_00442004);
      _DAT_0078addc = GetProcAddress(DAT_0078adfc,s_IsThemeDialogTextureEnabled_00442020);
      _DAT_0078ade0 = GetProcAddress(DAT_0078adfc,s_GetThemeAppProperties_0044203c);
      _DAT_0078ade4 = GetProcAddress(DAT_0078adfc,s_SetThemeAppProperties_00442054);
      _DAT_0078ade8 = GetProcAddress(DAT_0078adfc,s_GetCurrentThemeName_0044206c);
      _DAT_0078adec = GetProcAddress(DAT_0078adfc,s_GetThemeDocumentationProperty_00442080);
      DAT_0078adf0 = GetProcAddress(DAT_0078adfc,s_DrawThemeParentBackground_004420a0);
      _DAT_0078adf4 = GetProcAddress(DAT_0078adfc,s_EnableTheming_004420bc);
    }
  }
  puVar1 = puStack_10;
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_00441d22;
  puStack_14 = (undefined1 *)0x441d1a;
  FUN_00441768(DAT_0078ae04,uStack_18,puVar1);
  return;
}

