// rea decompile_all
// name: FUN_004c7f6c
// address: 0x4c7f6c
// body: available
// range: 0x4c7f6c-0x4c82b2 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004c7f6c(int *param_1,int param_2,int param_3)

{
  char cVar1;
  HDC hdc;
  HWND pHVar2;
  uint uVar3;
  int iVar4;
  undefined4 uVar5;
  DWORD DVar6;
  DWORD DVar7;
  HWND hWndInsertAfter;
  int X;
  int Y;
  RECT *lprcUpdate;
  HRGN hrgnUpdate;
  UINT UVar8;
  int iStack_48;
  undefined1 local_3c [4];
  int iStack_38;
  
  if (param_2 == 0) {
    param_2 = param_1[0x12];
  }
  if (param_3 == 0) {
    param_3 = param_1[0x13];
  }
  FUN_00407b80(0,0,local_3c);
  (**(code **)(*param_1 + 0xe0))(param_1,param_2,param_3);
  hdc = GetDC((HWND)0x0);
  SaveDC(hdc);
  pHVar2 = (HWND)FUN_00460b1c(param_1);
  uVar3 = GetWindowLongA(pHVar2,-0x14);
  iVar4 = -0x14;
  pHVar2 = (HWND)FUN_00460b1c(param_1);
  SetWindowLongA(pHVar2,iVar4,uVar3 | 0x80000);
  FUN_0043b8dc(param_1[0x89]);
  FUN_00436ed0();
  iVar4 = FUN_00460b1c(param_1);
  (**(code **)PTR_DAT_00786714)();
  cVar1 = FUN_004c6688(DAT_0078cb30);
  if (((cVar1 == '\0') || (cVar1 = FUN_0055aee8(), cVar1 == '\0')) ||
     (*(char *)(DAT_0078cb30 + 0xbc) != '\0')) {
    cVar1 = FUN_0055aee8();
    if (cVar1 == '\0') {
      UVar8 = 0x52;
      Y = 0;
      X = 0;
      hWndInsertAfter = (HWND)0xffffffff;
      pHVar2 = (HWND)FUN_00460b1c(param_1);
      SetWindowPos(pHVar2,hWndInsertAfter,X,Y,param_2,iVar4,UVar8);
    }
    else {
      DAT_0078cb3a = 0xff;
      FUN_0043b8dc(param_1[0x89]);
      FUN_00436ed0();
      FUN_00460b1c(param_1);
      (**(code **)PTR_DAT_00786714)();
      iVar4 = 4;
      pHVar2 = (HWND)FUN_00460b1c(param_1);
      ShowWindow(pHVar2,iVar4);
    }
  }
  else {
    cVar1 = FUN_004c668c(DAT_0078cb30);
    if ((cVar1 == '\0') ||
       (*(int *)(*(int *)(*(int *)PTR_DAT_00786e3c + 0x7894) + 0x40 + param_1[0x8e] * 300) == 100))
    {
      uVar5 = 0;
    }
    else {
      uVar5 = *(undefined4 *)
               (*(int *)(*(int *)PTR_DAT_00786e3c + 0x7894) + 0x40 + param_1[0x8e] * 300);
    }
    uVar5 = FUN_0043da8c(100,uVar5);
    FUN_0043db50(0,uVar5);
    if ((*(byte *)(param_1 + 7) & 8) == 0) {
      iStack_48 = FUN_0043db50(0xc,1);
      FUN_004034f4();
      DAT_0078cb3a = 0;
      iStack_38 = iStack_48;
      FUN_0043b8dc(param_1[0x89]);
      FUN_00436ed0();
      FUN_00460b1c(param_1);
      (**(code **)PTR_DAT_00786714)();
      iVar4 = 4;
      pHVar2 = (HWND)FUN_00460b1c(param_1);
      ShowWindow(pHVar2,iVar4);
      UVar8 = 0x1a0;
      hrgnUpdate = (HRGN)0x0;
      lprcUpdate = (RECT *)0x0;
      pHVar2 = (HWND)FUN_00460b1c(param_1);
      RedrawWindow(pHVar2,lprcUpdate,hrgnUpdate,UVar8);
      if (-1 < iStack_48 + -1) {
        do {
          DVar6 = GetTickCount();
          DAT_0078cb3a = FUN_004034f4();
          if ((*(byte *)(param_1 + 7) & 8) != 0) break;
          FUN_0043b8dc(param_1[0x89]);
          FUN_00436ed0();
          FUN_00460b1c(param_1);
          (**(code **)PTR_DAT_00786714)();
          do {
            DVar7 = GetTickCount();
          } while (DVar7 < DVar6 + 0xc);
          iStack_48 = iStack_48 + -1;
        } while (iStack_48 != 0);
      }
    }
  }
  *(undefined1 *)(DAT_0078cb30 + 0xbc) = 1;
  RestoreDC(hdc,(int)hdc);
  ReleaseDC((HWND)0x0,hdc);
  if (param_1[0x89] != 0) {
    FUN_00414340(param_1 + 0x89);
  }
  return;
}

