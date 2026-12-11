// rea decompile_all
// name: FUN_0072e80c
// address: 0x72e80c
// body: available
// range: 0x72e80c-0x72e9e2 inclusive
// range: 0x72e9ed-0x72ea2d inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72e844 (push 0x72ea2e followed by fs-segment stack chaining); handler 0x72ea2e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72e856 (push 0x72e9e3 followed by fs-segment stack chaining); handler 0x72e9e3 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0072e80c(int param_1)

{
  undefined1 *puVar1;
  int iVar2;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  int extraout_EDX;
  int extraout_EDX_00;
  int *in_FS_OFFSET;
  undefined1 uVar3;
  undefined4 *puVar4;
  int iStack_98;
  undefined1 *puStack_94;
  undefined1 *puStack_90;
  undefined1 *puStack_8c;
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
  undefined4 local_44;
  undefined4 local_40;
  int *local_10;
  undefined4 local_c;
  undefined1 local_5;
  
  local_74 = 0;
  local_70 = 0;
  local_6c = 0;
  local_68 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_84 = (undefined1 *)0x72e839;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_88 = &LAB_0072ea2e;
  puStack_8c = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_8c;
  local_5 = 0;
  uVar3 = 1;
  puStack_94 = &LAB_0072e9e3;
  iStack_98 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_98;
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  local_44 = 1;
  local_40 = 0;
  puStack_90 = local_64 + 0x60;
  puStack_84 = local_64 + 0x60;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCMPPKMatchPK_0072ea8c,
               s_http___nc_qzone_qq_com_cgi_bin_m_0072ea48);
  puVar4 = &local_c;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0x7b),local_64,puVar4,1);
  FUN_00405b74(&local_68,local_c);
  FUN_005e5b04(local_68,&local_10);
  (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_0072eaa0,&local_6c);
  FUN_00405cb0(local_6c,&DAT_0072eab0);
  if ((bool)uVar3) {
    iVar2 = (**(code **)(*local_10 + 0x34))(local_10,u_zhanli_0072eab8);
    if (extraout_EDX == 0) {
      if (iVar2 == 0) goto LAB_0072e9d9;
    }
    else if (extraout_EDX < 1) goto LAB_0072e9d9;
    local_5 = 1;
    FUN_006d28f8(PTR_DAT_006cc754,&DAT_0072ead0,0xff);
    goto LAB_0072e9d9;
  }
  local_44 = 2;
  local_40 = 0;
  uVar3 = *(int *)(param_1 + 0x328) == 0;
  if (*(int *)(param_1 + 0x328) < 1) goto LAB_0072e9d9;
  FUN_006ebda4(param_1,CONCAT22(extraout_var_00,0x7b),local_64,&local_c,1);
  FUN_00405b74(&local_70,local_c);
  FUN_005e5b04(local_70,&local_10);
  (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_0072eaa0,&local_74);
  FUN_00405cb0(local_74,&DAT_0072eab0);
  if (!(bool)uVar3) goto LAB_0072e9d9;
  *(int *)(param_1 + 0x328) = *(int *)(param_1 + 0x328) + -1;
  iVar2 = (**(code **)(*local_10 + 0x34))(local_10,u_zhanli_0072eab8);
  if (extraout_EDX_00 == 0) {
    if (iVar2 == 0) {
LAB_0072e9c1:
      local_5 = 0;
      FUN_006d28f8(PTR_DAT_006cc754,&DAT_0072eaec,0xff);
      goto LAB_0072e9d9;
    }
  }
  else if (extraout_EDX_00 < 1) goto LAB_0072e9c1;
  local_5 = 1;
  FUN_006d28f8(PTR_DAT_006cc754,&DAT_0072ead0,0xff);
LAB_0072e9d9:
  iVar2 = iStack_98;
  *in_FS_OFFSET = (int)puVar4;
  iStack_98 = 0x72e9f5;
  FUN_00407300(&local_10,puVar4,iVar2);
  puVar1 = puStack_8c;
  *in_FS_OFFSET = (int)puStack_94;
  puStack_8c = &LAB_0072ea35;
  puStack_90 = (undefined1 *)0x72ea0f;
  FUN_00405a00(&local_74,4,puVar1);
  puStack_90 = (undefined1 *)0x72ea1d;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_90 = (undefined1 *)0x72ea25;
  FUN_00407300(&local_10);
  puStack_90 = (undefined1 *)0x72ea2d;
  FUN_004052dc(&local_c);
  return;
}

