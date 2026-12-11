// rea decompile_all
// name: FUN_0044a6a8
// address: 0x44a6a8
// body: available
// range: 0x44a6a8-0x44a792 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x44a6c8 (push 0x44a793 followed by fs-segment stack chaining); handler 0x44a793 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0044a6a8(int param_1,WPARAM param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  HWND pHVar2;
  WPARAM WVar3;
  LRESULT LVar4;
  undefined4 *in_FS_OFFSET;
  UINT UVar5;
  WPARAM WVar6;
  LPARAM LVar7;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  puStack_20 = &LAB_0044a793;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = param_3;
  if ((int)param_2 < 0) goto LAB_0044a77d;
  LVar7 = 0;
  UVar5 = 0xbb;
  WVar3 = param_2;
  pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x10));
  WVar3 = SendMessageA(pHVar2,UVar5,WVar3,LVar7);
  if ((int)WVar3 < 0) {
    LVar7 = 0;
    param_2 = param_2 - 1;
    UVar5 = 0xbb;
    pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x10));
    WVar3 = SendMessageA(pHVar2,UVar5,param_2,LVar7);
    puVar1 = puStack_1c;
    if ((int)WVar3 < 0) goto LAB_0044a77d;
    LVar7 = 0;
    UVar5 = 0xc1;
    WVar6 = WVar3;
    pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x10));
    LVar4 = SendMessageA(pHVar2,UVar5,WVar6,LVar7);
    puVar1 = puStack_1c;
    if (LVar4 == 0) goto LAB_0044a77d;
    WVar3 = WVar3 + LVar4;
    FUN_004055e8(&local_c,&LAB_0044a7ac,local_8);
  }
  else {
    FUN_004055e8(&local_c,local_8,&LAB_0044a7ac);
  }
  UVar5 = 0xb1;
  WVar6 = WVar3;
  pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x10));
  SendMessageA(pHVar2,UVar5,WVar3,WVar6);
  LVar7 = FUN_0040579c(local_c);
  WVar3 = 0;
  UVar5 = 0xc2;
  pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x10));
  SendMessageA(pHVar2,UVar5,WVar3,LVar7);
  puVar1 = puStack_1c;
LAB_0044a77d:
  puStack_1c = puVar1;
  puVar1 = puStack_1c;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_0044a79a;
  puStack_20 = (undefined1 *)0x44a792;
  FUN_004052dc(&local_c,uStack_24,puVar1);
  return;
}

