// rea decompile_all
// name: FUN_005cdc30
// address: 0x5cdc30
// body: available
// range: 0x5cdc30-0x5cdc9d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5cdc4c (push 0x5cdcbb followed by fs-segment stack chaining); handler 0x5cdcbb lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5cdc69 (push 0x5cdc9e followed by fs-segment stack chaining); handler 0x5cdc9e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005cdc30(undefined4 param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  int *in_FS_OFFSET;
  undefined4 *puVar2;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  int iStack_24;
  int iStack_20;
  undefined1 *puStack_1c;
  int iStack_18;
  undefined4 local_c;
  undefined4 local_8;
  
  iStack_18 = (int)register0x00000010 + -4;
  local_c = 0;
  puStack_1c = &LAB_005cdcbb;
  iStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_20;
  iStack_24 = 0x5cdc5b;
  local_8 = FUN_005ccbcc(PTR_PTR_005ccb28,1);
  puStack_28 = &LAB_005cdc9e;
  puStack_2c = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_2c;
  puVar2 = &local_c;
  iStack_24 = (int)register0x00000010 + -4;
  FUN_005cc5d8(local_8,param_1,0,puVar2,0);
  FUN_0040c860(local_c,param_2);
  puVar1 = puStack_2c;
  *in_FS_OFFSET = (int)puVar2;
  puStack_2c = &LAB_005cdca5;
  FUN_004043ac(local_8,puVar2,puVar1);
  return;
}

