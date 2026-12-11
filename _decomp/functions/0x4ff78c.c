// rea decompile_all
// name: FUN_004ff78c
// address: 0x4ff78c
// body: available
// range: 0x4ff78c-0x4ff889 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4ff79e (push 0x4ff88a followed by fs-segment stack chaining); handler 0x4ff88a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004ff78c(int param_1)

{
  uint uVar1;
  WPARAM wParam;
  HWND hWnd;
  undefined2 extraout_var;
  undefined4 *in_FS_OFFSET;
  UINT Msg;
  LPARAM lParam;
  undefined4 uStack_14;
  undefined1 *puStack_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = (undefined1 *)((int)register0x00000010 + -4);
  puStack_10 = &LAB_004ff88a;
  uStack_14 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_14;
  local_8 = param_1;
  if ((((*(char *)(param_1 + 0x48) != '\0') || (*(int *)(*(int *)(param_1 + 0x54) + 0x44) == 0)) ||
      ((*(byte *)(*(int *)(*(int *)(param_1 + 0x54) + 0x44) + 0x1c) & 8) != 0)) ||
     ((*(int *)(param_1 + 0x58) == 0 || (*(int *)(param_1 + 0x5c) < 0)))) {
    puStack_c = (undefined1 *)((int)register0x00000010 + -4);
    FUN_00404cfc();
    return;
  }
  *(undefined1 *)(param_1 + 0x48) = 1;
  FUN_0050b450(*(undefined4 *)(param_1 + 0x50),*(undefined4 *)(param_1 + 0x4c));
  uVar1 = 0xffU - (*(int *)(local_8 + 0x5c) * 0xff) / *(int *)(local_8 + 0x58) & 0xff;
  if (0xff < uVar1) {
    uVar1 = thunk_FUN_004030dc();
  }
  FUN_00512d98(*(undefined4 *)(local_8 + 0x50),*(undefined4 *)(*(int *)(local_8 + 0x54) + 0x4c),
               uVar1);
  FUN_004ff89c(local_8);
  if (*(int *)PTR_DAT_00786f04 != 0) {
    lParam = 0;
    wParam = FUN_00408bc8(0,CONCAT22(extraout_var,3));
    Msg = 0xa100;
    hWnd = (HWND)FUN_00460b1c(*(undefined4 *)PTR_DAT_00786f04);
    SendMessageA(hWnd,Msg,wParam,lParam);
  }
  *in_FS_OFFSET = uStack_14;
  *(int *)(local_8 + 0x5c) = *(int *)(local_8 + 0x5c) + 1;
  return;
}

