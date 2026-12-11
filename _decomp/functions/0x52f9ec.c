// rea decompile_all
// name: FUN_0052f9ec
// address: 0x52f9ec
// body: available
// range: 0x52f9ec-0x52fc40 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0052f9ec(int param_1,undefined4 param_2,undefined4 param_3)

{
  char cVar1;
  byte bVar2;
  int iVar3;
  undefined4 uVar4;
  HWND pHVar5;
  HWND hWnd;
  uint uVar6;
  int X;
  int Y;
  int cx;
  int cy;
  HRGN hRgn;
  UINT uFlags;
  BOOL bRedraw;
  
  iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0),param_2,param_3,param_3);
  if (*(char *)(*(int *)(*(int *)(iVar3 + 0x6c) + 0x20) + 6) != '\0') {
    FUN_0053d238(param_1);
    if ((*(uint *)(param_1 + 0x244) & 0x100) == 0x100) {
      return;
    }
    *(uint *)(param_1 + 0x244) = *(uint *)(param_1 + 0x244) | 0x100;
    *(undefined1 *)(param_1 + 0x23b) = 1;
    if ((*(int *)(param_1 + 0x230) != 0) &&
       (cVar1 = FUN_00404544(*(int *)(param_1 + 0x230),PTR_PTR_0052f0ec), cVar1 == '\0')) {
      FUN_00414340(param_1 + 0x230);
    }
    if (*(int *)(param_1 + 0x230) == 0) {
      uVar4 = FUN_0054d4dc(PTR_PTR_0052f0ec,1,param_1,1);
      *(undefined4 *)(param_1 + 0x230) = uVar4;
    }
    else if ((*(uint *)(param_1 + 0x244) & 0x400) != 0x400) {
      FUN_0054d6f4();
    }
    *(uint *)(param_1 + 0x244) = *(uint *)(param_1 + 0x244) & 0xfffffbff;
    iVar3 = *(int *)(param_1 + 0x230);
    bVar2 = FUN_0054d430(iVar3);
    if ((double)bVar2 <= *(double *)(iVar3 + 200)) {
      if (*(int *)(param_1 + 0x280) == 0) {
        if (*(int *)(*(int *)(param_1 + 0x230) + 0xec) != 0) {
          FUN_00414340(*(int *)(param_1 + 0x230) + 0xec);
        }
        uVar4 = FUN_00530580(param_1,0);
        *(undefined4 *)(*(int *)(param_1 + 0x230) + 0xec) = uVar4;
      }
      else {
        FUN_0054afdc(*(int *)(param_1 + 0x280),0,0xff);
        uVar4 = FUN_00460b1c(*(undefined4 *)(*(int *)(param_1 + 0x280) + 0x18));
        FUN_0052f994(uVar4,0,0);
        FUN_0050b450(*(undefined4 *)(*(int *)(param_1 + 0x230) + 0xec),
                     *(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x4c));
        iVar3 = *(int *)(param_1 + 0x280);
        *(undefined1 *)(iVar3 + 0x28) = 1;
        uFlags = 0x60b;
        cy = 0;
        cx = 0;
        Y = 0;
        X = 0;
        pHVar5 = (HWND)FUN_0052f64c();
        hWnd = (HWND)FUN_00460b1c(*(undefined4 *)(iVar3 + 0x18));
        SetWindowPos(hWnd,pHVar5,X,Y,cx,cy,uFlags);
        bRedraw = 0;
        hRgn = (HRGN)0x0;
        pHVar5 = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)(param_1 + 0x280) + 0x18));
        SetWindowRgn(pHVar5,hRgn,bRedraw);
      }
    }
    iVar3 = -0x14;
    pHVar5 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
    uVar6 = GetWindowLongA(pHVar5,iVar3);
    if ((uVar6 & 0x80000) != 0x80000) {
      iVar3 = -0x14;
      pHVar5 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
      uVar6 = GetWindowLongA(pHVar5,iVar3);
      uVar6 = uVar6 | 0x80000;
      iVar3 = -0x14;
      pHVar5 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
      SetWindowLongA(pHVar5,iVar3,uVar6);
    }
    FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
    (**(code **)PTR_DAT_00786dcc)();
    (**(code **)(**(int **)(param_1 + 0x230) + 0x30))();
    if (((*(int *)(param_1 + 0x280) != 0) || (*(int *)PTR_DAT_00786844 < 6)) ||
       (cVar1 = FUN_00530a60(), cVar1 != '\0')) {
      FUN_004b7828(*(undefined4 *)(param_1 + 0x230),1);
    }
  }
  uVar4 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
  FUN_0055d438(uVar4,1);
  FUN_0052f650(uVar4);
  return;
}

