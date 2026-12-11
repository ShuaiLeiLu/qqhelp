// rea decompile_all
// name: FUN_005185d8
// address: 0x5185d8
// body: available
// range: 0x5185d8-0x518d44 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005185d8(int param_1,uint param_2,uint param_3)

{
  undefined1 uVar1;
  char cVar2;
  HWND pHVar3;
  BOOL BVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  HWND pHVar10;
  undefined4 uVar11;
  HDC pHVar12;
  DWORD DVar13;
  DWORD DVar14;
  int iVar15;
  int iVar16;
  RECT *lprcUpdate;
  WPARAM wParam;
  UINT UVar17;
  LPARAM lParam;
  int *piVar18;
  undefined4 uVar19;
  HRGN pHVar20;
  undefined4 uVar21;
  tagRECT *lpRect;
  int local_a0;
  int local_9c;
  tagRECT local_90;
  int *local_80;
  undefined1 local_7c [8];
  int local_74;
  int local_70;
  uint local_6c;
  int local_68;
  int local_64;
  HDC local_60;
  int *local_5c;
  undefined1 local_58;
  undefined1 local_57;
  undefined1 local_56;
  undefined1 local_55;
  int *local_20 [3];
  uint local_14;
  uint local_10;
  
  if (*(int *)(param_1 + 0xc0) == 0) {
    return;
  }
  local_10 = param_3;
  pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
  BVar4 = IsIconic(pHVar3);
  if (BVar4 != 0) {
    return;
  }
  PTR_LAB_00408cff_1_0077ae5c._0_1_ = 1;
  if (*(int *)(param_1 + 0x280) == 0) {
    FUN_00537b50(param_1);
    local_80 = (int *)FUN_00472e74(PTR_PTR_004701fc,1,*(undefined4 *)PTR_DAT_007870d0);
    local_80[3] = 0x100;
    FUN_00474648(local_80,0);
    iVar7 = -0x14;
    pHVar3 = (HWND)FUN_00460b1c(local_80);
    uVar9 = GetWindowLongA(pHVar3,iVar7);
    uVar9 = uVar9 | 0x8000080;
    iVar7 = -0x14;
    pHVar3 = (HWND)FUN_00460b1c(local_80);
    SetWindowLongA(pHVar3,iVar7,uVar9);
  }
  else {
    if (*(int *)(*(int *)(param_1 + 0x280) + 0x18) == 0) {
      FUN_0054c1e8();
    }
    local_80 = *(int **)(*(int *)(param_1 + 0x280) + 0x18);
    BVar4 = 0;
    pHVar20 = (HRGN)0x0;
    pHVar3 = (HWND)FUN_00460b1c(local_80);
    SetWindowRgn(pHVar3,pHVar20,BVar4);
    FUN_0054bc58(*(undefined4 *)(param_1 + 0x280));
  }
  piVar18 = *(int **)(*(int *)(param_1 + 0xc0) + 0x4c);
  if (piVar18 == (int *)0x0) {
    return;
  }
  uVar5 = (**(code **)(**(int **)(*(int *)(param_1 + 0xc0) + 0x4c) + 0x20))();
  uVar6 = (**(code **)(*piVar18 + 0x2c))();
  local_20[0] = (int *)FUN_00515d88(uVar6,uVar5);
  FUN_0043b8dc(local_20[0]);
  FUN_004369bc();
  FUN_00517f10(local_20[0],*(undefined4 *)(param_1 + 0x264),0,param_1,0);
  if (*(int *)(param_1 + 0x280) == 0) {
    uVar21 = 0x1fffffff;
    uVar5 = (**(code **)(*local_20[0] + 0x20))();
    piVar18 = &local_a0;
    uVar6 = (**(code **)(*local_20[0] + 0x2c))();
    FUN_00407b64(0,0,uVar6,piVar18,uVar5);
    FUN_00523bc4(local_20[0],&local_a0,0xff,uVar21);
  }
  if (local_20[0] == (int *)0x0) {
    return;
  }
  FUN_0043b8dc(local_20[0]);
  FUN_00436da4();
  local_74 = (**(code **)(*local_20[0] + 0x2c))();
  local_70 = (**(code **)(*local_20[0] + 0x20))();
  local_14 = (param_2 & 0xffff) / 0xc;
  local_6c = 0x718;
  FUN_00407b80(0,0,local_7c);
  if ((int)local_14 < 1) {
    local_56 = (undefined1)local_10;
  }
  else {
    local_56 = 0;
  }
  local_58 = 0;
  local_57 = 0;
  local_55 = 1;
  local_64 = 0;
  local_68 = 0;
  if (*(int *)(param_1 + 0x280) == 0) {
    lpRect = &local_90;
    pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
    GetWindowRect(pHVar3,lpRect);
    FUN_00531314(param_1);
    FUN_00518270(*(undefined4 *)(param_1 + 0xbc),local_20[0]);
    goto LAB_00518900;
  }
  iVar7 = *(int *)(param_1 + 0x264);
  iVar8 = *(int *)(*(int *)(param_1 + 0x264) + 0x40);
  FUN_00407b64(iVar8,*(undefined4 *)(iVar7 + 0x44),iVar8 + *(int *)(iVar7 + 0x48),&local_90,
               *(int *)(*(int *)(param_1 + 0x264) + 0x44) + *(int *)(iVar7 + 0x4c));
  pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
  BVar4 = IsZoomed(pHVar3);
  if (BVar4 == 0) {
LAB_0051882e:
    uVar1 = 0;
  }
  else {
    iVar7 = FUN_00532494(param_1,1);
    iVar8 = FUN_00530868(*(undefined4 *)(param_1 + 0x264));
    if (iVar8 + 4 <= iVar7) goto LAB_0051882e;
    uVar1 = 1;
  }
  *(undefined1 *)(param_1 + 0x220) = uVar1;
  if (*(char *)(param_1 + 0x220) == '\0') {
    local_64 = FUN_0054bac4(*(undefined4 *)(param_1 + 0x280));
  }
  else {
    uVar5 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
    iVar7 = FUN_00530800(uVar5,*(undefined4 *)(param_1 + 0x280),0);
    FUN_0053d1fc(param_1,&local_a0);
    iVar8 = FUN_0053092c(*(undefined4 *)(param_1 + 0x280));
    local_64 = iVar7 + local_9c + iVar8;
  }
  uVar5 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
  iVar7 = FUN_00530800(uVar5,*(undefined4 *)(param_1 + 0x280),0);
  iVar8 = FUN_00530900(*(undefined4 *)(param_1 + 0x280));
  FUN_0053d1fc(param_1,&local_a0);
  local_68 = (iVar8 - iVar7) + local_a0;
LAB_00518900:
  iVar7 = -0x14;
  pHVar3 = (HWND)FUN_00460b1c(local_80);
  uVar9 = GetWindowLongA(pHVar3,iVar7);
  uVar9 = uVar9 | 0x8000000;
  iVar7 = -0x14;
  pHVar3 = (HWND)FUN_00460b1c(local_80);
  SetWindowLongA(pHVar3,iVar7,uVar9);
  iVar7 = -0x14;
  pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
  uVar9 = GetWindowLongA(pHVar3,iVar7);
  if ((uVar9 & 8) == 8) {
    FUN_00474944(local_80,3);
    FUN_0045996c(local_80,0);
    FUN_00459990(local_80,0);
    iVar7 = -0x14;
    pHVar3 = (HWND)FUN_00460b1c(local_80);
    uVar9 = GetWindowLongA(pHVar3,iVar7);
    uVar9 = uVar9 | 0x80000;
    iVar7 = -0x14;
    pHVar3 = (HWND)FUN_00460b1c(local_80);
    SetWindowLongA(pHVar3,iVar7,uVar9);
    pHVar3 = (HWND)0xffffffff;
  }
  else {
    UVar17 = 3;
    pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
    pHVar3 = GetWindow(pHVar3,UVar17);
  }
  local_60 = GetDC((HWND)0x0);
  iVar7 = -0x14;
  pHVar10 = (HWND)FUN_00460b1c(local_80);
  uVar9 = GetWindowLongA(pHVar10,iVar7);
  if ((uVar9 & 0x80000) != 0x80000) {
    iVar7 = -0x14;
    pHVar10 = (HWND)FUN_00460b1c(local_80);
    uVar9 = GetWindowLongA(pHVar10,iVar7);
    uVar9 = uVar9 | 0x80000;
    iVar7 = -0x14;
    pHVar10 = (HWND)FUN_00460b1c(local_80);
    SetWindowLongA(pHVar10,iVar7,uVar9);
  }
  FUN_0043b8dc(local_20[0]);
  uVar5 = FUN_00436ed0();
  piVar18 = &local_74;
  uVar19 = 0;
  pHVar12 = local_60;
  uVar6 = FUN_00460b1c(local_80);
  (**(code **)PTR_DAT_00786714)();
  uVar21 = (**(code **)(*local_20[0] + 0x2c))();
  uVar11 = (**(code **)(*local_20[0] + 0x20))();
  (**(code **)(*local_80 + 0x84))
            (local_80,local_90.left - local_68,local_90.top - local_64,uVar11,uVar21,uVar6,pHVar12,
             uVar19,piVar18,uVar5);
  iVar7 = 4;
  pHVar10 = (HWND)FUN_00460b1c(local_80);
  ShowWindow(pHVar10,iVar7);
  uVar9 = local_6c | 8;
  iVar7 = local_80[0x11];
  iVar8 = local_80[0x10];
  iVar15 = local_74;
  iVar16 = local_70;
  pHVar10 = (HWND)FUN_00460b1c(local_80);
  SetWindowPos(pHVar10,pHVar3,iVar8,iVar7,iVar15,iVar16,uVar9);
  local_5c = (int *)FUN_00515d88(local_74,local_70);
  uVar5 = (**(code **)(*local_5c + 0x20))();
  piVar18 = &local_a0;
  uVar6 = (**(code **)(*local_5c + 0x2c))();
  FUN_00407b64(0,0,uVar6,piVar18,uVar5);
  piVar18 = &local_a0;
  FUN_0043b8dc(local_5c);
  uVar5 = FUN_00436ed0();
  FUN_00510860(uVar5,piVar18,0);
  iVar7 = 3;
  FUN_0043b8dc(local_5c);
  pHVar12 = (HDC)FUN_00436ed0();
  SetStretchBltMode(pHVar12,iVar7);
  if (0 < (int)local_14) {
    FUN_005182a4();
    iVar7 = 0;
    if (local_14 < 0x80000000) {
      do {
        FUN_005183c0();
        DVar13 = GetTickCount();
        FUN_0043b8dc(local_5c);
        FUN_00436ed0();
        FUN_00460b1c(local_80);
        (**(code **)PTR_DAT_00786714)();
        FUN_0051857c();
        iVar7 = iVar7 + 1;
        if (0 < (int)local_14) {
          do {
            DVar14 = GetTickCount();
          } while (DVar14 < DVar13 + 0xc);
        }
      } while (iVar7 <= (int)local_14);
    }
    local_56 = (undefined1)local_10;
  }
  uVar9 = local_6c | 4;
  iVar15 = local_90.top - local_64;
  iVar16 = local_90.left - local_68;
  pHVar10 = (HWND)0x0;
  iVar7 = local_74;
  iVar8 = local_70;
  pHVar3 = (HWND)FUN_00460b1c(local_80);
  SetWindowPos(pHVar3,pHVar10,iVar16,iVar15,iVar7,iVar8,uVar9);
  FUN_0043b8dc(local_20[0]);
  FUN_00436ed0();
  FUN_00460b1c(local_80);
  (**(code **)PTR_DAT_00786714)();
  FUN_00414340(&local_5c);
  ReleaseDC((HWND)0x0,local_60);
  if (param_1 != 0) {
    *(undefined1 *)(param_1 + 0x238) = 0;
    if (*(char *)(*(int *)(param_1 + 0x264) + 0x2e0) != '\0') {
      FUN_00477b18(*(int *)(param_1 + 0x264),local_10 & 0xff);
    }
  }
  UVar17 = 0x61b;
  iVar16 = 0;
  iVar15 = 0;
  iVar8 = 0;
  iVar7 = 0;
  pHVar3 = (HWND)FUN_00460b1c(local_80);
  pHVar10 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
  SetWindowPos(pHVar10,pHVar3,iVar7,iVar8,iVar15,iVar16,UVar17);
  lParam = 0;
  wParam = 1;
  UVar17 = 0xb;
  pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
  SendMessageA(pHVar3,UVar17,wParam,lParam);
  PTR_LAB_00408cff_1_0077ae5c._0_1_ = 0;
  if (*(int *)(param_1 + 0x280) != 0) {
    *(undefined1 *)(*(int *)(param_1 + 0x280) + 0x28) = 1;
  }
  UVar17 = 0x785;
  pHVar20 = (HRGN)0x0;
  lprcUpdate = (RECT *)0x0;
  pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
  RedrawWindow(pHVar3,lprcUpdate,pHVar20,UVar17);
  if (*(int *)(param_1 + 0x280) != 0) {
    *(undefined1 *)(*(int *)(param_1 + 0x280) + 0x28) = 0;
  }
  FUN_00414340(local_20);
  cVar2 = FUN_00530a60();
  if (cVar2 != '\0') {
    Sleep(0x30);
  }
  uVar9 = local_6c | 3;
  iVar16 = 0;
  iVar15 = 0;
  iVar8 = 0;
  iVar7 = 0;
  pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
  pHVar10 = (HWND)FUN_00460b1c(local_80);
  SetWindowPos(pHVar10,pHVar3,iVar7,iVar8,iVar15,iVar16,uVar9);
  if (*(int *)(param_1 + 0x280) == 0) {
    FUN_00414340(&local_80);
  }
  else {
    BVar4 = 0;
    pHVar20 = (HRGN)FUN_0054c080(*(undefined4 *)(param_1 + 0x280),0,0);
    pHVar3 = (HWND)FUN_00460b1c(local_80);
    SetWindowRgn(pHVar3,pHVar20,BVar4);
    iVar7 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
    if (*(char *)(*(int *)(iVar7 + 0x7888) + 0x8c) != '\0') {
      FUN_0054afdc(*(undefined4 *)(param_1 + 0x280),1,0xff);
    }
  }
  if (*(short *)(param_1 + 0x7a) != 0) {
    (**(code **)(param_1 + 0x78))(*(undefined4 *)(param_1 + 0x7c),0);
  }
  return;
}

