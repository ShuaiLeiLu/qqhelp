// rea decompile_all
// name: FUN_0048f4b8
// address: 0x48f4b8
// body: available
// range: 0x48f4b8-0x48f589 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x48f4da (push 0x48f58a followed by fs-segment stack chaining); handler 0x48f58a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0048f4b8(int param_1,WPARAM param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  uint uVar2;
  HWND hWnd;
  LRESULT LVar3;
  undefined4 *in_FS_OFFSET;
  UINT Msg;
  WPARAM wParam;
  uint *lParam;
  undefined4 *puVar4;
  undefined4 uStack_50;
  undefined1 *puStack_4c;
  undefined1 *puStack_48;
  undefined4 local_38;
  undefined1 local_34;
  WPARAM local_30;
  undefined1 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  uint local_20 [3];
  undefined4 local_14;
  undefined4 local_c;
  undefined1 auStack_8 [4];
  
  puStack_48 = auStack_8 + 4;
  local_24 = 0;
  local_28 = 0;
  puStack_4c = &LAB_0048f58a;
  uStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50;
  uVar2 = FUN_0045a80c(*(undefined4 *)(param_1 + 0x10));
  local_20[0] = *(uint *)(&DAT_00777200 + (uVar2 & 0x7f) * 4) | 3;
  local_14 = FUN_0040579c(param_3);
  local_c = (**(code **)(**(int **)(param_1 + 0x10) + 0xd0))(*(int **)(param_1 + 0x10),param_2);
  lParam = local_20;
  Msg = 0x1306;
  wParam = param_2;
  hWnd = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x10));
  LVar3 = SendMessageA(hWnd,Msg,wParam,(LPARAM)lParam);
  if (LVar3 == 0) {
    puVar4 = &local_24;
    FUN_004077e0(PTR_PTR_00787380,&local_28);
    local_34 = 0xb;
    local_2c = 0;
    local_38 = param_3;
    local_30 = param_2;
    FUN_0040e878(local_28,&local_38,1,puVar4);
    FUN_0048f1e0(local_24);
  }
  FUN_0048ffa4(*(undefined4 *)(param_1 + 0x10));
  puVar1 = puStack_48;
  *in_FS_OFFSET = uStack_50;
  puStack_48 = &LAB_0048f591;
  puStack_4c = (undefined1 *)0x48f589;
  FUN_00405300(&local_28,2,puVar1);
  return;
}

