// rea decompile_all
// name: FUN_004f2144
// address: 0x4f2144
// body: available
// range: 0x4f2144-0x4f2259 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004f2144(int param_1,int param_2)

{
  char cVar1;
  LONG LVar2;
  WPARAM wParam;
  BOOL BVar3;
  HDC hdc;
  HDC hdcSrc;
  int cy;
  int cx;
  undefined2 extraout_var;
  int x1;
  int y1;
  LPARAM lParam;
  DWORD rop;
  tagPAINTSTRUCT tStack_4c;
  
  FUN_004d615c(*(undefined4 *)(param_1 + 0x54),param_1 + 0x3c,param_1 + 0xc,param_1 + 0x24,
               param_1 + 0x1c,param_1 + 0x2c);
  BeginPaint(*(HWND *)(param_1 + 0x54),&tStack_4c);
  cVar1 = FUN_0056b834(*(undefined4 *)(param_1 + 0x6c),0);
  if (cVar1 == '\0') {
    LVar2 = GetWindowLongA(*(HWND *)(param_1 + 0x54),-0x10);
    *(LONG *)PTR_DAT_00786654 = LVar2;
    FUN_004d615c(*(undefined4 *)(param_1 + 0x54),param_1 + 0x3c,param_1 + 0xc,param_1 + 0x24,
                 param_1 + 0x1c,param_1 + 0x2c);
    lParam = 0;
    wParam = FUN_00408bc8(0,CONCAT22(extraout_var,5));
    SendMessageA(*(HWND *)(param_1 + 0x3c),0xa100,wParam,lParam);
    BVar3 = IsWindowVisible(*(HWND *)(param_1 + 0x54));
    if ((BVar3 != 0) || (*(int *)(param_2 + 4) != 0)) {
      hdc = *(HDC *)(param_2 + 4);
      if (hdc == (HDC)0x0) {
        hdc = GetDC(*(HWND *)(param_1 + 0x54));
      }
      FUN_004f22b4(param_1);
      rop = 0xcc0020;
      y1 = 0;
      x1 = 0;
      FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
      hdcSrc = (HDC)FUN_00436ed0();
      cy = (**(code **)(**(int **)(*(int *)(param_1 + 0x6c) + 0x4c) + 0x20))();
      cx = (**(code **)(**(int **)(*(int *)(param_1 + 0x6c) + 0x4c) + 0x2c))();
      BitBlt(hdc,0,0,cx,cy,hdcSrc,x1,y1,rop);
      if (*(int *)(param_2 + 4) == 0) {
        ReleaseDC(*(HWND *)(param_1 + 0x54),hdc);
      }
    }
  }
  EndPaint(*(HWND *)(param_1 + 0x54),&tStack_4c);
  return;
}

