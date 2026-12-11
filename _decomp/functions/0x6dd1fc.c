// rea decompile_all
// name: FUN_006dd1fc
// address: 0x6dd1fc
// body: available
// range: 0x6dd1fc-0x6dd2ae inclusive
// range: 0x6dd2b9-0x6dd2db inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6dd21b (push 0x6dd2dc followed by fs-segment stack chaining); handler 0x6dd2dc lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6dd229 (push 0x6dd2af followed by fs-segment stack chaining); handler 0x6dd2af lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006dd1fc(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 *puVar1;
  int *in_FS_OFFSET;
  undefined4 *puVar2;
  int iStack_40;
  undefined1 *puStack_3c;
  int iStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  int iStack_2c;
  undefined4 local_1c;
  char *local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  iStack_2c = (int)register0x00000010 + -4;
  iStack_38 = (int)register0x00000010 + -4;
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = (char *)0x0;
  local_1c = 0;
  puStack_30 = &LAB_006dd2dc;
  puStack_34 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_34;
  puStack_3c = &LAB_006dd2af;
  iStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_40;
  FUN_006dd1c0(PTR_DAT_006cc6a4,param_2,&local_c);
  FUN_0061ceac(DAT_0078da84,local_c,&local_8);
  local_18 = s_qzone_006dd2f4;
  local_14 = CONCAT31(local_14._1_3_,0xb);
  FUN_0040e878(local_8,&local_18,0,&local_10);
  FUN_00405374(&local_8,local_10);
  puVar2 = &local_1c;
  FUN_00413aa4(local_8,s_http____006dd31c,s_https____006dd308,puVar2,DAT_006dd2fc);
  FUN_00405374(&local_8,local_1c);
  FUN_00405330(param_4,local_8);
  puVar1 = puStack_34;
  *in_FS_OFFSET = (int)puVar2;
  *in_FS_OFFSET = (int)puStack_3c;
  puStack_34 = &LAB_006dd2e3;
  iStack_38 = 0x6dd2ce;
  FUN_004052dc(&local_1c,puStack_3c,puVar1);
  iStack_38 = 0x6dd2db;
  FUN_00405300(&local_10,3);
  return;
}

