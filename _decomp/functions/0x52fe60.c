// rea decompile_all
// name: FUN_0052fe60
// address: 0x52fe60
// body: available
// range: 0x52fe60-0x530182 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0052fe60(int param_1,int param_2,undefined4 param_3)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  HWND pHVar7;
  uint uVar8;
  HWND pHVar9;
  int cx;
  int cy;
  RECT *pRVar10;
  UINT UVar11;
  HRGN pHVar12;
  WPARAM wParam;
  LPARAM lParam;
  int local_24;
  int local_20;
  
  iVar3 = *(int *)(param_1 + 0x280);
  if (iVar3 == 0) {
    iVar3 = *(int *)(param_1 + 0x264);
    if (*(char *)(iVar3 + 0x2e0) == '\0') {
      if (param_2 == 0) {
        FUN_00460b1c(iVar3);
        local_24 = FUN_0052f7e0();
      }
      else {
        local_24 = param_2;
      }
      iVar3 = -0x14;
      pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
      uVar8 = GetWindowLongA(pHVar7,iVar3);
      uVar8 = uVar8 & 0xfff7ffff;
      iVar3 = -0x14;
      pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
      SetWindowLongA(pHVar7,iVar3,uVar8);
      pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
      UpdateWindow(pHVar7);
      if (*(int *)(param_1 + 0x230) != 0) {
        FUN_004b7828(*(int *)(param_1 + 0x230),0);
      }
      UVar11 = 0x585;
      pHVar12 = (HRGN)0x0;
      pRVar10 = (RECT *)0x0;
      pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
      RedrawWindow(pHVar7,pRVar10,pHVar12,UVar11);
      FUN_00414340(&local_24);
    }
    else {
      FUN_00460b1c(iVar3,param_2,param_3,0x1fffffff,
                   CONCAT31((int3)((uint)*(int *)(param_1 + 0x264) >> 8),
                            *(undefined1 *)(*(int *)(param_1 + 0x264) + 0x2e1)),2);
      (**(code **)PTR_DAT_00786dcc)();
    }
    *(uint *)(param_1 + 0x244) = *(uint *)(param_1 + 0x244) & 0xffffff7f;
  }
  else {
    if (*(char *)(*(int *)(param_1 + 0x264) + 0x2e0) == '\0') {
      uVar2 = FUN_00460b1c(*(undefined4 *)(iVar3 + 0x18),param_2,param_3,0);
      FUN_0052f6bc(uVar2,*(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x4c),0xff);
    }
    else {
      uVar2 = FUN_00460b1c(*(undefined4 *)(iVar3 + 0x18),param_2,param_3,0);
      FUN_0052f6bc(uVar2,*(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x4c),
                   *(undefined1 *)(*(int *)(param_1 + 0x264) + 0x2e1));
    }
    if (*(char *)(param_1 + 0x220) == '\0') {
      iVar3 = FUN_0054bac4(*(undefined4 *)(param_1 + 0x280));
    }
    else {
      uVar2 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
      iVar3 = FUN_00530800(uVar2,*(undefined4 *)(param_1 + 0x280),0);
      FUN_0053d1fc(param_1,&local_24);
      iVar4 = FUN_0053092c(*(undefined4 *)(param_1 + 0x280));
      iVar3 = iVar3 + local_20 + iVar4;
    }
    uVar2 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
    iVar5 = FUN_00530800(uVar2,*(undefined4 *)(param_1 + 0x280),0);
    iVar6 = FUN_00530900(*(undefined4 *)(param_1 + 0x280));
    FUN_0053d1fc(param_1,&local_24);
    UVar11 = 0x61d;
    cy = 0;
    cx = 0;
    iVar4 = *(int *)(*(int *)(param_1 + 0x280) + 0x18);
    iVar3 = iVar3 + *(int *)(iVar4 + 0x44);
    iVar4 = (iVar6 - iVar5) + local_24 + *(int *)(iVar4 + 0x40);
    pHVar9 = (HWND)0x0;
    pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
    SetWindowPos(pHVar7,pHVar9,iVar4,iVar3,cx,cy,UVar11);
    *(uint *)(param_1 + 0x244) = *(uint *)(param_1 + 0x244) & 0xffffff7f;
    iVar3 = *(int *)(param_1 + 0x264);
    if (*(char *)(iVar3 + 0x2e0) == '\0') {
      iVar4 = -0x14;
      pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
      uVar8 = GetWindowLongA(pHVar7,iVar4);
      uVar8 = uVar8 & 0xfff7ffff;
      iVar4 = -0x14;
      pHVar7 = (HWND)FUN_00460b1c(iVar3);
      SetWindowLongA(pHVar7,iVar4,uVar8);
    }
    else {
      iVar3 = *(int *)(param_1 + 0x280);
      *(undefined1 *)(iVar3 + 0x28) = 0;
      FUN_0054afdc(iVar3,1,0xff);
      FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
      (**(code **)PTR_DAT_00786dcc)();
    }
    *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x80) = 1;
    UVar11 = 0x585;
    pHVar12 = (HRGN)0x0;
    pRVar10 = (RECT *)0x0;
    pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
    RedrawWindow(pHVar7,pRVar10,pHVar12,UVar11);
    UVar11 = 0x60f;
    iVar6 = 0;
    iVar5 = 0;
    iVar4 = 0;
    iVar3 = 0;
    pHVar9 = (HWND)0x0;
    pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
    SetWindowPos(pHVar7,pHVar9,iVar3,iVar4,iVar5,iVar6,UVar11);
    cVar1 = FUN_00530a60();
    if ((cVar1 != '\0') && (*(int *)(*(int *)(param_1 + 0x264) + 0x248) != 0)) {
      lParam = 0;
      wParam = 0;
      UVar11 = 0x85;
      pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
      SendMessageA(pHVar7,UVar11,wParam,lParam);
    }
    iVar3 = *(int *)(param_1 + 0x280);
    *(undefined1 *)(iVar3 + 0x28) = 0;
    FUN_0054afdc(iVar3,1,0xff);
  }
  iVar3 = *(int *)(param_1 + 0x230);
  if (iVar3 != 0) {
    *(undefined4 *)(iVar3 + 0x58) = 0;
    *(undefined4 *)(iVar3 + 0x5c) = 0x406fe000;
    FUN_00414340(param_1 + 0x230);
  }
  return;
}

