// rea decompile_all
// name: FUN_0044c1b0
// address: 0x44c1b0
// body: available
// range: 0x44c1b0-0x44c26b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x44c1c7 (push 0x44c26c followed by fs-segment stack chaining); handler 0x44c26c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0044c1b0(void)

{
  undefined1 *puVar1;
  HWND pHVar2;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  UINT UVar3;
  undefined4 *wParam;
  WPARAM WVar4;
  int *lParam;
  LPARAM LVar5;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 0;
  puStack_1c = &LAB_0044c26c;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  FUN_0045a1b0(*(undefined4 *)(in_stack_00000004 + -4),&local_10);
  lParam = &local_c;
  wParam = &local_8;
  UVar3 = 0x140;
  pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)(in_stack_00000004 + -4));
  SendMessageA(pHVar2,UVar3,(WPARAM)wParam,(LPARAM)lParam);
  FUN_0040583c(&local_10,local_8 + 1,local_c - local_8);
  LVar5 = 0;
  WVar4 = 0xffffffff;
  UVar3 = 0x14e;
  pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)(in_stack_00000004 + -4));
  SendMessageA(pHVar2,UVar3,WVar4,LVar5);
  FUN_0045a1e0(*(undefined4 *)(in_stack_00000004 + -4),local_10);
  LVar5 = FUN_00408bd0((undefined2)local_8,(undefined2)local_8);
  WVar4 = 0;
  UVar3 = 0x142;
  pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)(in_stack_00000004 + -4));
  SendMessageA(pHVar2,UVar3,WVar4,LVar5);
  puVar1 = puStack_18;
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_0044c273;
  puStack_1c = (undefined1 *)0x44c26b;
  FUN_004052dc(&local_10,uStack_20,puVar1);
  return;
}

