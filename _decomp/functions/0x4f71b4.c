// rea decompile_all
// name: FUN_004f71b4
// address: 0x4f71b4
// body: available
// range: 0x4f71b4-0x4f738c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004f71b4(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  HWND pHVar5;
  uint uVar6;
  int iVar7;
  HWND pHVar8;
  int cx;
  int cy;
  UINT UVar9;
  int local_24 [5];
  
  if (*(int *)(param_1 + 0xbc) == 0) {
    local_24[0] = FUN_0052f7e0(*(undefined4 *)(param_1 + 0x54));
    pHVar5 = *(HWND *)(param_1 + 0x54);
    uVar6 = GetWindowLongA(pHVar5,-0x14);
    SetWindowLongA(pHVar5,-0x14,uVar6 & 0xfff7ffff);
    UpdateWindow(*(HWND *)(param_1 + 0x54));
    if (*(int *)(param_1 + 0xb0) != 0) {
      FUN_004b7828(*(int *)(param_1 + 0xb0),0);
    }
    SetFocus(*(HWND *)(param_1 + 0x54));
    RedrawWindow(*(HWND *)(param_1 + 0x54),(RECT *)0x0,(HRGN)0x0,0x585);
    FUN_00414340(local_24);
    *(uint *)(param_1 + 0x17c) = *(uint *)(param_1 + 0x17c) & 0xffffff7f;
  }
  else {
    uVar1 = FUN_00460b1c(*(undefined4 *)(*(int *)(param_1 + 0xbc) + 0x18),param_2,param_3,0);
    FUN_0052f6bc(uVar1,*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c),0xff);
    iVar2 = FUN_0054bac4(*(undefined4 *)(param_1 + 0xbc));
    iVar3 = FUN_00530800(*(undefined4 *)(param_1 + 0x54),*(undefined4 *)(param_1 + 0xbc),0);
    iVar4 = FUN_00530900(*(undefined4 *)(param_1 + 0xbc));
    FUN_004fe874(param_1,local_24);
    UVar9 = 0x60d;
    cy = 0;
    cx = 0;
    iVar7 = *(int *)(*(int *)(param_1 + 0xbc) + 0x18);
    iVar2 = iVar2 + *(int *)(iVar7 + 0x44);
    iVar7 = (iVar4 - iVar3) + local_24[0] + *(int *)(iVar7 + 0x40);
    pHVar5 = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)(param_1 + 0xbc) + 0x18));
    SetWindowPos(*(HWND *)(param_1 + 0x54),pHVar5,iVar7,iVar2,cx,cy,UVar9);
    UVar9 = 0x61b;
    iVar4 = 0;
    iVar3 = 0;
    iVar2 = 0;
    iVar7 = 0;
    pHVar8 = (HWND)0x0;
    pHVar5 = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)(param_1 + 0xbc) + 0x18));
    SetWindowPos(pHVar5,pHVar8,iVar7,iVar2,iVar3,iVar4,UVar9);
    *(uint *)(param_1 + 0x17c) = *(uint *)(param_1 + 0x17c) & 0xffffff7f;
    pHVar5 = *(HWND *)(param_1 + 0x54);
    uVar6 = GetWindowLongA(pHVar5,-0x14);
    SetWindowLongA(pHVar5,-0x14,uVar6 & 0xfff7ffff);
    SetFocus(*(HWND *)(param_1 + 0x54));
    RedrawWindow(*(HWND *)(param_1 + 0x54),(RECT *)0x0,(HRGN)0x0,0x585);
    Sleep(0x28);
    UVar9 = 0x61b;
    iVar4 = 0;
    iVar3 = 0;
    iVar2 = 0;
    iVar7 = 0;
    pHVar5 = *(HWND *)(param_1 + 0x54);
    pHVar8 = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)(param_1 + 0xbc) + 0x18));
    SetWindowPos(pHVar8,pHVar5,iVar7,iVar2,iVar3,iVar4,UVar9);
  }
  iVar7 = *(int *)(param_1 + 0xb0);
  if (iVar7 != 0) {
    *(undefined4 *)(iVar7 + 0x58) = 0;
    *(undefined4 *)(iVar7 + 0x5c) = 0x406fe000;
    FUN_00414340(param_1 + 0xb0);
  }
  iVar7 = *(int *)(param_1 + 0xbc);
  if (iVar7 != 0) {
    *(undefined1 *)(iVar7 + 0x28) = 0;
    FUN_0054afdc(iVar7,1,0xff);
  }
  return;
}

