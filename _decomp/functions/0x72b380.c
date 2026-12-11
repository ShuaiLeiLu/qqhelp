// rea decompile_all
// name: FUN_0072b380
// address: 0x72b380
// body: available
// range: 0x72b380-0x72b640 inclusive
// range: 0x72b64b-0x72b71c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72b3ad (push 0x72b71d followed by fs-segment stack chaining); handler 0x72b71d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72b3bb (push 0x72b641 followed by fs-segment stack chaining); handler 0x72b641 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0072b380(int param_1)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  undefined2 extraout_var;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  int *unaff_EBX;
  int iVar4;
  int *in_FS_OFFSET;
  undefined1 uVar5;
  undefined4 local_ac;
  undefined4 local_a8;
  int *local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  int *local_94;
  undefined4 local_90;
  undefined4 local_8c;
  int *local_88;
  int *local_84;
  undefined4 local_80;
  int *local_7c;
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
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 uStack_3c;
  undefined4 *puStack_38;
  undefined4 uStack_34;
  int iStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  iVar3 = 0x15;
  do {
    local_8 = 0;
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  puStack_1c = (undefined1 *)0x72b3a2;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_20 = &LAB_0072b71d;
  puStack_24 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_24;
  uVar5 = 1;
  puStack_2c = &LAB_0072b641;
  iStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_30;
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  local_44 = 0;
  local_40 = 0;
  uStack_34 = 0x72b3fe;
  puStack_28 = local_64 + 0x60;
  puStack_1c = local_64 + 0x60;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCMPCrop_0072b778,
               s_http___nc_qzone_qq_com_cgi_bin_m_0072b738);
  uStack_34 = 1;
  puStack_38 = &local_c;
  uStack_3c = 0x72b412;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0x80),local_64);
  uStack_3c = 0x72b41d;
  FUN_00405b74(&local_68,local_c);
  uStack_3c = 0x72b428;
  FUN_005e5b04(local_68,local_64 + 0x54);
  uStack_3c = 0x72b438;
  (**(code **)(*unaff_EBX + 0x4c))(unaff_EBX,u_ecode_0072b788,&local_6c);
  uStack_3c = 0x72b445;
  FUN_00405cb0(local_6c,&DAT_0072b798);
  if ((bool)uVar5) {
    uStack_3c = 0x72b458;
    FUN_005e5b04(&DAT_0072b7a0,&local_70);
    uStack_3c = 0x72b466;
    FUN_00407318(param_1 + 0x310,local_70);
    uStack_3c = 0x72b473;
    FUN_005e5b04(&DAT_0072b7a0,&local_74);
    uStack_3c = 0x72b481;
    FUN_00407318(param_1 + 0x314,local_74);
    uStack_3c = 0x72b491;
    (**(code **)(*unaff_EBX + 0x24))(unaff_EBX,u_crop_0072b7ac,&local_7c);
    uStack_3c = 0x72b49f;
    (**(code **)(*local_7c + 0xb0))(local_7c,&local_78);
    uStack_3c = 0x72b4ad;
    FUN_00407318(param_1 + 0x314,local_78);
    uStack_3c = 0x72b4ba;
    iVar3 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_crop_0072b7ac);
    iVar3 = *(int *)(iVar3 + 8);
    if (-1 < iVar3 + -1) {
      iVar4 = 0;
      do {
        uStack_3c = 0x72b4d9;
        uVar2 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_crop_0072b7ac);
        uStack_3c = 0x72b4e3;
        FUN_005ecadc(uVar2,iVar4,&local_84);
        uStack_3c = 0x72b4f3;
        (**(code **)(*local_84 + 0x4c))(local_84,u_crop_id_0072b7bc,&local_80);
        uStack_3c = 0x72b4fe;
        FUN_00405564(&local_8,local_80);
        uStack_3c = 0x72b50b;
        uVar2 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_crop_0072b7ac);
        uStack_3c = 0x72b518;
        FUN_005ecadc(uVar2,iVar4,&local_88);
        uStack_3c = 0x72b528;
        local_40 = (**(code **)(*local_88 + 0x34))(local_88,u_crop_num_0072b7d0);
        local_44 = 0x72b53d;
        uStack_3c = extraout_EDX;
        FUN_004055e8(&local_90,local_8,s__crop_num_0072b7ec);
        local_44 = 0x72b54e;
        FUN_00405b74(&local_8c,local_90);
        local_44 = 0x72b55f;
        (**(code **)(**(int **)(param_1 + 0x310) + 0x38))(*(int **)(param_1 + 0x310),local_8c);
        local_44 = 0x72b56c;
        uVar2 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_crop_0072b7ac);
        local_44 = 0x72b579;
        FUN_005ecadc(uVar2,iVar4,&local_94);
        local_44 = 0x72b589;
        uStack_48 = (**(code **)(*local_94 + 0x34))(local_94,u_seed_num_0072b7fc);
        uStack_4c = 0x72b59e;
        local_44 = extraout_EDX_00;
        FUN_004055e8(&local_9c,local_8,s__seed_num_0072b818);
        uStack_4c = 0x72b5af;
        FUN_00405b74(&local_98,local_9c);
        uStack_4c = 0x72b5c0;
        (**(code **)(**(int **)(param_1 + 0x310) + 0x38))(*(int **)(param_1 + 0x310),local_98);
        uStack_4c = 0x72b5cd;
        uVar2 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_crop_0072b7ac);
        uStack_4c = 0x72b5da;
        FUN_005ecadc(uVar2,iVar4,&local_a4);
        uStack_4c = 0x72b5f0;
        (**(code **)(*local_a4 + 0x4c))(local_a4,u_name_0072b828,&local_a0);
        uStack_4c = local_a0;
        local_50 = 0x72b60a;
        FUN_004055e8(&local_ac,local_8,s__name_0072b83c);
        local_50 = 0x72b61b;
        FUN_00405b74(&local_a8,local_ac);
        uVar2 = uStack_4c;
        uStack_4c = 0x72b62d;
        (**(code **)(**(int **)(param_1 + 0x310) + 0x50))(*(int **)(param_1 + 0x310),local_a8,uVar2)
        ;
        iVar4 = iVar4 + 1;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
    }
  }
  puVar1 = puStack_24;
  *in_FS_OFFSET = (int)puStack_38;
  *in_FS_OFFSET = (int)puStack_2c;
  puStack_24 = &LAB_0072b727;
  puStack_28 = (undefined1 *)0x72b663;
  FUN_004052dc(&local_ac,puStack_2c,puVar1);
  puStack_28 = (undefined1 *)0x72b66e;
  FUN_004059e8(&local_a8);
  puStack_28 = (undefined1 *)0x72b679;
  FUN_00407300(&local_a4);
  puStack_28 = (undefined1 *)0x72b684;
  FUN_004059e8(&local_a0);
  puStack_28 = (undefined1 *)0x72b68f;
  FUN_004052dc(&local_9c);
  puStack_28 = (undefined1 *)0x72b69a;
  FUN_004059e8(&local_98);
  puStack_28 = (undefined1 *)0x72b6a5;
  FUN_00407300(&local_94);
  puStack_28 = (undefined1 *)0x72b6b0;
  FUN_004052dc(&local_90);
  puStack_28 = (undefined1 *)0x72b6bb;
  FUN_004059e8(&local_8c);
  puStack_28 = (undefined1 *)0x72b6d1;
  FUN_00405f54(&local_88,PTR_DAT_005e53f8,2);
  puStack_28 = (undefined1 *)0x72b6d9;
  FUN_004059e8(&local_80);
  puStack_28 = (undefined1 *)0x72b6ec;
  FUN_00405f54(&local_7c,PTR_DAT_005e53f8,4);
  puStack_28 = (undefined1 *)0x72b6f9;
  FUN_00405a00(&local_6c,2);
  puStack_28 = (undefined1 *)0x72b707;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_28 = (undefined1 *)0x72b70f;
  FUN_00407300(local_64 + 0x54);
  puStack_28 = (undefined1 *)0x72b71c;
  FUN_00405300(&local_c,2);
  return;
}

