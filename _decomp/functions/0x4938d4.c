// rea decompile_all
// name: FUN_004938d4
// address: 0x4938d4
// body: available
// range: 0x4938d4-0x4939f9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4938f7 (push 0x4939fa followed by fs-segment stack chaining); handler 0x4939fa lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004938d4(int param_1,WPARAM param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  HWND pHVar2;
  LRESULT LVar3;
  undefined4 *in_FS_OFFSET;
  UINT UVar4;
  WPARAM WVar5;
  undefined4 *puVar6;
  LPARAM LVar7;
  WPARAM *lParam;
  undefined4 *puVar8;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 local_24;
  undefined4 local_20;
  undefined1 local_1c;
  undefined4 local_18;
  undefined *local_14;
  WPARAM local_10;
  WPARAM local_c;
  undefined4 local_8;
  
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  local_24 = 0;
  local_18 = 0;
  puStack_38 = &LAB_004939fa;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = param_3;
  if ((int)param_2 < 0) goto LAB_004939dc;
  LVar7 = 0;
  UVar4 = 0xbb;
  WVar5 = param_2;
  pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x10));
  local_10 = SendMessageA(pHVar2,UVar4,WVar5,LVar7);
  if ((int)local_10 < 0) {
    LVar7 = 0;
    param_2 = param_2 - 1;
    UVar4 = 0xbb;
    pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x10));
    WVar5 = SendMessageA(pHVar2,UVar4,param_2,LVar7);
    puVar1 = puStack_34;
    local_10 = WVar5;
    if ((int)WVar5 < 0) goto LAB_004939dc;
    LVar7 = 0;
    UVar4 = 0xc1;
    pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x10));
    LVar3 = SendMessageA(pHVar2,UVar4,WVar5,LVar7);
    puVar1 = puStack_34;
    if (LVar3 == 0) goto LAB_004939dc;
    local_10 = local_10 + LVar3;
    local_14 = &LAB_00493a10;
  }
  else {
    local_14 = &DAT_00493a08;
  }
  local_c = local_10;
  lParam = &local_10;
  WVar5 = 0;
  UVar4 = 0x437;
  pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x10));
  SendMessageA(pHVar2,UVar4,WVar5,(LPARAM)lParam);
  puVar8 = &local_18;
  local_20 = local_8;
  local_1c = 0xb;
  puVar6 = &local_20;
  FUN_004054d4(&local_24,local_14);
  FUN_0040e878(local_24,puVar6,0,puVar8);
  LVar7 = FUN_0040579c(local_18);
  WVar5 = 0;
  UVar4 = 0xc2;
  pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x10));
  SendMessageA(pHVar2,UVar4,WVar5,LVar7);
  puVar1 = puStack_34;
LAB_004939dc:
  puStack_34 = puVar1;
  puVar1 = puStack_34;
  *in_FS_OFFSET = uStack_3c;
  puStack_34 = &LAB_00493a01;
  puStack_38 = (undefined1 *)0x4939f1;
  FUN_004052dc(&local_24,uStack_3c,puVar1);
  puStack_38 = (undefined1 *)0x4939f9;
  FUN_004052dc(&local_18);
  return;
}

