// rea decompile_all
// name: FUN_00545dfc
// address: 0x545dfc
// body: available
// range: 0x545dfc-0x545f27 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined * FUN_00545dfc(int param_1,int param_2)

{
  undefined *puVar1;
  int iVar2;
  HWND pHVar3;
  RECT *pRVar4;
  HRGN hrgnUpdate;
  BOOL bErase;
  UINT flags;
  
  (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
  puVar1 = PTR_DAT_00787010;
  if ((*(int *)PTR_DAT_00787010 != 0) &&
     (puVar1 = *(undefined **)PTR_DAT_00787010, puVar1[0x57] != '\0')) {
    puVar1 = (undefined *)FUN_0047703c(*(undefined4 *)PTR_DAT_00787010);
  }
  if (*(int *)(param_2 + 4) == 1) {
    iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
    puVar1 = *(undefined **)(*(int *)(iVar2 + 0x6c) + 0x20);
    if ((puVar1[6] != '\0') &&
       (puVar1 = (undefined *)(*(uint *)(param_1 + 0x244) & 0x100), puVar1 != (undefined *)0x100)) {
      if (*(int *)(param_1 + 0x280) == 0) {
        puVar1 = *(undefined **)PTR_DAT_007870d0;
        iVar2 = *(int *)(puVar1 + 0x44);
        if (((iVar2 == *(int *)(param_1 + 0x264)) && (*(int *)(param_2 + 4) == 1)) &&
           (puVar1 = PTR_DAT_007870d0, *(char *)(iVar2 + 0x22b) == '\x01')) {
          pHVar3 = (HWND)FUN_00460b1c(iVar2);
          puVar1 = (undefined *)IsIconic(pHVar3);
          if ((puVar1 == (undefined *)0x0) &&
             ((*(int *)(param_1 + 0x230) == 0 ||
              (*(char *)(*(int *)(param_1 + 0x230) + 0xf4) == '\0')))) {
            FUN_00474dc0(*(undefined4 *)(*(int *)PTR_DAT_007870d0 + 0x44),0);
            bErase = -1;
            pRVar4 = (RECT *)0x0;
            pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)PTR_DAT_007870d0 + 0x44));
            InvalidateRect(pHVar3,pRVar4,bErase);
            flags = 0x585;
            hrgnUpdate = (HRGN)0x0;
            pRVar4 = (RECT *)0x0;
            pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)PTR_DAT_007870d0 + 0x44));
            puVar1 = (undefined *)RedrawWindow(pHVar3,pRVar4,hrgnUpdate,flags);
          }
        }
      }
      else {
        puVar1 = (undefined *)FUN_0054afdc(*(int *)(param_1 + 0x280),0,0xff);
      }
    }
  }
  return puVar1;
}

