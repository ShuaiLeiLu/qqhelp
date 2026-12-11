// rea decompile_all
// name: FUN_0054afdc
// address: 0x54afdc
// body: available
// range: 0x54afdc-0x54b43a inclusive
// range: 0x54b442-0x54b581 inclusive
// range: 0x54b589-0x54ba4a inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x54b33f (push 0x54b43b followed by fs-segment stack chaining); handler 0x54b43b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x54b486 (push 0x54b582 followed by fs-segment stack chaining); handler 0x54b582 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0054afdc(int param_1,char param_2,char param_3)

{
  char cVar1;
  byte bVar2;
  BOOL BVar3;
  HWND pHVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  HDC pHVar10;
  undefined4 uVar11;
  HRGN pHVar12;
  HWND pHVar13;
  uint uVar14;
  undefined4 *in_FS_OFFSET;
  UINT uFlags;
  HDC pHVar15;
  int *piVar16;
  LONG LVar17;
  undefined4 *puVar18;
  LONG LVar19;
  DWORD DVar20;
  undefined4 uVar21;
  undefined1 local_8c [2];
  undefined1 auStack_8a [10];
  int local_80;
  int local_7c;
  int local_78;
  int local_74;
  int local_70;
  HWND local_6c;
  undefined1 local_68;
  undefined1 local_67;
  char local_66;
  undefined1 local_65;
  HWND local_64;
  byte local_5d;
  undefined1 local_5c [8];
  undefined4 local_54;
  undefined4 local_50;
  HDC local_4c;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_36;
  int local_32;
  char local_2e;
  char local_2d;
  tagRECT local_2c;
  tagRECT local_1c;
  undefined4 local_c;
  int local_8;
  
  local_2e = param_3;
  local_2d = param_2;
  local_8 = param_1;
  local_6c = (HWND)FUN_0054bb18(param_1);
  if (*(char *)(*(int *)PTR_DAT_007870d0 + 0x9c) != '\0') {
    return;
  }
  if (*(char *)(local_8 + 0x28) != '\0') {
    return;
  }
  if (local_6c == (HWND)0x0) {
    return;
  }
  BVar3 = GetWindowRect(local_6c,&local_1c);
  if (BVar3 == 0) {
    return;
  }
  if (*(int *)(*(int *)(local_8 + 0x34) + 0x5c) != 0) {
    return;
  }
  if (*PTR_PTR_007867a0 != '\0') {
    return;
  }
  if (((*(int *)(local_8 + 8) != 0) &&
      (*(int *)(*(int *)(*(int *)(local_8 + 8) + 0x264) + 0x40) != local_1c.left)) &&
     (BVar3 = IsIconic(local_6c), BVar3 == 0)) {
    return;
  }
  if (*(int *)(local_8 + 0x18) == 0) {
    FUN_0054c1e8(local_8);
  }
  if (*(int *)(local_8 + 8) == 0) {
    BVar3 = IsWindowVisible(local_6c);
    if (BVar3 == 0) {
      return;
    }
    *(undefined1 *)(local_8 + 0x28) = 1;
    uVar5 = GetWindowLongA(local_6c,-0x14);
    if ((uVar5 & 8) == 8) {
      pHVar4 = GetActiveWindow();
      if (pHVar4 == local_6c) {
        SetWindowPos(local_6c,(HWND)0xffffffff,0,0,0,0,0x613);
      }
      local_64 = (HWND)0xffffffff;
    }
    else {
      local_64 = (HWND)0x0;
    }
  }
  else {
    if ((*(ushort *)(*(int *)(*(int *)(local_8 + 8) + 0xc0) + 0x56) & 0x800) == 0x800) {
      return;
    }
    cVar1 = FUN_00530ba8(*(undefined4 *)(local_8 + 8));
    if (cVar1 != '\0') {
      return;
    }
    if (*(char *)(*(int *)(local_8 + 0x34) + 0x28) != '\0') {
      return;
    }
    if (*(char *)(*(int *)(local_8 + 8) + 0x68) == '\0') {
      return;
    }
    if (*(short *)(*(int *)PTR_DAT_007876e4 + 0x8c) == 1) {
      return;
    }
    iVar6 = *(int *)(local_8 + 8);
    if (((*(byte *)(iVar6 + 0x1c) & 8) != 0) ||
       ((*(byte *)(*(int *)(iVar6 + 0x264) + 0x1c) & 8) != 0)) {
      FUN_0053cfe4(iVar6,0);
      return;
    }
    pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)(local_8 + 8) + 0x264));
    BVar3 = IsWindowVisible(pHVar4);
    if ((BVar3 == 0) &&
       ((iVar6 = *(int *)(*(int *)(local_8 + 8) + 0x244), iVar6 == 0 || (iVar6 == 0x8000)))) {
      FUN_00414340(local_8 + 0x18);
      *(undefined1 *)(*(int *)(local_8 + 0x34) + 0x80) = 1;
      return;
    }
    *(undefined1 *)(local_8 + 0x28) = 1;
    if (*(char *)(*(int *)(*(int *)(local_8 + 8) + 0x264) + 0x22f) == '\x03') {
      pHVar4 = GetActiveWindow();
      if (pHVar4 == local_6c) {
        SetWindowPos(local_6c,(HWND)0x0,0,0,0,0,0x613);
      }
      local_64 = (HWND)0x0;
    }
    else {
      uVar5 = GetWindowLongA(local_6c,-0x14);
      if ((uVar5 & 8) == 8) {
        SetWindowPos(local_6c,(HWND)0xffffffff,0,0,0,0,0x613);
        local_64 = (HWND)0xffffffff;
      }
      else {
        local_64 = local_6c;
      }
    }
  }
  local_44 = 0;
  uVar5 = FUN_0054c1bc(local_8);
  if (((uVar5 & 0x1180) == 0) && (*PTR_PTR_00787760 == '\0')) {
    if (*(char *)(*(int *)(local_8 + 0x34) + 0x80) != '\0') {
      FUN_0054bc58(local_8);
      local_2d = '\x01';
    }
  }
  else {
    if (*(char *)(*(int *)(local_8 + 0x34) + 0x80) != '\0') {
      FUN_0054bc58(local_8);
    }
    local_2d = '\x01';
    if (*(int *)(local_8 + 8) == 0) {
      local_4c = GetWindowDC(local_6c);
      local_48 = SaveDC(local_4c);
      uVar11 = *in_FS_OFFSET;
      *in_FS_OFFSET = local_8c + -0x18;
      FUN_0051cd08(local_6c,&local_2c);
      DVar20 = 0xcc0020;
      pHVar15 = local_4c;
      LVar17 = local_2c.left;
      LVar19 = local_2c.top;
      iVar6 = FUN_0055aa68(&local_2c,0);
      iVar7 = FUN_0055aa54(&local_2c,0);
      iVar8 = FUN_0054bac4(local_8);
      iVar8 = iVar8 + local_2c.top;
      iVar9 = FUN_0054ba8c(local_8);
      iVar9 = iVar9 + local_2c.left;
      FUN_0043b8dc(*(undefined4 *)(*(int *)(local_8 + 0x34) + 0x4c));
      pHVar10 = (HDC)FUN_00436ed0();
      BitBlt(pHVar10,iVar9,iVar8,iVar7,iVar6,pHVar15,LVar17,LVar19,DVar20);
      uVar21 = 0x1fffffff;
      iVar6 = FUN_0055aa68(&local_2c,0);
      iVar7 = FUN_0054bac4(local_8);
      iVar6 = iVar6 + iVar7 + local_2c.top;
      piVar16 = &local_7c;
      iVar7 = FUN_0055aa54(&local_2c,0);
      iVar8 = FUN_0054ba8c(local_8);
      iVar7 = iVar7 + iVar8 + local_2c.left;
      iVar8 = FUN_0054bac4(local_8);
      iVar8 = iVar8 + local_2c.top;
      iVar9 = FUN_0054ba8c(local_8);
      FUN_00407b64(iVar9 + local_2c.left,iVar8,iVar7,piVar16,iVar6);
      FUN_00523bc4(*(undefined4 *)(*(int *)(local_8 + 0x34) + 0x4c),&local_7c,0xff,uVar21);
      *in_FS_OFFSET = uVar11;
      RestoreDC(local_4c,local_48);
      ReleaseDC(local_6c,local_4c);
      return;
    }
    GetWindowRect(local_6c,&local_2c);
    cVar1 = FUN_00530ba8(*(undefined4 *)(local_8 + 8));
    if ((((cVar1 == '\0') && (*(int *)(*(int *)(*(int *)(local_8 + 8) + 0xc0) + 0x4c) != 0)) &&
        (FUN_0051996c(*(undefined4 *)(*(int *)(local_8 + 8) + 0x264),&local_7c),
        local_2c.right <= local_74)) &&
       (FUN_0051996c(*(undefined4 *)(*(int *)(local_8 + 8) + 0x264),local_8c),
       local_2c.bottom <= local_80)) {
      local_4c = GetWindowDC(local_6c);
      local_48 = SaveDC(local_4c);
      uVar11 = *in_FS_OFFSET;
      *in_FS_OFFSET = local_8c + -0x18;
      FUN_0051cd08(local_6c,&local_2c);
      DVar20 = 0xcc0020;
      pHVar15 = local_4c;
      LVar17 = local_2c.left;
      LVar19 = local_2c.top;
      iVar6 = FUN_0055aa68(&local_2c,0);
      iVar7 = FUN_0055aa54(&local_2c,0);
      iVar8 = FUN_0054bac4(local_8);
      iVar8 = iVar8 + local_2c.top;
      iVar9 = FUN_0054ba8c(local_8);
      iVar9 = iVar9 + local_2c.left;
      FUN_0043b8dc(*(undefined4 *)(*(int *)(local_8 + 0x34) + 0x4c));
      pHVar10 = (HDC)FUN_00436ed0();
      BitBlt(pHVar10,iVar9,iVar8,iVar7,iVar6,pHVar15,LVar17,LVar19,DVar20);
      uVar21 = 0x1fffffff;
      iVar6 = FUN_0055aa68(&local_2c,0);
      iVar7 = FUN_0054bac4(local_8);
      iVar6 = iVar6 + iVar7 + local_2c.top;
      piVar16 = &local_7c;
      iVar7 = FUN_0055aa54(&local_2c,0);
      iVar8 = FUN_0054ba8c(local_8);
      iVar7 = iVar7 + iVar8 + local_2c.left;
      iVar8 = FUN_0054bac4(local_8);
      iVar8 = iVar8 + local_2c.top;
      iVar9 = FUN_0054ba8c(local_8);
      FUN_00407b64(iVar9 + local_2c.left,iVar8,iVar7,piVar16,iVar6);
      FUN_00523bc4(*(undefined4 *)(*(int *)(local_8 + 0x34) + 0x4c),&local_7c,0xff,uVar21);
      *in_FS_OFFSET = uVar11;
      RestoreDC(local_4c,local_48);
      ReleaseDC(local_6c,local_4c);
      return;
    }
    uVar11 = FUN_00530580(*(undefined4 *)(local_8 + 8),1);
    *(undefined4 *)(*(int *)(*(int *)(local_8 + 8) + 0xc0) + 0x4c) = uVar11;
  }
  if (*(int *)(local_8 + 8) == 0) {
    local_3c = FUN_0054bac4(local_8);
  }
  else if (*(char *)(*(int *)(local_8 + 8) + 0x220) == '\0') {
    local_3c = FUN_0054bac4(local_8);
  }
  else {
    FUN_0054bb70(local_8,&local_7c);
    iVar6 = FUN_0053092c(local_8);
    local_3c = local_78 + iVar6 + 4;
  }
  iVar6 = FUN_00530800(local_6c,local_8,0);
  iVar7 = FUN_00530900(local_8);
  FUN_0054bb70(local_8,&local_7c);
  local_40 = (iVar7 - iVar6) + local_7c;
  iVar6 = (**(code **)(**(int **)(*(int *)(local_8 + 0x34) + 0x4c) + 0x2c))();
  iVar7 = (**(code **)(**(int **)(*(int *)(local_8 + 0x34) + 0x4c) + 0x20))();
  if (local_64 == (HWND)0x0) {
    BVar3 = IsIconic(local_6c);
    if ((BVar3 == 0) && (uVar5 = FUN_0054c1bc(local_8), (uVar5 & 1) != 1)) {
      local_64 = local_6c;
    }
    else {
      local_64 = GetWindow(local_6c,3);
    }
  }
  uVar14 = 0x610;
  uVar5 = FUN_0054c1bc(local_8);
  if ((uVar5 & 1) == 1) {
    uVar14 = 0x614;
  }
  if (((local_2d == '\0') && (iVar6 == *(int *)(*(int *)(local_8 + 0x18) + 0x48))) &&
     (iVar7 == *(int *)(*(int *)(local_8 + 0x18) + 0x4c))) {
    uVar14 = uVar14 | 1;
    local_5d = 0;
  }
  else {
    local_5d = 1;
  }
  if (local_2d == '\0') {
    uVar14 = uVar14 | 8;
  }
  FUN_00407b80(local_1c.left - local_40,local_1c.top - local_3c,&local_36);
  bVar2 = FUN_0050c03c();
  if (((bVar2 & local_5d) == 0) || (*(char *)(local_8 + 0x14) != '\0')) {
    uVar14 = uVar14 | 1;
    iVar7 = 0;
    iVar6 = 0;
    pHVar4 = local_64;
    pHVar13 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x18));
    SetWindowPos(pHVar13,pHVar4,local_36,local_32,iVar6,iVar7,uVar14);
  }
  else {
    local_54 = (**(code **)(**(int **)(*(int *)(local_8 + 0x34) + 0x4c) + 0x2c))();
    local_50 = (**(code **)(**(int **)(*(int *)(local_8 + 0x34) + 0x4c) + 0x20))();
    FUN_00407b80(0,0,local_5c);
    cVar1 = FUN_00404544(*(undefined4 *)(local_8 + 4),PTR_PTR_0052e690);
    if ((cVar1 == '\0') || (*(char *)(*(int *)(*(int *)(local_8 + 4) + 0x264) + 0x2e0) == '\0')) {
      local_66 = local_2e;
    }
    else {
      local_66 = *(char *)(*(int *)(*(int *)(local_8 + 4) + 0x264) + 0x2e1);
    }
    local_68 = 0;
    local_67 = 0;
    local_65 = 1;
    piVar16 = *(int **)(local_8 + 0x18);
    if ((iVar6 != piVar16[0x12]) || (iVar7 != piVar16[0x13])) {
      (**(code **)(*piVar16 + 0x84))(piVar16,local_1c.left - local_40,local_1c.top - local_3c);
    }
    iVar6 = *(int *)(local_8 + 4);
    cVar1 = FUN_00404544(iVar6,PTR_PTR_0052e690);
    if ((cVar1 != '\0') && (*(char *)(*(int *)(iVar6 + 0x264) + 0x22b) == '\x02')) {
      if (local_44 != 0) {
        piVar16 = *(int **)(*(int *)(local_8 + 0x34) + 0x4c);
        iVar6 = (**(code **)(*piVar16 + 0x20))();
        FUN_0054bb70(local_8,&local_7c);
        uVar11 = FUN_00460b1c(*(undefined4 *)(*(int *)(local_8 + 4) + 0x264));
        iVar7 = FUN_00530800(uVar11,local_8,1);
        (**(code **)(*piVar16 + 0x34))(piVar16,((iVar6 - local_70) - iVar7) - local_44);
      }
      local_50 = (**(code **)(**(int **)(*(int *)(local_8 + 0x34) + 0x4c) + 0x20))();
      FUN_00459990(*(undefined4 *)(local_8 + 0x18),local_50);
    }
    FUN_00460af8(*(undefined4 *)(local_8 + 0x18));
    cVar1 = FUN_00460e20(*(undefined4 *)(local_8 + 0x18));
    if (cVar1 != '\0') {
      iVar6 = FUN_0056d940(*(undefined4 *)(local_8 + 0x34));
      if ((*(char *)(*(int *)(iVar6 + 0x80) + 5) == '\0') ||
         (iVar6 = FUN_0056d940(*(undefined4 *)(local_8 + 0x34)),
         *(char *)(*(int *)(iVar6 + 0x7888) + 0x8c) == '\0')) {
        uVar11 = FUN_00460b1c(*(undefined4 *)(local_8 + 0x18));
        FUN_0052f994(uVar11,0,0);
      }
      else {
        FUN_0054ae58();
        uVar11 = FUN_00460b1c(*(undefined4 *)(local_8 + 0x18));
        FUN_0052f994(uVar11,1,local_c);
      }
      uVar5 = FUN_0054c1bc(local_8);
      if ((uVar5 & 0x80) == 0x80) {
        BVar3 = 0;
        pHVar12 = (HRGN)FUN_0054c080(local_8,0,0);
        pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x18));
        SetWindowRgn(pHVar4,pHVar12,BVar3);
      }
      local_4c = GetDC((HWND)0x0);
      FUN_0043b8dc(*(undefined4 *)(*(int *)(local_8 + 0x34) + 0x4c));
      uVar11 = FUN_00436ed0();
      puVar18 = &local_54;
      piVar16 = &local_36;
      pHVar15 = local_4c;
      uVar21 = FUN_00460b1c(*(undefined4 *)(local_8 + 0x18));
      (**(code **)PTR_DAT_00786714)();
      ReleaseDC((HWND)0x0,local_4c);
      uVar5 = FUN_0054c1bc(local_8);
      if ((uVar5 & 0x1180) != 0x80) {
        BVar3 = 0;
        pHVar12 = (HRGN)FUN_0054c080(local_8,0,0,0,uVar21,pHVar15,piVar16,puVar18,uVar11);
        pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x18));
        SetWindowRgn(pHVar4,pHVar12,BVar3);
      }
      iVar6 = -0x10;
      pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x18));
      uVar5 = GetWindowLongA(pHVar4,iVar6);
      if ((uVar5 & 0x10000000) == 0x10000000) {
        uVar14 = uVar14 | 3;
        iVar9 = 0;
        iVar8 = 0;
        iVar7 = 0;
        iVar6 = 0;
        pHVar4 = local_64;
        pHVar13 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x18));
        SetWindowPos(pHVar13,pHVar4,iVar6,iVar7,iVar8,iVar9,uVar14);
      }
      else {
        if (local_2e == '\0') {
          uVar5 = GetWindowLongA(local_6c,-0x10);
          SetWindowLongA(local_6c,-0x10,uVar5 & 0xefffffff);
        }
        uFlags = 0x53;
        iVar9 = 0;
        iVar8 = 0;
        iVar7 = 0;
        iVar6 = 0;
        pHVar4 = local_64;
        pHVar13 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x18));
        SetWindowPos(pHVar13,pHVar4,iVar6,iVar7,iVar8,iVar9,uFlags);
        if (local_2e == '\0') {
          uVar5 = GetWindowLongA(local_6c,-0x10);
          SetWindowLongA(local_6c,-0x10,uVar5 | 0x10000000);
        }
      }
    }
  }
  *(undefined1 *)(local_8 + 0x28) = 0;
  return;
}

