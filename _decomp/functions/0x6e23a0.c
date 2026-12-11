// rea decompile_all
// name: FUN_006e23a0
// address: 0x6e23a0
// body: available
// range: 0x6e23a0-0x6e244a inclusive
// range: 0x6e2460-0x6e2469 inclusive
// range: 0x6e247c-0x6e2491 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e23c1 (push 0x6e2492 followed by fs-segment stack chaining); handler 0x6e2492 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e23dc (push 0x6e246a followed by fs-segment stack chaining); handler 0x6e246a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e2410 (push 0x6e244b followed by fs-segment stack chaining); handler 0x6e244b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006e23a0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  undefined4 *wParam;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  HWND hWnd;
  undefined4 *in_FS_OFFSET;
  UINT Msg;
  LPARAM lParam;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 local_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)0x6e23b6;
  local_8 = param_2;
  FUN_0040578c(param_2);
  puStack_20 = &LAB_006e2492;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  puStack_28 = (undefined1 *)0x6e23ce;
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  wParam = (undefined4 *)FUN_0040c77c(0xc);
  puStack_2c = &LAB_006e246a;
  local_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_30;
  *wParam = param_3;
  *(undefined1 *)(wParam + 1) = 2;
  puStack_34 = (undefined1 *)0x6e23f3;
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  iVar2 = FUN_0040559c(local_8);
  puStack_34 = (undefined1 *)0x6e23fd;
  uVar3 = FUN_0040c77c(iVar2 + 1);
  wParam[2] = uVar3;
  puStack_38 = &LAB_006e244b;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  uVar4 = FUN_0040579c(local_8);
  FUN_00403188(uVar4,uVar3,iVar2);
  lParam = 0;
  Msg = 0x7e8;
  hWnd = (HWND)FUN_00460b1c(*(undefined4 *)PTR_DAT_00786710);
  PostMessageA(hWnd,Msg,(WPARAM)wParam,lParam);
  puVar1 = puStack_1c;
  *in_FS_OFFSET = uStack_3c;
  *in_FS_OFFSET = local_30;
  *in_FS_OFFSET = local_24;
  puStack_1c = &LAB_006e2499;
  puStack_20 = (undefined1 *)0x6e2491;
  FUN_004052dc(&local_8,local_24,puVar1);
  return;
}

