// rea decompile_all
// name: FUN_00519d80
// address: 0x519d80
// body: available
// range: 0x519d80-0x51a3fe inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00519d80(int param_1,ushort param_2,undefined4 param_3)

{
  char cVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  HDC pHVar4;
  int iVar5;
  int iVar6;
  HDC pHVar7;
  uint uVar8;
  HWND pHVar9;
  DWORD DVar10;
  HWND pHVar11;
  uint uFlags;
  int *piVar12;
  HRGN hRgn;
  BOOL bRedraw;
  int iVar13;
  int iVar14;
  int x1;
  int y1;
  DWORD DVar15;
  undefined4 uVar16;
  int local_b4;
  int local_b0;
  int local_a4;
  int local_a0;
  tagRECT local_9c;
  tagRECT local_8c;
  int *local_7c;
  undefined1 local_78 [8];
  int local_70;
  int local_6c;
  uint local_68;
  int local_64;
  ushort local_5e;
  int *local_5c;
  undefined1 local_58;
  undefined1 local_57;
  undefined1 local_56;
  undefined1 local_55;
  int *local_20 [3];
  uint local_14;
  undefined4 local_10;
  
  PTR_LAB_00408cff_1_0077ae5c._0_1_ = 1;
  local_5e = param_2;
  local_10 = param_3;
  if (*(int *)(param_1 + 0xbc) == 0) {
    local_7c = (int *)FUN_00472e74(PTR_PTR_004701fc,1,*(undefined4 *)PTR_DAT_007870d0);
    local_7c[3] = 0x100;
    FUN_00474648(local_7c,0);
    iVar5 = -0x14;
    pHVar11 = (HWND)FUN_00460b1c(local_7c);
    uVar8 = GetWindowLongA(pHVar11,iVar5);
    uVar8 = uVar8 | 0x8000080;
    iVar5 = -0x14;
    pHVar11 = (HWND)FUN_00460b1c(local_7c);
    SetWindowLongA(pHVar11,iVar5,uVar8);
  }
  else {
    local_7c = *(int **)(*(int *)(param_1 + 0xbc) + 0x18);
  }
  FUN_004fb9a0(param_1);
  GetClientRect(*(HWND *)(param_1 + 0x54),&local_9c);
  uVar2 = (**(code **)(**(int **)(*(int *)(param_1 + 0x6c) + 0x4c) + 0x20))();
  uVar3 = (**(code **)(**(int **)(*(int *)(param_1 + 0x6c) + 0x4c) + 0x2c))();
  local_20[0] = (int *)FUN_00515d88(uVar3,uVar2);
  DVar15 = 0xcc0020;
  y1 = 0;
  x1 = 0;
  FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
  pHVar4 = (HDC)FUN_00436ed0();
  iVar5 = (**(code **)(*local_20[0] + 0x20))();
  iVar6 = (**(code **)(*local_20[0] + 0x2c))();
  iVar14 = 0;
  iVar13 = 0;
  FUN_0043b8dc(local_20[0]);
  pHVar7 = (HDC)FUN_00436ed0();
  BitBlt(pHVar7,iVar13,iVar14,iVar6,iVar5,pHVar4,x1,y1,DVar15);
  FUN_0043b8dc(local_20[0]);
  FUN_004369bc();
  FUN_0043b8dc(local_20[0]);
  pHVar4 = (HDC)FUN_00436ed0();
  iVar5 = SaveDC(pHVar4);
  uVar2 = FUN_004fb2f8(param_1);
  uVar3 = FUN_004fb2ac(param_1);
  FUN_00407b80(uVar3,uVar2,&local_a4);
  local_8c.left = local_a4;
  local_8c.top = local_a0;
  FUN_00458aec(pHVar4,local_a4,local_a0);
  iVar6 = FUN_0055aa68(&local_9c,0);
  iVar13 = FUN_0055aa54(&local_9c,0);
  IntersectClipRect(pHVar4,0,0,iVar13,iVar6);
  FUN_004f900c(*(undefined4 *)(param_1 + 0x1b4),*(undefined4 *)(param_1 + 0x54),pHVar4);
  if (*(int *)(param_1 + 0xbc) == 0) {
    uVar16 = 0x1fffffff;
    uVar2 = (**(code **)(*local_20[0] + 0x20))();
    piVar12 = &local_b4;
    uVar3 = (**(code **)(*local_20[0] + 0x2c))();
    FUN_00407b64(0,0,uVar3,piVar12,uVar2);
    FUN_00523bc4(local_20[0],&local_b4,0xff,uVar16);
  }
  else {
    uVar2 = FUN_004fb2f8(param_1);
    uVar3 = FUN_004fb2ac(param_1);
    FUN_00407b80(uVar3,uVar2,&local_a4);
    local_8c.left = local_a4;
    local_8c.top = local_a0;
    local_8c.right = FUN_0055aa54(&local_9c,0);
    local_8c.right = local_8c.right + local_8c.left;
    local_8c.bottom = FUN_0055aa68(&local_9c,0);
    local_8c.bottom = local_8c.bottom + local_8c.top;
    FUN_00523bc4(local_20[0],&local_8c,0xff,0x1fffffff);
  }
  RestoreDC(pHVar4,iVar5);
  if (local_20[0] != (int *)0x0) {
    FUN_0043b8dc(local_20[0]);
    FUN_00436da4();
    local_70 = (**(code **)(*local_20[0] + 0x2c))();
    local_6c = (**(code **)(*local_20[0] + 0x20))();
    local_14 = local_5e / 0xc;
    local_68 = 0x718;
    FUN_00407b80(0,0,local_78);
    if ((int)local_14 < 1) {
      local_56 = (undefined1)local_10;
    }
    else {
      local_56 = 0;
    }
    local_58 = 0;
    local_57 = 0;
    local_55 = 1;
    iVar5 = *(int *)(param_1 + 0xbc);
    if (iVar5 == 0) {
      iVar5 = 0;
      local_b4 = 0;
    }
    else {
      FUN_004fe874(param_1,&local_b4);
      iVar6 = FUN_005308e0(iVar5);
      iVar13 = FUN_004fadf0(param_1,0);
      iVar5 = FUN_00530800(*(undefined4 *)(param_1 + 0x54),*(undefined4 *)(param_1 + 0xbc),0);
      iVar5 = ((local_b0 + iVar6) - iVar13) - iVar5;
      iVar6 = FUN_00530800(*(undefined4 *)(param_1 + 0x54),*(undefined4 *)(param_1 + 0xbc),0);
      iVar13 = FUN_00530900(*(undefined4 *)(param_1 + 0xbc));
      FUN_004fe874(param_1,&local_b4);
      local_b4 = (iVar13 - iVar6) + local_b4;
    }
    GetWindowRect(*(HWND *)(param_1 + 0x54),&local_8c);
    uVar2 = (**(code **)(*local_20[0] + 0x2c))();
    uVar3 = (**(code **)(*local_20[0] + 0x20))();
    (**(code **)(*local_7c + 0x84))
              (local_7c,local_8c.left - local_b4,local_8c.top - iVar5,uVar3,uVar2);
    uVar8 = GetWindowLongA(*(HWND *)(param_1 + 0x54),-0x14);
    if ((uVar8 & 8) == 8) {
      FUN_00474944(local_7c,3);
      pHVar11 = (HWND)0xffffffff;
    }
    else {
      pHVar11 = GetWindow(*(HWND *)(param_1 + 0x54),3);
    }
    pHVar4 = GetDC((HWND)0x0);
    iVar5 = -0x14;
    pHVar9 = (HWND)FUN_00460b1c(local_7c);
    uVar8 = GetWindowLongA(pHVar9,iVar5);
    uVar8 = uVar8 | 0x8080000;
    iVar5 = -0x14;
    pHVar9 = (HWND)FUN_00460b1c(local_7c);
    SetWindowLongA(pHVar9,iVar5,uVar8);
    FUN_0043b8dc(local_20[0]);
    FUN_00436ed0();
    FUN_00460b1c(local_7c);
    (**(code **)PTR_DAT_00786714)();
    iVar5 = 4;
    pHVar9 = (HWND)FUN_00460b1c(local_7c);
    ShowWindow(pHVar9,iVar5);
    uVar8 = local_68 | 8;
    iVar5 = local_7c[0x11];
    iVar6 = local_7c[0x10];
    iVar13 = local_70;
    iVar14 = local_6c;
    pHVar9 = (HWND)FUN_00460b1c(local_7c);
    SetWindowPos(pHVar9,pHVar11,iVar6,iVar5,iVar13,iVar14,uVar8);
    local_5c = (int *)FUN_00515d88(local_70,local_6c);
    uVar2 = (**(code **)(*local_5c + 0x20))();
    piVar12 = &local_b4;
    uVar3 = (**(code **)(*local_5c + 0x2c))();
    FUN_00407b64(0,0,uVar3,piVar12,uVar2);
    piVar12 = &local_b4;
    FUN_0043b8dc(local_5c);
    uVar2 = FUN_00436ed0();
    FUN_00510860(uVar2,piVar12,0);
    iVar5 = 3;
    FUN_0043b8dc(local_5c);
    pHVar7 = (HDC)FUN_00436ed0();
    SetStretchBltMode(pHVar7,iVar5);
    if (0 < (int)local_14) {
      FUN_00519a44();
      local_64 = 0;
      if (-1 < (int)local_14) {
        do {
          DVar15 = GetTickCount();
          FUN_00519b68();
          FUN_0043b8dc(local_5c);
          FUN_00436ed0();
          FUN_00460b1c(local_7c);
          (**(code **)PTR_DAT_00786714)();
          FUN_00519d24();
          local_64 = local_64 + 1;
          if (0 < (int)local_14) {
            do {
              DVar10 = GetTickCount();
            } while (DVar10 < DVar15 + 0xc);
          }
        } while (local_64 <= (int)local_14);
      }
      local_56 = (undefined1)local_10;
    }
    bRedraw = 0;
    hRgn = (HRGN)0x0;
    pHVar11 = (HWND)FUN_00460b1c(local_7c);
    SetWindowRgn(pHVar11,hRgn,bRedraw);
    uFlags = local_68 | 3;
    iVar14 = 0;
    iVar13 = 0;
    iVar6 = 0;
    iVar5 = 0;
    pHVar9 = (HWND)0x0;
    uVar8 = uFlags;
    pHVar11 = (HWND)FUN_00460b1c(local_7c);
    SetWindowPos(pHVar11,pHVar9,iVar5,iVar6,iVar13,iVar14,uVar8);
    FUN_0043b8dc(local_20[0]);
    FUN_00436ed0();
    FUN_00460b1c(local_7c);
    (**(code **)PTR_DAT_00786714)();
    FUN_00414340(&local_5c);
    ReleaseDC((HWND)0x0,pHVar4);
    FUN_004f950c(param_1,0);
    SendMessageA(*(HWND *)(param_1 + 0x54),0xb,1,0);
    PTR_LAB_00408cff_1_0077ae5c._0_1_ = 0;
    if (*(int *)(param_1 + 0xbc) == 0) {
      RedrawWindow(*(HWND *)(param_1 + 0x54),(RECT *)0x0,(HRGN)0x0,0x585);
    }
    else {
      *(undefined1 *)(*(int *)(param_1 + 0xbc) + 0x28) = 1;
      RedrawWindow(*(HWND *)(param_1 + 0x54),(RECT *)0x0,(HRGN)0x0,0x585);
      FUN_004f950c(param_1,0);
      iVar5 = *(int *)(param_1 + 0xbc);
      *(undefined1 *)(iVar5 + 0x28) = 0;
      FUN_0054afdc(iVar5,1,0xff);
    }
    cVar1 = FUN_00530a60();
    if (cVar1 != '\0') {
      Sleep(0x30);
    }
    iVar14 = 0;
    iVar13 = 0;
    iVar6 = 0;
    iVar5 = 0;
    pHVar11 = *(HWND *)(param_1 + 0x54);
    pHVar9 = (HWND)FUN_00460b1c(local_7c);
    SetWindowPos(pHVar9,pHVar11,iVar5,iVar6,iVar13,iVar14,uFlags);
    FUN_00414340(local_20);
    if (*(int *)(param_1 + 0xbc) == 0) {
      FUN_00414340(&local_7c);
    }
  }
  return;
}

