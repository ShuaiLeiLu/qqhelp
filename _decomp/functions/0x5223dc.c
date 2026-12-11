// rea decompile_all
// name: FUN_005223dc
// address: 0x5223dc
// body: available
// range: 0x5223dc-0x52247f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005223dc(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  HRGN hRgn;
  HWND pHVar3;
  undefined1 uVar4;
  UINT Msg;
  WPARAM wParam;
  BOOL bRedraw;
  LPARAM lParam;
  
  *(undefined1 *)(param_1 + 0x238) = 1;
  *(uint *)(param_1 + 0x244) = *(uint *)(param_1 + 0x244) | 0x10000;
  iVar1 = *(int *)(param_1 + 0x280);
  if ((iVar1 != 0) && (*(int *)(iVar1 + 0x18) != 0)) {
    if (*(int *)(param_1 + 0xe4) != 0) {
      if (*(char *)(*(int *)(param_1 + 0x264) + 0x2e0) == '\0') {
        uVar4 = 0xff;
      }
      else {
        uVar4 = *(undefined1 *)(*(int *)(param_1 + 0x264) + 0x2e1);
      }
      uVar2 = FUN_00460b1c(*(undefined4 *)(iVar1 + 0x18),param_2,param_3,0);
      FUN_0052f6bc(uVar2,*(undefined4 *)(param_1 + 0xe4),uVar4);
    }
    bRedraw = 0;
    hRgn = (HRGN)FUN_0054c080(*(undefined4 *)(param_1 + 0x280),0,0);
    pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)(param_1 + 0x280) + 0x18));
    SetWindowRgn(pHVar3,hRgn,bRedraw);
  }
  lParam = 0;
  wParam = 0;
  Msg = 0xb;
  pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
  SendMessageA(pHVar3,Msg,wParam,lParam);
  return;
}

