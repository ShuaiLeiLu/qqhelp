// rea decompile_all
// name: FUN_005d9f4c
// address: 0x5d9f4c
// body: available
// range: 0x5d9f4c-0x5da0e5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5d9f7e (push 0x5da0e6 followed by fs-segment stack chaining); handler 0x5da0e6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005d9f4c(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  int *in_FS_OFFSET;
  undefined4 *puVar2;
  undefined1 *puStack_58;
  undefined1 *puStack_54;
  undefined1 *puStack_50;
  undefined4 local_40;
  undefined4 local_3c;
  undefined1 local_38 [8];
  undefined1 local_30;
  undefined2 local_2c;
  ushort local_28;
  undefined2 local_26;
  int local_24;
  undefined2 local_20;
  undefined2 local_1e;
  int local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_50 = local_38 + 0x34;
  local_40 = 0;
  local_3c = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  puStack_54 = &LAB_005da0e6;
  puStack_58 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_58;
  local_8 = param_3;
  FUN_00597250(&local_c);
  puVar2 = &local_10;
  FUN_0040c810(param_1,&local_3c);
  FUN_005996b8(local_3c,local_c,0,puVar2);
  FUN_0040c810(param_2,&local_40);
  FUN_005996b8(local_40,local_c,0);
  FUN_00407300(&local_c);
  FUN_00403aac(local_38,0x20,0);
  FUN_00403188(s_NTLMSSP_007826cc,local_38,8);
  local_30 = 1;
  local_2c = DAT_007826c4;
  local_28 = FUN_00406858(local_10);
  local_24 = 0x20;
  local_20 = FUN_00406858(local_14);
  local_1c = (uint)local_28 + local_24;
  local_30 = FUN_00597600(local_30);
  local_2c = FUN_00597600(local_2c);
  local_28 = FUN_00597600(local_28);
  local_26 = local_28;
  local_24 = FUN_00597604(local_24);
  local_20 = FUN_00597600(local_20);
  local_1e = local_20;
  local_1c = FUN_00597604(local_1c);
  FUN_005999dc(local_38,0x20,&local_18);
  FUN_0059a154(&local_18,local_10,0,0xffffffff);
  FUN_0059a154(&local_18,local_14,0,0xffffffff);
  FUN_005c0ef8(PTR_PTR_005c1860,local_18,local_8);
  puVar1 = puStack_58;
  *in_FS_OFFSET = (int)&local_14;
  puStack_58 = &LAB_005da0ed;
  FUN_00405300(&local_40,2,puVar1);
  FUN_00405f54(&local_18,PTR_DAT_005952f4,3);
  FUN_00407300(&local_c);
  return;
}

