// rea decompile_all
// name: FUN_0051cf20
// address: 0x51cf20
// body: available
// range: 0x51cf20-0x51d12b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0051cf20(int param_1)

{
  undefined1 uVar1;
  undefined2 uVar2;
  HDC pHVar3;
  int iVar4;
  int iVar5;
  HDC pHVar6;
  undefined4 uVar7;
  float10 in_ST0;
  int iVar8;
  int iVar9;
  int xSrc;
  int ySrc;
  int iVar10;
  int iVar11;
  undefined1 *puVar12;
  undefined2 uVar13;
  undefined1 auStack_14 [16];
  
  FUN_0043dbcc();
  *(double *)(param_1 + 0xb8) = (double)in_ST0;
  uVar1 = FUN_004034f4();
  *(undefined1 *)(param_1 + 0x72) = uVar1;
  if (*(char *)(param_1 + 0xb4) == '\x01') {
    if ((*(double *)(param_1 + 0x88) < (double)_DAT_0051d12c) ||
       (*(double *)(param_1 + 0x90) < (double)_DAT_0051d12c)) {
      uVar2 = 0x20;
      uVar13 = 0xcc;
      iVar11 = 0;
      iVar10 = 0;
      FUN_0043b8dc(*(undefined4 *)(param_1 + 200));
      pHVar3 = (HDC)FUN_00436ed0();
      iVar4 = (**(code **)(**(int **)(param_1 + 200) + 0x20))();
      iVar5 = (**(code **)(**(int **)(param_1 + 200) + 0x2c))();
      iVar9 = 0;
      iVar8 = 0;
      FUN_0043b8dc(*(undefined4 *)(param_1 + 0xcc));
      pHVar6 = (HDC)FUN_00436ed0();
      BitBlt(pHVar6,iVar8,iVar9,iVar5,iVar4,pHVar3,iVar10,iVar11,CONCAT22(uVar13,uVar2));
    }
    else {
      puVar12 = auStack_14;
      uVar2 = (**(code **)(**(int **)(param_1 + 0xcc) + 0x20))();
      uVar7 = (**(code **)(**(int **)(param_1 + 0xcc) + 0x2c))();
      FUN_00407b64(0,0,uVar7,puVar12,uVar2);
      puVar12 = auStack_14;
      FUN_0043b8dc(*(undefined4 *)(param_1 + 0xcc));
      uVar7 = FUN_00436ed0();
      FUN_00510860(uVar7,puVar12,0);
      uVar2 = 3;
      uVar13 = 0;
      FUN_0043b8dc(*(undefined4 *)(param_1 + 0xcc));
      pHVar3 = (HDC)FUN_00436ed0();
      SetStretchBltMode(pHVar3,CONCAT22(uVar13,uVar2));
      uVar2 = 0x20;
      uVar13 = 0xcc;
      iVar4 = (**(code **)(**(int **)(param_1 + 200) + 0x20))();
      iVar5 = (**(code **)(**(int **)(param_1 + 200) + 0x2c))();
      ySrc = 0;
      xSrc = 0;
      FUN_0043b8dc(*(undefined4 *)(param_1 + 200));
      pHVar3 = (HDC)FUN_00436ed0();
      iVar8 = FUN_004034f4();
      iVar9 = FUN_004034f4();
      iVar10 = FUN_004034f4();
      iVar11 = FUN_004034f4();
      FUN_0043b8dc(*(undefined4 *)(param_1 + 0xcc));
      pHVar6 = (HDC)FUN_00436ed0();
      StretchBlt(pHVar6,iVar11,iVar10,iVar9,iVar8,pHVar3,xSrc,ySrc,iVar5,iVar4,
                 CONCAT22(uVar13,uVar2));
    }
  }
  else if (*(double *)(param_1 + 0x88) == (double)_DAT_0051d12c) {
    uVar2 = 0x20;
    uVar13 = 0xcc;
    iVar11 = 0;
    iVar10 = 0;
    FUN_0043b8dc(*(undefined4 *)(param_1 + 200));
    pHVar3 = (HDC)FUN_00436ed0();
    iVar4 = (**(code **)(**(int **)(param_1 + 200) + 0x20))();
    iVar5 = (**(code **)(**(int **)(param_1 + 200) + 0x2c))();
    iVar9 = 0;
    iVar8 = 0;
    FUN_0043b8dc(*(undefined4 *)(param_1 + 0xcc));
    pHVar6 = (HDC)FUN_00436ed0();
    BitBlt(pHVar6,iVar8,iVar9,iVar5,iVar4,pHVar3,iVar10,iVar11,CONCAT22(uVar13,uVar2));
    *(undefined4 *)(param_1 + 0x88) = 0;
    *(undefined4 *)(param_1 + 0x8c) = 0x3ff00000;
  }
  return;
}

