// rea decompile_all
// name: FUN_004e1300
// address: 0x4e1300
// body: available
// range: 0x4e1300-0x4e15ba inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004e1300(int *param_1,HDC param_2)

{
  int *piVar1;
  char cVar2;
  BOOL BVar3;
  int iVar4;
  HDC pHVar5;
  int iVar6;
  int iVar7;
  HDC pHVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  int iVar11;
  int iVar12;
  int *piVar13;
  undefined1 *puVar14;
  int iVar15;
  int *piVar16;
  int iVar17;
  undefined4 uVar18;
  DWORD DVar19;
  undefined4 uVar20;
  undefined4 uVar21;
  undefined4 uVar22;
  int *piStack_60;
  int local_5c;
  int iStack_58;
  tagRECT tStack_4c;
  undefined1 auStack_3c [8];
  undefined1 auStack_34 [36];
  
  if (param_1[0x1b] == 0) {
    return;
  }
  if (((HWND)param_1[0x32] == (HWND)0x0) ||
     (BVar3 = IsWindowVisible((HWND)param_1[0x32]), BVar3 == 0)) {
    cVar2 = FUN_0056d5dc(param_1[0x1b]);
    if ((cVar2 == '\0') && (*(int *)(*(int *)PTR_DAT_00786e3c + 0x70) != param_1[0x15])) {
      uVar10 = 0;
    }
    else {
      uVar10 = 1;
    }
  }
  else {
    uVar10 = 2;
  }
  (**(code **)(*param_1 + 0x1c))(param_1,&local_5c);
  piStack_60 = (int *)FUN_00515c24(*(undefined4 *)(param_1[0x1b] + 0x4c));
  iVar4 = FUN_0056d940(param_1[0x1b]);
  piVar1 = (int *)(iVar4 + 0x79f4);
  if (*piVar1 < 0) {
    DVar19 = 0xcc0020;
    iVar17 = 0;
    iVar15 = 0;
    FUN_0043b8dc(*(undefined4 *)(param_1[0x1b] + 0x4c));
    pHVar5 = (HDC)FUN_00436ed0();
    iVar6 = (**(code **)(*piStack_60 + 0x20))();
    iVar7 = (**(code **)(*piStack_60 + 0x2c))();
    iVar12 = 0;
    iVar11 = 0;
    FUN_0043b8dc(piStack_60);
    pHVar8 = (HDC)FUN_00436ed0();
    BitBlt(pHVar8,iVar11,iVar12,iVar7,iVar6,pHVar5,iVar15,iVar17,DVar19);
  }
  else {
    DVar19 = 0xcc0020;
    iVar17 = 0;
    iVar15 = 0;
    FUN_0043b8dc(*(undefined4 *)(param_1[0x1b] + 0x4c));
    pHVar5 = (HDC)FUN_00436ed0();
    iVar6 = (**(code **)(*piStack_60 + 0x20))();
    iVar7 = (**(code **)(*piStack_60 + 0x2c))();
    iVar12 = 0;
    iVar11 = 0;
    FUN_0043b8dc(piStack_60);
    pHVar8 = (HDC)FUN_00436ed0();
    BitBlt(pHVar8,iVar11,iVar12,iVar7,iVar6,pHVar5,iVar15,iVar17,DVar19);
    uVar20 = 1;
    piVar16 = &local_5c;
    uVar18 = uVar10;
    FUN_00407b80(0,0,auStack_3c,piVar16,uVar10,1);
    puVar14 = auStack_3c;
    piVar13 = piStack_60;
    uVar9 = FUN_0056d940(param_1[0x1b]);
    uVar21 = *(undefined4 *)(iVar4 + 0x7a00);
    uVar22 = *(undefined4 *)(iVar4 + 0x7a04);
    FUN_0055af0c(piStack_60,0,0,auStack_34);
    FUN_0050e9fc(*piVar1,*(undefined4 *)(iVar4 + 0x7a08),auStack_34,uVar22,uVar21,uVar9,piVar13,
                 puVar14,piVar16,uVar18,uVar20);
  }
  if (*(int *)(iVar4 + 0x79fc) < 0) {
    if (*piVar1 < 0) {
      uVar10 = 0;
    }
    else {
      iVar4 = FUN_0043da8c(uVar10,1);
      iVar4 = iVar4 * 7;
      iVar6 = FUN_0056d940(param_1[0x1b]);
      uVar10 = *(undefined4 *)(*(int *)(iVar6 + 0x7894) + *piVar1 * 300 + 0x10 + iVar4 * 8);
    }
    uVar22 = 3;
    uVar21 = FUN_0043b8dc(piStack_60);
    FUN_0050b554(uVar21,uVar10,&local_5c,uVar22);
  }
  else {
    GetWindowRect((HWND)param_1[0x15],&tStack_4c);
    uVar21 = 1;
    iVar6 = FUN_0056d940(param_1[0x1b]);
    iVar6 = *(int *)(iVar6 + 0x788c) + *(int *)(iVar4 + 0x79fc) * 0x38;
    FUN_0055af0c(piStack_60,0,0,auStack_34);
    puVar14 = auStack_34;
    iVar7 = FUN_0055aa54(&local_5c,0);
    iVar11 = FUN_0056d940(param_1[0x1b]);
    iVar4 = FUN_004b5f40(*(int *)(iVar11 + 0x788c) + *(int *)(iVar4 + 0x79fc) * 0x38);
    iVar11 = iVar7 - iVar4 >> 1;
    if (iVar11 < 0) {
      iVar11 = iVar11 + (uint)((iVar7 - iVar4 & 1U) != 0);
    }
    iVar11 = iVar11 + local_5c;
    iVar4 = FUN_0055aa68(&tStack_4c,0);
    iVar7 = FUN_004e0a60(param_1);
    iVar12 = iVar4 - iVar7 >> 1;
    if (iVar12 < 0) {
      iVar12 = iVar12 + (uint)((iVar4 - iVar7 & 1U) != 0);
    }
    FUN_00407b80(iVar11,iVar12,auStack_3c);
    FUN_00525ecc(piStack_60,auStack_3c,uVar10,puVar14,iVar6,uVar21);
  }
  DVar19 = 0xcc0020;
  iVar4 = local_5c;
  iVar6 = iStack_58;
  FUN_0043b8dc(piStack_60);
  pHVar5 = (HDC)FUN_00436ed0();
  iVar7 = FUN_0055aa68(&local_5c,0);
  iVar11 = FUN_0055aa54(&local_5c,0);
  BitBlt(param_2,local_5c,iStack_58,iVar11,iVar7,pHVar5,iVar4,iVar6,DVar19);
  FUN_00414340(&piStack_60);
  return;
}

