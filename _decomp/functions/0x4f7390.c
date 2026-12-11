// rea decompile_all
// name: FUN_004f7390
// address: 0x4f7390
// body: available
// range: 0x4f7390-0x4f7592 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004f7390(int param_1)

{
  byte bVar1;
  int iVar2;
  HWND pHVar3;
  uint uVar4;
  int X;
  int Y;
  int cx;
  int cy;
  UINT uFlags;
  undefined1 auStack_12 [6];
  
  if ((*(uint *)(param_1 + 0x17c) & 0x80) != 0x80) {
    iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
    if (*(char *)(*(int *)(*(int *)(iVar2 + 0x6c) + 0x24) + 6) != '\0') {
      *(uint *)(param_1 + 0x17c) = *(uint *)(param_1 + 0x17c) | 0x80;
      if (*(int *)(param_1 + 0xb0) != 0) {
        FUN_00414340(param_1 + 0xb0);
      }
      iVar2 = FUN_004b789c(PTR_PTR_0052f02c,1,*(undefined4 *)PTR_DAT_007870d0);
      *(int *)(param_1 + 0xb0) = iVar2;
      *(undefined4 *)(iVar2 + 0x58) = 0;
      *(undefined4 *)(iVar2 + 0x5c) = 0x406fe000;
      *(undefined4 *)(iVar2 + 0x68) = *(undefined4 *)(param_1 + 0xbc);
      *(undefined4 *)(iVar2 + 0x6c) = *(undefined4 *)(param_1 + 0x54);
      iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
      bVar1 = *(byte *)(*(int *)(*(int *)(iVar2 + 0x6c) + 0x24) + 8);
      iVar2 = *(int *)(param_1 + 0xb0);
      *(byte *)(iVar2 + 0x50) = bVar1;
      *(double *)(iVar2 + 0x60) = (double)((int)(0xff - (uint)bVar1) / 0x1e);
      FUN_004b7838(iVar2,0xc);
      if (*(int *)(param_1 + 0xbc) == 0) {
        FUN_0052f7e0(*(undefined4 *)(param_1 + 0x54));
        uVar4 = GetWindowLongA(*(HWND *)(param_1 + 0x54),-0x14);
        if ((uVar4 & 0x80000) != 0x80000) {
          pHVar3 = *(HWND *)(param_1 + 0x54);
          uVar4 = GetWindowLongA(pHVar3,-0x14);
          SetWindowLongA(pHVar3,-0x14,uVar4 | 0x80000);
        }
        (**(code **)PTR_DAT_00786dcc)();
        RedrawWindow(*(HWND *)(param_1 + 0x54),(RECT *)0x0,(HRGN)0x0,0x185);
        FUN_00414340(auStack_12 + -6);
        FUN_004b7828(*(undefined4 *)(param_1 + 0xb0),1);
        SendMessageA(*(HWND *)(param_1 + 0x54),0x112,0xf012,0);
      }
      else {
        FUN_0054afdc(*(int *)(param_1 + 0xbc),1,0xff);
        iVar2 = *(int *)(param_1 + 0xbc);
        *(undefined1 *)(iVar2 + 0x28) = 1;
        uFlags = 0x60b;
        cy = 0;
        cx = 0;
        Y = 0;
        X = 0;
        pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(iVar2 + 0x18));
        SetWindowPos(*(HWND *)(param_1 + 0x54),pHVar3,X,Y,cx,cy,uFlags);
        pHVar3 = *(HWND *)(param_1 + 0x54);
        uVar4 = GetWindowLongA(pHVar3,-0x14);
        SetWindowLongA(pHVar3,-0x14,uVar4 | 0x80000);
        FUN_0052f6bc(*(undefined4 *)(param_1 + 0x54),0,0);
        FUN_004b7828(*(undefined4 *)(param_1 + 0xb0),1);
        FUN_0045b388(*(undefined4 *)(*(int *)(param_1 + 0xbc) + 0x18),0x112,0xf012,0);
      }
      FUN_004f71b4(param_1);
    }
  }
  return;
}

