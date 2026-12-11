// rea decompile_all
// name: FUN_00518ff4
// address: 0x518ff4
// body: available
// range: 0x518ff4-0x5192de inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00518ff4(int param_1)

{
  HWND hWnd;
  undefined4 uVar1;
  undefined4 uVar2;
  int *piVar3;
  HDC pHVar4;
  int iVar5;
  HDC pHVar6;
  int iVar7;
  undefined1 uVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  undefined1 *puVar12;
  int iVar13;
  int iVar14;
  LONG dwNewLong;
  DWORD DVar15;
  undefined4 uVar16;
  undefined1 auStack_20 [16];
  
  FUN_004c1ec0(1);
  if (((param_1 != 0) && (*(char *)(*(int *)(param_1 + 0x264) + 0x22f) != '\x01')) &&
     (*(int *)(*(int *)(param_1 + 0xc0) + 0x4c) != 0)) {
    if (*(char *)(*(int *)(param_1 + 0x264) + 0x2e0) == '\0') {
      uVar8 = 0xff;
    }
    else {
      uVar8 = *(undefined1 *)(*(int *)(param_1 + 0x264) + 0x2e1);
    }
    PTR_LAB_00408cff_1_0077ae5c._0_1_ = 1;
    if ((*(uint *)(param_1 + 0x244) & 0x200) != 0x200) {
      FUN_00537b50(param_1);
    }
    if (*(int *)(param_1 + 0x280) == 0) {
      iVar7 = *(int *)(param_1 + 0xe0);
      if (iVar7 == 0) {
        FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        iVar7 = FUN_0052f7e0();
      }
      else {
        *(undefined4 *)(param_1 + 0xe0) = 0;
      }
      uVar1 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
      FUN_00534810(uVar1,1,1);
      uVar1 = (**(code **)(**(int **)(*(int *)(param_1 + 0xc0) + 0x4c) + 0x20))();
      uVar2 = (**(code **)(**(int **)(*(int *)(param_1 + 0xc0) + 0x4c) + 0x2c))();
      piVar3 = (int *)FUN_00515d88(uVar2,uVar1);
      DVar15 = 0xcc0020;
      iVar14 = 0;
      iVar11 = 0;
      FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x4c));
      pHVar4 = (HDC)FUN_00436ed0();
      iVar13 = (**(code **)(**(int **)(*(int *)(param_1 + 0xc0) + 0x4c) + 0x20))();
      iVar5 = (**(code **)(**(int **)(*(int *)(param_1 + 0xc0) + 0x4c) + 0x2c))();
      iVar10 = 0;
      iVar9 = 0;
      FUN_0043b8dc(piVar3);
      pHVar6 = (HDC)FUN_00436ed0();
      BitBlt(pHVar6,iVar9,iVar10,iVar5,iVar13,pHVar4,iVar11,iVar14,DVar15);
      uVar16 = 0x1fffffff;
      uVar1 = (**(code **)(*piVar3 + 0x20))();
      puVar12 = auStack_20;
      uVar2 = (**(code **)(*piVar3 + 0x2c))();
      FUN_00407b64(0,0,uVar2,puVar12,uVar1);
      FUN_00523bc4(piVar3,auStack_20,0xff,uVar16);
    }
    else {
      if (*(int *)(*(int *)(param_1 + 0x280) + 0x18) == 0) {
        FUN_0054c1e8();
      }
      iVar7 = *(int *)(*(int *)(param_1 + 0x280) + 0x18);
      if (*(int *)(*(int *)(param_1 + 0x280) + 0x30) != 0) {
        dwNewLong = *(LONG *)(*(int *)(param_1 + 0x280) + 0x30);
        iVar13 = -8;
        hWnd = (HWND)FUN_00460b1c(iVar7);
        SetWindowLongA(hWnd,iVar13,dwNewLong);
      }
      iVar13 = *(int *)(param_1 + 0x280);
      *(undefined4 *)(iVar7 + 0x38) = *(undefined4 *)(iVar13 + 0x20);
      *(undefined4 *)(iVar7 + 0x3c) = *(undefined4 *)(iVar13 + 0x24);
      uVar1 = (**(code **)(**(int **)(*(int *)(param_1 + 0xc0) + 0x4c) + 0x20))();
      uVar2 = (**(code **)(**(int **)(*(int *)(param_1 + 0xc0) + 0x4c) + 0x2c))();
      piVar3 = (int *)FUN_00515d88(uVar2,uVar1);
      DVar15 = 0xcc0020;
      iVar14 = 0;
      iVar11 = 0;
      FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x4c));
      pHVar4 = (HDC)FUN_00436ed0();
      iVar13 = (**(code **)(**(int **)(*(int *)(param_1 + 0xc0) + 0x4c) + 0x20))();
      iVar5 = (**(code **)(**(int **)(*(int *)(param_1 + 0xc0) + 0x4c) + 0x2c))();
      iVar10 = 0;
      iVar9 = 0;
      FUN_0043b8dc(piVar3);
      pHVar6 = (HDC)FUN_00436ed0();
      BitBlt(pHVar6,iVar9,iVar10,iVar5,iVar13,pHVar4,iVar11,iVar14,DVar15);
      *(undefined4 *)(*(int *)(param_1 + 0x280) + 0x18) = 0;
      uVar1 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
      FUN_00534810(uVar1,1,1);
    }
    uVar16 = 0xff;
    iVar13 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
    iVar13 = *(int *)(*(int *)(iVar13 + 0x6c) + 0x10);
    uVar1 = CONCAT31((int3)((uint)iVar13 >> 8),*(undefined1 *)(iVar13 + 7));
    uVar2 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
    iVar13 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
    FUN_00518d48(iVar7,piVar3,*(undefined2 *)(*(int *)(*(int *)(iVar13 + 0x6c) + 0x10) + 4),uVar2,
                 uVar1,uVar16);
    if (*(int *)(param_1 + 0x264) != 0) {
      uVar1 = FUN_00460b1c(*(int *)(param_1 + 0x264));
      FUN_00534810(uVar1,0,uVar8);
    }
    iVar7 = *(int *)(param_1 + 0x280);
    if (iVar7 != 0) {
      if (*(char *)(*(int *)PTR_DAT_007870d0 + 0x9c) == '\0') {
        if (*(int *)(iVar7 + 0x18) != 0) {
          FUN_00414340(iVar7 + 0x18);
        }
      }
      else {
        FUN_00414340(param_1 + 0x280);
      }
    }
    PTR_LAB_00408cff_1_0077ae5c._0_1_ = 0;
  }
  return;
}

