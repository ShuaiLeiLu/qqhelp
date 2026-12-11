// rea decompile_all
// name: FUN_004cec2c
// address: 0x4cec2c
// body: available
// range: 0x4cec2c-0x4cecec inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_004cec2c(int param_1)

{
  char cVar1;
  HWND pHVar2;
  uint uVar3;
  int iVar4;
  undefined4 uVar5;
  UINT Msg;
  WPARAM wParam;
  LPARAM lParam;
  
  lParam = 0;
  wParam = 0;
  Msg = 0xf2;
  pHVar2 = (HWND)FUN_00460b1c(param_1);
  uVar3 = SendMessageA(pHVar2,Msg,wParam,lParam);
  if (((uVar3 & 4) == 4) || (*PTR_PTR_00786c8c != '\0')) {
    if (*(char *)(*(int *)(param_1 + 0x234) + 0x55) != '\0') {
      return 2;
    }
    if ((*(byte *)(param_1 + 0x54) & 1) == 0) {
      return 2;
    }
    iVar4 = FUN_0056d940(*(int *)(param_1 + 0x234));
    cVar1 = FUN_00569920(*(undefined4 *)(iVar4 + 0xc4),1);
    if (cVar1 != '\0') {
      return 2;
    }
  }
  if (*(char *)(param_1 + 0x239) != '\0') {
    return 2;
  }
  if (((*(byte *)(param_1 + 0x1c) & 0x10) == 0) &&
     (cVar1 = FUN_0056d5dc(*(undefined4 *)(param_1 + 0x234)), cVar1 != '\0')) {
    return 1;
  }
  if (*(char *)(param_1 + 0x210) == '\0') {
    uVar5 = 0;
  }
  else {
    pHVar2 = GetFocus();
    if (pHVar2 == (HWND)0x0) {
      uVar5 = 3;
    }
    else {
      uVar3 = GetWindowLongA(pHVar2,-0x10);
      if ((uVar3 & 8) == 8) {
        uVar5 = 0;
      }
      else {
        uVar5 = 3;
      }
    }
  }
  return uVar5;
}

