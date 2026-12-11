// rea decompile_all
// name: FUN_0053c02c
// address: 0x53c02c
// body: available
// range: 0x53c02c-0x53c71c inclusive
// range: 0x53c72e-0x53c734 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x53c245 (push 0x53c71d followed by fs-segment stack chaining); handler 0x53c71d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0053c02c(int param_1)

{
  char cVar1;
  int iVar2;
  HWND pHVar3;
  BOOL BVar4;
  uint uVar5;
  int iVar6;
  undefined4 uVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  HDC pHVar11;
  int iVar12;
  int iVar13;
  undefined4 *in_FS_OFFSET;
  DWORD DVar14;
  undefined4 uVar15;
  HRGN hRgn;
  undefined1 local_48 [2];
  undefined1 auStack_46 [6];
  int local_40;
  int local_38 [4];
  int local_28 [2];
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  HDC local_c;
  int local_8;
  
  if ((char)PTR_LAB_00408cff_1_0077aed4 != '\0') {
    return;
  }
  if (*(char *)(param_1 + 0x68) == '\0') {
    return;
  }
  local_8 = param_1;
  if ((*(char *)(param_1 + 0x49) == '\x01') && (cVar1 = FUN_00530a60(), cVar1 != '\0')) {
    *(undefined1 *)(local_8 + 0x49) = 0;
  }
  if ((((*(char *)(*(int *)(local_8 + 0x264) + 0x22f) == '\x01') && (*(int *)PTR_DAT_007872e8 != 0))
      && (iVar2 = FUN_00474718(*(undefined4 *)(*(int *)PTR_DAT_007872e8 + 0x264)), iVar2 != 0)) &&
     ((iVar2 = FUN_00474718(*(undefined4 *)(*(int *)PTR_DAT_007872e8 + 0x264)),
      *(char *)(iVar2 + 0x22b) == '\x02' &&
      (iVar2 = FUN_00474718(*(undefined4 *)(*(int *)PTR_DAT_007872e8 + 0x264)),
      iVar2 != *(int *)(local_8 + 0x264))))) {
    return;
  }
  FUN_0053b3f8(local_8);
  cVar1 = FUN_0053bfc4();
  if (cVar1 == '\0') {
    return;
  }
  if ((*(char *)(local_8 + 0x248) == '\0') && (*(char *)(local_8 + 0x30) != '\0')) {
    pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x264));
    BVar4 = IsIconic(pHVar3);
    cVar1 = FUN_005314f0(local_8);
    if (cVar1 == '\0') {
      FUN_00460b1c(*(undefined4 *)(local_8 + 0x264));
      cVar1 = FUN_005314d8();
      if ((cVar1 == '\0') && (BVar4 == 0)) {
        BVar4 = 0;
        hRgn = (HRGN)0x0;
        pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x264));
        SetWindowRgn(pHVar3,hRgn,BVar4);
        goto LAB_0053c20a;
      }
    }
    if (BVar4 != 0) {
      iVar2 = -0x14;
      pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x264));
      uVar5 = GetWindowLongA(pHVar3,iVar2);
      if ((uVar5 & 0x40000) == 0x40000) {
        return;
      }
    }
    if (*(int *)(local_8 + 0x280) == 0) {
      FUN_00531314(local_8);
    }
    *(undefined1 *)(local_8 + 0x30) = 0;
    iVar2 = *(int *)(local_8 + 0x264);
    if ((((*(byte *)(iVar2 + 0x2f4) & 4) == 0) || (*(char *)(iVar2 + 0x230) == '\x01')) ||
       (*(char *)(iVar2 + 0x22b) == '\x02')) {
      FUN_00531528(local_8,CONCAT31((int3)((uint)PTR_PTR_007867a0 >> 8),*PTR_PTR_007867a0) ^ 1);
      if (*(char *)(*(int *)(local_8 + 0xc0) + 0x80) == '\0') {
        return;
      }
    }
    else {
      FUN_00531528(local_8,0);
    }
  }
LAB_0053c20a:
  *(undefined1 *)(*(int *)(local_8 + 0xc0) + 0x28) = 0;
  pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x264));
  local_c = GetWindowDC(pHVar3);
  local_10 = SaveDC(local_c);
  uVar15 = *in_FS_OFFSET;
  *in_FS_OFFSET = local_48 + -0x18;
  if (*(int *)(local_8 + 0x280) == 0) {
    cVar1 = FUN_005314f0(local_8);
    if (cVar1 == '\0') {
      FUN_00460b1c(*(undefined4 *)(local_8 + 0x264));
      cVar1 = FUN_005314d8();
      if (cVar1 != '\0') {
        pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x264));
        BVar4 = IsIconic(pHVar3);
        if (BVar4 == 0) {
          iVar9 = FUN_00532308(local_8,1);
          iVar9 = iVar9 + 3;
          DVar14 = 0xcc0020;
          iVar6 = 0;
          iVar2 = 0;
          FUN_0043b8dc(*(undefined4 *)(*(int *)(local_8 + 0xc0) + 0x4c));
          pHVar11 = (HDC)FUN_00436ed0();
          BitBlt(local_c,0,0,*(int *)(*(int *)(local_8 + 0x264) + 0x48),iVar9,pHVar11,iVar2,iVar6,
                 DVar14);
          DVar14 = 0xcc0020;
          iVar8 = 0;
          iVar2 = iVar9;
          FUN_0043b8dc(*(undefined4 *)(*(int *)(local_8 + 0xc0) + 0x4c));
          pHVar11 = (HDC)FUN_00436ed0();
          iVar6 = (**(code **)(**(int **)(*(int *)(local_8 + 0xc0) + 0x4c) + 0x20))();
          BitBlt(local_c,0,iVar9,iVar9,iVar6,pHVar11,iVar8,iVar2,DVar14);
          DVar14 = 0xcc0020;
          iVar6 = *(int *)(*(int *)(local_8 + 0x264) + 0x4c) - iVar9;
          iVar2 = iVar9;
          FUN_0043b8dc(*(undefined4 *)(*(int *)(local_8 + 0xc0) + 0x4c));
          pHVar11 = (HDC)FUN_00436ed0();
          BitBlt(local_c,iVar9,*(int *)(*(int *)(local_8 + 0x264) + 0x4c) - iVar9,
                 *(int *)(*(int *)(local_8 + 0x264) + 0x48) - iVar9,iVar9,pHVar11,iVar2,iVar6,DVar14
                );
          DVar14 = 0xcc0020;
          iVar8 = iVar9;
          iVar10 = (**(code **)(**(int **)(*(int *)(local_8 + 0xc0) + 0x4c) + 0x2c))();
          iVar10 = iVar10 - iVar9;
          FUN_0043b8dc(*(undefined4 *)(*(int *)(local_8 + 0xc0) + 0x4c));
          pHVar11 = (HDC)FUN_00436ed0();
          iVar12 = (**(code **)(**(int **)(*(int *)(local_8 + 0xc0) + 0x4c) + 0x20))();
          iVar2 = iVar9;
          iVar6 = iVar9;
          iVar13 = (**(code **)(**(int **)(*(int *)(local_8 + 0xc0) + 0x4c) + 0x2c))();
          BitBlt(local_c,iVar13 - iVar9,iVar2,iVar6,iVar12,pHVar11,iVar10,iVar8,DVar14);
          goto LAB_0053c6ea;
        }
      }
    }
    FUN_00535af8(local_8,local_c);
  }
  else {
    iVar2 = *(int *)(*(int *)(local_8 + 0x264) + 0x16c);
    iVar6 = FUN_00532494(local_8,0);
    uVar7 = FUN_00460b1c(*(undefined4 *)(local_8 + 0x264));
    iVar8 = FUN_00530800(uVar7,*(undefined4 *)(local_8 + 0x280),0);
    iVar6 = iVar6 + iVar8;
    if (*(char *)(local_8 + 0x220) != '\0') {
      iVar6 = iVar6 + -4;
    }
    iVar9 = FUN_0053a60c(local_8);
    iVar10 = FUN_00539f1c(local_8);
    iVar9 = iVar9 * iVar10 + iVar6;
    uVar5 = FUN_005307a4(local_8);
    local_14 = iVar9 + (uVar5 & 0x7f) + *(int *)(*(int *)(local_8 + 0x264) + 0x16c);
    iVar9 = FUN_0053a60c(local_8);
    iVar10 = FUN_00539f1c(local_8);
    iVar9 = iVar9 * iVar10;
    iVar10 = FUN_00539e28(local_8);
    iVar9 = ((iVar10 - iVar9) - *(int *)(*(int *)(local_8 + 0x264) + 0x16c)) + -1;
    DVar14 = 0xcc0020;
    local_18 = iVar9;
    uVar7 = FUN_00460b1c(*(undefined4 *)(local_8 + 0x264));
    iVar10 = FUN_00530800(uVar7,*(undefined4 *)(local_8 + 0x280),1);
    FUN_0053d1fc(local_8,local_28);
    iVar10 = iVar10 + local_28[0];
    FUN_0043b8dc(*(undefined4 *)(*(int *)(local_8 + 0xc0) + 0x4c));
    pHVar11 = (HDC)FUN_00436ed0();
    iVar12 = FUN_0053a60c(local_8);
    iVar13 = FUN_00539f1c(local_8);
    iVar12 = iVar12 * iVar13;
    uVar5 = FUN_005307a4(local_8);
    iVar13 = iVar12 + (uVar5 & 0x7f) + *(int *)(*(int *)(local_8 + 0x264) + 0x16c);
    iVar12 = (**(code **)(**(int **)(*(int *)(local_8 + 0xc0) + 0x4c) + 0x2c))();
    FUN_0053d1fc(local_8,local_38);
    iVar12 = iVar12 - local_38[0];
    FUN_0053d1fc(local_8,local_48);
    BitBlt(local_c,iVar8,iVar6,iVar12 - local_40,iVar13,pHVar11,iVar10,iVar9,DVar14);
    if (iVar2 != 0) {
      DVar14 = 0xcc0020;
      iVar6 = FUN_00539e28(local_8);
      iVar9 = FUN_00539d90(local_8);
      iVar9 = iVar9 - *(int *)(*(int *)(local_8 + 0x264) + 0x16c);
      FUN_0043b8dc(*(undefined4 *)(*(int *)(local_8 + 0xc0) + 0x4c));
      pHVar11 = (HDC)FUN_00436ed0();
      BitBlt(local_c,iVar8,local_14,iVar2,*(int *)(*(int *)(local_8 + 0x264) + 0x4c) - iVar8,pHVar11
             ,iVar9,iVar6,DVar14);
      DVar14 = 0xcc0020;
      iVar9 = (**(code **)(**(int **)(*(int *)(local_8 + 0xc0) + 0x4c) + 0x20))();
      iVar6 = FUN_00532308(local_8,1);
      iVar9 = iVar9 - iVar6;
      FUN_0053d1fc(local_8,local_28);
      iVar9 = iVar9 - local_1c;
      iVar10 = FUN_00532308(local_8,1);
      FUN_0053d1fc(local_8,local_38);
      iVar10 = iVar10 + local_38[0];
      FUN_0043b8dc(*(undefined4 *)(*(int *)(local_8 + 0xc0) + 0x4c));
      pHVar11 = (HDC)FUN_00436ed0();
      iVar6 = *(int *)(local_8 + 0x264);
      BitBlt(local_c,*(int *)(iVar6 + 0x16c) + iVar8,(*(int *)(iVar6 + 0x4c) - iVar2) - iVar8,
             ((*(int *)(iVar6 + 0x48) - iVar2) - iVar8) -
             *(int *)(*(int *)(local_8 + 0x264) + 0x16c),iVar2,pHVar11,iVar10,iVar9,DVar14);
      DVar14 = 0xcc0020;
      iVar6 = FUN_00539e28(local_8);
      iVar9 = (**(code **)(**(int **)(*(int *)(local_8 + 0xc0) + 0x4c) + 0x2c))();
      iVar10 = FUN_00532308(local_8,1);
      FUN_0053d1fc(local_8,local_28);
      iVar10 = (iVar9 - iVar10) - local_20;
      FUN_0043b8dc(*(undefined4 *)(*(int *)(local_8 + 0xc0) + 0x4c));
      pHVar11 = (HDC)FUN_00436ed0();
      iVar9 = (**(code **)(**(int **)(*(int *)(local_8 + 0xc0) + 0x4c) + 0x20))();
      BitBlt(local_c,(*(int *)(*(int *)(local_8 + 0x264) + 0x48) - iVar2) - iVar8,local_14,iVar2,
             iVar9 - iVar8,pHVar11,iVar10,iVar6,DVar14);
    }
  }
LAB_0053c6ea:
  *in_FS_OFFSET = uVar15;
  RestoreDC(local_c,local_10);
  pHVar11 = local_c;
  pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x264));
  ReleaseDC(pHVar3,pHVar11);
  return;
}

