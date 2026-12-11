// rea decompile_all
// name: FUN_0053caac
// address: 0x53caac
// body: available
// range: 0x53caac-0x53cc58 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0053caac(int param_1,char param_2)

{
  char cVar1;
  undefined4 uVar2;
  HWND pHVar3;
  int iVar4;
  uint uVar5;
  RECT *lprcUpdate;
  HRGN pHVar6;
  UINT flags;
  BOOL bRedraw;
  
  if ((param_2 != *(char *)(param_1 + 0x68)) &&
     (*(char *)(param_1 + 0x68) = param_2, (*(byte *)(param_1 + 0x1c) & 0x10) == 0)) {
    if (param_2 == '\0') {
      if (*(int *)(param_1 + 0x280) != 0) {
        FUN_00414340(param_1 + 0x280);
      }
      iVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
      if (iVar4 != 0) {
        iVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
        FUN_00520dbc(*(undefined4 *)(iVar4 + 0x44),
                     *(undefined4 *)(*(int *)(param_1 + 0x264) + 0x248),0);
      }
      if (*(int *)PTR_DAT_007876b8 != 0) {
        FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        (**(code **)PTR_DAT_00786bf4)();
      }
      if (*(int *)(param_1 + 0x23c) != 0) {
        FUN_00414340(param_1 + 0x23c);
      }
      cVar1 = FUN_0053a434(param_1);
      if (cVar1 != '\0') {
        iVar4 = -0x10;
        pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        uVar5 = GetWindowLongA(pHVar3,iVar4);
        uVar5 = uVar5 | 0x80000;
        iVar4 = -0x10;
        pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        SetWindowLongA(pHVar3,iVar4,uVar5);
      }
      if (*(char *)(*(int *)(param_1 + 0x264) + 0x1a6) != '\0') {
        bRedraw = -1;
        pHVar6 = (HRGN)0x0;
        pHVar3 = (HWND)FUN_00460b1c(*(int *)(param_1 + 0x264));
        SetWindowRgn(pHVar3,pHVar6,bRedraw);
      }
      if (*(int *)(param_1 + 0x280) != 0) {
        FUN_0054afdc(*(int *)(param_1 + 0x280),1,0xff);
      }
    }
    else {
      FUN_0053c9b0(param_1,1);
      if ((((*(byte *)(param_1 + 0x1c) & 0x10) == 0) && (*(int *)(param_1 + 0x264) != 0)) &&
         (*(char *)(*(int *)(param_1 + 0x264) + 0x1a6) != '\0')) {
        cVar1 = FUN_0056e41c(*(undefined4 *)(param_1 + 0xc0),0);
        if (cVar1 != '\0') {
          *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x80) = 1;
          FUN_0053b3f8(param_1);
          FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
          uVar2 = FUN_00568d64();
          FUN_0053cfe4(param_1,uVar2);
          flags = 0x501;
          pHVar6 = (HRGN)0x0;
          lprcUpdate = (RECT *)0x0;
          pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
          RedrawWindow(pHVar3,lprcUpdate,pHVar6,flags);
          FUN_00531874(param_1,param_1 + 0x23c,0);
        }
      }
    }
  }
  return;
}

