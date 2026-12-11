// rea decompile_all
// name: FUN_0065c7c8
// address: 0x65c7c8
// body: available
// range: 0x65c7c8-0x65c8c6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x65c7eb (push 0x65c8e9 followed by fs-segment stack chaining); handler 0x65c8e9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x65c7f9 (push 0x65c8c7 followed by fs-segment stack chaining); handler 0x65c8c7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0065c7c8(int param_1,undefined4 param_2)

{
  undefined4 uVar1;
  int *in_FS_OFFSET;
  undefined4 *puVar2;
  int iStack_34;
  undefined1 *puStack_30;
  int iStack_2c;
  int iStack_28;
  undefined1 *puStack_24;
  int iStack_20;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  iStack_20 = 0x65c7e0;
  local_8 = param_2;
  FUN_0040578c(param_2);
  puStack_24 = &LAB_0065c8e9;
  iStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_28;
  puStack_30 = &LAB_0065c8c7;
  iStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_34;
  iStack_2c = (int)register0x00000010 + -4;
  iStack_20 = (int)register0x00000010 + -4;
  FUN_00582b5c(local_8,&DAT_0065c90c,&DAT_0065c900,&local_c,1);
  FUN_00405330(param_1 + 0x10,local_c);
  FUN_00582b5c(local_8,&PTR_LAB_0065c918,&DAT_0065c900,&local_10,1);
  FUN_004055e8(param_1 + 8,&DAT_0065c924,local_10);
  uVar1 = FUN_004058e0(*(undefined4 *)(param_1 + 8),local_8);
  FUN_0040583c(&local_8,1,uVar1);
  FUN_00413aa4(*(undefined4 *)(param_1 + 8),&DAT_0065c934,0,&local_14,DAT_0065c928);
  FUN_00405330(param_1 + 8,local_14);
  puVar2 = &local_18;
  FUN_00582b5c(local_8,&DAT_0065c90c,&LAB_0065c940,puVar2,1);
  FUN_00405330(param_1 + 0x38,local_18);
  if (*(int *)(param_1 + 0x38) == 0) {
    FUN_00405330(param_1 + 0x3c,*(undefined4 *)(param_1 + 0x10));
  }
  *in_FS_OFFSET = (int)puVar2;
  return;
}

