// rea decompile_all
// name: FUN_0074c1c0
// address: 0x74c1c0
// body: available
// range: 0x74c1c0-0x74c35f inclusive
// range: 0x74c36a-0x74c3bf inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74c20c (push 0x74c3c0 followed by fs-segment stack chaining); handler 0x74c3c0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74c21e (push 0x74c360 followed by fs-segment stack chaining); handler 0x74c360 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0074c1c0(undefined4 param_1,int param_2,int param_3)

{
  int iVar1;
  undefined1 *puVar2;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 uVar3;
  int *in_FS_OFFSET;
  undefined1 uVar4;
  undefined4 *puVar5;
  int iStack_ac;
  undefined1 *puStack_a8;
  undefined1 *puStack_a4;
  undefined1 *puStack_a0;
  undefined1 *puStack_9c;
  undefined1 *puStack_98;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined1 local_74 [8];
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  int local_20;
  int *local_1c;
  undefined4 local_18;
  int local_14;
  undefined4 local_10;
  undefined1 local_9;
  undefined4 local_8;
  
  local_84 = 0;
  local_88 = 0;
  local_80 = 0;
  local_7c = 0;
  local_78 = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = (int *)0x0;
  puStack_98 = (undefined1 *)0x74c201;
  local_8 = param_2;
  FUN_00405e38(local_74,PTR_DAT_006cc4e0);
  puStack_9c = &LAB_0074c3c0;
  puStack_a0 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_a0;
  local_9 = 0;
  puStack_a8 = &LAB_0074c360;
  iStack_ac = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_ac;
  puStack_a4 = local_74 + 0x70;
  puStack_98 = local_74 + 0x70;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCTimeUseTool_0074c424,
               s_https___nc__s_qq_com_cgi_bin_cgi_0074c3dc);
  local_6c = 0;
  local_68 = 0;
  local_64 = 0;
  local_60 = 0;
  local_50 = local_8 >> 0x1f;
  local_54 = local_8;
  local_48 = param_3 >> 0x1f;
  local_4c = param_3;
  local_20 = FUN_00705744(param_1,param_3);
  uVar4 = local_20 == 0;
  uVar3 = extraout_var;
  if (!(bool)uVar4) {
    FUN_00405374(&local_14,*(undefined4 *)(local_20 + 4));
    uVar3 = extraout_var_00;
  }
  puVar5 = &local_10;
  FUN_006ebda4(param_1,CONCAT22(uVar3,0x57),local_74,puVar5,1);
  FUN_00405b74(&local_78,local_10);
  FUN_005e5b04(local_78,&local_1c);
  (**(code **)(*local_1c + 0x4c))(local_1c,u_ecode_0074c438,&local_7c);
  FUN_00405cb0(local_7c,&DAT_0074c448);
  if ((bool)uVar4) {
    local_9 = 1;
    if (local_14 == 0) {
      FUN_0040d0a8(local_8,&local_84);
      FUN_0040d0a8(param_3,&local_88);
      FUN_0040565c(&local_18,4);
    }
    else {
      FUN_0040d0a8(local_8,&local_80);
      FUN_0040565c(&local_18,5);
    }
    FUN_006d28f8(PTR_DAT_006cc754,local_18,0xff);
  }
  iVar1 = iStack_ac;
  *in_FS_OFFSET = (int)puVar5;
  iStack_ac = 0x74c372;
  FUN_00407300(&local_1c,puVar5,iVar1);
  puVar2 = puStack_a0;
  *in_FS_OFFSET = (int)puStack_a8;
  puStack_a0 = &LAB_0074c3c7;
  puStack_a4 = (undefined1 *)0x74c38f;
  FUN_00405300(&local_88,3,puVar2);
  puStack_a4 = (undefined1 *)0x74c39c;
  FUN_00405a00(&local_7c,2);
  puStack_a4 = (undefined1 *)0x74c3aa;
  FUN_00405f08(local_74,PTR_DAT_006cc4e0);
  puStack_a4 = (undefined1 *)0x74c3b2;
  FUN_00407300(&local_1c);
  puStack_a4 = (undefined1 *)0x74c3bf;
  FUN_00405300(&local_18,3);
  return;
}

