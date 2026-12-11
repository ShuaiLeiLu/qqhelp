// rea decompile_all
// name: FUN_00747164
// address: 0x747164
// body: available
// range: 0x747164-0x7472d7 inclusive
// range: 0x7472e2-0x747322 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74719b (push 0x747323 followed by fs-segment stack chaining); handler 0x747323 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7471ba (push 0x7472d8 followed by fs-segment stack chaining); handler 0x7472d8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00747164(undefined4 param_1,int param_2,int param_3)

{
  undefined1 *puVar1;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar2;
  undefined4 uStack_98;
  undefined1 *puStack_94;
  undefined1 *puStack_90;
  undefined4 local_8c;
  undefined1 *puStack_88;
  undefined1 *puStack_84;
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
  int local_1c;
  int local_18;
  int *local_14;
  undefined4 local_10;
  undefined1 local_9;
  undefined4 local_8;
  
  local_74 = 0;
  local_70 = 0;
  local_10 = 0;
  local_14 = (int *)0x0;
  puStack_84 = (undefined1 *)0x747190;
  local_8 = param_2;
  FUN_00405e38(local_6c,PTR_DAT_006cc4e0);
  puStack_88 = &LAB_00747323;
  local_8c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_8c;
  local_9 = 0;
  local_1c = 0;
  puStack_84 = local_6c + 0x68;
  if (0 < param_3) {
    puStack_94 = &LAB_007472d8;
    uStack_98 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_98;
    puStack_90 = local_6c + 0x68;
    puStack_84 = local_6c + 0x68;
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCTimeSellCrop_00747380,
                 s_https___nc__s_qq_com_cgi_bin_cgi_0074733c);
    local_64 = 0;
    local_60 = 0;
    local_5c = 0;
    local_58 = 0;
    local_44 = 1;
    local_40 = 0;
    if (999 < param_3) {
      local_1c = param_3 + -999;
      param_3 = 999;
    }
    local_30 = param_3 >> 0x1f;
    local_48 = local_8 >> 0x1f;
    local_4c = local_8;
    local_34 = param_3;
    local_18 = FUN_007087d8(param_1,local_8);
    if ((local_18 == 0) || (uVar2 = *(int *)(local_18 + 8) == 0, *(int *)(local_18 + 8) < 1)) {
      *in_FS_OFFSET = uStack_98;
    }
    else {
      FUN_006ebda4(param_1,CONCAT22(extraout_var,0x54),local_6c,&local_10,1);
      FUN_00405b74(&local_70,local_10);
      FUN_005e5b04(local_70,&local_14);
      (**(code **)(*local_14 + 0x4c))(local_14,u_ecode_00747394,&local_74);
      FUN_00405cb0(local_74,&DAT_007473a4);
      if ((bool)uVar2) {
        local_9 = 1;
        FUN_006d2aac(PTR_DAT_006cc754,CONCAT22(extraout_var_00,0x54),local_6c,local_14);
      }
      puVar1 = puStack_90;
      if (local_1c < 1) {
        *in_FS_OFFSET = uStack_98;
        puStack_90 = (undefined1 *)0x7472ea;
        FUN_00407300(&local_14,uStack_98,puVar1);
      }
      else {
        FUN_00747164(param_1,local_8,local_1c);
        *in_FS_OFFSET = uStack_98;
      }
    }
  }
  puVar1 = puStack_84;
  *in_FS_OFFSET = local_8c;
  puStack_84 = &LAB_0074732a;
  puStack_88 = (undefined1 *)0x747304;
  FUN_00405a00(&local_74,2,puVar1);
  puStack_88 = (undefined1 *)0x747312;
  FUN_00405f08(local_6c,PTR_DAT_006cc4e0);
  puStack_88 = (undefined1 *)0x74731a;
  FUN_00407300(&local_14);
  puStack_88 = (undefined1 *)0x747322;
  FUN_004052dc(&local_10);
  return;
}

