// rea decompile_all
// name: FUN_004e9f20
// address: 0x4e9f20
// body: available
// range: 0x4e9f20-0x4ea092 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004e9f20(int param_1,int *param_2)

{
  int iVar1;
  HWND hWnd;
  char cVar2;
  uint uVar3;
  BOOL BVar4;
  undefined1 auStack_10 [8];
  
  iVar1 = *param_2;
  if (iVar1 < 0x202) {
    if (iVar1 == 0x201) {
      *(undefined1 *)(param_1 + 0x7c) = 1;
    }
    else {
      if (iVar1 == 0xf) {
        FUN_004e9c88(param_1,param_2);
        param_2[3] = 0;
        return;
      }
      if ((iVar1 == 0x14) || (iVar1 == 0x85)) {
        param_2[3] = 1;
        return;
      }
    }
  }
  else if (iVar1 == 0x202) {
    *(undefined1 *)(param_1 + 0x7c) = 0;
  }
  else if (iVar1 == 0x2a3) {
    InvalidateRect(*(HWND *)(param_1 + 0x54),(RECT *)0x0,0);
  }
  else if ((iVar1 == 0xa100) && (*(short *)((int)param_2 + 6) == 0x1e)) {
    RedrawWindow(*(HWND *)(param_1 + 0x54),(RECT *)0x0,(HRGN)0x0,0x501);
  }
  FUN_004e54ec(param_1,param_2);
  if (*param_2 == 0x200) {
    if ((*(int *)PTR_DAT_00786e3c != 0) &&
       ((*(byte *)(*(int *)PTR_DAT_00786e3c + 0x1c) & 0x10) == 0)) {
      BVar4 = IsWindowEnabled(*(HWND *)(param_1 + 0x54));
      if (BVar4 != 0) {
        FUN_00517da0(auStack_10);
        cVar2 = FUN_00407b88(param_1 + 0xc,auStack_10);
        if (cVar2 == '\0') {
          if (*(int *)(*(int *)PTR_DAT_00786e3c + 0x70) == *(int *)(param_1 + 0x54)) {
            FUN_005681e0(*(undefined4 *)PTR_DAT_00786e3c,0);
          }
        }
        else {
          hWnd = *(HWND *)(param_1 + 0x54);
          if (*(HWND *)(*(int *)PTR_DAT_00786e3c + 0x70) == hWnd) {
            RedrawWindow(hWnd,(RECT *)0x0,(HRGN)0x0,0x501);
          }
          else {
            FUN_005681e0(*(undefined4 *)PTR_DAT_00786e3c,hWnd);
          }
        }
      }
    }
  }
  else {
    uVar3 = *param_2 - 0x201;
    if (uVar3 < 2) {
      RedrawWindow(*(HWND *)(param_1 + 0x54),(RECT *)0x0,(HRGN)0x0,0x501);
    }
    else if (uVar3 == 2) {
      *(undefined1 *)(param_1 + 0x7c) = 1;
      RedrawWindow(*(HWND *)(param_1 + 0x54),(RECT *)0x0,(HRGN)0x0,0x501);
      *(undefined1 *)(param_1 + 0x7c) = 0;
    }
  }
  return;
}

