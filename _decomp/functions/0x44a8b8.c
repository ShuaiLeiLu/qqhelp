// rea decompile_all
// name: FUN_0044a8b8
// address: 0x44a8b8
// body: available
// range: 0x44a8b8-0x44a980 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x44a8d2 (push 0x44a981 followed by fs-segment stack chaining); handler 0x44a981 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0044a8b8(int param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  HWND hWnd;
  LRESULT LVar4;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar5;
  UINT Msg;
  WPARAM wParam;
  LPARAM lParam;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  puStack_20 = &LAB_0044a981;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  FUN_0040ce50(param_2,1,&local_8);
  iVar2 = FUN_0040559c(local_8);
  iVar3 = FUN_0045a124(*(undefined4 *)(param_1 + 0x10));
  uVar5 = iVar2 == iVar3;
  if ((bool)uVar5) {
    FUN_0045a1b0(*(undefined4 *)(param_1 + 0x10),&local_c);
    FUN_004056e8(local_8,local_c);
    if ((bool)uVar5) goto LAB_0044a95b;
  }
  wParam = 0;
  Msg = 0xc;
  lParam = local_8;
  hWnd = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x10));
  LVar4 = SendMessageA(hWnd,Msg,wParam,lParam);
  if (LVar4 == 0) {
    FUN_004077e0(PTR_PTR_0078728c,&local_10);
    FUN_004124e0(PTR_DAT_00426080,1,local_10);
    FUN_00404c50();
  }
  FUN_0045b388(*(undefined4 *)(param_1 + 0x10),0xb012,0,0);
LAB_0044a95b:
  puVar1 = puStack_1c;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_0044a988;
  puStack_20 = (undefined1 *)0x44a970;
  FUN_004052dc(&local_10,uStack_24,puVar1);
  puStack_20 = (undefined1 *)0x44a978;
  FUN_004052dc(&local_c);
  puStack_20 = (undefined1 *)0x44a980;
  FUN_004052dc(&local_8);
  return;
}

