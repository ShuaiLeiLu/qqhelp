// rea decompile_all
// name: FUN_0047ed64
// address: 0x47ed64
// body: available
// range: 0x47ed64-0x47edf7 inclusive
// range: 0x47ee1d-0x47ee2e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x47ed94 (push 0x47ee16 followed by fs-segment stack chaining); handler 0x47ee16 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x47edb6 (push 0x47edf8 followed by fs-segment stack chaining); handler 0x47edf8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047ed64(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5)

{
  undefined4 uVar1;
  undefined1 *puVar2;
  char cVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  
  puStack_1c = (undefined1 *)0x47ed7c;
  iVar4 = FUN_0047ec38(param_1);
  if (iVar4 == 0) {
    puStack_1c = (undefined1 *)0x47ee27;
    FUN_00405330(param_4,param_5);
    return;
  }
  puStack_20 = &LAB_0047ee16;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  uVar1 = *(undefined4 *)(param_1 + 4);
  puStack_28 = (undefined1 *)0x47edab;
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_0047e66c(param_1,iVar4);
  puStack_2c = &LAB_0047edf8;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  cVar3 = FUN_0047ec28(param_1,param_3);
  if (cVar3 == '\0') {
    FUN_00405330(param_4,param_5);
  }
  else {
    FUN_0047eaf4(param_1,param_3,param_4);
  }
  puVar2 = puStack_28;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_0047edff;
  puStack_2c = (undefined1 *)0x47edf7;
  FUN_0047e66c(param_1,uVar1,puVar2);
  return;
}

