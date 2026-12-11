// rea decompile_all
// name: FUN_0075d07c
// address: 0x75d07c
// body: available
// range: 0x75d07c-0x75d0f6 inclusive
// range: 0x75d109-0x75d11e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x75d09d (push 0x75d11f followed by fs-segment stack chaining); handler 0x75d11f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x75d0c0 (push 0x75d0f7 followed by fs-segment stack chaining); handler 0x75d0f7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0075d07c(undefined4 param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  int iVar2;
  WPARAM wParam;
  undefined4 uVar3;
  HWND hWnd;
  undefined4 *in_FS_OFFSET;
  UINT Msg;
  LPARAM lParam;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)0x75d092;
  local_8 = param_2;
  FUN_0040578c(param_2);
  puStack_20 = &LAB_0075d11f;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  puStack_28 = (undefined1 *)0x75d0a8;
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  iVar2 = FUN_0040559c(local_8);
  puStack_28 = (undefined1 *)0x75d0b2;
  wParam = FUN_0040c77c(iVar2 + 1);
  puStack_2c = &LAB_0075d0f7;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  uVar3 = FUN_0040579c(local_8);
  FUN_00403188(uVar3,wParam,iVar2);
  lParam = 1;
  Msg = 0x807;
  hWnd = (HWND)FUN_00460b1c(param_1);
  PostMessageA(hWnd,Msg,wParam,lParam);
  puVar1 = puStack_1c;
  *in_FS_OFFSET = uStack_30;
  *in_FS_OFFSET = local_24;
  puStack_1c = &LAB_0075d126;
  puStack_20 = (undefined1 *)0x75d11e;
  FUN_004052dc(&local_8,local_24,puVar1);
  return;
}

