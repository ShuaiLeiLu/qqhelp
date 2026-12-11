// rea decompile_all
// name: FUN_0074a6d0
// address: 0x74a6d0
// body: available
// range: 0x74a6d0-0x74a98c inclusive
// range: 0x74a997-0x74a9ac inclusive
// range: 0x74a9bc-0x74aa0f inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74a720 (push 0x74aa10 followed by fs-segment stack chaining); handler 0x74aa10 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74a73a (push 0x74a9ad followed by fs-segment stack chaining); handler 0x74a9ad lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74a748 (push 0x74a98d followed by fs-segment stack chaining); handler 0x74a98d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0074a6d0(int param_1)

{
  uint uVar1;
  uint uVar2;
  undefined1 *puVar3;
  int iVar4;
  uint uVar5;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar6;
  undefined4 uStack_c0;
  undefined1 *puStack_bc;
  undefined1 *puStack_b8;
  undefined4 uStack_b4;
  undefined1 *puStack_b0;
  undefined1 *puStack_ac;
  undefined4 uStack_a8;
  undefined1 *puStack_a4;
  undefined1 *puStack_a0;
  undefined4 local_90;
  undefined4 local_8c;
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
  int local_20;
  int local_1c;
  undefined4 local_18;
  int local_14;
  int *local_10;
  undefined4 local_c;
  undefined1 local_5;
  
  local_8c = 0;
  local_90 = 0;
  local_88 = 0;
  local_84 = 0;
  local_80 = 0;
  local_7c = 0;
  local_78 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  local_18 = 0;
  puStack_a0 = (undefined1 *)0x74a715;
  FUN_00405e38(local_74,PTR_DAT_006cc4e0);
  puStack_a4 = &LAB_0074aa10;
  uStack_a8 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_a8;
  local_5 = 0;
  puStack_ac = (undefined1 *)0x74a72c;
  puStack_a0 = local_74 + 0x70;
  local_20 = FUN_006ebd64();
  puStack_b0 = &LAB_0074a9ad;
  uStack_b4 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_b4;
  puStack_bc = &LAB_0074a98d;
  uStack_c0 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_c0;
  if ((*(char *)(param_1 + 0x140) != '\0') || (*(char *)(param_1 + 0x196) == '\0')) {
    *in_FS_OFFSET = uStack_c0;
    puStack_b8 = (undefined1 *)0x74a76a;
    puStack_ac = local_74 + 0x70;
    FUN_00404cfc(0,uStack_c0,local_74 + 0x70);
    goto LAB_0074a9bc;
  }
  if (*(char *)(local_20 + 4) == '\0') {
    *in_FS_OFFSET = uStack_c0;
    puStack_b8 = (undefined1 *)0x74a785;
    puStack_ac = local_74 + 0x70;
    FUN_00404cfc(0,uStack_c0,local_74 + 0x70);
    goto LAB_0074a9bc;
  }
  puStack_b8 = local_74 + 0x70;
  puStack_ac = local_74 + 0x70;
  iVar4 = FUN_00406858(*(undefined4 *)(param_1 + 0xa4));
  puVar3 = puStack_b8;
  uVar6 = iVar4 == *(int *)PTR_DAT_007869e0;
  if (*(int *)PTR_DAT_007869e0 <= iVar4) {
    *in_FS_OFFSET = uStack_c0;
    puStack_b8 = (undefined1 *)0x74a7ac;
    FUN_00404cfc(0,uStack_c0,puVar3);
    goto LAB_0074a9bc;
  }
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCTimeOpenLand_0074aa78,
               s_https___nc__s_qq_com_cgi_bin_cgi_0074aa2c);
  local_6c = 0;
  local_68 = 0;
  local_64 = 0;
  local_60 = 0;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0x53),local_74,&local_c,1);
  FUN_00405b74(&local_78,local_c);
  FUN_005e5b04(local_78,&local_10);
  (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_0074aa8c,&local_7c);
  FUN_00405cb0(local_7c,&DAT_0074aa9c);
  if (!(bool)uVar6) goto LAB_0074a983;
  uVar5 = (**(code **)(*local_10 + 0x34))(local_10,u_res_timemoney_0074aaa4);
  local_14 = (**(code **)(*local_10 + 0x34))(local_10,u_res_timeenergy_0074aac4);
  local_1c = (**(code **)(*local_10 + 0x34))(local_10,u_res_level_0074aae8);
  (**(code **)(*local_10 + 0x4c))(local_10,u_res_ID_0074ab00,&local_80);
  FUN_00405564(&local_18,local_80);
  puVar3 = puStack_b8;
  uVar1 = (uint)(*(uint *)(param_1 + 0x38) < uVar5);
  uVar2 = *(int *)(param_1 + 0x3c) - ((int)uVar5 >> 0x1f);
  if (uVar2 == uVar1) {
    if (899 < *(uint *)(param_1 + 0x38) - uVar5) {
LAB_0074a8b0:
      if ((local_1c <= *(int *)(param_1 + 0x84)) &&
         (uVar6 = *(int *)(param_1 + 0x98) == local_14, local_14 <= *(int *)(param_1 + 0x98))) {
        FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCTimeOpenLand_0074aa78,
                     s_https___nc__s_qq_com_cgi_bin_cgi_0074ab18);
        FUN_006ebda4(param_1,CONCAT22(extraout_var_00,0x53),local_74,&local_c,1);
        FUN_00405b74(&local_84,local_c);
        FUN_005e5b04(local_84,&local_10);
        (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_0074aa8c,&local_88);
        FUN_00405cb0(local_88,&DAT_0074aa9c);
        if ((bool)uVar6) {
          local_5 = 1;
          FUN_0040d0a8(uVar5,&local_90);
          FUN_0040565c(&local_8c,4);
          FUN_006d28f8(PTR_DAT_006cc754,local_8c,0xff);
          FUN_00746094(param_1);
        }
      }
LAB_0074a983:
      puVar3 = puStack_ac;
      *in_FS_OFFSET = uStack_c0;
      *in_FS_OFFSET = uStack_b4;
      puStack_ac = &DAT_0074a9b4;
      puStack_b0 = (undefined1 *)0x74a9ac;
      FUN_004043ac(local_20,uStack_b4,puVar3);
      return;
    }
  }
  else if (-1 < (int)(uVar2 - uVar1)) goto LAB_0074a8b0;
  *in_FS_OFFSET = uStack_c0;
  puStack_b8 = (undefined1 *)0x74a8ab;
  FUN_00404cfc(0,uStack_c0,puVar3);
LAB_0074a9bc:
  puVar3 = puStack_a0;
  *in_FS_OFFSET = uStack_a8;
  puStack_a0 = &LAB_0074aa17;
  puStack_a4 = (undefined1 *)0x74a9d9;
  FUN_00405300(&local_90,2,puVar3);
  puStack_a4 = (undefined1 *)0x74a9e9;
  FUN_00405a00(&local_88,5);
  puStack_a4 = (undefined1 *)0x74a9f7;
  FUN_00405f08(local_74,PTR_DAT_006cc4e0);
  puStack_a4 = (undefined1 *)0x74a9ff;
  FUN_004052dc(&local_18);
  puStack_a4 = (undefined1 *)0x74aa07;
  FUN_00407300(&local_10);
  puStack_a4 = (undefined1 *)0x74aa0f;
  FUN_004052dc(&local_c);
  return;
}

