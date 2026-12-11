// rea decompile_all
// name: FUN_007258a0
// address: 0x7258a0
// body: available
// range: 0x7258a0-0x725aec inclusive
// range: 0x725af7-0x725b70 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7258fb (push 0x725b71 followed by fs-segment stack chaining); handler 0x725b71 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72590d (push 0x725aed followed by fs-segment stack chaining); handler 0x725aed lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_007258a0(undefined4 param_1,int param_2,int param_3)

{
  int iVar1;
  undefined1 *puVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar4;
  undefined4 *puVar5;
  undefined4 uStack_c8;
  undefined1 *puStack_c4;
  undefined1 *puStack_c0;
  undefined4 local_bc;
  undefined1 *puStack_b8;
  undefined1 *puStack_b4;
  undefined4 local_a4 [2];
  undefined4 local_9c;
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined1 local_84;
  int local_80;
  undefined1 local_7c;
  undefined4 *local_78;
  undefined1 local_74;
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
  int *local_14;
  undefined4 local_10;
  undefined1 local_9;
  undefined4 local_8;
  
  local_70 = 0;
  local_8c = 0;
  local_98 = 0;
  local_9c = 0;
  local_90 = 0;
  local_94 = 0;
  local_6c = 0;
  local_68 = 0;
  local_10 = 0;
  local_14 = (int *)0x0;
  puStack_b4 = (undefined1 *)0x7258f0;
  local_8 = param_2;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_b8 = &LAB_00725b71;
  local_bc = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_bc;
  local_9 = 0;
  puStack_c4 = &LAB_00725aed;
  uStack_c8 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_c8;
  uVar4 = param_3 == 0;
  if (param_3 < 1) {
    *in_FS_OFFSET = uStack_c8;
    puStack_c0 = local_64 + 0x60;
    puStack_b4 = local_64 + 0x60;
  }
  else {
    local_5c = 0;
    local_58 = 0;
    local_54 = 0;
    local_50 = 0;
    puStack_c0 = local_64 + 0x60;
    puStack_b4 = local_64 + 0x60;
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCMPBuySeed_00725bd0,
                 s_http___nc_qzone_qq_com_cgi_bin_m_00725b8c);
    local_40 = local_8 >> 0x1f;
    local_44 = local_8;
    iVar3 = param_3 >> 0x1f;
    local_2c = param_3;
    local_28 = iVar3;
    FUN_006ebda4(param_1,CONCAT22((short)(param_3 >> 0x1f),0x76),local_64,&local_10,1);
    FUN_00405b74(&local_68,local_10);
    FUN_005e5b04(local_68,&local_14);
    (**(code **)(*local_14 + 0x4c))(local_14,u_ecode_00725be0,&local_6c);
    FUN_00405cb0(local_6c,&DAT_00725bf0);
    if ((bool)uVar4) {
      local_9 = 1;
      puVar5 = &local_70;
      FUN_0040d0a8(local_8,&local_94);
      FUN_004055a4(&local_94,s__name_00725bfc);
      FUN_00405b74(&local_90,local_94);
      (**(code **)(**(int **)PTR_DAT_00786550 + 0x4c))
                (*(int **)PTR_DAT_00786550,local_90,&local_8c,puVar5);
      local_88 = local_8c;
      local_84 = 0xf;
      local_7c = 0;
      local_80 = param_3;
      FUN_0040d0a8(local_8,&local_9c);
      FUN_004055a4(&local_9c,s__saleCouponPrice_00725c0c);
      FUN_00405b74(&local_98,local_9c);
      iVar1 = **(int **)PTR_DAT_00786550;
      (**(code **)(iVar1 + 0x34))(*(int **)PTR_DAT_00786550,local_98,iVar1,param_3,iVar3);
      local_a4[0] = FUN_004063fc();
      local_78 = local_a4;
      local_74 = 0x10;
      FUN_0040e878(&DAT_00725c28,&local_88,2,puVar5);
      FUN_006d28f8(PTR_DAT_006cc754,local_70,0xff);
    }
    else {
      iVar3 = FUN_004058e0(&DAT_00725c4c,local_10);
      if (0 < iVar3) {
        FUN_006d28f8(PTR_DAT_006cc754,local_10,0);
        FUN_006d28f8(PTR_DAT_006cc754,&DAT_00725c5c,0xff);
        FUN_0072bc60(param_1,1);
      }
    }
    puVar2 = puStack_c0;
    *in_FS_OFFSET = uStack_c8;
    puStack_c0 = (undefined1 *)0x725aff;
    FUN_00407300(&local_14,uStack_c8,puVar2);
  }
  puVar2 = puStack_b4;
  *in_FS_OFFSET = local_bc;
  puStack_b4 = &LAB_00725b78;
  puStack_b8 = (undefined1 *)0x725b17;
  FUN_004052dc(&local_9c,local_bc,puVar2);
  puStack_b8 = (undefined1 *)0x725b22;
  FUN_004059e8(&local_98);
  puStack_b8 = (undefined1 *)0x725b2d;
  FUN_004052dc(&local_94);
  puStack_b8 = (undefined1 *)0x725b3d;
  FUN_00405a00(&local_90,2);
  puStack_b8 = (undefined1 *)0x725b45;
  FUN_004052dc(&local_70);
  puStack_b8 = (undefined1 *)0x725b52;
  FUN_00405a00(&local_6c,2);
  puStack_b8 = (undefined1 *)0x725b60;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_b8 = (undefined1 *)0x725b68;
  FUN_00407300(&local_14);
  puStack_b8 = (undefined1 *)0x725b70;
  FUN_004052dc(&local_10);
  return;
}

