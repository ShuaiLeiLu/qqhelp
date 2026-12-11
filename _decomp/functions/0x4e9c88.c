// rea decompile_all
// name: FUN_004e9c88
// address: 0x4e9c88
// body: available
// range: 0x4e9c88-0x4e9f1f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004e9c88(int param_1,int param_2)

{
  char cVar1;
  int iVar2;
  HDC pHVar3;
  HDC pHVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  DWORD DVar8;
  undefined1 *puVar9;
  tagPAINTSTRUCT tStack_64;
  undefined1 local_24 [8];
  undefined1 local_1c [16];
  
  FUN_004d615c(*(undefined4 *)(param_1 + 0x54),param_1 + 0x3c,param_1 + 0xc,param_1 + 0x24,
               param_1 + 0x1c,param_1 + 0x2c);
  cVar1 = FUN_004ea954(param_1);
  if (cVar1 == '\0') {
    FUN_00517da0(local_24);
    cVar1 = FUN_00407b88(param_1 + 0xc,local_24);
    if (cVar1 == '\0') {
      *(undefined4 *)(param_1 + 0x80) = 0;
      *(undefined4 *)(param_1 + 0x84) = 0;
    }
    else {
      iVar2 = (int)*(uint *)(param_1 + 0x1c) >> 1;
      if (iVar2 < 0) {
        iVar2 = iVar2 + (uint)((*(uint *)(param_1 + 0x1c) & 1) != 0);
      }
      FUN_00407b64(*(undefined4 *)(param_1 + 0xc),*(undefined4 *)(param_1 + 0x10),
                   *(int *)(param_1 + 0x14) - iVar2,local_1c,*(undefined4 *)(param_1 + 0x18));
      puVar9 = local_1c;
      FUN_00517da0(local_24);
      cVar1 = FUN_00407b88(puVar9,local_24);
      if (cVar1 == '\0') {
        *(undefined4 *)(param_1 + 0x80) = 0;
        *(uint *)(param_1 + 0x84) = *(byte *)(param_1 + 0x7c) + 1;
      }
      else {
        *(uint *)(param_1 + 0x80) = *(byte *)(param_1 + 0x7c) + 1;
        *(undefined4 *)(param_1 + 0x84) = 0;
      }
    }
    BeginPaint(*(HWND *)(param_1 + 0x54),&tStack_64);
    cVar1 = FUN_0056b834(*(undefined4 *)(param_1 + 0x6c),0);
    if (cVar1 == '\0') {
      pHVar3 = *(HDC *)(param_2 + 4);
      if (pHVar3 == (HDC)0x0) {
        pHVar3 = GetDC(*(HWND *)(param_1 + 0x54));
      }
      *(undefined1 *)(*(int *)(param_1 + 0x6c) + 0x80) = 1;
      FUN_004ea094(param_1);
      DVar8 = 0xcc0020;
      iVar7 = 0;
      iVar6 = 0;
      FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
      pHVar4 = (HDC)FUN_00436ed0();
      iVar2 = (**(code **)(**(int **)(*(int *)(param_1 + 0x6c) + 0x4c) + 0x20))();
      iVar5 = (**(code **)(**(int **)(*(int *)(param_1 + 0x6c) + 0x4c) + 0x2c))();
      BitBlt(pHVar3,0,0,iVar5,iVar2,pHVar4,iVar6,iVar7,DVar8);
      if (*(int *)(param_2 + 4) != 0) {
        ReleaseDC(*(HWND *)(param_1 + 0x54),pHVar3);
      }
    }
    EndPaint(*(HWND *)(param_1 + 0x54),&tStack_64);
  }
  else {
    FUN_00517da0(local_24);
    cVar1 = FUN_00407b88(param_1 + 0xc,local_24);
    if (cVar1 == '\0') {
      *(undefined4 *)(param_1 + 0x80) = 0;
      *(undefined4 *)(param_1 + 0x84) = 0;
    }
    else {
      iVar2 = (int)*(uint *)(param_1 + 0x20) >> 1;
      if (iVar2 < 0) {
        iVar2 = iVar2 + (uint)((*(uint *)(param_1 + 0x20) & 1) != 0);
      }
      FUN_00407b64(*(undefined4 *)(param_1 + 0xc),*(undefined4 *)(param_1 + 0x10),
                   *(undefined4 *)(param_1 + 0x14),local_1c,*(int *)(param_1 + 0x18) - iVar2);
      puVar9 = local_1c;
      FUN_00517da0(local_24);
      cVar1 = FUN_00407b88(puVar9,local_24);
      if (cVar1 == '\0') {
        *(undefined4 *)(param_1 + 0x80) = 0;
        *(uint *)(param_1 + 0x84) = *(byte *)(param_1 + 0x7c) + 1;
      }
      else {
        *(uint *)(param_1 + 0x80) = *(byte *)(param_1 + 0x7c) + 1;
        *(undefined4 *)(param_1 + 0x84) = 0;
      }
    }
    BeginPaint(*(HWND *)(param_1 + 0x54),&tStack_64);
    cVar1 = FUN_0056b834(*(undefined4 *)(param_1 + 0x6c),0);
    if (cVar1 == '\0') {
      pHVar3 = *(HDC *)(param_2 + 4);
      if (pHVar3 == (HDC)0x0) {
        pHVar3 = GetDC(*(HWND *)(param_1 + 0x54));
      }
      *(undefined1 *)(*(int *)(param_1 + 0x6c) + 0x80) = 1;
      FUN_004ea094(param_1);
      DVar8 = 0xcc0020;
      iVar7 = 0;
      iVar2 = *(int *)(param_1 + 0x78);
      FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
      pHVar4 = (HDC)FUN_00436ed0();
      iVar5 = (**(code **)(**(int **)(*(int *)(param_1 + 0x6c) + 0x4c) + 0x20))();
      iVar6 = (**(code **)(**(int **)(*(int *)(param_1 + 0x6c) + 0x4c) + 0x2c))();
      BitBlt(pHVar3,*(int *)(param_1 + 0x78),0,iVar6 - *(int *)(param_1 + 0x78),iVar5,pHVar4,iVar2,
             iVar7,DVar8);
      if (*(int *)(param_2 + 4) != 0) {
        ReleaseDC(*(HWND *)(param_1 + 0x54),pHVar3);
      }
    }
    EndPaint(*(HWND *)(param_1 + 0x54),&tStack_64);
  }
  return;
}

