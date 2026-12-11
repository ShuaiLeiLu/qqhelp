// rea decompile_all
// name: FUN_0044f430
// address: 0x44f430
// body: available
// range: 0x44f430-0x44f503 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x44f44f (push 0x44f504 followed by fs-segment stack chaining); handler 0x44f504 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0044f430(int param_1,WPARAM param_2)

{
  undefined1 *puVar1;
  HWND hWnd;
  LRESULT LVar2;
  undefined4 *in_FS_OFFSET;
  UINT Msg;
  WPARAM wParam;
  undefined4 uVar3;
  LPARAM lParam;
  undefined4 *puVar4;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined1 local_8;
  undefined1 auStack_7 [3];
  
  puStack_20 = auStack_7 + 3;
  local_14 = 0;
  local_10 = 0;
  puStack_24 = &LAB_0044f504;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  if ((byte)(*(char *)(param_1 + 0x238) - 3U) < 2) {
    lParam = 0;
    Msg = 0x1a7;
    wParam = param_2;
    puStack_20 = auStack_7 + 3;
    hWnd = (HWND)FUN_00460b1c(param_1);
    LVar2 = SendMessageA(hWnd,Msg,wParam,lParam);
    if ((LVar2 == -1) || (LVar2 == -2)) {
      local_c = *(undefined4 *)(param_1 + 8);
      local_8 = 0xb;
      puVar4 = &local_c;
      uVar3 = 0;
      FUN_004077e0(PTR_PTR_00787310,&local_10);
      FUN_0041251c(PTR_DAT_0040ba38,1,local_10,uVar3,puVar4);
      FUN_00404c50();
    }
    else {
      *(WPARAM *)(param_1 + 0x214) = param_2;
    }
  }
  else {
    local_c = *(undefined4 *)(param_1 + 8);
    local_8 = 0xb;
    FUN_004077e0(PTR_PTR_007869b8,&local_14,0,0,&local_c);
    FUN_0041251c(PTR_DAT_0040ba38,1,local_14);
    FUN_00404c50();
  }
  puVar1 = puStack_20;
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_0044f50b;
  puStack_24 = (undefined1 *)0x44f503;
  FUN_00405300(&local_14,2,puVar1);
  return;
}

