// rea decompile_all
// name: FUN_0060f9f0
// address: 0x60f9f0
// body: available
// range: 0x60f9f0-0x60fa6f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_0060f9f0(int param_1,char param_2,HPALETTE param_3)

{
  UINT UVar1;
  undefined4 uVar2;
  HPALETTE extraout_ECX;
  char extraout_DL;
  char cVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  
  cVar3 = '\0';
  if (param_2 != '\0') {
    param_1 = FUN_00404724();
    param_3 = extraout_ECX;
    cVar3 = extraout_DL;
  }
  FUN_0060f9b8(param_1,0,param_3);
  *(HPALETTE *)(param_1 + 0xc) = param_3;
  UVar1 = GetPaletteEntries(param_3,0,0x100,(LPPALETTEENTRY)0x0);
  *(UINT *)(param_1 + 4) = UVar1;
  if (0 < (int)UVar1) {
    uVar2 = FUN_00402ee0(UVar1 << 2);
    *(undefined4 *)(param_1 + 8) = uVar2;
    UVar1 = GetPaletteEntries(param_3,0,0x100,*(LPPALETTEENTRY *)(param_1 + 8));
    *(UINT *)(param_1 + 4) = UVar1;
  }
  if (cVar3 != '\0') {
    FUN_0040477c(param_1);
    *in_FS_OFFSET = uStack_24;
  }
  return param_1;
}

