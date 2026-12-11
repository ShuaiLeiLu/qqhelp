// rea decompile_all
// name: FUN_006ba868
// address: 0x6ba868
// body: available
// range: 0x6ba868-0x6baa53 inclusive
// range: 0x6baa5e-0x6baac0 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ba8bc (push 0x6baac1 followed by fs-segment stack chaining); handler 0x6baac1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ba8ce (push 0x6baa54 followed by fs-segment stack chaining); handler 0x6baa54 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006ba868(undefined4 param_1,undefined4 *param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,int param_6,int param_7,undefined4 param_8)

{
  undefined1 *puVar1;
  int iVar2;
  int extraout_EDX;
  int *in_FS_OFFSET;
  undefined1 uVar3;
  undefined4 *puVar4;
  int iStack_a0;
  undefined1 *puStack_9c;
  undefined1 *puStack_98;
  undefined1 *puStack_94;
  undefined1 *puStack_90;
  undefined1 *puStack_8c;
  undefined4 local_7c;
  undefined4 local_78;
  undefined1 local_74;
  undefined4 *local_70;
  undefined1 local_6c;
  undefined4 local_68;
  undefined1 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined1 local_54 [8];
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_38;
  int local_34;
  undefined4 local_30;
  int local_2c;
  undefined4 local_24;
  int *local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined1 local_d;
  undefined4 local_c;
  undefined4 local_8;
  
  local_7c = 0;
  local_60 = 0;
  local_5c = 0;
  local_58 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = (int *)0x0;
  puStack_8c = (undefined1 *)0x6ba89b;
  local_c = param_3;
  local_8 = param_2;
  FUN_0040578c(param_2);
  puStack_8c = (undefined1 *)0x6ba8a3;
  FUN_0040578c(local_c);
  puStack_8c = (undefined1 *)0x6ba8b1;
  FUN_00405e38(local_54,PTR_DAT_006cc510);
  puStack_90 = &LAB_006baac1;
  puStack_94 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_94;
  local_d = 0;
  puStack_9c = &LAB_006baa54;
  iStack_a0 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_a0;
  puStack_98 = local_54 + 0x50;
  puStack_8c = local_54 + 0x50;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_MCHBookExchange_006bab14,
               s_http___mc_qzone_qq_com_cgi_bin_c_006baadc);
  local_4c = 0;
  local_48 = 0;
  local_44 = 0;
  local_40 = 0;
  local_38 = param_5;
  local_34 = param_6;
  local_30 = param_8;
  local_2c = param_7;
  local_24 = param_4;
  uVar3 = param_6 == 1;
  if ((bool)uVar3) {
    FUN_00405374(&local_18,&DAT_006bab2c);
  }
  else {
    uVar3 = param_6 == 2;
    if ((bool)uVar3) {
      FUN_00405374(&local_18,&DAT_006bab3c);
    }
  }
  puVar4 = &local_14;
  FUN_0069a0c4(param_1,0x53,local_54,puVar4,1);
  FUN_00405b74(&local_58,local_14);
  FUN_005e5b04(local_58,&local_1c);
  (**(code **)(*local_1c + 0x4c))(local_1c,u_ecode_006bab48,&local_5c);
  FUN_00405cb0(local_5c,&DAT_006bab58);
  if (!(bool)uVar3) {
    FUN_0040565c(&local_7c,7);
    FUN_006e23a0(PTR_DAT_006cc7a8,local_7c,0);
    puVar4 = local_8;
    FUN_006bc24c(param_1,param_8,param_7 + -1,local_8,param_6);
    goto LAB_006baa4a;
  }
  local_d = 1;
  local_78 = local_18;
  local_74 = 0xb;
  local_70 = local_8;
  local_6c = 0xb;
  local_68 = local_c;
  local_64 = 0xb;
  FUN_0040e878(&DAT_006bab64,&local_78,2,&local_60);
  FUN_006e23a0(PTR_DAT_006cc7a8,local_60,0xff);
  iVar2 = (**(code **)(*local_1c + 0x34))(local_1c,u_free_cnt_006bab84);
  if (extraout_EDX == 0) {
    if (iVar2 != 0) {
LAB_006ba9f0:
      FUN_006ba69c(param_1);
    }
  }
  else if (0 < extraout_EDX) goto LAB_006ba9f0;
  FUN_006a3384(param_1);
LAB_006baa4a:
  iVar2 = iStack_a0;
  *in_FS_OFFSET = (int)puVar4;
  iStack_a0 = 0x6baa66;
  FUN_00407300(&local_1c,puVar4,iVar2);
  puVar1 = puStack_94;
  *in_FS_OFFSET = (int)puStack_9c;
  puStack_94 = &LAB_006baac8;
  puStack_98 = (undefined1 *)0x6baa7b;
  FUN_004052dc(&local_7c,puStack_9c,puVar1);
  puStack_98 = (undefined1 *)0x6baa83;
  FUN_004052dc(&local_60);
  puStack_98 = (undefined1 *)0x6baa90;
  FUN_00405a00(&local_5c,2);
  puStack_98 = (undefined1 *)0x6baa9e;
  FUN_00405f08(local_54,PTR_DAT_006cc510);
  puStack_98 = (undefined1 *)0x6baaa6;
  FUN_00407300(&local_1c);
  puStack_98 = (undefined1 *)0x6baab3;
  FUN_00405300(&local_18,2);
  puStack_98 = (undefined1 *)0x6baac0;
  FUN_00405300(&local_c,2);
  return;
}

