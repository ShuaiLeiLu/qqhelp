// rea decompile_all
// name: FUN_005183c0
// address: 0x5183c0
// body: available
// range: 0x5183c0-0x518574 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_005183c0(void)

{
  undefined1 uVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  HDC pHVar5;
  HDC hdcDest;
  float10 in_ST0;
  int in_stack_00000004;
  int iVar6;
  int iVar7;
  int xSrc;
  undefined2 uVar8;
  undefined2 uVar9;
  int iVar10;
  int iVar11;
  undefined2 uVar12;
  undefined2 uVar13;
  
  FUN_0043db08();
  *(double *)(in_stack_00000004 + -8) = (double)in_ST0;
  uVar1 = FUN_004034f4();
  *(undefined1 *)(in_stack_00000004 + -0x52) = uVar1;
  if (*(char *)(in_stack_00000004 + 8) == '\x01') {
    if (((double)_DAT_00518578 <= *(double *)(in_stack_00000004 + -0x28)) &&
       ((double)_DAT_00518578 <= *(double *)(in_stack_00000004 + -0x30))) {
      uVar12 = 0x20;
      uVar13 = 0xcc;
      iVar3 = (**(code **)(**(int **)(in_stack_00000004 + -0x1c) + 0x20))();
      iVar4 = (**(code **)(**(int **)(in_stack_00000004 + -0x1c) + 0x2c))();
      uVar8 = 0;
      uVar9 = 0;
      xSrc = 0;
      FUN_0043b8dc(*(undefined4 *)(in_stack_00000004 + -0x1c));
      pHVar5 = (HDC)FUN_00436ed0();
      iVar6 = FUN_004034f4();
      iVar7 = FUN_004034f4();
      iVar10 = FUN_004034f4();
      iVar11 = FUN_004034f4();
      FUN_0043b8dc(*(undefined4 *)(in_stack_00000004 + -0x58));
      hdcDest = (HDC)FUN_00436ed0();
      StretchBlt(hdcDest,iVar11,iVar10,iVar7,iVar6,pHVar5,xSrc,CONCAT22(uVar9,uVar8),iVar4,iVar3,
                 CONCAT22(uVar13,uVar12));
      return;
    }
    uVar12 = 0x20;
    uVar13 = 0xcc;
    iVar11 = 0;
    iVar10 = 0;
    FUN_0043b8dc(*(undefined4 *)(in_stack_00000004 + -0x1c));
    uVar2 = FUN_00436ed0();
    uVar8 = (undefined2)uVar2;
    uVar9 = (undefined2)((uint)uVar2 >> 0x10);
    iVar3 = (**(code **)(**(int **)(in_stack_00000004 + -0x1c) + 0x20))();
    iVar4 = (**(code **)(**(int **)(in_stack_00000004 + -0x1c) + 0x2c))();
    iVar7 = 0;
    iVar6 = 0;
    FUN_0043b8dc(*(undefined4 *)(in_stack_00000004 + -0x58));
    pHVar5 = (HDC)FUN_00436ed0();
    BitBlt(pHVar5,iVar6,iVar7,iVar4,iVar3,(HDC)CONCAT22(uVar9,uVar8),iVar10,iVar11,
           CONCAT22(uVar13,uVar12));
  }
  else if (*(double *)(in_stack_00000004 + -0x28) == (double)_DAT_00518578) {
    uVar12 = 0x20;
    uVar13 = 0xcc;
    iVar11 = 0;
    iVar10 = 0;
    FUN_0043b8dc(*(undefined4 *)(in_stack_00000004 + -0x1c));
    uVar2 = FUN_00436ed0();
    uVar8 = (undefined2)uVar2;
    uVar9 = (undefined2)((uint)uVar2 >> 0x10);
    iVar3 = (**(code **)(**(int **)(in_stack_00000004 + -0x1c) + 0x20))();
    iVar4 = (**(code **)(**(int **)(in_stack_00000004 + -0x1c) + 0x2c))();
    iVar7 = 0;
    iVar6 = 0;
    FUN_0043b8dc(*(undefined4 *)(in_stack_00000004 + -0x58));
    pHVar5 = (HDC)FUN_00436ed0();
    BitBlt(pHVar5,iVar6,iVar7,iVar4,iVar3,(HDC)CONCAT22(uVar9,uVar8),iVar10,iVar11,
           CONCAT22(uVar13,uVar12));
    *(undefined4 *)(in_stack_00000004 + -0x28) = 0;
    *(undefined4 *)(in_stack_00000004 + -0x24) = 0x3ff00000;
  }
  return;
}

