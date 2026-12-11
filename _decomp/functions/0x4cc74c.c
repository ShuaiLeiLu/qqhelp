// rea decompile_all
// name: FUN_004cc74c
// address: 0x4cc74c
// body: available
// range: 0x4cc74c-0x4cce06 inclusive
// range: 0x4cce0e-0x4cce51 inclusive
// range: 0x4cce59-0x4cce5f inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4cc7cd (push 0x4cce52 followed by fs-segment stack chaining); handler 0x4cce52 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4ccdae (push 0x4cce07 followed by fs-segment stack chaining); handler 0x4cce07 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004cc74c(int param_1,HDC param_2)

{
  char cVar1;
  undefined1 uVar2;
  byte bVar3;
  HWND pHVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  HDC pHVar9;
  undefined4 *puVar10;
  undefined4 *puVar11;
  undefined4 *in_FS_OFFSET;
  byte bVar12;
  undefined4 auStackY_1858 [1496];
  int iVar13;
  int iVar14;
  HRGN hRgn;
  RECT *pRVar15;
  DWORD DVar16;
  BOOL BVar17;
  tagPAINTSTRUCT *ptVar18;
  BOOL *pBVar19;
  undefined1 local_b0 [2];
  undefined1 auStack_ae [30];
  char local_90;
  undefined1 local_8c [16];
  undefined4 local_7c;
  undefined4 auStack_78 [3];
  RECT local_6c;
  tagPAINTSTRUCT local_5c;
  int local_1c;
  char local_15;
  int local_14;
  HDC local_10;
  HDC local_c;
  BOOL local_8;
  
  bVar12 = 0;
  pBVar19 = &(&local_5c)[1].fRestore;
  if (*PTR_PTR_007867a0 != '\0') {
    if (*(HDC *)(*(int *)(param_1 + 0x218) + 0x5c) != param_2) {
      return;
    }
    if (param_2 == (HDC)0x0) {
      return;
    }
  }
  local_c = param_2;
  local_8 = param_1;
  if (param_2 == (HDC)0x0) {
    pHVar4 = (HWND)FUN_00460b1c(param_1);
    local_10 = GetDC(pHVar4);
  }
  else {
    local_10 = param_2;
  }
  if (*PTR_PTR_007867a0 == '\0') {
    ptVar18 = &local_5c;
    pHVar4 = (HWND)FUN_00460b1c(local_8);
    BeginPaint(pHVar4,ptVar18);
  }
  uVar5 = *in_FS_OFFSET;
  *in_FS_OFFSET = local_b0 + -0x18;
  cVar1 = FUN_0056b834(*(undefined4 *)(local_8 + 0x218),0);
  if ((cVar1 != '\0') ||
     ((*(int *)(local_8 + 0x238) != 0 && (*(char *)(*(int *)(local_8 + 0x238) + 0x40) != '\0')))) {
    *in_FS_OFFSET = uVar5;
    if (local_c != local_10) {
      pHVar9 = local_10;
      pHVar4 = (HWND)FUN_00460b1c(local_8,uVar5,pBVar19);
      ReleaseDC(pHVar4,pHVar9);
    }
    if (*PTR_PTR_007867a0 == '\0') {
      ptVar18 = &local_5c;
      pHVar4 = (HWND)FUN_00460b1c(local_8);
      EndPaint(pHVar4,ptVar18);
    }
    return;
  }
  if (((*(char *)(*(int *)(local_8 + 0x218) + 0x80) == '\0') &&
      (*(char *)(*(int *)(local_8 + 0x218) + 0x40) == '\0')) &&
     (cVar1 = FUN_0051ca70(*(undefined4 *)(local_8 + 0x30),0xb), cVar1 == '\0')) {
    uVar2 = 0;
  }
  else {
    uVar2 = 1;
  }
  *(undefined1 *)(*(int *)(local_8 + 0x218) + 0x80) = uVar2;
  (**(code **)(**(int **)(local_8 + 0x30) + 0x44))(*(int **)(local_8 + 0x30),&local_7c);
  puVar10 = &local_7c;
  FUN_00459b50(local_8,local_8c);
  bVar3 = FUN_0055a9fc(puVar10,local_8c);
  *(byte *)(*(int *)(local_8 + 0x218) + 0x40) = bVar3 ^ 1;
  if ((*(int *)(local_8 + 0x284) == 1) || (*PTR_PTR_00787760 != '\0')) {
    local_15 = '\x01';
  }
  else {
    local_15 = '\0';
  }
  *(undefined4 *)(local_8 + 0x284) = 0;
  if (*(char *)(local_8 + 0x21e) != '\0') {
    uVar5 = FUN_0056d940(*(undefined4 *)(local_8 + 0x218));
    cVar1 = FUN_005606c0(uVar5,*(undefined4 *)(*(int *)(local_8 + 0x218) + 0x30));
    if (((cVar1 != '\0') &&
        (iVar6 = FUN_0056d940(*(undefined4 *)(local_8 + 0x218)),
        *(int *)(*(int *)(iVar6 + 0x788c) + 0x34 + *(int *)(*(int *)(local_8 + 0x218) + 0x30) * 0x38
                ) == 2)) && ((*(byte *)(local_8 + 0x1c) & 0x10) == 0)) {
      cVar1 = FUN_004cce64(local_8);
      if (cVar1 == '\0') {
        FUN_00404cfc();
        return;
      }
      uVar5 = FUN_004cbb90(local_8);
      FUN_00527f4c(*(undefined4 *)(local_8 + 0x218),uVar5,DAT_004cce60);
      uVar5 = FUN_0056d940(*(undefined4 *)(local_8 + 0x218));
      local_1c = FUN_005680d4(uVar5,*(undefined4 *)(*(int *)(local_8 + 0x218) + 0x30));
      uVar5 = FUN_0056d940(*(undefined4 *)(local_8 + 0x218));
      iVar6 = FUN_00568190(uVar5,*(undefined4 *)(*(int *)(local_8 + 0x218) + 0x30));
      uVar5 = FUN_0056d940(*(undefined4 *)(local_8 + 0x218));
      iVar7 = FUN_00568140(uVar5,*(undefined4 *)(*(int *)(local_8 + 0x218) + 0x30));
      uVar5 = FUN_0056d940(*(undefined4 *)(local_8 + 0x218));
      iVar8 = FUN_00568084(uVar5,*(undefined4 *)(*(int *)(local_8 + 0x218) + 0x30));
      DVar16 = 0xcc0020;
      iVar14 = 0;
      iVar13 = 0;
      FUN_0043b8dc(*(undefined4 *)(*(int *)(local_8 + 0x218) + 0x4c));
      pHVar9 = (HDC)FUN_00436ed0();
      BitBlt(local_10,0,0,local_1c,iVar6,pHVar9,iVar13,iVar14,DVar16);
      DVar16 = 0xcc0020;
      iVar13 = *(int *)(local_8 + 0x4c) - iVar8;
      iVar14 = 0;
      FUN_0043b8dc(*(undefined4 *)(*(int *)(local_8 + 0x218) + 0x4c));
      pHVar9 = (HDC)FUN_00436ed0();
      BitBlt(local_10,0,*(int *)(local_8 + 0x4c) - iVar8,*(int *)(local_8 + 0x48),iVar8,pHVar9,
             iVar14,iVar13,DVar16);
      DVar16 = 0xcc0020;
      iVar13 = *(int *)(local_8 + 0x4c) - iVar8;
      iVar14 = *(int *)(local_8 + 0x48) - iVar7;
      FUN_0043b8dc(*(undefined4 *)(*(int *)(local_8 + 0x218) + 0x4c));
      pHVar9 = (HDC)FUN_00436ed0();
      BitBlt(local_10,*(int *)(local_8 + 0x48) - iVar7,*(int *)(local_8 + 0x4c) - iVar8,iVar7,iVar8,
             pHVar9,iVar14,iVar13,DVar16);
      DVar16 = 0xcc0020;
      iVar13 = 0;
      iVar8 = *(int *)(local_8 + 0x48) - iVar7;
      FUN_0043b8dc(*(undefined4 *)(*(int *)(local_8 + 0x218) + 0x4c));
      pHVar9 = (HDC)FUN_00436ed0();
      BitBlt(local_10,*(int *)(local_8 + 0x48) - iVar7,0,iVar7,iVar6,pHVar9,iVar8,iVar13,DVar16);
      if (((*(HDC *)(*(int *)(local_8 + 0x218) + 0x5c) != local_10) &&
          ((*(byte *)(local_8 + 0x54) & 0x10) == 0)) && (*(int *)(local_8 + 0x284) != 0)) {
        iVar6 = -(uint)(local_15 != '\0');
        hRgn = *(HRGN *)(local_8 + 0x284);
        pHVar4 = (HWND)FUN_00460b1c(local_8);
        SetWindowRgn(pHVar4,hRgn,iVar6);
        iVar6 = FUN_0055aa54(local_8 + 0x23d,0);
        if (((*(int *)(local_8 + 0x48) < iVar6) ||
            (iVar6 = FUN_0055aa68(local_8 + 0x23d,0), *(int *)(local_8 + 0x4c) < iVar6)) &&
           (FUN_0056cd04(*(undefined4 *)(local_8 + 0x218),local_b0), local_90 == '\0')) {
          iVar6 = *(int *)(local_8 + 0x218);
          FUN_0056d940(iVar6);
          iVar7 = FUN_0056d940(*(undefined4 *)(local_8 + 0x218));
          FUN_00407b64(*(int *)(local_8 + 0x245) -
                       (int)*(short *)(*(int *)(iVar7 + 0x788c) + 0x30 +
                                      *(int *)(iVar6 + 0x30) * 0x38),
                       *(undefined4 *)(local_8 + 0x241),*(undefined4 *)(local_8 + 0x245));
          BVar17 = -1;
          pRVar15 = &local_6c;
          pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x30));
          InvalidateRect(pHVar4,pRVar15,BVar17);
          iVar6 = *(int *)(local_8 + 0x218);
          iVar7 = FUN_0056d940(iVar6);
          iVar8 = *(int *)(local_8 + 0x249) -
                  (int)*(short *)(*(int *)(iVar7 + 0x788c) + 0x32 +
                                 *(int *)(*(int *)(local_8 + 0x218) + 0x30) * 0x38);
          iVar7 = FUN_0056d940(*(undefined4 *)(local_8 + 0x218));
          FUN_00407b64(*(int *)(local_8 + 0x245) -
                       (int)*(short *)(*(int *)(iVar7 + 0x788c) + 0x30 +
                                      *(int *)(iVar6 + 0x30) * 0x38),iVar8,
                       *(undefined4 *)(local_8 + 0x245));
          BVar17 = -1;
          pRVar15 = &local_6c;
          pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x30));
          InvalidateRect(pHVar4,pRVar15,BVar17);
          iVar6 = *(int *)(local_8 + 0x218);
          iVar7 = FUN_0056d940(iVar6);
          iVar7 = (int)*(short *)(*(int *)(iVar7 + 0x788c) + 0x2c +
                                 *(int *)(*(int *)(local_8 + 0x218) + 0x30) * 0x38) +
                  *(int *)(local_8 + 0x23d);
          iVar8 = FUN_0056d940(*(undefined4 *)(local_8 + 0x218));
          FUN_00407b64(*(undefined4 *)(local_8 + 0x23d),
                       *(int *)(local_8 + 0x249) -
                       (int)*(short *)(*(int *)(iVar8 + 0x788c) + 0x32 +
                                      *(int *)(iVar6 + 0x30) * 0x38),iVar7);
          BVar17 = -1;
          pRVar15 = &local_6c;
          pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x30));
          InvalidateRect(pHVar4,pRVar15,BVar17);
        }
        FUN_00459b50(local_8,&local_7c);
        puVar10 = (undefined4 *)(local_8 + 0x241 + (uint)bVar12 * -8);
        *(undefined4 *)(local_8 + 0x23d) = local_7c;
        puVar11 = puVar10 + (uint)bVar12 * -2 + 1;
        *puVar10 = auStack_78[(uint)bVar12 * -2];
        *puVar11 = auStack_78[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1];
        puVar11[(uint)bVar12 * -2 + 1] =
             (auStack_78 + (uint)bVar12 * -2 + (uint)bVar12 * -2 + 1)[(uint)bVar12 * -2 + 1];
        *(undefined4 *)(local_8 + 0x284) = 0;
      }
      goto LAB_004ccd97;
    }
  }
  if ((*(char *)(*(int *)(local_8 + 0x218) + 0x80) != '\0') &&
     (cVar1 = FUN_004cce64(local_8), cVar1 == '\0')) {
    FUN_00404cfc();
    return;
  }
LAB_004ccd97:
  local_14 = SaveDC(local_10);
  uVar5 = *in_FS_OFFSET;
  *in_FS_OFFSET = local_b0 + -0x24;
  DVar16 = 0xcc0020;
  iVar7 = 0;
  iVar6 = 0;
  FUN_0043b8dc(*(undefined4 *)(*(int *)(local_8 + 0x218) + 0x4c));
  pHVar9 = (HDC)FUN_00436ed0();
  BitBlt(local_10,0,0,*(int *)(local_8 + 0x48),*(int *)(local_8 + 0x4c),pHVar9,iVar6,iVar7,DVar16);
  *in_FS_OFFSET = uVar5;
  RestoreDC(local_10,local_14);
  return;
}

