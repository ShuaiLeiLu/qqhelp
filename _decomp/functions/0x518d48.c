// rea decompile_all
// name: FUN_00518d48
// address: 0x518d48
// body: available
// range: 0x518d48-0x518ff0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00518d48(int param_1,int param_2,int param_3,undefined4 param_4,undefined1 param_5,
                 undefined4 param_6)

{
  undefined4 uVar1;
  HDC pHVar2;
  HWND pHVar3;
  uint uVar4;
  DWORD DVar5;
  DWORD DVar6;
  HWND hWndInsertAfter;
  int X;
  int Y;
  int cx;
  UINT uFlags;
  int iVar7;
  undefined4 local_10;
  undefined4 local_c;
  int local_8;
  
  local_8 = param_3;
  if ((DAT_0077ae68 != 0) && (*(int *)(DAT_0077ae68 + 0x5c) != 0)) {
    FUN_00414340(DAT_0077ae68 + 0x5c);
  }
  if (local_8 / 0xc == 0) {
    if (param_1 != 0) {
      FUN_004043ac(param_1,local_8 % 0xc);
    }
    if (param_2 != 0) {
      FUN_004043ac(param_2);
    }
  }
  else {
    if (DAT_0077ae68 == 0) {
      DAT_0077ae68 = FUN_0051d2f4(PTR_PTR_00517ce4,CONCAT31((int3)((uint)(local_8 % 0xc) >> 8),1),
                                  *(undefined4 *)PTR_DAT_007870d0);
    }
    *(undefined4 *)(DAT_0077ae68 + 0x54) = param_4;
    *(undefined1 *)(DAT_0077ae68 + 0xb5) = 0;
    *(undefined4 *)(DAT_0077ae68 + 0xac) = 0;
    if ((*(int *)(DAT_0077ae68 + 200) != 0) && (param_2 != *(int *)(DAT_0077ae68 + 200))) {
      FUN_00414340(DAT_0077ae68 + 200);
    }
    *(int *)(DAT_0077ae68 + 200) = param_2;
    *(undefined4 *)(DAT_0077ae68 + 0xa8) = param_6;
    *(int *)(DAT_0077ae68 + 0x5c) = param_1;
    *(undefined1 *)(DAT_0077ae68 + 0xb4) = param_5;
    FUN_004b7838(DAT_0077ae68,0xc);
    *(int *)(DAT_0077ae68 + 0xb0) = local_8 / 0xc;
    uVar1 = (**(code **)(**(int **)(DAT_0077ae68 + 200) + 0x2c))();
    *(undefined4 *)(DAT_0077ae68 + 0x60) = uVar1;
    uVar1 = (**(code **)(**(int **)(DAT_0077ae68 + 200) + 0x20))();
    *(undefined4 *)(DAT_0077ae68 + 100) = uVar1;
    FUN_00407b80(0,0,&local_10);
    iVar7 = DAT_0077ae68;
    *(undefined4 *)(DAT_0077ae68 + 0x68) = local_10;
    *(undefined4 *)(iVar7 + 0x6c) = local_c;
    *(undefined1 *)(DAT_0077ae68 + 0x72) = (undefined1)param_6;
    *(undefined1 *)(DAT_0077ae68 + 0x70) = 0;
    *(undefined1 *)(DAT_0077ae68 + 0x71) = 0;
    *(undefined1 *)(DAT_0077ae68 + 0x73) = 1;
    pHVar2 = GetDC((HWND)0x0);
    *(HDC *)(DAT_0077ae68 + 0x58) = pHVar2;
    iVar7 = -0x14;
    pHVar3 = (HWND)FUN_00460b1c(param_1);
    uVar4 = GetWindowLongA(pHVar3,iVar7);
    uVar4 = uVar4 | 0x8080000;
    iVar7 = -0x14;
    pHVar3 = (HWND)FUN_00460b1c(param_1);
    SetWindowLongA(pHVar3,iVar7,uVar4);
    FUN_0043b8dc(param_2);
    FUN_00436ed0();
    FUN_00460b1c(param_1);
    (**(code **)PTR_DAT_00786714)();
    iVar7 = 4;
    pHVar3 = (HWND)FUN_00460b1c(param_1);
    ShowWindow(pHVar3,iVar7);
    uFlags = 0x318;
    iVar7 = *(int *)(DAT_0077ae68 + 100);
    cx = *(int *)(DAT_0077ae68 + 0x60);
    Y = *(int *)(param_1 + 0x44);
    X = *(int *)(param_1 + 0x40);
    hWndInsertAfter = (HWND)0xffffffff;
    pHVar3 = (HWND)FUN_00460b1c(param_1);
    SetWindowPos(pHVar3,hWndInsertAfter,X,Y,cx,iVar7,uFlags);
    if (*(int *)(DAT_0077ae68 + 0xcc) != 0) {
      FUN_00414340(DAT_0077ae68 + 0xcc);
    }
    uVar1 = FUN_00515d88(*(undefined4 *)(DAT_0077ae68 + 0x60),*(undefined4 *)(DAT_0077ae68 + 100));
    *(undefined4 *)(DAT_0077ae68 + 0xcc) = uVar1;
    ReleaseDC((HWND)0x0,*(HDC *)(DAT_0077ae68 + 0x58));
    FUN_0051d184(DAT_0077ae68);
    if (*(char *)(*(int *)PTR_DAT_007870d0 + 0x9c) == '\0') {
      FUN_004b7854(DAT_0077ae68);
      *(undefined4 *)(DAT_0077ae68 + 0xac) = 0;
      FUN_0051d384(DAT_0077ae68,DAT_0077ae68);
      FUN_004b7828(DAT_0077ae68,1);
    }
    else {
      while (*(int *)(DAT_0077ae68 + 0xac) <= *(int *)(DAT_0077ae68 + 0xb0)) {
        DVar5 = GetTickCount();
        FUN_0051d384(DAT_0077ae68,DAT_0077ae68);
        do {
          DVar6 = GetTickCount();
        } while (DVar6 < DVar5 + 0xc);
      }
    }
  }
  return;
}

