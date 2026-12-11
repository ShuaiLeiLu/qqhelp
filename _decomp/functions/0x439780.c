// rea decompile_all
// name: FUN_00439780
// address: 0x439780
// body: available
// range: 0x439780-0x43980f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00439780(int *param_1,undefined4 param_2,LONG *param_3)

{
  HPALETTE pHVar1;
  HDC pHVar2;
  HPALETTE pHVar3;
  LONG *pLVar4;
  LONG *pLVar5;
  byte bVar6;
  LONG aLStackY_17fc [1523];
  HENHMETAFILE hmf;
  BOOL BVar7;
  RECT *lprect;
  RECT RStack_20;
  
  bVar6 = 0;
  if (param_1[10] != 0) {
    pHVar1 = (HPALETTE)(**(code **)(*param_1 + 0x24))();
    pHVar3 = (HPALETTE)0x0;
    if (pHVar1 != (HPALETTE)0x0) {
      BVar7 = -1;
      pHVar3 = pHVar1;
      pHVar2 = (HDC)FUN_00436ed0(param_2);
      pHVar3 = SelectPalette(pHVar2,pHVar3,BVar7);
      pHVar2 = (HDC)FUN_00436ed0(param_2);
      RealizePalette(pHVar2);
    }
    pLVar4 = param_3 + (uint)bVar6 * -2 + 1;
    RStack_20.left = *param_3;
    pLVar5 = (LONG *)((int)&RStack_20 + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8);
    *(LONG *)((int)&RStack_20 + (uint)bVar6 * -8 + 4) = *pLVar4;
    *pLVar5 = pLVar4[(uint)bVar6 * -2 + 1];
    pLVar5[(uint)bVar6 * -2 + 1] = (pLVar4 + (uint)bVar6 * -2 + 1)[(uint)bVar6 * -2 + 1];
    RStack_20.right = RStack_20.right + -1;
    RStack_20.bottom = RStack_20.bottom + -1;
    lprect = &RStack_20;
    hmf = *(HENHMETAFILE *)(param_1[10] + 8);
    pHVar2 = (HDC)FUN_00436ed0(param_2);
    PlayEnhMetaFile(pHVar2,hmf,lprect);
    if (pHVar1 != (HPALETTE)0x0) {
      BVar7 = -1;
      pHVar2 = (HDC)FUN_00436ed0(param_2);
      SelectPalette(pHVar2,pHVar3,BVar7);
    }
  }
  return;
}

