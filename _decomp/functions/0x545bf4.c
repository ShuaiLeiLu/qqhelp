// rea decompile_all
// name: FUN_00545bf4
// address: 0x545bf4
// body: available
// range: 0x545bf4-0x545dbc inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00545bf4(int param_1,int param_2)

{
  int iVar1;
  char cVar2;
  HWND pHVar3;
  BOOL BVar4;
  HDC hDC;
  UINT Msg;
  RECT *lpRect;
  WPARAM wParam;
  tagPAINTSTRUCT *lpPaint;
  tagPAINTSTRUCT *lpPaint_00;
  LPARAM lParam;
  tagPAINTSTRUCT tStack_54;
  undefined1 local_14 [8];
  
  if (*(char *)(param_1 + 0x96) == '\0') {
    (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
    return;
  }
  if ((*(byte *)(*(int *)(param_1 + 0x264) + 0x54) & 0x80) != 0) {
    return;
  }
  if ((*(int *)(param_1 + 0x280) != 0) && (cVar2 = FUN_00530ba8(param_1), cVar2 == '\0')) {
    iVar1 = *(int *)(*(int *)(param_1 + 0x280) + 0x18);
    if (iVar1 != 0) {
      pHVar3 = (HWND)FUN_00460b1c(iVar1);
      BVar4 = IsWindowVisible(pHVar3);
      if (BVar4 != 0) goto LAB_00545c5c;
    }
    FUN_0054afdc(*(undefined4 *)(param_1 + 0x280),0,0xff);
  }
LAB_00545c5c:
  cVar2 = FUN_0056b7b0(*(undefined4 *)(param_1 + 0xc0));
  if (cVar2 == '\0') {
    if (*(char *)(*(int *)(param_1 + 0x264) + 0x1a6) == '\0') {
      (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
    }
    else {
      if ((*(byte *)(param_1 + 0x1c) & 8) == 0) {
        BVar4 = -1;
        lpRect = (RECT *)0x0;
        pHVar3 = (HWND)FUN_00460b1c(*(int *)(param_1 + 0x264));
        InvalidateRect(pHVar3,lpRect,BVar4);
      }
      lpPaint = &tStack_54;
      lpPaint_00 = &tStack_54;
      pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
      BeginPaint(pHVar3,lpPaint);
      pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
      EndPaint(pHVar3,lpPaint_00);
      *(undefined4 *)(param_2 + 0xc) = 0;
    }
  }
  else if (*(char *)(*(int *)(param_1 + 0x264) + 0x1a6) == '\0') {
    (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
  }
  else {
    FUN_0053c79c(param_1,param_2);
    if ((char)PTR_LAB_00408cff_1_0077aed4 != '\0') {
      PTR_LAB_00408cff_1_0077aed4._0_1_ = '\0';
    }
    if (*(char *)(*(int *)(param_1 + 0x264) + 0x22f) == '\x02') {
      hDC = *(HDC *)(param_2 + 4);
      if (hDC == (HDC)0x0) {
        pHVar3 = (HWND)FUN_00460b1c(*(int *)(param_1 + 0x264));
        hDC = GetDC(pHVar3);
      }
      FUN_00407b80(0,0,local_14);
      FUN_0051c1a0(hDC,*(undefined4 *)(param_1 + 0x264),1,1,0,local_14);
      if (*(int *)(param_2 + 4) == 0) {
        pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        ReleaseDC(pHVar3,hDC);
      }
    }
    *(undefined4 *)(param_2 + 0xc) = 0;
  }
  if ((*(char *)(param_1 + 0x68) == '\0') && (*(int *)(*(int *)(param_1 + 0x264) + 0x248) != 0)) {
    lParam = 0;
    wParam = 0;
    Msg = 0x85;
    pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
    SendMessageA(pHVar3,Msg,wParam,lParam);
  }
  return;
}

