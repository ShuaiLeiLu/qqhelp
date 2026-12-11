// rea decompile_all
// name: FUN_0057183c
// address: 0x57183c
// body: available
// range: 0x57183c-0x5719bb inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x571893 (push 0x5719d9 followed by fs-segment stack chaining); handler 0x5719d9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5718b0 (push 0x5719bc followed by fs-segment stack chaining); handler 0x5719bc lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0057183c(undefined4 param_1,undefined4 param_2,int *param_3,undefined4 param_4,int *param_5
                 )

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  HDC pHVar4;
  HDC pHVar5;
  COLORREF color;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  int cx;
  int cy;
  int iVar9;
  undefined4 *in_FS_OFFSET;
  int xDest;
  undefined4 uVar10;
  int yDest;
  undefined4 uVar11;
  int iVar12;
  int iVar13;
  undefined4 uVar14;
  undefined4 uVar15;
  int wSrc;
  int iVar16;
  int hSrc;
  int iVar17;
  DWORD DVar18;
  undefined4 uStack_5c;
  undefined1 *puStack_58;
  undefined1 *puStack_54;
  undefined4 uStack_50;
  undefined1 *puStack_4c;
  undefined1 *puStack_48;
  
  iVar12 = *param_5;
  iVar13 = param_5[1];
  cx = param_3[2] - *param_3;
  cy = param_3[3] - param_3[1];
  iVar9 = param_5[2] - iVar12;
  iVar1 = param_5[3] - iVar13;
  puStack_48 = (undefined1 *)0x571885;
  piVar2 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
  puStack_4c = &LAB_005719d9;
  uStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50;
  puStack_54 = (undefined1 *)0x5718a2;
  puStack_48 = (undefined1 *)((int)register0x00000010 + -4);
  piVar3 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
  puStack_58 = &LAB_005719bc;
  uStack_5c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_5c;
  puStack_54 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(*piVar3 + 0x40))(piVar3,cx);
  (**(code **)(*piVar3 + 0x34))(piVar3,cy);
  DVar18 = 0xcc0020;
  wSrc = iVar9;
  hSrc = iVar1;
  FUN_0043b8dc(param_2);
  pHVar4 = (HDC)FUN_00436ed0();
  yDest = 0;
  xDest = 0;
  iVar16 = cx;
  iVar17 = cy;
  FUN_0043b8dc(piVar3);
  pHVar5 = (HDC)FUN_00436ed0();
  StretchBlt(pHVar5,xDest,yDest,iVar16,iVar17,pHVar4,iVar12,iVar13,wSrc,hSrc,DVar18);
  FUN_0043c798(piVar2,1);
  (**(code **)(*piVar2 + 0x34))(piVar2,cy);
  (**(code **)(*piVar2 + 0x40))(piVar2,cx);
  color = FUN_004358a0(param_4);
  FUN_0043b8dc(piVar3);
  pHVar4 = (HDC)FUN_00436ed0();
  SetBkColor(pHVar4,color);
  DVar18 = 0xcc0020;
  iVar17 = 0;
  iVar16 = 0;
  FUN_0043b8dc(piVar3);
  pHVar4 = (HDC)FUN_00436ed0();
  iVar13 = 0;
  iVar12 = 0;
  FUN_0043b8dc(piVar2);
  pHVar5 = (HDC)FUN_00436ed0();
  BitBlt(pHVar5,iVar12,iVar13,cx,cy,pHVar4,iVar16,iVar17,DVar18);
  FUN_0043b8dc(piVar3);
  uVar6 = FUN_00436ed0();
  uVar15 = 0;
  uVar14 = 0;
  FUN_0043b8dc(piVar2);
  uVar7 = FUN_00436ed0();
  uVar11 = 0;
  uVar10 = 0;
  uVar8 = FUN_00436ed0(param_1);
  FUN_0043746c(uVar8,0,0,uVar10,uVar11,uVar7,iVar1,iVar9,uVar14,uVar15,uVar6);
  *in_FS_OFFSET = uVar10;
  FUN_004043ac(piVar3,uVar10,uVar7,&LAB_005719c3);
  return;
}

