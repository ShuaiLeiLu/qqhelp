// rea decompile_all
// name: FUN_00449fd0
// address: 0x449fd0
// body: available
// range: 0x449fd0-0x44a059 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x44a014 (push 0x44a05a followed by fs-segment stack chaining); handler 0x44a05a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00449fd0(int *param_1,undefined4 param_2,int param_3)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  int local_c;
  undefined1 local_8 [4];
  
  puStack_20 = (undefined1 *)0x449fea;
  iVar2 = (**(code **)(*param_1 + 0xd0))();
  puStack_20 = (undefined1 *)0x449ff6;
  local_c = (**(code **)(*param_1 + 0xcc))();
  puStack_20 = (undefined1 *)0x44a000;
  iVar3 = FUN_0045a124(param_1);
  puStack_20 = (undefined1 *)0x44a006;
  iVar3 = FUN_0040dfd8(iVar3 + 1);
  puStack_24 = &LAB_0044a05a;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  puStack_20 = local_8 + 4;
  uVar4 = FUN_0040dfec(iVar3);
  FUN_0045a134(param_1,iVar3,uVar4);
  if (param_3 <= local_c) {
    local_c = param_3 + -1;
  }
  FUN_0040de20(param_2,iVar3 + iVar2,local_c);
  puVar1 = puStack_20;
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_0044a061;
  puStack_24 = (undefined1 *)0x44a059;
  FUN_0040e034(iVar3,uStack_28,puVar1);
  return;
}

