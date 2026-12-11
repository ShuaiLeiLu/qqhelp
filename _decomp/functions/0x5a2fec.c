// rea decompile_all
// name: FUN_005a2fec
// address: 0x5a2fec
// body: available
// range: 0x5a2fec-0x5a3142 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a3019 (push 0x5a3143 followed by fs-segment stack chaining); handler 0x5a3143 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005a2fec(undefined4 param_1,int param_2)

{
  undefined1 *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  int local_14;
  char local_d;
  int local_c;
  undefined4 local_8;
  
  local_24 = 0;
  local_20 = 0;
  local_1c = 0;
  local_18 = 0;
  puStack_28 = (undefined1 *)0x5a300e;
  local_c = param_2;
  local_8 = param_1;
  FUN_0040578c(param_2);
  puStack_2c = &LAB_005a3143;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00597884(&local_c,&DAT_005a315c,1,&local_18,1);
  local_14 = FUN_005995a4(local_18,0xffffffff);
  if ((local_14 < 0) || (0xff < local_14)) {
    local_d = '\0';
  }
  else {
    local_d = '\x01';
  }
  FUN_00597884(&local_c,&DAT_005a315c,1,&local_1c,1);
  local_14 = FUN_005995a4(local_1c,0xffffffff);
  if (((local_d == '\0') || (local_14 < 0)) || (0xff < local_14)) {
    local_d = '\0';
  }
  else {
    local_d = '\x01';
  }
  FUN_00597884(&local_c,&DAT_005a315c,1,&local_20,1);
  local_14 = FUN_005995a4(local_20,0xffffffff);
  if (((local_d == '\0') || (local_14 < 0)) || (0xff < local_14)) {
    local_d = '\0';
  }
  else {
    local_d = '\x01';
  }
  FUN_00597884(&local_c,&DAT_005a315c,1,&local_24,1);
  local_14 = FUN_005995a4(local_24,0xffffffff);
  puVar1 = puStack_28;
  if (((local_d == '\0') || (local_14 < 0)) || ((0xff < local_14 || (local_c != 0)))) {
    local_d = 0;
  }
  else {
    local_d = 1;
  }
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_005a314a;
  puStack_2c = (undefined1 *)0x5a313a;
  FUN_00405300(&local_24,4,puVar1);
  puStack_2c = (undefined1 *)0x5a3142;
  FUN_004052dc(&local_c);
  return;
}

