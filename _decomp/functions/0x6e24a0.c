// rea decompile_all
// name: FUN_006e24a0
// address: 0x6e24a0
// body: available
// range: 0x6e24a0-0x6e251d inclusive
// range: 0x6e2530-0x6e2545 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e24bf (push 0x6e2546 followed by fs-segment stack chaining); handler 0x6e2546 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e24e2 (push 0x6e251e followed by fs-segment stack chaining); handler 0x6e251e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006e24a0(undefined4 param_1,undefined4 param_2)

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
  
  puStack_1c = (undefined1 *)0x6e24b4;
  local_8 = param_2;
  FUN_0040578c(param_2);
  puStack_20 = &LAB_006e2546;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  puStack_28 = (undefined1 *)0x6e24ca;
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  iVar2 = FUN_0040559c(local_8);
  puStack_28 = (undefined1 *)0x6e24d4;
  wParam = FUN_0040c77c(iVar2 + 1);
  puStack_2c = &LAB_006e251e;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  uVar3 = FUN_0040579c(local_8);
  FUN_00403188(uVar3,wParam,iVar2);
  lParam = 2;
  Msg = 0x7ea;
  hWnd = (HWND)FUN_00460b1c(*(undefined4 *)PTR_DAT_00786710);
  PostMessageA(hWnd,Msg,wParam,lParam);
  puVar1 = puStack_1c;
  *in_FS_OFFSET = uStack_30;
  *in_FS_OFFSET = local_24;
  puStack_1c = &LAB_006e254d;
  puStack_20 = (undefined1 *)0x6e2545;
  FUN_004052dc(&local_8,local_24,puVar1);
  return;
}

