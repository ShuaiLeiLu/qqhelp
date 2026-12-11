// rea decompile_all
// name: FUN_0051959c
// address: 0x51959c
// body: available
// range: 0x51959c-0x51972b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0051959c(int param_1)

{
  HWND hWnd;
  undefined4 uVar1;
  undefined4 uVar2;
  int *piVar3;
  HDC pHVar4;
  int iVar5;
  HDC pHVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  LONG dwNewLong;
  DWORD DVar13;
  undefined4 uVar14;
  
  PTR_LAB_00408cff_1_0077ae5c._0_1_ = 1;
  FUN_004c1ec0(0);
  iVar11 = *(int *)(param_1 + 0xbc);
  if (iVar11 == 0) {
    iVar7 = *(int *)(param_1 + 0xb8);
    if (iVar7 == 0) {
      iVar7 = FUN_0052f7e0(*(undefined4 *)(param_1 + 0x54));
    }
    uVar1 = (**(code **)(**(int **)(*(int *)(param_1 + 0x6c) + 0x4c) + 0x20))();
    uVar2 = (**(code **)(**(int **)(*(int *)(param_1 + 0x6c) + 0x4c) + 0x2c))();
    piVar3 = (int *)FUN_00515d88(uVar2,uVar1);
    DVar13 = 0xcc0020;
    iVar12 = 0;
    iVar10 = 0;
    FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
    pHVar4 = (HDC)FUN_00436ed0();
    iVar11 = (**(code **)(*piVar3 + 0x20))();
    iVar5 = (**(code **)(*piVar3 + 0x2c))();
    iVar9 = 0;
    iVar8 = 0;
    FUN_0043b8dc(piVar3);
    pHVar6 = (HDC)FUN_00436ed0();
    BitBlt(pHVar6,iVar8,iVar9,iVar5,iVar11,pHVar4,iVar10,iVar12,DVar13);
  }
  else {
    iVar7 = *(int *)(iVar11 + 0x18);
    if (*(int *)(iVar11 + 0x30) != 0) {
      dwNewLong = *(LONG *)(*(int *)(param_1 + 0xbc) + 0x30);
      iVar11 = -8;
      hWnd = (HWND)FUN_00460b1c(iVar7);
      SetWindowLongA(hWnd,iVar11,dwNewLong);
    }
    iVar11 = *(int *)(param_1 + 0xbc);
    *(undefined4 *)(iVar7 + 0x38) = *(undefined4 *)(iVar11 + 0x20);
    *(undefined4 *)(iVar7 + 0x3c) = *(undefined4 *)(iVar11 + 0x24);
    uVar1 = (**(code **)(**(int **)(*(int *)(param_1 + 0x6c) + 0x4c) + 0x20))();
    uVar2 = (**(code **)(**(int **)(*(int *)(param_1 + 0x6c) + 0x4c) + 0x2c))();
    piVar3 = (int *)FUN_00515d88(uVar2,uVar1);
    DVar13 = 0xcc0020;
    iVar12 = 0;
    iVar10 = 0;
    FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
    pHVar4 = (HDC)FUN_00436ed0();
    iVar11 = (**(code **)(**(int **)(*(int *)(param_1 + 0x6c) + 0x4c) + 0x20))();
    iVar5 = (**(code **)(**(int **)(*(int *)(param_1 + 0x6c) + 0x4c) + 0x2c))();
    iVar9 = 0;
    iVar8 = 0;
    FUN_0043b8dc(piVar3);
    pHVar6 = (HDC)FUN_00436ed0();
    BitBlt(pHVar6,iVar8,iVar9,iVar5,iVar11,pHVar4,iVar10,iVar12,DVar13);
  }
  uVar14 = 0xff;
  iVar11 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
  iVar11 = *(int *)(*(int *)(iVar11 + 0x6c) + 0x1c);
  uVar1 = CONCAT31((int3)((uint)iVar11 >> 8),*(undefined1 *)(iVar11 + 7));
  uVar2 = 0;
  iVar11 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
  FUN_00518d48(iVar7,piVar3,*(undefined2 *)(*(int *)(*(int *)(iVar11 + 0x6c) + 0x1c) + 4),uVar2,
               uVar1,uVar14);
  if (*(int *)(param_1 + 0xbc) != 0) {
    *(undefined4 *)(*(int *)(param_1 + 0xbc) + 0x18) = 0;
    FUN_00414340(param_1 + 0xbc);
  }
  PTR_LAB_00408cff_1_0077ae5c._0_1_ = 0;
  return;
}

