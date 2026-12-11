// rea decompile_all
// name: FUN_007473a8
// address: 0x7473a8
// body: available
// range: 0x7473a8-0x747599 inclusive
// range: 0x7475a4-0x7475f1 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7473e7 (push 0x7475f2 followed by fs-segment stack chaining); handler 0x7475f2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x747401 (push 0x74759a followed by fs-segment stack chaining); handler 0x74759a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_007473a8(int param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  int iVar2;
  undefined1 *puVar3;
  undefined4 uVar4;
  undefined2 extraout_var;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar5;
  undefined4 uStack_a4;
  undefined1 *puStack_a0;
  undefined1 *puStack_9c;
  undefined4 local_98;
  undefined1 *puStack_94;
  undefined1 *puStack_90;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined1 local_6c [8];
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  int local_4c;
  int local_48;
  undefined4 local_44;
  undefined4 local_40;
  int local_34;
  int local_30;
  undefined4 local_1c;
  undefined4 local_18;
  int local_14;
  int *local_10;
  undefined4 local_c;
  undefined1 local_5;
  
  local_80 = 0;
  local_7c = 0;
  local_78 = 0;
  local_70 = 0;
  local_74 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_90 = (undefined1 *)0x7473dc;
  FUN_00405e38(local_6c,PTR_DAT_006cc4e0);
  puStack_94 = &LAB_007475f2;
  local_98 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_98;
  local_5 = 0;
  puStack_90 = local_6c + 0x68;
  if (param_3 < 1) goto LAB_007475ac;
  puStack_a0 = &LAB_0074759a;
  uStack_a4 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_a4;
  puStack_9c = local_6c + 0x68;
  puStack_90 = local_6c + 0x68;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCTimeBuySeed_00747648,
               s_https___nc__s_qq_com_cgi_bin_exc_0074760c);
  local_64 = 0;
  local_60 = 0;
  local_5c = 0;
  local_58 = 0;
  local_14 = FUN_006c27f8(*(undefined4 *)PTR_DAT_00787630,param_2);
  if (local_14 == 0) {
    FUN_0040d0a8(param_2,&local_74);
    FUN_004055e8(&local_70,&LAB_00747660,local_74);
    FUN_006d28f8(PTR_DAT_006cc754,local_70,0xff);
    *in_FS_OFFSET = uStack_a4;
    goto LAB_007475ac;
  }
  local_4c = *(int *)(local_14 + 4);
  local_48 = local_4c >> 0x1f;
  iVar1 = *(int *)(local_14 + 8);
  iVar2 = *(int *)(local_14 + 0xc);
  local_18 = *(undefined4 *)(local_14 + 0x28);
  local_1c = FUN_00406420(*(undefined4 *)(param_1 + 0x38),*(undefined4 *)(param_1 + 0x3c));
  uVar4 = FUN_0043da8c(iVar1 - iVar2,param_3);
  local_34 = FUN_0043da8c(uVar4,local_1c);
  local_30 = local_34 >> 0x1f;
  uVar5 = -1 < local_34;
  if ((bool)uVar5) {
    uVar5 = local_34 == 0;
    if (!(bool)uVar5) {
LAB_00747520:
      local_44 = 1;
      local_40 = 0;
      FUN_006ebda4(param_1,CONCAT22((short)(local_34 >> 0x1f),0x55),local_6c,&local_c,1);
      FUN_00405b74(&local_7c,local_c);
      FUN_005e5b04(local_7c,&local_10);
      (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_007476bc,&local_80);
      FUN_00405cb0(local_80,&DAT_007476cc);
      if ((bool)uVar5) {
        local_5 = 1;
        FUN_006d2aac(PTR_DAT_006cc754,CONCAT22(extraout_var,0x55),local_6c,local_10);
      }
      puVar3 = puStack_9c;
      *in_FS_OFFSET = uStack_a4;
      puStack_9c = (undefined1 *)0x7475ac;
      FUN_00407300(&local_10,uStack_a4,puVar3);
      goto LAB_007475ac;
    }
  }
  else if (0 < local_30) goto LAB_00747520;
  FUN_0040565c(&local_78,3);
  FUN_006d28f8(PTR_DAT_006cc754,local_78,0xff);
  *in_FS_OFFSET = uStack_a4;
LAB_007475ac:
  puVar3 = puStack_90;
  *in_FS_OFFSET = local_98;
  puStack_90 = &LAB_007475f9;
  puStack_94 = (undefined1 *)0x7475c6;
  FUN_00405a00(&local_80,2,puVar3);
  puStack_94 = (undefined1 *)0x7475d3;
  FUN_00405300(&local_78,3);
  puStack_94 = (undefined1 *)0x7475e1;
  FUN_00405f08(local_6c,PTR_DAT_006cc4e0);
  puStack_94 = (undefined1 *)0x7475e9;
  FUN_00407300(&local_10);
  puStack_94 = (undefined1 *)0x7475f1;
  FUN_004052dc(&local_c);
  return;
}

