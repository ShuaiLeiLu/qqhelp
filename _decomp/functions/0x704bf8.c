// rea decompile_all
// name: FUN_00704bf8
// address: 0x704bf8
// body: available
// range: 0x704bf8-0x704cd6 inclusive
// range: 0x704ce1-0x704d21 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x704c32 (push 0x704d22 followed by fs-segment stack chaining); handler 0x704d22 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x704c40 (push 0x704cd7 followed by fs-segment stack chaining); handler 0x704cd7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00704bf8(undefined4 param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_8c;
  undefined1 *puStack_88;
  undefined1 *puStack_84;
  undefined4 uStack_80;
  undefined1 *puStack_7c;
  undefined1 *puStack_78;
  undefined4 local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined1 local_4c [16];
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_68 = 0;
  local_c = 0;
  local_10 = 0;
  puStack_78 = (undefined1 *)0x704c19;
  local_8 = param_2;
  FUN_0040578c(param_2);
  puStack_78 = (undefined1 *)0x704c27;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_7c = &LAB_00704d22;
  uStack_80 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_80;
  puStack_88 = &LAB_00704cd7;
  uStack_8c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_8c;
  puStack_84 = local_4c + 0x48;
  puStack_78 = local_4c + 0x48;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_FishSale_00704d70,
               s_http___farm_qzone_qq_com_cgi_bin_00704d38);
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  local_3c = 0;
  local_38 = 0;
  FUN_00405374(local_4c,local_8);
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0x10a),local_64,&local_c);
  FUN_00405b74(&local_68,local_c);
  FUN_005e5b04(local_68,&local_10);
  uVar2 = local_10;
  FUN_006d2aac(PTR_DAT_006cc754,CONCAT22(extraout_var_00,0x10a),local_64);
  *in_FS_OFFSET = uVar2;
  FUN_00407300(&local_10,uVar2,1);
  puVar1 = puStack_84;
  *in_FS_OFFSET = uStack_8c;
  puStack_84 = &LAB_00704d29;
  puStack_88 = (undefined1 *)0x704cfe;
  FUN_004059e8(&local_68,uStack_8c,puVar1);
  puStack_88 = (undefined1 *)0x704d0c;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_88 = (undefined1 *)0x704d14;
  FUN_00407300(&local_10);
  puStack_88 = (undefined1 *)0x704d21;
  FUN_00405300(&local_c,2);
  return;
}

