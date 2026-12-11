// rea decompile_all
// name: FUN_00452c50
// address: 0x452c50
// body: available
// range: 0x452c50-0x452d0f inclusive
// range: 0x452d53-0x452d7f inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x452c6f (push 0x452d80 followed by fs-segment stack chaining); handler 0x452d80 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x452c8c (push 0x452d4c followed by fs-segment stack chaining); handler 0x452d4c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x452cb1 (push 0x452d21 followed by fs-segment stack chaining); handler 0x452d21 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x452ccb (push 0x452d10 followed by fs-segment stack chaining); handler 0x452d10 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00452c50(undefined4 param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  BOOL BVar2;
  int iVar3;
  HGLOBAL hMem;
  LPVOID pvVar4;
  undefined4 uVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_4c;
  undefined4 uStack_40;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)0x452c64;
  local_8 = param_2;
  FUN_0040578c(param_2);
  puStack_24 = &LAB_00452d80;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  puStack_30 = (undefined1 *)0x452c79;
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  BVar2 = OpenClipboard((HWND)0x0);
  if (BVar2 == 0) {
    FUN_0041259c(PTR_DAT_0040ba38,1,PTR_PTR_00786658);
    FUN_00404c50();
    puVar1 = puStack_20;
    *in_FS_OFFSET = uStack_28;
    puStack_20 = &LAB_00452d87;
    puStack_24 = (undefined1 *)0x452d7f;
    FUN_004052dc(&local_8,uStack_28,puVar1);
    return;
  }
  puStack_30 = &LAB_00452d4c;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  iVar3 = FUN_0040559c(local_8);
  uStack_40 = 0x452ca3;
  hMem = GlobalAlloc(0x2002,iVar3 + 1);
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  pvVar4 = GlobalLock(hMem);
  uStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_4c;
  iVar3 = FUN_0040559c(local_8);
  iVar3 = iVar3 + 1;
  uVar5 = FUN_0040579c(local_8);
  FUN_00403188(uVar5,pvVar4,iVar3);
  EmptyClipboard();
  SetClipboardData(1,hMem);
  *in_FS_OFFSET = uStack_4c;
  uStack_4c = 0x452d0f;
  GlobalUnlock(hMem);
  return;
}

