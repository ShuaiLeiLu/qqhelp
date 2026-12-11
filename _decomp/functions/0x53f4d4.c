// rea decompile_all
// name: FUN_0053f4d4
// address: 0x53f4d4
// body: available
// range: 0x53f4d4-0x53fc55 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0053f4d4(int param_1,int param_2)

{
  char cVar1;
  undefined1 uVar2;
  HWND pHVar3;
  BOOL BVar4;
  undefined4 uVar5;
  uint uVar6;
  HWND hWndInsertAfter;
  int Y;
  int cx;
  UINT UVar7;
  int cy;
  RECT *pRVar8;
  WPARAM WVar9;
  HRGN pHVar10;
  LPARAM LVar11;
  undefined4 uVar12;
  int iVar13;
  tagRECT *lpRect;
  tagRECT tStack_20;
  
  if ((*(uint *)(param_1 + 0x244) & 0x400) == 0x400) {
    return;
  }
  if ((((*(byte *)(param_1 + 0x1c) & 8) != 0) || (*(char *)(param_1 + 0x68) == '\0')) ||
     (cVar1 = FUN_00460e20(*(undefined4 *)(param_1 + 0x264)), cVar1 == '\0')) {
    (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
    return;
  }
  if (*(int *)(param_1 + 0x26c) == 0) {
    FUN_0053b478(param_1);
  }
  *(uint *)(param_1 + 0x244) = *(uint *)(param_1 + 0x244) | 0x8000;
  if ((*(uint *)(param_1 + 0x244) & 0x80) != 0x80) {
    *(char *)(param_1 + 0x25c) = '\x01' - (*(int *)(param_2 + 4) == 0);
  }
  if ((*(char *)(param_1 + 0x25c) == '\0') && (*(char *)(param_1 + 0x239) == '\x03')) {
    *(undefined1 *)(param_1 + 0x239) = 0;
  }
  else if (*(char *)(param_1 + 0x239) == '\x03') {
    *(bool *)(*(int *)(param_1 + 0xc0) + 0x28) = *(int *)(param_1 + 0x280) == 0;
  }
  else {
    iVar13 = *(int *)(param_1 + 0xc0);
    if (*(int *)(iVar13 + 0x34) < 0) {
      *(undefined1 *)(iVar13 + 0x80) = 1;
    }
    else if (*(int *)(iVar13 + 0x30) < 0) {
      iVar13 = FUN_0056d940(iVar13);
      if (1 < *(int *)(*(int *)(iVar13 + 0x7894) + 8 +
                      *(int *)(*(int *)(param_1 + 0xc0) + 0x34) * 300)) {
        *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x80) = 1;
      }
    }
    else {
      iVar13 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
      if ((1 < *(short *)(*(int *)(iVar13 + 0x788c) + 0x1c +
                         *(int *)(*(int *)(param_1 + 0xc0) + 0x30) * 0x38)) ||
         (iVar13 = FUN_0056d940(*(int *)(param_1 + 0xc0)),
         1 < *(int *)(*(int *)(iVar13 + 0x7894) + 8 +
                     *(int *)(*(int *)(param_1 + 0xc0) + 0x34) * 300))) {
        *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x80) = 1;
      }
    }
    *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x28) = 0;
  }
  if (*(char *)(*(int *)(param_1 + 0x264) + 0x1a6) != '\0') {
    pHVar3 = (HWND)FUN_00460b1c(*(int *)(param_1 + 0x264));
    BVar4 = IsWindowVisible(pHVar3);
    if (BVar4 != 0) {
      if ((*(short *)(param_2 + 4) != 0) != (bool)*(char *)(param_1 + 0x25c)) {
        *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x80) = 1;
      }
      cVar1 = FUN_00530a60();
      if (cVar1 == '\0') {
        if (*(char *)(param_1 + 0x23b) == '\0') {
          if (((*(byte *)(*(int *)(param_1 + 0x264) + 0x2f4) & 4) == 0) &&
             (((*(int *)(param_1 + 0x280) == 0 || (cVar1 = FUN_005307a4(param_1), cVar1 != '\0')) &&
              (*(short *)(*(int *)(param_1 + 0x264) + 0x2ba) == 0)))) {
            FUN_00530f84(param_1,0);
          }
        }
        else if (*(char *)(param_1 + 0x234) != '\0') {
          LVar11 = 0;
          WVar9 = 0;
          UVar7 = 0xb;
          pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
          SendMessageA(pHVar3,UVar7,WVar9,LVar11);
        }
      }
      else {
        if (*(int *)(param_1 + 0x280) == 0) {
          LVar11 = 0;
          WVar9 = 0;
          UVar7 = 0xb;
          pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
          SendMessageA(pHVar3,UVar7,WVar9,LVar11);
        }
        else if ((*(int *)(*(int *)(param_1 + 0xc0) + 0x4c) != 0) &&
                (iVar13 = FUN_00539f1c(param_1), 0 < iVar13)) {
          if (*(int *)(*(int *)(param_1 + 0x280) + 0x18) == 0) {
            FUN_0054c1e8();
          }
          BVar4 = 0;
          pHVar10 = (HRGN)FUN_0054c080(*(undefined4 *)(param_1 + 0x280),0,0);
          pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)(param_1 + 0x280) + 0x18));
          SetWindowRgn(pHVar3,pHVar10,BVar4);
          if (*(char *)(*(int *)(param_1 + 0x264) + 0x2e0) == '\0') {
            uVar12 = 0;
            uVar5 = FUN_00460b1c(*(undefined4 *)(*(int *)(param_1 + 0x280) + 0x18));
            FUN_0052f6bc(uVar5,*(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x4c),0xff,uVar12);
          }
          else {
            uVar12 = 0;
            uVar5 = FUN_00460b1c(*(undefined4 *)(*(int *)(param_1 + 0x280) + 0x18));
            FUN_0052f6bc(uVar5,*(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x4c),
                         *(undefined1 *)(*(int *)(param_1 + 0x264) + 0x2e1),uVar12);
          }
          UVar7 = 0x613;
          cy = 0;
          cx = 0;
          Y = 0;
          iVar13 = 0;
          hWndInsertAfter = (HWND)0x0;
          pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)(param_1 + 0x280) + 0x18));
          SetWindowPos(pHVar3,hWndInsertAfter,iVar13,Y,cx,cy,UVar7);
        }
        if (((*(char *)(param_1 + 0x23b) == '\0') &&
            ((*(int *)(param_1 + 0x280) == 0 || (cVar1 = FUN_005307a4(param_1), cVar1 != '\0')))) &&
           (*(short *)(*(int *)(param_1 + 0x264) + 0x2ba) == 0)) {
          FUN_00530f84(param_1,0);
        }
      }
      if ((((*(int *)(param_1 + 0x280) != 0) && (*(char *)(param_1 + 0x23b) == '\0')) &&
          ((*(uint *)(param_1 + 0x244) & 0x80) != 0x80)) && (cVar1 = FUN_00530a60(), cVar1 == '\0'))
      {
        FUN_00531528(param_1,0);
      }
      (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
      cVar1 = FUN_00530a60();
      if (cVar1 == '\0') {
        if ((*(char *)(param_1 + 0x23b) == '\0') && (*(char *)(param_1 + 0x234) == '\0')) {
          if ((*(int *)(param_1 + 0x280) == 0) || (cVar1 = FUN_005307a4(param_1), cVar1 != '\0')) {
            UVar7 = 0x521;
            pHVar10 = (HRGN)0x0;
            pRVar8 = (RECT *)0x0;
            pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
            RedrawWindow(pHVar3,pRVar8,pHVar10,UVar7);
            FUN_005312e8(param_1);
          }
        }
        else {
          LVar11 = 0;
          WVar9 = 1;
          UVar7 = 0xb;
          pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
          SendMessageA(pHVar3,UVar7,WVar9,LVar11);
        }
        if (*(char *)(param_1 + 0x234) != '\0') {
          UVar7 = 0x85;
          pHVar10 = (HRGN)0x0;
          pRVar8 = (RECT *)0x0;
          pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
          RedrawWindow(pHVar3,pRVar8,pHVar10,UVar7);
        }
      }
      else {
        if (*(int *)(param_1 + 0x280) == 0) {
          LVar11 = 0;
          WVar9 = 1;
          UVar7 = 0xb;
          pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
          SendMessageA(pHVar3,UVar7,WVar9,LVar11);
          UVar7 = 0x121;
          pHVar10 = (HRGN)0x0;
          pRVar8 = (RECT *)0x0;
          pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
          RedrawWindow(pHVar3,pRVar8,pHVar10,UVar7);
        }
        if (*(char *)(param_1 + 0x23b) == '\0') {
          LVar11 = 0;
          WVar9 = 0;
          UVar7 = 0x85;
          pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
          SendMessageA(pHVar3,UVar7,WVar9,LVar11);
          FUN_005312e8(param_1);
        }
      }
      goto LAB_0053f97d;
    }
  }
  (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
LAB_0053f97d:
  lpRect = &tStack_20;
  iVar13 = *(int *)(param_1 + 0x264);
  if ((((iVar13 != 0) && (*(char *)(iVar13 + 0x57) != '\0')) &&
      (*(char *)(iVar13 + 0x22f) == '\x01')) &&
     ((((*(byte *)(iVar13 + 0x2f4) & 0x10) != 0 && ((*(byte *)(iVar13 + 0x2f4) & 4) != 0)) &&
      ((*(int *)PTR_DAT_007872e8 != 0 && (*(int *)(*(int *)PTR_DAT_007872e8 + 600) != 0)))))) {
    iVar13 = *(int *)PTR_DAT_007872e8;
    *(undefined1 *)(*(int *)(iVar13 + 0xc0) + 0x80) = 1;
    *(undefined4 *)(iVar13 + 0x268) = 0xffffffff;
    FUN_004c9398(*(undefined4 *)(iVar13 + 600),PTR_DAT_007872e8);
    LVar11 = 0;
    WVar9 = 0;
    UVar7 = 0x85;
    pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)PTR_DAT_007872e8 + 0x264));
    SendMessageA(pHVar3,UVar7,WVar9,LVar11);
    SendMessageA(*(HWND *)(*(int *)(*(int *)PTR_DAT_007872e8 + 0x264) + 0x254),0x85,0,0);
  }
  iVar13 = -0x14;
  pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
  uVar6 = GetWindowLongA(pHVar3,iVar13);
  if (((uVar6 & 0x80000) == 0x80000) && (*(int *)(param_1 + 0x230) == 0)) {
    FUN_0053d7b0(param_1,0x85,0,0);
  }
  if ((*(byte *)(*(int *)(param_1 + 0x264) + 0x54) & 0x40) != 0) {
    return;
  }
  cVar1 = FUN_005314f0(param_1);
  if ((cVar1 != '\0') && ((*(uint *)(param_1 + 0x244) & 0x80) != 0x80)) {
    cVar1 = FUN_0053a5a0(param_1);
    if (cVar1 == '\0') {
      if ((*(short *)(param_2 + 4) != 0) != (bool)*(char *)(param_1 + 0x25c)) {
        *(bool *)(param_1 + 0x25c) = *(short *)(param_2 + 4) != 0;
        *(undefined4 *)(param_1 + 0x268) = 0xffffffff;
      }
    }
    else if ((*(short *)(param_2 + 4) != 0) ||
            (iVar13 = FUN_00474718(*(undefined4 *)(param_1 + 0x264)),
            *(char *)(iVar13 + 0x22e) != '\0')) {
      if ((*(short *)(param_2 + 4) == 0) &&
         (iVar13 = FUN_00474718(*(undefined4 *)(param_1 + 0x264)), *(char *)(iVar13 + 0x22e) == '\0'
         )) {
        uVar2 = 0;
      }
      else {
        uVar2 = 1;
      }
      *(undefined1 *)(param_1 + 0x25c) = uVar2;
      *(undefined4 *)(param_1 + 0x268) = 0xffffffff;
    }
  }
  *(uint *)(param_1 + 0x244) = *(uint *)(param_1 + 0x244) & 0xffff7fff;
  if ((*(int *)(param_1 + 0x230) == 0) || (*(char *)(*(int *)(param_1 + 0x230) + 0x30) == '\0')) {
    pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
    GetWindowRect(pHVar3,lpRect);
    iVar13 = FUN_0055aa54(&tStack_20,0);
    if ((iVar13 == *(int *)(*(int *)(param_1 + 0x264) + 0x48)) ||
       (iVar13 = FUN_0055aa68(&tStack_20,0), iVar13 == *(int *)(*(int *)(param_1 + 0x264) + 0x4c)))
    {
      FUN_0053d7b0(param_1,0x85,0,0);
      if (*(int *)(param_1 + 0x280) != 0) {
        cVar1 = *(char *)(*(int *)(param_1 + 0x264) + 0x22b);
        if (cVar1 == '\0') {
          FUN_0054afdc(*(int *)(param_1 + 0x280),
                       CONCAT31((int3)((uint)*(int *)(param_1 + 0x264) >> 8),1),0xff);
        }
        else if (cVar1 == '\x02') {
          iVar13 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
          cVar1 = FUN_00569920(*(undefined4 *)(iVar13 + 0xc4),2);
          if (cVar1 == '\0') {
            FUN_0054afdc(*(undefined4 *)(param_1 + 0x280),1,0xff);
          }
          else {
            FUN_00414340(param_1 + 0x280);
            FUN_00531528(param_1,0);
          }
        }
      }
    }
  }
  FUN_0053b3f8(param_1);
  cVar1 = FUN_0056e41c(*(undefined4 *)(param_1 + 0xc0),0);
  if (cVar1 == '\0') {
    return;
  }
  if (*(int *)(param_1 + 0x240) == 0) {
    FUN_0053b954(param_1);
    return;
  }
  return;
}

