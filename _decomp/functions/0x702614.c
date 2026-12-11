// rea decompile_all
// name: FUN_00702614
// address: 0x702614
// body: available
// range: 0x702614-0x70283d inclusive
// range: 0x702848-0x702898 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x702656 (push 0x702899 followed by fs-segment stack chaining); handler 0x702899 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x702668 (push 0x70283e followed by fs-segment stack chaining); handler 0x70283e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00702614(int param_1,int param_2,int param_3)

{
  undefined1 *puVar1;
  int iVar2;
  undefined2 extraout_var;
  int extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_a0;
  undefined1 *puStack_9c;
  undefined1 *puStack_98;
  undefined4 local_94;
  undefined1 *puStack_90;
  undefined1 *puStack_8c;
  undefined4 local_7c;
  undefined4 local_78;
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
  int local_2c;
  int local_28;
  int local_14;
  int *local_10;
  undefined4 local_c;
  undefined1 local_5;
  
  local_6c = 0;
  local_70 = 0;
  local_74 = 0;
  local_78 = 0;
  local_7c = 0;
  local_68 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_8c = (undefined1 *)0x70264b;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_90 = &LAB_00702899;
  local_94 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_94;
  local_5 = 0;
  puStack_9c = &LAB_0070283e;
  uStack_a0 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_a0;
  if (param_3 == 0) {
    *in_FS_OFFSET = uStack_a0;
    puStack_98 = local_64 + 0x60;
    puStack_8c = local_64 + 0x60;
  }
  else {
    puStack_98 = local_64 + 0x60;
    puStack_8c = local_64 + 0x60;
    iVar2 = FUN_006c2724(*(undefined4 *)PTR_DAT_00787630,param_2);
    if (*(char *)(iVar2 + 100) == '\0') {
      FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_BuyFish_007028ec,
                   s_http___farm_qzone_qq_com_cgi_bin_007028b4);
      local_14 = FUN_006c2724(*(undefined4 *)PTR_DAT_00787630,param_2);
      if ((0x62 < param_2 - 1U) ||
         ((local_14 != 0 && (*(int *)(param_1 + 100) < *(int *)(local_14 + 8))))) {
        param_2 = 2;
      }
      local_40 = param_2 >> 0x1f;
      local_28 = param_3 >> 0x1f;
      local_5c = 0;
      local_58 = 0;
      local_54 = 0;
      local_50 = 0;
      local_44 = param_2;
      local_2c = param_3;
      FUN_006ebda4(param_1,CONCAT22((short)(param_3 >> 0x1f),0xf7),local_64,&local_c,1);
      iVar2 = FUN_004058e0(&DAT_007028fc,local_c);
      if (0 < iVar2) {
        FUN_007029d0(param_1,param_2);
        FUN_006ebda4(param_1,CONCAT22(extraout_var,0xf7),local_64,&local_c,1);
      }
      FUN_00405b74(&local_68,local_c);
      FUN_005e5b04(local_68,&local_10);
      iVar2 = (**(code **)(*local_10 + 0x34))(local_10,u_code_00702908);
      if ((extraout_EDX == 0) && (iVar2 == 1)) {
        (**(code **)(*local_10 + 0x4c))(local_10,u_name_0070292c,&local_74,&DAT_00702918);
        (**(code **)(*local_10 + 0x4c))(local_10,&DAT_00702948,&local_78,&DAT_0070293c,local_74);
        (**(code **)(*local_10 + 0x4c))(local_10,u_money_00702964,&local_7c,&DAT_00702954,local_78);
        FUN_00405c68(&local_70,6);
        FUN_00405564(&local_6c,local_70);
        FUN_006d28f8(PTR_DAT_006cc754,local_6c,0xff);
        local_5 = 1;
      }
      else {
        iVar2 = FUN_004058e0(&DAT_00702978,local_c);
        if (0 < iVar2) {
          FUN_006d28f8(PTR_DAT_006cc754,&DAT_0070298c,0xff);
          FUN_0072bc60(param_1,1);
          local_5 = 0;
        }
      }
      puVar1 = puStack_98;
      *in_FS_OFFSET = uStack_a0;
      puStack_98 = (undefined1 *)0x702850;
      FUN_00407300(&local_10,uStack_a0,puVar1);
    }
    else {
      FUN_0070aee4(param_1,param_2,param_3);
      *in_FS_OFFSET = uStack_a0;
    }
  }
  puVar1 = puStack_8c;
  *in_FS_OFFSET = local_94;
  puStack_8c = &LAB_007028a0;
  puStack_90 = (undefined1 *)0x70286a;
  FUN_00405a00(&local_7c,4,puVar1);
  puStack_90 = (undefined1 *)0x702872;
  FUN_004052dc(&local_6c);
  puStack_90 = (undefined1 *)0x70287a;
  FUN_004059e8(&local_68);
  puStack_90 = (undefined1 *)0x702888;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_90 = (undefined1 *)0x702890;
  FUN_00407300(&local_10);
  puStack_90 = (undefined1 *)0x702898;
  FUN_004052dc(&local_c);
  return;
}

