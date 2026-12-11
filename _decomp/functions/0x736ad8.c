// rea decompile_all
// name: FUN_00736ad8
// address: 0x736ad8
// body: available
// range: 0x736ad8-0x736e05 inclusive
// range: 0x736e10-0x736ec1 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x736b0e (push 0x736ec2 followed by fs-segment stack chaining); handler 0x736ec2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x736b20 (push 0x736e06 followed by fs-segment stack chaining); handler 0x736e06 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00736ad8(int param_1,undefined1 *param_2,undefined4 param_3,undefined4 param_4,uint param_5
                 )

{
  undefined1 *puVar1;
  uint uVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int extraout_EDX;
  int *unaff_ESI;
  uint *in_FS_OFFSET;
  undefined1 uVar6;
  undefined4 local_e0 [2];
  undefined4 local_d8;
  undefined4 local_d4;
  undefined4 local_d0;
  undefined1 local_cc;
  undefined1 local_c4;
  uint local_c0;
  undefined1 local_bc;
  undefined4 *local_b8;
  undefined1 local_b4;
  undefined4 local_b0;
  undefined1 local_ac;
  undefined4 local_a8;
  undefined1 local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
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
  undefined4 uStack_50;
  undefined1 *local_4c;
  int local_48;
  int local_44;
  undefined4 *local_40;
  undefined4 *puStack_3c;
  undefined4 uStack_38;
  uint local_34;
  undefined1 *local_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 uStack_20;
  undefined4 local_10;
  undefined4 uStack_c;
  undefined4 local_8;
  
  iVar5 = 0x1b;
  do {
    uStack_c = 0;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  LOCK();
  UNLOCK();
  uStack_20 = (undefined1 *)0x736b03;
  local_8 = param_2;
  FUN_00405e38(local_6c,PTR_DAT_006cc4e0);
  puStack_24 = &LAB_00736ec2;
  puStack_28 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (uint)&puStack_28;
  uStack_c = uStack_c & 0xffffff;
  uVar6 = 1;
  local_30 = &LAB_00736e06;
  local_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (uint)&local_34;
  local_64 = 0;
  local_60 = 0;
  local_5c = 0;
  local_58 = 0;
  uStack_38 = 0x736b55;
  puStack_2c = local_6c + 0x68;
  uStack_20 = local_6c + 0x68;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCMPAddFood_00736f24,
               s_http___nc_qzone_qq_com_cgi_bin_m_00736ee0);
  local_48 = (int)local_8 >> 0x1f;
  local_4c = local_8;
  local_44 = 0;
  local_34 = param_5;
  uStack_38 = 1;
  puStack_3c = &local_10;
  local_40 = (undefined4 *)0x736b86;
  local_30 = (undefined1 *)((int)param_5 >> 0x1f);
  FUN_006ebda4(param_1,CONCAT22((short)((int)param_5 >> 0x1f),0x74),local_6c);
  local_40 = (undefined4 *)0x736b91;
  FUN_00405b74(&local_70,local_10);
  local_40 = (undefined4 *)0x736b9c;
  FUN_005e5b04(local_70,local_6c + 0x54);
  local_40 = (undefined4 *)0x736bac;
  (**(code **)(*unaff_ESI + 0x4c))(unaff_ESI,u_ecode_00736f34,&local_74);
  local_40 = (undefined4 *)0x736bb9;
  FUN_00405cb0(local_74,&DAT_00736f44);
  if ((bool)uVar6) {
    uStack_c = CONCAT13(1,(undefined3)uStack_c);
    local_40 = (undefined4 *)0x736bcd;
    iVar5 = FUN_00735650(param_1,local_8);
    local_40 = (undefined4 *)0x736bda;
    FUN_0040d0a8(0,&local_7c);
    local_40 = (undefined4 *)0x736be7;
    FUN_004055a4(&local_7c,s__crop_num_00736f50);
    local_40 = (undefined4 *)0x736bf2;
    FUN_00405b74(&local_78,local_7c);
    local_40 = (undefined4 *)0x736c00;
    uVar2 = (**(code **)(**(int **)(param_1 + 0x310) + 0x34))(*(int **)(param_1 + 0x310),local_78);
    local_44 = uVar2 - param_5;
    local_40 = (undefined4 *)((extraout_EDX - ((int)param_5 >> 0x1f)) - (uint)(uVar2 < param_5));
    local_48 = 0x736c1b;
    FUN_0040d0a8(0,&local_84);
    local_48 = 0x736c28;
    FUN_004055a4(&local_84,s__crop_num_00736f50);
    local_48 = 0x736c33;
    FUN_00405b74(&local_80,local_84);
    local_48 = 0x736c41;
    uVar3 = (**(code **)(**(int **)(param_1 + 0x310) + 0x38))(*(int **)(param_1 + 0x310),local_80);
    local_48 = CONCAT31((int3)((uint)uVar3 >> 8),DAT_00736f5c);
    local_4c = local_6c + 0x58;
    uStack_50 = 0x736c58;
    FUN_0040d0a8(0,&local_94);
    uStack_50 = 0x736c68;
    FUN_004055a4(&local_94,s__name_00736f68);
    uStack_50 = 0x736c79;
    FUN_00405b74(&local_90,local_94);
    uStack_50 = 0x736c91;
    (**(code **)(**(int **)PTR_DAT_00786550 + 0x4c))(*(int **)PTR_DAT_00786550,local_90,&local_8c);
    uStack_50 = 0x736ca2;
    FUN_00405564(&local_88,local_8c);
    uStack_50 = 0x736cb7;
    FUN_00413aa4(local_88,&DAT_00736f88,&DAT_00736f78);
    uStack_50 = 0x736cc4;
    FUN_0040d0a8(0,&local_9c);
    uStack_50 = 0x736cd4;
    FUN_004055a4(&local_9c,s__croptype_00736f98);
    uStack_50 = 0x736ce5;
    FUN_00405b74(&local_98,local_9c);
    uStack_50 = 0x736cf7;
    iVar4 = (**(code **)(**(int **)PTR_DAT_00786550 + 0x34))(*(int **)PTR_DAT_00786550,local_98);
    if (iVar4 == 2) {
      local_40 = (undefined4 *)0x736d0d;
      uVar3 = (**(code **)(*unaff_ESI + 0x34))(unaff_ESI,u_leftPhysical_00736fa8);
      *(undefined4 *)(iVar5 + 0x14) = uVar3;
      local_40 = &local_a0;
      local_d0 = *(undefined4 *)(iVar5 + 0x10);
      local_cc = 0xb;
      local_c4 = 0xb;
      local_c0 = param_5;
      local_bc = 0;
      local_44 = 0x736d5a;
      FUN_0040d0a8(0,&local_d8);
      local_44 = 0x736d6a;
      FUN_004055a4(&local_d8,s__addNum_00736fcc);
      local_44 = 0x736d7b;
      FUN_00405b74(&local_d4,local_d8);
      local_44 = 0x736d8d;
      local_e0[0] = (**(code **)(**(int **)PTR_DAT_00786550 + 0x34))
                              (*(int **)PTR_DAT_00786550,local_d4);
      local_b8 = local_e0;
      local_b4 = 0x10;
      local_b0 = *(undefined4 *)(iVar5 + 0x14);
      local_ac = 0;
      local_a8 = *(undefined4 *)(iVar5 + 0x18);
      local_a4 = 0;
      local_44 = 0x736de7;
      FUN_0040e878(&LAB_00736fdc,&local_d0,5);
      local_40 = (undefined4 *)0x736dfc;
      FUN_006d28f8(PTR_DAT_006cc754,local_a0,0xff);
    }
  }
  uVar2 = local_34;
  *in_FS_OFFSET = (uint)puStack_3c;
  local_34 = 0x736e18;
  FUN_00407300(local_6c + 0x54,puStack_3c,uVar2);
  puVar1 = puStack_28;
  *in_FS_OFFSET = (uint)local_30;
  puStack_28 = &LAB_00736ecc;
  puStack_2c = (undefined1 *)0x736e30;
  FUN_004052dc(&local_d8,local_30,puVar1);
  puStack_2c = (undefined1 *)0x736e3b;
  FUN_004059e8(&local_d4);
  puStack_2c = (undefined1 *)0x736e4b;
  FUN_00405300(&local_a0,2);
  puStack_2c = (undefined1 *)0x736e56;
  FUN_004059e8(&local_98);
  puStack_2c = (undefined1 *)0x736e61;
  FUN_004052dc(&local_94);
  puStack_2c = (undefined1 *)0x736e71;
  FUN_00405a00(&local_90,2);
  puStack_2c = (undefined1 *)0x736e81;
  FUN_00405300(&local_88,2);
  puStack_2c = (undefined1 *)0x736e89;
  FUN_004059e8(&local_80);
  puStack_2c = (undefined1 *)0x736e91;
  FUN_004052dc(&local_7c);
  puStack_2c = (undefined1 *)0x736e9e;
  FUN_00405a00(&local_78,3);
  puStack_2c = (undefined1 *)0x736eac;
  FUN_00405f08(local_6c,PTR_DAT_006cc4e0);
  puStack_2c = (undefined1 *)0x736eb4;
  FUN_00407300(local_6c + 0x54);
  puStack_2c = (undefined1 *)0x736ec1;
  FUN_00405300(local_6c + 0x58,2);
  return;
}

