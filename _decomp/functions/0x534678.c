// rea decompile_all
// name: FUN_00534678
// address: 0x534678
// body: available
// range: 0x534678-0x5347e6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00534678(char param_1)

{
  int iVar1;
  UINT UVar2;
  HWND pHVar3;
  RECT *pRVar4;
  HRGN pHVar5;
  
  if (*(int *)PTR_DAT_007872e8 != 0) {
    iVar1 = *(int *)PTR_DAT_007872e8;
    if (*(char *)(iVar1 + 0x68) == '\0') {
      UVar2 = 0x501;
      pHVar5 = (HRGN)0x0;
      pRVar4 = (RECT *)0x0;
      pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(iVar1 + 0x264));
      RedrawWindow(pHVar3,pRVar4,pHVar5,UVar2);
    }
    else {
      FUN_0056d6bc(*(undefined4 *)(iVar1 + 0xc0));
      if (*(int *)(*(int *)PTR_DAT_007872e8 + 600) != 0) {
        FUN_004c9398(*(int *)(*(int *)PTR_DAT_007872e8 + 600),PTR_DAT_007872e8);
      }
      iVar1 = *(int *)PTR_DAT_007872e8;
      *(undefined1 *)(*(int *)(iVar1 + 0xc0) + 0x80) = 1;
      if (*(int *)(iVar1 + 0xd8) != 0) {
        FUN_00414340(iVar1 + 0xd8,PTR_DAT_007872e8);
      }
      if (*(int *)(*(int *)PTR_DAT_007872e8 + 0xdc) != 0) {
        FUN_00414340(*(int *)PTR_DAT_007872e8 + 0xdc,PTR_DAT_007872e8);
      }
      iVar1 = *(int *)PTR_DAT_007872e8;
      *(undefined1 *)(iVar1 + 0x24a) = 1;
      *(undefined4 *)(iVar1 + 0x268) = 0xffffffff;
      FUN_0056d8b8(*(undefined4 *)(iVar1 + 0xc0),0);
      UVar2 = 0x407;
      if (param_1 != '\0') {
        UVar2 = 0x507;
      }
      RedrawWindow(*(HWND *)(*(int *)(*(int *)PTR_DAT_007872e8 + 0x264) + 0x254),(RECT *)0x0,
                   (HRGN)0x0,UVar2);
      UVar2 = 0x401;
      pHVar5 = (HRGN)0x0;
      pRVar4 = (RECT *)0x0;
      pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)PTR_DAT_007872e8 + 0x264));
      RedrawWindow(pHVar3,pRVar4,pHVar5,UVar2);
      if ((param_1 != '\0') && (*(int *)(*(int *)PTR_DAT_007872e8 + 0x280) != 0)) {
        FUN_0054afdc(*(undefined4 *)(*(int *)PTR_DAT_007872e8 + 0x280),1,0xff);
      }
    }
  }
  return;
}

