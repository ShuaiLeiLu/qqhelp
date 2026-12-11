// rea decompile_all
// name: FUN_005cf67c
// address: 0x5cf67c
// body: available
// range: 0x5cf67c-0x5cf726 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5cf6ae (push 0x5cf727 followed by fs-segment stack chaining); handler 0x5cf727 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005cf67c(undefined4 *param_1,char param_2,int param_3,undefined4 param_4)

{
  undefined1 *puVar1;
  int extraout_ECX;
  undefined1 extraout_DL;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffa0;
  undefined4 *puVar2;
  undefined1 *puStack_58;
  undefined1 *puStack_54;
  undefined1 *puStack_50;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined1 local_24;
  int local_20;
  undefined1 local_1c;
  int local_18;
  undefined1 local_14;
  undefined4 local_10;
  undefined1 local_c;
  undefined1 local_5;
  
  local_2c = 0;
  local_30 = 0;
  local_5 = 0;
  if (param_2 != '\0') {
    puStack_50 = (undefined1 *)0x5cf699;
    param_1 = (undefined4 *)FUN_00404724();
    param_3 = extraout_ECX;
    local_5 = extraout_DL;
  }
  puStack_54 = &LAB_005cf727;
  puStack_58 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_58;
  if (param_3 == 0) {
    puStack_50 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_004124e0(param_1,0,param_4);
  }
  else {
    local_28 = param_4;
    local_24 = 0xb;
    local_1c = 0;
    local_14 = 0;
    puStack_50 = (undefined1 *)((int)register0x00000010 + -4);
    local_20 = param_3;
    local_18 = param_3;
    FUN_005cef88(*param_1,param_3,&local_2c);
    local_10 = local_2c;
    local_c = 0xb;
    puVar2 = &local_28;
    in_stack_ffffffa0 = 3;
    FUN_004077e0(PTR_PTR_007867cc,&local_30);
    FUN_0041251c(param_1,0,local_30,in_stack_ffffffa0,puVar2);
  }
  puVar1 = puStack_58;
  *in_FS_OFFSET = in_stack_ffffffa0;
  puStack_58 = &LAB_005cf72e;
  FUN_00405300(&local_30,2,puVar1);
  return;
}

