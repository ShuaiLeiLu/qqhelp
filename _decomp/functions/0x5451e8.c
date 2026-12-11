// rea decompile_all
// name: FUN_005451e8
// address: 0x5451e8
// body: available
// range: 0x5451e8-0x545690 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005451e8(int param_1,int param_2)

{
  HDC hdc;
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 uVar4;
  HWND pHVar5;
  int iVar6;
  int cy;
  int iVar7;
  uint uVar8;
  int cy_00;
  int iVar9;
  int iVar10;
  HDC pHVar11;
  DWORD DVar12;
  LPRECT ptVar13;
  int in_stack_ffffffd8;
  int in_stack_ffffffdc;
  DWORD in_stack_ffffffe0;
  undefined1 auStack_1c [2];
  undefined1 auStack_1a [2];
  undefined1 auStack_18 [8];
  
  if ((*(byte *)(param_1 + 0x1c) & 1) != 0) {
    return;
  }
  if ((*(byte *)(*(int *)(param_1 + 0x264) + 0x2f4) & 1) != 0) {
    return;
  }
  if ((*(byte *)(*(int *)(param_1 + 0x264) + 0x1c) & 8) != 0) {
    return;
  }
  uVar2 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
  FUN_00530af4(uVar2,1,0);
  if ((((*(char *)(*(int *)(param_1 + 0x264) + 0x22f) == '\x01') && (*(int *)PTR_DAT_007872e8 != 0))
      && (iVar3 = FUN_00474718(*(undefined4 *)(*(int *)PTR_DAT_007872e8 + 0x264)), iVar3 != 0)) &&
     ((iVar3 = FUN_00474718(*(undefined4 *)(*(int *)PTR_DAT_007872e8 + 0x264)),
      *(char *)(iVar3 + 0x22b) == '\x02' &&
      (iVar3 = FUN_00474718(*(undefined4 *)(*(int *)PTR_DAT_007872e8 + 0x264)),
      iVar3 != *(int *)(param_1 + 0x264))))) {
    return;
  }
  if ((*(char *)(param_1 + 0xd1) == '\0') && (cVar1 = FUN_0053a628(param_1), cVar1 != '\0')) {
    *(undefined1 *)(param_1 + 0xd1) = 1;
  }
  if ((*(uint *)(param_2 + 8) & 8) == 8) {
    FUN_0053d7b0(param_1,0x14,*(undefined4 *)(param_2 + 4),*(uint *)(param_2 + 8));
    return;
  }
  hdc = *(HDC *)(param_2 + 4);
  iVar3 = *(int *)(param_1 + 0xc0);
  *(HDC *)(iVar3 + 0x5c) = hdc;
  *(undefined1 *)(iVar3 + 0x28) = 0;
  if (*(int *)(param_1 + 0x280) != 0) {
    if (*(char *)(iVar3 + 0x80) != '\0') {
      FUN_00537b50(param_1);
    }
    pHVar11 = (HDC)0xcc0020;
    iVar9 = 0;
    FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x4c));
    FUN_00436ed0();
    (**(code **)(**(int **)(*(int *)(param_1 + 0xc0) + 0x4c) + 0x20))();
    iVar3 = (**(code **)(**(int **)(*(int *)(param_1 + 0xc0) + 0x4c) + 0x2c))();
    BitBlt(hdc,0,0,iVar3,iVar9,pHVar11,in_stack_ffffffd8,in_stack_ffffffdc,in_stack_ffffffe0);
    uVar2 = FUN_00539e28(param_1);
    uVar4 = FUN_00539d90(param_1);
    FUN_00458aec(hdc,uVar4,uVar2);
    ptVar13 = (LPRECT)auStack_1c;
    pHVar5 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
    GetClientRect(pHVar5,ptVar13);
    iVar3 = FUN_0055aa68(auStack_1c,0);
    iVar9 = FUN_0055aa54(auStack_1c,0);
    IntersectClipRect(hdc,0,0,iVar9,iVar3);
    iVar3 = *(int *)(param_1 + 0x264);
    if (*(char *)(iVar3 + 0x22f) != '\x02') {
      FUN_00407b80(0,0,auStack_18 + 0xc);
      FUN_0051c1a0(hdc,iVar3,1);
    }
    goto LAB_00545615;
  }
  if (*(char *)(param_1 + 0x68) != '\0') {
    cVar1 = FUN_005314f0(param_1);
    if (cVar1 == '\0') {
      FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
      cVar1 = FUN_005314d8();
      if (cVar1 != '\0') {
        if (*(char *)(*(int *)(param_1 + 0xc0) + 0x80) != '\0') {
          FUN_00537b50(param_1);
        }
        iVar3 = *(int *)(param_1 + 0x264);
        cy_00 = *(int *)(iVar3 + 0x16c) + 3;
        DVar12 = 0xcc0020;
        iVar10 = 0;
        iVar9 = 0;
        FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x4c));
        pHVar11 = (HDC)FUN_00436ed0();
        BitBlt(hdc,0,0,*(int *)(iVar3 + 0x48),cy_00,pHVar11,iVar9,iVar10,DVar12);
        DVar12 = 0xcc0020;
        iVar10 = 0;
        iVar3 = cy_00;
        FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x4c));
        pHVar11 = (HDC)FUN_00436ed0();
        iVar9 = (**(code **)(**(int **)(*(int *)(param_1 + 0xc0) + 0x4c) + 0x20))();
        BitBlt(hdc,0,cy_00,cy_00,iVar9,pHVar11,iVar10,iVar3,DVar12);
        DVar12 = 0xcc0020;
        iVar9 = *(int *)(*(int *)(param_1 + 0x264) + 0x4c) - cy_00;
        iVar3 = cy_00;
        FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x4c));
        pHVar11 = (HDC)FUN_00436ed0();
        BitBlt(hdc,cy_00,*(int *)(*(int *)(param_1 + 0x264) + 0x4c) - cy_00,
               *(int *)(*(int *)(param_1 + 0x264) + 0x48) - cy_00,cy_00,pHVar11,iVar3,iVar9,DVar12);
        DVar12 = 0xcc0020;
        iVar10 = cy_00;
        iVar6 = (**(code **)(**(int **)(*(int *)(param_1 + 0xc0) + 0x4c) + 0x2c))();
        iVar6 = iVar6 - cy_00;
        FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x4c));
        pHVar11 = (HDC)FUN_00436ed0();
        cy = (**(code **)(**(int **)(*(int *)(param_1 + 0xc0) + 0x4c) + 0x20))();
        iVar3 = cy_00;
        iVar9 = cy_00;
        iVar7 = (**(code **)(**(int **)(*(int *)(param_1 + 0xc0) + 0x4c) + 0x2c))();
        BitBlt(hdc,iVar7 - cy_00,iVar3,iVar9,cy,pHVar11,iVar6,iVar10,DVar12);
        goto LAB_00545538;
      }
    }
    FUN_00535af8(param_1,hdc);
  }
LAB_00545538:
  ptVar13 = (LPRECT)(auStack_1c + -0xc);
  uVar2 = FUN_00539e28(param_1);
  uVar4 = FUN_00539d90(param_1);
  FUN_00458aec(hdc,uVar4,uVar2);
  pHVar5 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
  GetClientRect(pHVar5,ptVar13);
  iVar3 = FUN_0055aa68(auStack_1c + -0xc,0);
  iVar9 = FUN_0055aa54(auStack_1c + -0xc,0);
  IntersectClipRect(hdc,0,0,iVar9,iVar3);
  if ((*(ushort *)(*(int *)(param_1 + 0xc0) + 0x56) & 1) == 1) {
    iVar3 = SaveDC(hdc);
    FUN_00510afc(hdc,*(undefined4 *)(param_1 + 0x264),0,0,0);
    FUN_00535e00(param_1,hdc,1);
    RestoreDC(hdc,iVar3);
    iVar3 = *(int *)(param_1 + 0x264);
    if (*(char *)(iVar3 + 0x22f) != '\x02') {
      FUN_00407b80(0,0,auStack_18);
      uVar8 = *(uint *)(param_1 + 0x244) & 0x200;
      FUN_0051c1a0(hdc,iVar3,1,CONCAT31((int3)(uVar8 >> 8),uVar8 == 0x200) ^ 1,0,auStack_18);
    }
  }
  else {
    FUN_00535e00(param_1,hdc,1);
  }
LAB_00545615:
  if (*(char *)(*(int *)(param_1 + 0x264) + 0x22f) == '\x02') {
    SendMessageA(*(HWND *)(*(int *)(param_1 + 0x264) + 0x254),0x317,(WPARAM)hdc,0);
  }
  *(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x5c) = 0;
  if (*(short *)(*(int *)(param_1 + 0x264) + 0x2ba) != 0) {
    uVar2 = FUN_00474900(*(int *)(param_1 + 0x264));
    FUN_00436f50(uVar2,hdc);
    iVar3 = *(int *)(param_1 + 0x264);
    (**(code **)(iVar3 + 0x2b8))(*(undefined4 *)(iVar3 + 700),iVar3);
    uVar2 = FUN_00474900(*(undefined4 *)(param_1 + 0x264));
    FUN_00436f50(uVar2,0);
  }
  return;
}

