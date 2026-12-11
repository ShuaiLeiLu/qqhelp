// rea decompile_all
// name: FUN_0073885c
// address: 0x73885c
// body: available
// range: 0x73885c-0x7389aa inclusive
// range: 0x7389b5-0x738a0d inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7388a1 (push 0x738a0e followed by fs-segment stack chaining); handler 0x738a0e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7388b3 (push 0x7389ab followed by fs-segment stack chaining); handler 0x7389ab lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0073885c(undefined4 param_1,int param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  int iVar2;
  undefined2 extraout_var;
  int *in_FS_OFFSET;
  undefined1 uVar3;
  undefined *in_stack_ffffff54;
  undefined4 uVar4;
  undefined *puStack_a4;
  undefined4 *puVar5;
  undefined1 *puStack_98;
  undefined1 *puStack_94;
  undefined1 *puStack_90;
  int iStack_8c;
  undefined1 *puStack_88;
  undefined1 *puStack_84;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  int local_44;
  int local_40;
  int *local_14;
  undefined4 local_10;
  undefined1 local_9;
  undefined4 local_8;
  
  local_74 = 0;
  local_70 = 0;
  local_6c = 0;
  local_68 = 0;
  local_10 = 0;
  local_14 = (int *)0x0;
  puStack_84 = (undefined1 *)0x738888;
  local_8 = param_3;
  FUN_0040578c(param_3);
  puStack_84 = (undefined1 *)0x738896;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_88 = &LAB_00738a0e;
  iStack_8c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_8c;
  local_9 = 0;
  uVar3 = 1;
  puStack_94 = &LAB_007389ab;
  puStack_98 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_98;
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  local_40 = param_2 >> 0x1f;
  puStack_90 = local_64 + 0x60;
  puStack_84 = local_64 + 0x60;
  local_44 = param_2;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCJZJoin_00738a6c,
               s_http___nc_qzone_qq_com_cgi_bin_c_00738a28);
  puVar5 = &local_10;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0x9d),local_64,puVar5,1);
  FUN_00405b74(&local_68,local_10);
  FUN_005e5b04(local_68,&local_14);
  (**(code **)(*local_14 + 0x4c))(local_14,u_ecode_00738a7c,&local_6c);
  FUN_00405cb0(local_6c,&DAT_00738a8c);
  if ((bool)uVar3) {
    puStack_a4 = &DAT_00738a98;
    in_stack_ffffff54 = &DAT_00738aac;
    uVar4 = local_8;
    FUN_0040565c(&local_70,3);
    FUN_006d28f8(PTR_DAT_006cc754,local_70,0xff,in_stack_ffffff54,uVar4);
  }
  else {
    puStack_a4 = (undefined *)0x738978;
    (**(code **)(*local_14 + 0x4c))(local_14,u_direction_00738ac8,&local_74);
    iVar2 = FUN_00405d80(&LAB_00738ae0,local_74);
    if (0 < iVar2) {
      local_9 = 1;
      FUN_006d28f8(PTR_DAT_006cc754,&DAT_00738b00,0xff);
    }
  }
  *in_FS_OFFSET = (int)in_stack_ffffff54;
  FUN_00407300(&local_14,in_stack_ffffff54,puStack_a4);
  puVar1 = puStack_98;
  *in_FS_OFFSET = (int)puVar5;
  puStack_98 = &LAB_00738a15;
  FUN_004059e8(&local_74,puVar5,puVar1);
  FUN_004052dc(&local_70);
  FUN_00405a00(&local_6c,2);
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  FUN_00407300(&local_14);
  FUN_004052dc(&local_10);
  FUN_004052dc(&local_8);
  return;
}

