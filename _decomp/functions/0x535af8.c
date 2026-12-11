// rea decompile_all
// name: FUN_00535af8
// address: 0x535af8
// body: available
// range: 0x535af8-0x535dfd inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00535af8(int param_1,HDC param_2)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  HWND pHVar4;
  BOOL BVar5;
  int iVar6;
  uint uVar7;
  int cx;
  int iVar8;
  HDC pHVar9;
  int iVar10;
  int x1;
  int iVar11;
  int iVar12;
  DWORD DVar13;
  int local_1c;
  
  uVar2 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
  local_1c = FUN_00530854(uVar2,*(undefined4 *)(param_1 + 0x280),1);
  iVar3 = FUN_00532494(param_1,1);
  local_1c = local_1c + iVar3;
  pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
  BVar5 = IsIconic(pHVar4);
  if (BVar5 != 0) {
    local_1c = local_1c + 1;
  }
  if (*(char *)(*(int *)(param_1 + 0xc0) + 0x80) == '\0') {
    cVar1 = FUN_0056b7b0(*(int *)(param_1 + 0xc0));
    if (cVar1 != '\0') goto LAB_00535bf3;
  }
  if ((*(char *)(param_1 + 0x24a) == '\0') && (*(int *)(*(int *)(param_1 + 0xc0) + 0x4c) != 0)) {
    iVar3 = *(int *)(param_1 + 0xc0);
    uVar2 = FUN_0056d940(iVar3);
    cVar1 = FUN_00530b40(*(undefined4 *)(iVar3 + 0x30),uVar2);
    if (cVar1 != '\0') goto LAB_00535bd3;
    iVar3 = (**(code **)(**(int **)(*(int *)(param_1 + 0xc0) + 0x4c) + 0x2c))();
    iVar6 = FUN_0053afd0(param_1);
    if (iVar3 != iVar6) goto LAB_00535bd3;
    iVar3 = (**(code **)(**(int **)(*(int *)(param_1 + 0xc0) + 0x4c) + 0x20))();
    if (iVar3 != *(int *)(*(int *)(param_1 + 0x264) + 0x4c)) goto LAB_00535bd3;
    cVar1 = FUN_005314f0(param_1);
    if (cVar1 == '\0') goto LAB_00535bd3;
  }
  else {
LAB_00535bd3:
    *(byte *)(param_1 + 0x3e) = *(byte *)(param_1 + 0x4a) ^ 1;
  }
  FUN_00537b50(param_1);
  iVar3 = *(int *)(param_1 + 0xc0);
  *(undefined1 *)(iVar3 + 0x80) = 0;
  *(undefined1 *)(iVar3 + 0x28) = 0;
LAB_00535bf3:
  iVar3 = FUN_00539f1c(param_1);
  iVar6 = FUN_0053a60c(param_1);
  uVar7 = FUN_00539c8c(param_1);
  iVar6 = (iVar3 * iVar6 + 1) * (uVar7 & 0x7f);
  iVar3 = FUN_005322d8(param_1,1);
  iVar12 = -0x10;
  pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
  uVar7 = GetWindowLongA(pHVar4,iVar12);
  if ((uVar7 & 0xc00000) == 0xc00000) {
    iVar12 = FUN_0053a448(param_1);
  }
  else {
    iVar12 = iVar3;
  }
  cx = FUN_00532308(param_1,1);
  iVar8 = FUN_0053afd0(param_1);
  if (iVar12 == 0) {
    DVar13 = 0xcc0020;
    iVar11 = 0;
    iVar10 = 0;
    FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x4c));
    pHVar9 = (HDC)FUN_00436ed0();
    BitBlt(param_2,0,0,iVar8,iVar6,pHVar9,iVar10,iVar11,DVar13);
  }
  else {
    DVar13 = 0xcc0020;
    iVar11 = 0;
    iVar10 = 0;
    FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x4c));
    pHVar9 = (HDC)FUN_00436ed0();
    BitBlt(param_2,0,0,iVar8,iVar12,pHVar9,iVar10,iVar11,DVar13);
  }
  DVar13 = 0xcc0020;
  iVar10 = local_1c + iVar6 + *(int *)(*(int *)(param_1 + 0x264) + 0x16c);
  x1 = 0;
  FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x4c));
  pHVar9 = (HDC)FUN_00436ed0();
  iVar11 = (**(code **)(**(int **)(*(int *)(param_1 + 0xc0) + 0x4c) + 0x20))();
  BitBlt(param_2,0,iVar12,cx,iVar11 - iVar12,pHVar9,x1,iVar10,DVar13);
  DVar13 = 0xcc0020;
  iVar10 = *(int *)(*(int *)(param_1 + 0x264) + 0x4c) - iVar3;
  uVar2 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
  iVar11 = FUN_00530800(uVar2,*(undefined4 *)(param_1 + 0x280),1);
  iVar11 = iVar11 + *(int *)(*(int *)(param_1 + 0x264) + 0x16c);
  FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x4c));
  pHVar9 = (HDC)FUN_00436ed0();
  BitBlt(param_2,cx,*(int *)(*(int *)(param_1 + 0x264) + 0x4c) - iVar3,iVar8 - cx,iVar3,pHVar9,
         iVar11,iVar10,DVar13);
  DVar13 = 0xcc0020;
  iVar6 = local_1c + iVar6 + *(int *)(*(int *)(param_1 + 0x264) + 0x16c);
  iVar8 = (**(code **)(**(int **)(*(int *)(param_1 + 0xc0) + 0x4c) + 0x2c))();
  iVar8 = iVar8 - cx;
  FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x4c));
  pHVar9 = (HDC)FUN_00436ed0();
  iVar10 = (**(code **)(**(int **)(*(int *)(param_1 + 0xc0) + 0x4c) + 0x20))();
  iVar10 = iVar10 - iVar3;
  iVar11 = (**(code **)(**(int **)(*(int *)(param_1 + 0xc0) + 0x4c) + 0x2c))();
  BitBlt(param_2,iVar11 - cx,iVar12,iVar3,iVar10,pHVar9,iVar8,iVar6,DVar13);
  return;
}

