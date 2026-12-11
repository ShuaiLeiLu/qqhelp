// rea decompile_all
// name: FUN_004f05d0
// address: 0x4f05d0
// body: available
// range: 0x4f05d0-0x4f07d1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004f05d0(int param_1,HDC param_2)

{
  char cVar1;
  HWND pHVar2;
  int iVar3;
  HDC hdc;
  int cy;
  HDC pHVar4;
  int iVar5;
  LONG LVar6;
  tagRECT *ptVar7;
  int y1;
  LONG y1_00;
  UINT cPoints;
  DWORD DVar8;
  tagRECT local_30;
  tagRECT local_20;
  
  cVar1 = FUN_0056b834(*(undefined4 *)(param_1 + 0x6c),0);
  if (cVar1 == '\0') {
    ptVar7 = &local_30;
    pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x78));
    GetClientRect(pHVar2,ptVar7);
    iVar3 = FUN_0055aa54(&local_30,0);
    if ((iVar3 == *(int *)(*(int *)(param_1 + 0x78) + 0x48)) &&
       (iVar3 = FUN_0055aa68(&local_30,0), iVar3 == *(int *)(*(int *)(param_1 + 0x78) + 0x4c))) {
      return;
    }
    ptVar7 = &local_20;
    pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x78));
    GetWindowRect(pHVar2,ptVar7);
    cPoints = 2;
    ptVar7 = &local_20;
    pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x78));
    MapWindowPoints((HWND)0x0,pHVar2,(LPPOINT)ptVar7,cPoints);
    FUN_00407c24(&local_30,-local_20.left,-local_20.top);
    if (param_2 == (HDC)0x0) {
      hdc = GetWindowDC(*(HWND *)(param_1 + 0x54));
    }
    else {
      hdc = param_2;
    }
    if (*(char *)(*(int *)(param_1 + 0x6c) + 0x80) != '\0') {
      FUN_004f03c4(param_1);
    }
    ExcludeClipRect(hdc,local_30.left,local_30.top,local_30.right,local_30.bottom);
    iVar3 = FUN_0055aa54(&local_30,0);
    cy = FUN_0055aa68(&local_30,0);
    DVar8 = 0xcc0020;
    y1 = 0;
    iVar5 = 0;
    FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
    pHVar4 = (HDC)FUN_00436ed0();
    BitBlt(hdc,0,0,*(int *)(*(int *)(param_1 + 0x78) + 0x48),local_30.top,pHVar4,iVar5,y1,DVar8);
    DVar8 = 0xcc0020;
    iVar5 = 0;
    LVar6 = local_30.top;
    FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
    pHVar4 = (HDC)FUN_00436ed0();
    BitBlt(hdc,0,local_30.top,local_30.left,cy,pHVar4,iVar5,LVar6,DVar8);
    DVar8 = 0xcc0020;
    iVar5 = 0;
    LVar6 = local_30.bottom;
    FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
    pHVar4 = (HDC)FUN_00436ed0();
    BitBlt(hdc,0,local_30.bottom,*(int *)(*(int *)(param_1 + 0x78) + 0x48),
           (*(int *)(*(int *)(param_1 + 0x78) + 0x4c) - cy) - local_30.top,pHVar4,iVar5,LVar6,DVar8)
    ;
    DVar8 = 0xcc0020;
    LVar6 = local_30.right;
    y1_00 = local_30.top;
    FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
    pHVar4 = (HDC)FUN_00436ed0();
    BitBlt(hdc,local_30.right,local_30.top,
           (*(int *)(*(int *)(param_1 + 0x78) + 0x48) - local_30.left) - iVar3,cy,pHVar4,LVar6,y1_00
           ,DVar8);
    IntersectClipRect(hdc,local_20.left,local_20.top,local_20.right,local_20.bottom);
    if (param_2 == (HDC)0x0) {
      ReleaseDC(*(HWND *)(param_1 + 0x54),hdc);
    }
  }
  return;
}

