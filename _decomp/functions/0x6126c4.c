// rea decompile_all
// name: FUN_006126c4
// address: 0x6126c4
// body: available
// range: 0x6126c4-0x612751 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006126c4(int *param_1,HPALETTE param_2)

{
  BYTE *pBVar1;
  UINT UVar2;
  tagPALETTEENTRY *ptVar3;
  UINT UVar4;
  int local_410;
  tagPALETTEENTRY local_40c [256];
  
  FUN_00612514(param_1);
  UVar2 = GetPaletteEntries(param_2,0,0x100,local_40c);
  if (UVar2 != 0) {
    FUN_0061267c(param_1,UVar2);
    if (-1 < (int)(UVar2 - 1)) {
      local_410 = 0;
      ptVar3 = local_40c;
      UVar4 = UVar2;
      do {
        pBVar1 = (BYTE *)(param_1[1] + local_410 * 3);
        *pBVar1 = ptVar3->peRed;
        pBVar1[1] = ptVar3->peGreen;
        pBVar1[2] = ptVar3->peBlue;
        local_410 = local_410 + 1;
        ptVar3 = ptVar3 + 1;
        UVar4 = UVar4 - 1;
      } while (UVar4 != 0);
    }
    param_1[2] = UVar2;
    (**(code **)(*param_1 + 0x1c))();
  }
  return;
}

