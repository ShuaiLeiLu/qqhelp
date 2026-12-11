// rea decompile_all
// name: FUN_0052fc44
// address: 0x52fc44
// body: available
// range: 0x52fc44-0x52fe5d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0052fc44(int param_1)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  HWND pHVar4;
  HWND hWnd;
  uint uVar5;
  int Y;
  int cx;
  int cy;
  UINT uFlags;
  undefined4 uVar6;
  
  if (*(int *)(param_1 + 0x230) != 0) {
    cVar1 = FUN_00404544(*(int *)(param_1 + 0x230),PTR_PTR_0052f0ec);
    if (cVar1 != '\0') {
      iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
      if ((*(char *)(*(int *)(*(int *)(iVar2 + 0x6c) + 0x20) + 6) != '\0') &&
         ((*(uint *)(param_1 + 0x244) & 0x400) != 0x400)) {
        *(uint *)(param_1 + 0x244) = *(uint *)(param_1 + 0x244) & 0xfffffeff;
        *(uint *)(param_1 + 0x244) = *(uint *)(param_1 + 0x244) | 0x400;
        *(undefined1 *)(param_1 + 0x23b) = 1;
        iVar2 = *(int *)(param_1 + 0x280);
        if (iVar2 == 0) {
          iVar2 = -0x14;
          pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
          uVar5 = GetWindowLongA(pHVar4,iVar2);
          if ((uVar5 & 0x80000) != 0x80000) {
            iVar2 = -0x14;
            pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
            uVar5 = GetWindowLongA(pHVar4,iVar2);
            uVar5 = uVar5 | 0x80000;
            iVar2 = -0x14;
            pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
            SetWindowLongA(pHVar4,iVar2,uVar5);
          }
          FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
          (**(code **)PTR_DAT_00786dcc)();
          FUN_004b7828(*(undefined4 *)(param_1 + 0x230),1);
        }
        else {
          *(undefined1 *)(iVar2 + 0x28) = 1;
          if (*(int *)(iVar2 + 0x18) == 0) {
            FUN_0054c1e8();
            uVar6 = 0;
            uVar3 = FUN_00460b1c(*(undefined4 *)(*(int *)(param_1 + 0x280) + 0x18));
            FUN_0052f6bc(uVar3,*(undefined4 *)(*(int *)(param_1 + 0x230) + 0xf0),0,uVar6);
          }
          *(undefined4 *)(*(int *)(param_1 + 0x230) + 0xd8) =
               *(undefined4 *)(*(int *)(param_1 + 0x280) + 0x18);
          uFlags = 0x60b;
          cy = 0;
          cx = 0;
          Y = 0;
          iVar2 = 0;
          pHVar4 = (HWND)FUN_0052f64c();
          hWnd = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)(param_1 + 0x280) + 0x18));
          SetWindowPos(hWnd,pHVar4,iVar2,Y,cx,cy,uFlags);
          iVar2 = -0x14;
          pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
          uVar5 = GetWindowLongA(pHVar4,iVar2);
          if ((uVar5 & 0x80000) != 0x80000) {
            iVar2 = -0x14;
            pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
            uVar5 = GetWindowLongA(pHVar4,iVar2);
            uVar5 = uVar5 | 0x80000;
            iVar2 = -0x14;
            pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
            SetWindowLongA(pHVar4,iVar2,uVar5);
          }
          FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
          (**(code **)PTR_DAT_00786dcc)();
          FUN_004b7828(*(undefined4 *)(param_1 + 0x230),1);
          *(undefined1 *)(param_1 + 0x25c) = 1;
          *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x80) = 1;
          FUN_00537b50(param_1);
          *(undefined1 *)(param_1 + 0x23a) = 0;
        }
        uVar3 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        FUN_0055d438(uVar3,0);
      }
    }
  }
  return 1;
}

