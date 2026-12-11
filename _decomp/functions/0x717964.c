// rea decompile_all
// name: FUN_00717964
// address: 0x717964
// body: available
// range: 0x717964-0x717ddc inclusive
// range: 0x717de7-0x717f0e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x71799a (push 0x717f0f followed by fs-segment stack chaining); handler 0x717f0f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7179ac (push 0x717ddd followed by fs-segment stack chaining); handler 0x717ddd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x00717a65) */
/* WARNING: Removing unreachable block (ram,0x00717a56) */

void FUN_00717964(undefined4 param_1,undefined *param_2,undefined4 param_3,int param_4)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  undefined2 extraout_var;
  int *unaff_EBX;
  int iVar5;
  int *in_FS_OFFSET;
  undefined1 uVar6;
  undefined4 local_ec;
  undefined1 local_e8;
  undefined4 local_e4;
  undefined4 local_e0;
  undefined1 local_dc;
  uint local_d8;
  undefined1 local_d4;
  undefined4 local_d0;
  int *local_cc;
  undefined1 *local_c8;
  undefined4 local_c4;
  undefined4 local_c0;
  undefined4 local_bc;
  int *local_b8;
  undefined1 *local_b4;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined4 local_a8;
  int *local_a4;
  undefined1 *local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  undefined4 local_94;
  int *local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  int *local_7c;
  int *local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined1 local_6c [8];
  undefined4 local_64;
  undefined4 local_60;
  undefined *local_5c;
  undefined4 local_58;
  undefined4 uStack_54;
  undefined *puStack_50;
  undefined *local_4c;
  undefined1 *local_48;
  undefined4 *local_44;
  undefined4 *local_40;
  undefined4 uStack_3c;
  int iStack_38;
  int local_34;
  undefined4 local_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_14 = 0x1c;
  do {
    local_c = 0;
    local_14 = local_14 - 1;
  } while (local_14 != 0);
  LOCK();
  UNLOCK();
  puStack_24 = (undefined1 *)0x71798f;
  local_8 = local_14;
  FUN_00405e38(local_6c,PTR_DAT_006cc4e0);
  puStack_28 = &LAB_00717f0f;
  puStack_2c = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_2c;
  local_8 = local_8 & 0xffffff;
  uVar6 = 1;
  iStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_38;
  local_64 = 0;
  local_60 = 0;
  local_5c = (undefined *)0x0;
  local_58 = 0;
  local_48 = (undefined1 *)((int)param_2 >> 0x1f);
  local_34 = 0;
  local_30 = 0;
  local_40 = (undefined4 *)(param_4 >> 0x1f);
  local_44 = (undefined4 *)param_4;
  uStack_3c = 0x7179fd;
  local_4c = param_2;
  puStack_24 = local_6c + 0x68;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCFishGet_00717f70,
               s_http___nc_qzone_qq_com_cgi_bin_c_00717f30);
  uStack_3c = 1;
  local_40 = &local_c;
  local_44 = (undefined4 *)0x717a11;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0xc1),local_6c);
  local_44 = (undefined4 *)0x717a1c;
  FUN_00405b74(&local_70,local_c);
  local_44 = (undefined4 *)0x717a27;
  FUN_005e5b04(local_70,local_6c + 0x54);
  local_44 = (undefined4 *)0x717a37;
  (**(code **)(*unaff_EBX + 0x4c))(unaff_EBX,u_ecode_00717f80,&local_74);
  local_44 = (undefined4 *)0x717a44;
  FUN_00405cb0(local_74,&DAT_00717f90);
  if ((bool)uVar6) {
    local_8 = CONCAT13(1,(undefined3)local_8);
    local_44 = (undefined4 *)0x717a7f;
    iVar2 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,&PTR_DAT_00717fb8);
    iVar2 = *(int *)(iVar2 + 8);
    if (-1 < iVar2 + -1) {
      iVar5 = 0;
      do {
        local_44 = (undefined4 *)0x717a9b;
        uVar3 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,&PTR_DAT_00717fb8);
        local_44 = (undefined4 *)0x717aa5;
        FUN_005ecadc(uVar3,iVar5,&local_78);
        local_44 = (undefined4 *)0x717ab2;
        iVar4 = (**(code **)(*local_78 + 0x34))(local_78,u_type_00717fc4);
        if (iVar4 == 6) {
          local_44 = (undefined4 *)0x717c3c;
          FUN_004055e8(&local_b0,local_14,&DAT_00718024);
          local_44 = (undefined4 *)0x717c4d;
          FUN_00405b74(&local_ac,local_b0);
          local_44 = (undefined4 *)local_ac;
          local_48 = (undefined1 *)0x717c60;
          uVar3 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,&PTR_DAT_00717fb8);
          local_48 = (undefined1 *)0x717c6d;
          FUN_005ecadc(uVar3,iVar5,&local_b8);
          local_48 = (undefined1 *)0x717c83;
          (**(code **)(*local_b8 + 0x4c))(local_b8,&DAT_00717ffc,&local_b4);
          local_48 = local_b4;
          local_4c = &DAT_00718008;
          puStack_50 = (undefined *)0x717c9e;
          FUN_00405c68(&local_a8,3);
          local_44 = (undefined4 *)0x717cac;
          FUN_00405564(&local_14,local_a8);
        }
        else if (iVar4 == 0x1e) {
          local_44 = (undefined4 *)0x717bb4;
          FUN_004055e8(&local_9c,local_14,&DAT_00718014);
          local_44 = (undefined4 *)0x717bc5;
          FUN_00405b74(&local_98,local_9c);
          local_44 = (undefined4 *)local_98;
          local_48 = (undefined1 *)0x717bd8;
          uVar3 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,&PTR_DAT_00717fb8);
          local_48 = (undefined1 *)0x717be5;
          FUN_005ecadc(uVar3,iVar5,&local_a4);
          local_48 = (undefined1 *)0x717bfb;
          (**(code **)(*local_a4 + 0x4c))(local_a4,&DAT_00717ffc,&local_a0);
          local_48 = local_a0;
          local_4c = &DAT_00718008;
          puStack_50 = (undefined *)0x717c16;
          FUN_00405c68(&local_94,3);
          local_44 = (undefined4 *)0x717c24;
          FUN_00405564(&local_14,local_94);
        }
        else if (iVar4 == 0x27) {
          local_44 = (undefined4 *)0x717cc4;
          FUN_004055e8(&local_c4,local_14,&DAT_00718034);
          local_44 = (undefined4 *)0x717cd5;
          FUN_00405b74(&local_c0,local_c4);
          local_44 = (undefined4 *)local_c0;
          local_48 = (undefined1 *)0x717ce8;
          uVar3 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,&PTR_DAT_00717fb8);
          local_48 = (undefined1 *)0x717cf5;
          FUN_005ecadc(uVar3,iVar5,&local_cc);
          local_48 = (undefined1 *)0x717d0b;
          (**(code **)(*local_cc + 0x4c))(local_cc,&DAT_00717ffc,&local_c8);
          local_48 = local_c8;
          local_4c = &DAT_00718008;
          puStack_50 = (undefined *)0x717d26;
          FUN_00405c68(&local_bc,3);
          local_44 = (undefined4 *)0x717d34;
          FUN_00405564(&local_14,local_bc);
        }
        else if (iVar4 == 0x59) {
          local_44 = (undefined4 *)0x717ae3;
          uVar3 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,&PTR_DAT_00717fb8);
          local_44 = (undefined4 *)0x717aed;
          FUN_005ecadc(uVar3,iVar5,&local_7c);
          local_44 = (undefined4 *)0x717afa;
          uVar3 = (**(code **)(*local_7c + 0x34))(local_7c,&DAT_00717fd4);
          local_44 = (undefined4 *)0x717b08;
          iVar4 = FUN_006c2724(*(undefined4 *)PTR_DAT_00787630,uVar3);
          if (iVar4 != 0) {
            local_44 = (undefined4 *)local_14;
            local_48 = &LAB_00717fe4;
            local_4c = *(undefined **)(iVar4 + 4);
            puStack_50 = &DAT_00717ff4;
            uStack_54 = 0x717b38;
            FUN_0040565c(&local_88,4);
            uStack_54 = 0x717b46;
            FUN_00405b74(&local_84,local_88);
            uStack_54 = local_84;
            local_58 = 0x717b56;
            uVar3 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,&PTR_DAT_00717fb8);
            local_58 = 0x717b63;
            FUN_005ecadc(uVar3,iVar5,&local_90);
            local_58 = 0x717b79;
            (**(code **)(*local_90 + 0x4c))(local_90,&DAT_00717ffc,&local_8c);
            local_58 = local_8c;
            local_5c = &DAT_00718008;
            local_60 = 0x717b91;
            FUN_00405c68(&local_80,3);
            local_44 = (undefined4 *)0x717b9c;
            FUN_00405564(&local_14,local_80);
          }
        }
        iVar5 = iVar5 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
    if (local_14 == 0) {
      local_44 = &local_e4;
      local_ec = local_10;
      local_e8 = 0xb;
      local_48 = (undefined1 *)0x717dbe;
      FUN_0040e878(&LAB_00718060,&local_ec,0);
      local_44 = (undefined4 *)0x717dd3;
      FUN_006d28f8(PTR_DAT_006cc754,local_e4,0xff);
    }
    else {
      local_44 = &local_d0;
      local_e0 = local_10;
      local_dc = 0xb;
      local_d8 = local_14;
      local_d4 = 0xb;
      local_48 = (undefined1 *)0x717d7e;
      FUN_0040e878(&LAB_00718044,&local_e0,1);
      local_44 = (undefined4 *)0x717d93;
      FUN_006d28f8(PTR_DAT_006cc754,local_d0,0xff);
    }
  }
  puVar1 = puStack_2c;
  *in_FS_OFFSET = (int)local_40;
  *in_FS_OFFSET = local_34;
  puStack_2c = &LAB_00717f19;
  local_30 = 0x717dff;
  FUN_004052dc(&local_e4,local_34,puVar1);
  local_30 = 0x717e0a;
  FUN_004052dc(&local_d0);
  local_30 = 0x717e15;
  FUN_00407300(&local_cc);
  local_30 = 0x717e20;
  FUN_004059e8(&local_c8);
  local_30 = 0x717e2b;
  FUN_004052dc(&local_c4);
  local_30 = 0x717e3b;
  FUN_00405a00(&local_c0,2);
  local_30 = 0x717e46;
  FUN_00407300(&local_b8);
  local_30 = 0x717e51;
  FUN_004059e8(&local_b4);
  local_30 = 0x717e5c;
  FUN_004052dc(&local_b0);
  local_30 = 0x717e6c;
  FUN_00405a00(&local_ac,2);
  local_30 = 0x717e77;
  FUN_00407300(&local_a4);
  local_30 = 0x717e82;
  FUN_004059e8(&local_a0);
  local_30 = 0x717e8d;
  FUN_004052dc(&local_9c);
  local_30 = 0x717e9d;
  FUN_00405a00(&local_98,2);
  local_30 = 0x717ea8;
  FUN_00407300(&local_90);
  local_30 = 0x717eb3;
  FUN_004059e8(&local_8c);
  local_30 = 0x717ebe;
  FUN_004052dc(&local_88);
  local_30 = 0x717ecb;
  FUN_00405a00(&local_84,2);
  local_30 = 0x717ede;
  FUN_00405f54(&local_7c,PTR_DAT_005e53f8,2);
  local_30 = 0x717eeb;
  FUN_00405a00(&local_74,2);
  local_30 = 0x717ef9;
  FUN_00405f08(local_6c,PTR_DAT_006cc4e0);
  local_30 = 0x717f01;
  FUN_00407300(local_6c + 0x54);
  local_30 = 0x717f0e;
  FUN_00405300(&local_14,3);
  return;
}

