// rea decompile_all
// name: FUN_007041f4
// address: 0x7041f4
// body: available
// range: 0x7041f4-0x7042b9 inclusive
// range: 0x7042c4-0x7042ff inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x704225 (push 0x704300 followed by fs-segment stack chaining); handler 0x704300 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x704233 (push 0x7042ba followed by fs-segment stack chaining); handler 0x7042ba lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_007041f4(undefined4 param_1,int param_2)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  undefined2 extraout_var;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_84;
  undefined1 *puStack_80;
  undefined1 *puStack_7c;
  undefined4 uStack_78;
  undefined1 *puStack_74;
  undefined1 *puStack_70;
  undefined4 local_60;
  undefined1 local_5c [8];
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  int local_3c;
  int local_38;
  undefined4 local_c;
  undefined4 local_8;
  
  local_60 = 0;
  local_8 = 0;
  local_c = 0;
  puStack_70 = (undefined1 *)0x70421a;
  FUN_00405e38(local_5c,PTR_DAT_006cc4e0);
  puStack_74 = &LAB_00704300;
  uStack_78 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_78;
  puStack_80 = &LAB_007042ba;
  uStack_84 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_84;
  puStack_7c = local_5c + 0x58;
  puStack_70 = local_5c + 0x58;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_FishRaise_00704350,
               s_http___nc_qzone_qq_com_cgi_bin_c_00704318);
  local_54 = 0;
  local_50 = 0;
  local_4c = 0;
  local_48 = 0;
  local_38 = param_2 >> 0x1f;
  local_3c = param_2;
  FUN_006ebda4(param_1,CONCAT22((short)(param_2 >> 0x1f),0xff),local_5c,&local_c);
  FUN_00405b74(&local_60,local_c);
  FUN_005e5b04(local_60,&local_8);
  uVar2 = local_8;
  FUN_006d2aac(PTR_DAT_006cc754,CONCAT22(extraout_var,0xff),local_5c);
  *in_FS_OFFSET = uVar2;
  FUN_00407300(&local_8,uVar2,1);
  puVar1 = puStack_7c;
  *in_FS_OFFSET = uStack_84;
  puStack_7c = &LAB_00704307;
  puStack_80 = (undefined1 *)0x7042e1;
  FUN_004059e8(&local_60,uStack_84,puVar1);
  puStack_80 = (undefined1 *)0x7042ef;
  FUN_00405f08(local_5c,PTR_DAT_006cc4e0);
  puStack_80 = (undefined1 *)0x7042f7;
  FUN_004052dc(&local_c);
  puStack_80 = (undefined1 *)0x7042ff;
  FUN_00407300(&local_8);
  return;
}

