// rea decompile_all
// name: FUN_0045a5f8
// address: 0x45a5f8
// body: available
// range: 0x45a5f8-0x45a681 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0045a5f8(int param_1,char param_2,char param_3)

{
  byte bVar1;
  char cVar2;
  HWND hWnd;
  RECT *lpRect;
  int bErase;
  RECT local_18;
  int local_8;
  
  if (param_2 == '\0') {
    if ((*(byte *)(param_1 + 0x1c) & 0x10) == 0) {
      return;
    }
    if ((*(byte *)(param_1 + 0x51) & 4) != 0) {
      return;
    }
  }
  if (*(int *)(param_1 + 0x30) == 0) {
    return;
  }
  local_8 = param_1;
  cVar2 = FUN_00460e20(*(undefined4 *)(param_1 + 0x30));
  if (cVar2 == '\0') {
    return;
  }
  FUN_00459b50(local_8,&local_18);
  if (((param_3 == '\0') && ((*(byte *)(*(int *)(local_8 + 0x30) + 0x50) & 0x40) == 0)) &&
     (cVar2 = FUN_0045a56c(), cVar2 == '\0')) {
    bVar1 = 1;
  }
  else {
    bVar1 = 0;
  }
  bErase = -(uint)bVar1;
  lpRect = &local_18;
  hWnd = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x30));
  InvalidateRect(hWnd,lpRect,bErase);
  return;
}

