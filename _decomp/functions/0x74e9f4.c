// rea decompile_all
// name: FUN_0074e9f4
// address: 0x74e9f4
// body: available
// range: 0x74e9f4-0x74eafb inclusive
// range: 0x74eb06-0x74eff9 inclusive
// range: 0x74f026-0x74f71d inclusive
// range: 0x74f756-0x74f91e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74ea1f (push 0x74f91f followed by fs-segment stack chaining); handler 0x74f91f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74ea31 (push 0x74eafc followed by fs-segment stack chaining); handler 0x74eafc lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74eb39 (push 0x74f74f followed by fs-segment stack chaining); handler 0x74f74f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74eb47 (push 0x74f72f followed by fs-segment stack chaining); handler 0x74f72f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74eb87 (push 0x74f71e followed by fs-segment stack chaining); handler 0x74f71e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0074e9f4(int param_1,int *param_2)

{
  int *piVar1;
  int *piVar2;
  undefined1 *puVar3;
  char cVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  int extraout_EDX_03;
  int iVar9;
  uint *in_FS_OFFSET;
  int *local_14c;
  int *local_148;
  int *local_144;
  int *local_140;
  int *local_13c;
  undefined4 local_138;
  undefined4 local_134;
  undefined4 local_130;
  undefined4 local_12c;
  undefined4 local_128;
  undefined4 local_124;
  undefined4 local_120;
  undefined4 local_11c;
  undefined4 local_118;
  undefined4 local_114;
  undefined4 local_110;
  undefined4 local_10c;
  undefined4 local_108;
  undefined4 local_104;
  int *local_100;
  int *local_fc;
  undefined4 local_f8;
  undefined4 local_f4;
  int *local_f0;
  int *local_ec;
  int *local_e8;
  undefined4 local_e4;
  undefined4 local_e0;
  undefined4 local_dc;
  int *local_d8;
  undefined1 *local_d4;
  undefined4 local_d0;
  int *local_cc;
  int *local_c8;
  undefined4 local_c4;
  undefined4 local_c0;
  int *local_bc;
  int *local_b8;
  undefined4 local_b4;
  int *local_b0;
  int *local_ac;
  int *local_a8;
  int *local_a4;
  int *local_a0;
  int *local_9c;
  int *local_98;
  int *local_94;
  int *local_90;
  int *local_8c;
  int *local_88;
  int *local_84;
  int *local_80;
  int *local_7c;
  int *local_78;
  int *local_74;
  int *local_70;
  int *local_6c;
  int *local_68;
  undefined4 local_64;
  int *local_60;
  undefined1 *local_5c;
  undefined4 local_58;
  undefined *local_54;
  undefined1 *local_50;
  int *local_4c;
  uint local_48;
  int *local_44;
  int *local_40;
  undefined4 uStack_3c;
  undefined1 *local_38;
  undefined1 *local_34;
  uint local_30;
  undefined1 *local_2c;
  undefined1 *local_28;
  uint local_24;
  undefined1 *local_20;
  undefined1 *local_1c;
  int iVar10;
  int *local_c;
  undefined4 local_8;
  
  iVar8 = 0x29;
  do {
    iVar8 = iVar8 + -1;
  } while (iVar8 != 0);
  local_1c = (undefined1 *)0x74ea14;
  local_c = param_2;
  local_8 = param_1;
  FUN_00407374(param_2);
  local_20 = &LAB_0074f91f;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = (uint)&local_24;
  local_2c = &LAB_0074eafc;
  local_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = (uint)&local_30;
  local_34 = (undefined1 *)0x74ea41;
  local_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_1c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_005e5b04(&DAT_0074f938,&local_54);
  local_34 = (undefined1 *)0x74ea51;
  FUN_00407318(local_8 + 0x690,local_54);
  local_34 = (undefined1 *)0x74ea5f;
  (**(code **)(*local_c + 0xb0))(local_c,&local_58);
  local_34 = (undefined1 *)0x74ea75;
  (**(code **)(**(int **)(local_8 + 0x690) + 0x28))
            (*(int **)(local_8 + 0x690),u_task_0074f944,local_58);
  local_34 = (undefined1 *)0x74ea80;
  iVar8 = (**(code **)(*local_c + 0x90))();
  if (-1 < (int)(*(undefined1 **)(iVar8 + 8) + -1)) {
    iVar9 = 0;
    local_50 = *(undefined1 **)(iVar8 + 8);
    do {
      local_34 = (undefined1 *)0x74ea99;
      uVar5 = (**(code **)(*local_c + 0x90))();
      local_34 = (undefined1 *)0x74eaa3;
      FUN_005ecadc(uVar5,iVar9,&local_60);
      local_34 = (undefined1 *)0x74eab1;
      (**(code **)(*local_60 + 0xb0))(local_60,&local_5c);
      local_34 = local_5c;
      local_38 = (undefined1 *)0x74eac0;
      uVar5 = (**(code **)(*local_c + 0x90))();
      local_38 = (undefined1 *)0x74eaca;
      FUN_005ecadc(uVar5,iVar9,&local_68);
      local_38 = (undefined1 *)0x74eada;
      (**(code **)(*local_68 + 0x4c))(local_68,u_npcid_0074f954,&local_64);
      puVar3 = local_34;
      local_34 = (undefined1 *)0x74eaec;
      (**(code **)(**(int **)(local_8 + 0x690) + 0x28))(*(int **)(local_8 + 0x690),local_64,puVar3);
      iVar9 = iVar9 + 1;
      local_50 = local_50 + -1;
    } while (local_50 != (undefined1 *)0x0);
  }
  puVar3 = local_28;
  *in_FS_OFFSET = local_30;
  if ((*(char *)(local_8 + 0x140) != '\0') || (*(char *)(local_8 + 0x196) == '\0')) {
    *in_FS_OFFSET = local_24;
    local_1c = &LAB_0074f929;
    local_20 = (undefined1 *)0x74f779;
    FUN_00405f54(&local_14c,PTR_DAT_005e53f8,5);
    local_20 = (undefined1 *)0x74f784;
    FUN_004052dc(&local_138);
    local_20 = (undefined1 *)0x74f78f;
    FUN_004059e8(&local_134);
    local_20 = (undefined1 *)0x74f79a;
    FUN_004052dc(&local_130);
    local_20 = (undefined1 *)0x74f7a5;
    FUN_004059e8(&local_12c);
    local_20 = (undefined1 *)0x74f7b0;
    FUN_004052dc(&local_128);
    local_20 = (undefined1 *)0x74f7bb;
    FUN_004059e8(&local_124);
    local_20 = (undefined1 *)0x74f7c6;
    FUN_004052dc(&local_120);
    local_20 = (undefined1 *)0x74f7d1;
    FUN_004059e8(&local_11c);
    local_20 = (undefined1 *)0x74f7dc;
    FUN_004052dc(&local_118);
    local_20 = (undefined1 *)0x74f7e7;
    FUN_004059e8(&local_114);
    local_20 = (undefined1 *)0x74f7f2;
    FUN_004052dc(&local_110);
    local_20 = (undefined1 *)0x74f7fd;
    FUN_004059e8(&local_10c);
    local_20 = (undefined1 *)0x74f80d;
    FUN_00405300(&local_108,2);
    local_20 = (undefined1 *)0x74f823;
    FUN_00405f54(&local_100,PTR_DAT_005e53f8,2);
    local_20 = (undefined1 *)0x74f82e;
    FUN_004059e8(&local_f8);
    local_20 = (undefined1 *)0x74f839;
    FUN_004052dc(&local_f4);
    local_20 = (undefined1 *)0x74f84f;
    FUN_00405f54(&local_f0,PTR_DAT_005e53f8,3);
    local_20 = (undefined1 *)0x74f85a;
    FUN_004059e8(&local_e4);
    local_20 = (undefined1 *)0x74f865;
    FUN_004052dc(&local_e0);
    local_20 = (undefined1 *)0x74f870;
    FUN_004059e8(&local_dc);
    local_20 = (undefined1 *)0x74f87b;
    FUN_00407300(&local_d8);
    local_20 = (undefined1 *)0x74f88b;
    FUN_00405300(&local_d4,2);
    local_20 = (undefined1 *)0x74f8a1;
    FUN_00405f54(&local_cc,PTR_DAT_005e53f8,2);
    local_20 = (undefined1 *)0x74f8ac;
    FUN_004059e8(&local_c4);
    local_20 = (undefined1 *)0x74f8b7;
    FUN_004052dc(&local_c0);
    local_20 = (undefined1 *)0x74f8cd;
    FUN_00405f54(&local_bc,PTR_DAT_005e53f8,2);
    local_20 = (undefined1 *)0x74f8d8;
    FUN_004059e8(&local_b4);
    local_20 = (undefined1 *)0x74f8ee;
    FUN_00405f54(&local_b0,PTR_DAT_005e53f8,0x13);
    local_20 = (undefined1 *)0x74f8f6;
    FUN_004059e8(&local_64);
    local_20 = (undefined1 *)0x74f909;
    FUN_00405f54(&local_60,PTR_DAT_005e53f8,4);
    local_20 = (undefined1 *)0x74f916;
    FUN_00405300(&local_38,2);
    local_20 = (undefined1 *)0x74f91e;
    FUN_00407300(&local_c);
    return;
  }
  local_28 = (undefined1 *)0x74eb2b;
  local_4c = (int *)FUN_006ebd64(local_8,local_30,puVar3);
  local_2c = &LAB_0074f74f;
  local_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = (uint)&local_30;
  local_38 = &LAB_0074f72f;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = (uint)&uStack_3c;
  local_40 = (int *)0x74eb56;
  local_34 = (undefined1 *)((int)register0x00000010 + -4);
  local_28 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_0040437c(PTR_PTR_00426744,1);
  local_40 = (int *)0x74eb65;
  local_44 = (int *)FUN_0040437c(PTR_PTR_00426744,1);
  piVar1 = local_40;
  local_40 = (int *)0x74eb72;
  FUN_0042b26c(piVar1,0x2c);
  local_40 = (int *)0x74eb7c;
  FUN_0042b26c(local_44,0x5f);
  local_44 = (int *)&LAB_0074f71e;
  local_48 = *in_FS_OFFSET;
  *in_FS_OFFSET = (uint)&local_48;
  local_40 = (int *)((int)register0x00000010 + -4);
  if (*(char *)(local_8 + 0x680) != '\0') {
    local_4c = (int *)0x74ebb0;
    local_40 = (int *)((int)register0x00000010 + -4);
    (**(code **)(**(int **)(local_8 + 0x690) + 0x24))
              (*(int **)(local_8 + 0x690),u_task_0074f944,&local_6c);
    local_4c = (int *)0x74ebbb;
    iVar8 = (**(code **)(*local_6c + 0x90))();
    if (-1 < (int)(*(undefined1 **)(iVar8 + 8) + -1)) {
      iVar9 = 0;
      local_50 = *(undefined1 **)(iVar8 + 8);
      do {
        local_4c = (int *)0x74ebe3;
        (**(code **)(**(int **)(local_8 + 0x690) + 0x24))
                  (*(int **)(local_8 + 0x690),u_task_0074f944,&local_74);
        local_4c = (int *)0x74ebee;
        uVar5 = (**(code **)(*local_74 + 0x90))();
        local_4c = (int *)0x74ebf8;
        FUN_005ecadc(uVar5,iVar9,&local_70);
        local_4c = (int *)0x74ec05;
        iVar8 = (**(code **)(*local_70 + 0x34))(local_70,u_tasktype_0074f964);
        local_4c = (int *)0x74ec1e;
        (**(code **)(**(int **)(local_8 + 0x690) + 0x24))
                  (*(int **)(local_8 + 0x690),u_task_0074f944,&local_7c);
        local_4c = (int *)0x74ec29;
        uVar5 = (**(code **)(*local_7c + 0x90))();
        local_4c = (int *)0x74ec33;
        FUN_005ecadc(uVar5,iVar9,&local_78);
        local_4c = (int *)0x74ec40;
        local_1c = (undefined1 *)(**(code **)(*local_78 + 0x34))(local_78,u_npcid_0074f954);
        local_4c = (int *)0x74ec59;
        (**(code **)(**(int **)(local_8 + 0x690) + 0x24))
                  (*(int **)(local_8 + 0x690),u_task_0074f944,&local_84);
        local_4c = (int *)0x74ec64;
        uVar5 = (**(code **)(*local_84 + 0x90))();
        local_4c = (int *)0x74ec6e;
        FUN_005ecadc(uVar5,iVar9,&local_80);
        local_4c = (int *)0x74ec7b;
        local_30 = (**(code **)(*local_80 + 0x34))(local_80,u_npctype_0074f97c);
        if ((iVar8 == 0) && (local_30 != 1)) {
          local_4c = (int *)0x74ec95;
          FUN_0074d00c(local_8,local_1c);
        }
        iVar9 = iVar9 + 1;
        local_50 = local_50 + -1;
      } while (local_50 != (undefined1 *)0x0);
    }
  }
  local_4c = (int *)0x74ecb8;
  (**(code **)(**(int **)(local_8 + 0x690) + 0x24))
            (*(int **)(local_8 + 0x690),u_task_0074f944,&local_88);
  local_4c = (int *)0x74ecc6;
  iVar8 = (**(code **)(*local_88 + 0x90))();
  if (-1 < (int)(*(undefined1 **)(iVar8 + 8) + -1)) {
    iVar9 = 0;
    local_50 = *(undefined1 **)(iVar8 + 8);
    do {
      local_4c = (int *)0x74ecf1;
      (**(code **)(**(int **)(local_8 + 0x690) + 0x24))
                (*(int **)(local_8 + 0x690),u_task_0074f944,&local_90);
      local_4c = (int *)0x74ecff;
      uVar5 = (**(code **)(*local_90 + 0x90))();
      local_4c = (int *)0x74ed0c;
      FUN_005ecadc(uVar5,iVar9,&local_8c);
      local_4c = (int *)0x74ed1c;
      uVar5 = (**(code **)(*local_8c + 0x34))(local_8c,u_tasktype_0074f964);
      local_4c = (int *)0x74ed38;
      (**(code **)(**(int **)(local_8 + 0x690) + 0x24))
                (*(int **)(local_8 + 0x690),u_task_0074f944,&local_98);
      local_4c = (int *)0x74ed46;
      uVar6 = (**(code **)(*local_98 + 0x90))();
      local_4c = (int *)0x74ed53;
      FUN_005ecadc(uVar6,iVar9,&local_94);
      local_4c = (int *)0x74ed63;
      local_30 = (**(code **)(*local_94 + 0x34))(local_94,u_npctype_0074f97c);
      local_4c = (int *)0x74ed7f;
      (**(code **)(**(int **)(local_8 + 0x690) + 0x24))
                (*(int **)(local_8 + 0x690),u_task_0074f944,&local_a0);
      local_4c = (int *)0x74ed8d;
      uVar6 = (**(code **)(*local_a0 + 0x90))();
      local_4c = (int *)0x74ed9a;
      FUN_005ecadc(uVar6,iVar9,&local_9c);
      local_4c = (int *)0x74edaa;
      local_1c = (undefined1 *)(**(code **)(*local_9c + 0x34))(local_9c,u_npcid_0074f954);
      local_4c = (int *)0x74edc6;
      (**(code **)(**(int **)(local_8 + 0x690) + 0x24))
                (*(int **)(local_8 + 0x690),u_task_0074f944,&local_a8);
      local_4c = (int *)0x74edd4;
      uVar6 = (**(code **)(*local_a8 + 0x90))();
      local_4c = (int *)0x74ede1;
      FUN_005ecadc(uVar6,iVar9,&local_a4);
      local_4c = (int *)0x74edf1;
      local_24 = (**(code **)(*local_a4 + 0x34))(local_a4,u_taskcurnum_0074f990);
      local_4c = (int *)0x74ee0d;
      (**(code **)(**(int **)(local_8 + 0x690) + 0x24))
                (*(int **)(local_8 + 0x690),u_task_0074f944,&local_b0);
      local_4c = (int *)0x74ee1b;
      uVar6 = (**(code **)(*local_b0 + 0x90))();
      local_4c = (int *)0x74ee28;
      FUN_005ecadc(uVar6,iVar9,&local_ac);
      local_4c = (int *)0x74ee38;
      local_28 = (undefined1 *)(**(code **)(*local_ac + 0x34))(local_ac,u_totalnum_0074f9ac);
      local_4c = (int *)0x74ee54;
      (**(code **)(**(int **)(local_8 + 0x690) + 0x24))
                (*(int **)(local_8 + 0x690),u_task_0074f944,&local_bc);
      local_4c = (int *)0x74ee62;
      uVar6 = (**(code **)(*local_bc + 0x90))();
      local_4c = (int *)0x74ee6f;
      FUN_005ecadc(uVar6,iVar9,&local_b8);
      local_4c = (int *)0x74ee85;
      (**(code **)(*local_b8 + 0x4c))(local_b8,u_desc_0074f9c4,&local_b4);
      local_4c = (int *)0x74ee93;
      FUN_00405564(&local_38,local_b4);
      local_4c = (int *)0x74eeac;
      (**(code **)(**(int **)(local_8 + 0x690) + 0x24))
                (*(int **)(local_8 + 0x690),u_task_0074f944,&local_cc);
      local_4c = (int *)0x74eeba;
      uVar6 = (**(code **)(*local_cc + 0x90))();
      local_4c = (int *)0x74eec7;
      FUN_005ecadc(uVar6,iVar9,&local_c8);
      local_4c = (int *)0x74eedd;
      (**(code **)(*local_c8 + 0x4c))(local_c8,u_reward_0074f9d4,&local_c4);
      local_4c = (int *)0x74eeee;
      FUN_00405564(&local_c0,local_c4);
      local_4c = (int *)0x74eefc;
      FUN_0042b0d4(local_40,local_c0);
      local_4c = (int *)0x74ef04;
      FUN_004052dc(&local_34);
      local_4c = (int *)0x74ef0c;
      iVar8 = (**(code **)(*local_40 + 0x14))();
      if (-1 < iVar8 + -1) {
        iVar10 = 0;
        do {
          local_4c = (int *)0x74ef2c;
          (**(code **)(*local_40 + 0xc))(local_40,iVar10,&local_d0);
          local_4c = (int *)0x74ef3a;
          FUN_0042b0d4(local_44,local_d0);
          local_4c = (int *)local_34;
          local_50 = (undefined1 *)0x74ef45;
          iVar7 = (**(code **)(*local_44 + 0x14))();
          local_50 = (undefined1 *)0x74ef56;
          (**(code **)(*local_44 + 0xc))(local_44,iVar7 + -1,&local_d4);
          local_50 = local_d4;
          local_54 = &DAT_0074f9ec;
          local_58 = 0x74ef6e;
          FUN_0040565c(&local_34,3);
          iVar10 = iVar10 + 1;
          iVar8 = iVar8 + -1;
        } while (iVar8 != 0);
      }
      local_4c = (int *)0x74ef82;
      FUN_0040d0a8(local_1c,&local_e0);
      local_4c = (int *)0x74ef93;
      FUN_00405b74(&local_dc,local_e0);
      local_4c = (int *)0x74efad;
      (**(code **)(**(int **)(local_8 + 0x690) + 0x24))
                (*(int **)(local_8 + 0x690),local_dc,&local_d8);
      local_4c = local_d8;
      local_50 = (undefined1 *)0x74efc2;
      FUN_00405b74(&local_e4,local_34);
      piVar1 = local_4c;
      iVar8 = *local_4c;
      local_4c = (int *)0x74efd3;
      (**(code **)(iVar8 + 0x50))(piVar1,u_rewardstr_0074f9f4,local_e4);
      if (((int)local_24 < (int)local_28) || ((int)local_24 < 1)) {
        cVar4 = false;
      }
      else {
        cVar4 = true;
      }
      switch(uVar5) {
      case 0:
        local_4c = (int *)0x74f030;
        iVar8 = FUN_0074ffbc(local_8,0);
        if (0 < iVar8) {
          if (*(int *)(local_8 + 0x684) == 0) {
            if (local_30 == 1) {
              local_4c = (int *)0x74f065;
              uVar5 = FUN_0074ffbc(local_8,local_1c);
              local_4c = (int *)0x74f072;
              FUN_0074d330(local_8,local_1c,uVar5);
              *(int *)(local_8 + 0x684) = *(int *)(local_8 + 0x684) + 1;
              *(undefined1 *)(local_8 + 0x6b0) = 0;
            }
            else {
              local_4c = (int *)0x74f055;
              FUN_0074d00c(local_8,local_1c);
            }
          }
          else if (local_30 == 1) {
            local_4c = (int *)0x74f09b;
            iVar8 = FUN_0074ffbc(local_8,local_1c);
            if (iVar8 == 0) {
              local_4c = (int *)0x74f0b3;
              FUN_006d28f8(PTR_DAT_006cc754,&DAT_0074fa10,0xff);
            }
            else {
              local_4c = (int *)0x74f0c5;
              FUN_0074d330(local_8,local_1c,iVar8);
            }
          }
          else {
            uStack_3c = uStack_3c & 0xffffff;
            local_4c = (int *)0x74f0e7;
            (**(code **)(**(int **)(local_8 + 0x690) + 0x24))
                      (*(int **)(local_8 + 0x690),u_task_0074f944,&local_e8);
            local_4c = (int *)0x74f0f5;
            iVar8 = (**(code **)(*local_e8 + 0x90))();
            iVar8 = *(int *)(iVar8 + 8) + -1;
            if (iVar9 <= iVar8) {
              iVar10 = (iVar8 - iVar9) + 1;
              iVar8 = iVar9;
              do {
                local_4c = (int *)0x74f11a;
                (**(code **)(**(int **)(local_8 + 0x690) + 0x24))
                          (*(int **)(local_8 + 0x690),u_task_0074f944,&local_f0);
                local_4c = (int *)0x74f128;
                uVar5 = (**(code **)(*local_f0 + 0x90))();
                local_4c = (int *)0x74f136;
                FUN_005ecadc(uVar5,iVar8,&local_ec);
                local_4c = (int *)0x74f146;
                iVar7 = (**(code **)(*local_ec + 0x34))(local_ec,u_npctype_0074f97c);
                if ((extraout_EDX == 0) && (iVar7 == 1)) {
                  uStack_3c = CONCAT13(1,(undefined3)uStack_3c);
                  break;
                }
                iVar8 = iVar8 + 1;
                iVar10 = iVar10 + -1;
              } while (iVar10 != 0);
            }
            if (uStack_3c._3_1_ == '\0') {
              local_4c = (int *)0x74f16c;
              uVar5 = FUN_0074ffbc(local_8,0);
              local_4c = (int *)0x74f179;
              FUN_0074d330(local_8,local_1c,uVar5);
            }
            else {
              local_4c = (int *)0x74f189;
              FUN_0074d00c(local_8,local_1c);
            }
          }
        }
        break;
      case 1:
        if ((bool)cVar4) {
          local_4c = (int *)0x74f1a0;
          FUN_0074d330(local_8,local_1c,0xffffffff);
        }
        else if (*(char *)((int)local_4c + 7) == '\0') {
          local_4c = (int *)0x74f1d7;
          (**(code **)(**(int **)(local_8 + 0x690) + 0x24))
                    (*(int **)(local_8 + 0x690),u_task_0074f944,&local_100);
          local_4c = (int *)0x74f1e5;
          uVar5 = (**(code **)(*local_100 + 0x90))();
          local_4c = (int *)0x74f1f2;
          FUN_005ecadc(uVar5,iVar9,&local_fc);
          local_4c = (int *)0x74f208;
          (**(code **)(*local_fc + 0x4c))(local_fc,u_totalnum_0074f9ac,&local_f8);
          local_4c = (int *)0x74f219;
          FUN_00405564(&local_f4,local_f8);
          local_4c = (int *)0x74f227;
          FUN_0042b0d4(local_40,local_f4);
          local_4c = (int *)0x74f237;
          (**(code **)(*local_40 + 0xc))(local_40,0,&local_104);
          local_4c = (int *)0x74f244;
          iVar8 = FUN_0040d250(local_104,0);
          local_4c = (int *)0x74f259;
          (**(code **)(*local_40 + 0xc))(local_40,1,&local_108);
          local_4c = (int *)0x74f266;
          local_2c = (undefined1 *)FUN_0040d250(local_108,0);
          if (0 < iVar8) {
            local_4c = (int *)0x74f281;
            (**(code **)(*local_40 + 0xc))(local_40,0,&local_110);
            local_4c = (int *)0x74f292;
            FUN_00405b74(&local_10c,local_110);
            local_4c = (int *)0x74f2a6;
            local_50 = (undefined1 *)
                       (**(code **)(**(int **)(local_8 + 0x68c) + 0x34))
                                 (*(int **)(local_8 + 0x68c),local_10c);
            if ((int)local_2c >> 0x1f == extraout_EDX_00) {
              if (local_2c <= local_50) goto LAB_0074f3a0;
            }
            else if ((int)local_2c >> 0x1f <= extraout_EDX_00) {
LAB_0074f3a0:
              local_4c = (int *)0x74f3ae;
              cVar4 = FUN_0074d330(local_8,local_1c,0xffffffff);
              if (cVar4 != '\0') {
                local_4c = (int *)0x74f3c2;
                (**(code **)(*local_40 + 0xc))(local_40,0,&local_130);
                local_4c = (int *)0x74f3d3;
                FUN_00405b74(&local_12c,local_130);
                local_4c = (int *)0x74f3e7;
                iVar8 = (**(code **)(**(int **)(local_8 + 0x68c) + 0x34))
                                  (*(int **)(local_8 + 0x68c),local_12c);
                local_50 = (undefined1 *)(iVar8 + -1);
                local_4c = (int *)(extraout_EDX_02 - (uint)(iVar8 == 0));
                local_54 = (undefined *)0x74f3ff;
                (**(code **)(*local_40 + 0xc))(local_40,0,&local_138);
                local_54 = (undefined *)0x74f410;
                FUN_00405b74(&local_134,local_138);
                local_54 = (undefined *)0x74f424;
                (**(code **)(**(int **)(local_8 + 0x68c) + 0x38))
                          (*(int **)(local_8 + 0x68c),local_134);
                break;
              }
              goto LAB_0074f429;
            }
            local_4c = (int *)0x74f2d7;
            (**(code **)(*local_40 + 0xc))(local_40,0,&local_118);
            local_4c = (int *)0x74f2e8;
            FUN_00405b74(&local_114,local_118);
            local_4c = (int *)0x74f2fc;
            iVar10 = (**(code **)(**(int **)(local_8 + 0x68c) + 0x34))
                               (*(int **)(local_8 + 0x68c),local_114);
            local_4c = (int *)0x74f30b;
            cVar4 = FUN_007507e4(local_8,iVar8,(int)local_2c - iVar10);
            if (cVar4 != '\0') {
              local_4c = (int *)0x74f321;
              cVar4 = FUN_0074d330(local_8,local_1c,0xffffffff);
              if (cVar4 != '\0') {
                local_4c = (int *)0x74f339;
                (**(code **)(*local_40 + 0xc))(local_40,0,&local_120);
                local_4c = (int *)0x74f34a;
                FUN_00405b74(&local_11c,local_120);
                local_4c = (int *)0x74f35e;
                iVar8 = (**(code **)(**(int **)(local_8 + 0x68c) + 0x34))
                                  (*(int **)(local_8 + 0x68c),local_11c);
                local_50 = (undefined1 *)(iVar8 + -1);
                local_4c = (int *)(extraout_EDX_01 - (uint)(iVar8 == 0));
                local_54 = (undefined *)0x74f376;
                (**(code **)(*local_40 + 0xc))(local_40,0,&local_128);
                local_54 = (undefined *)0x74f387;
                FUN_00405b74(&local_124,local_128);
                local_54 = (undefined *)0x74f39b;
                (**(code **)(**(int **)(local_8 + 0x68c) + 0x38))
                          (*(int **)(local_8 + 0x68c),local_124);
                break;
              }
            }
          }
LAB_0074f429:
          local_4c = (int *)0x74f434;
          FUN_0074d00c(local_8,local_1c);
        }
        else {
          local_4c = (int *)0x74f1b9;
          FUN_0074d00c(local_8,local_1c);
        }
        break;
      case 2:
        if ((bool)cVar4) {
          local_4c = (int *)0x74f44b;
          FUN_0074d330(local_8,local_1c,0xffffffff);
        }
        else {
          local_4c = (int *)0x74f45b;
          FUN_0074d00c(local_8,local_1c);
        }
        break;
      case 3:
        local_4c = (int *)0x74f46b;
        FUN_0074d00c(local_8,local_1c);
        break;
      case 4:
        if ((bool)cVar4) {
          local_4c = (int *)0x74f482;
          FUN_0074d330(local_8,local_1c,0xffffffff);
        }
        else {
          local_4c = (int *)0x74f492;
          FUN_0074d00c(local_8,local_1c);
        }
        break;
      case 5:
        if ((bool)cVar4) {
          local_4c = (int *)0x74f4a9;
          FUN_0074d330(local_8,local_1c,0xffffffff);
        }
        else {
          local_4c = (int *)0x74f4bb;
          local_48 = FUN_007087d8(local_8,0x17c5);
          if ((local_48 != 0) && (*(int *)(local_48 + 8) <= (int)((int)local_28 - local_24))) {
            local_4c = (int *)0x74f4e1;
            cVar4 = FUN_00747164(local_8,0x17c5,(int)local_28 - local_24);
            if (cVar4 != '\0') {
              local_4c = (int *)0x74f4f3;
              FUN_0074d330(local_8,local_1c,0xffffffff);
              break;
            }
          }
          local_4c = (int *)0x74f503;
          FUN_0074d00c(local_8,local_1c);
        }
        break;
      case 6:
        if (!(bool)cVar4) {
          local_4c = (int *)0x74f514;
          cVar4 = FUN_00750adc(local_8);
        }
        if (cVar4 != '\0') {
          local_4c = (int *)0x74f52a;
          FUN_0074d330(local_8,local_1c,0xffffffff);
        }
        break;
      case 7:
        if (!(bool)cVar4) {
          local_4c = (int *)0x74f550;
          (**(code **)(**(int **)(local_8 + 0x694) + 0x24))
                    (*(int **)(local_8 + 0x694),u_xtList_0074fa30,&local_13c);
          local_4c = (int *)0x74f55e;
          iVar8 = (**(code **)(*local_13c + 0x90))();
          iVar8 = *(int *)(iVar8 + 8);
          if (-1 < iVar8 + -1) {
            do {
              local_4c = (int *)0x74f584;
              (**(code **)(**(int **)(local_8 + 0x694) + 0x24))
                        (*(int **)(local_8 + 0x694),u_xtList_0074fa30,&local_144);
              local_4c = (int *)0x74f592;
              uVar5 = (**(code **)(*local_144 + 0x90))();
              local_4c = (int *)0x74f59f;
              FUN_005ecadc(uVar5,iVar9,&local_140);
              local_4c = (int *)0x74f5af;
              iVar10 = (**(code **)(*local_140 + 0x34))(local_140,u_itemid_0074fa44);
              if ((extraout_EDX_03 == 0) && (iVar10 == 0)) {
                local_4c = (int *)0x74f5da;
                (**(code **)(**(int **)(local_8 + 0x694) + 0x24))
                          (*(int **)(local_8 + 0x694),u_xtList_0074fa30,&local_14c);
                local_4c = (int *)0x74f5e8;
                uVar5 = (**(code **)(*local_14c + 0x90))();
                local_4c = (int *)0x74f5f5;
                FUN_005ecadc(uVar5,iVar9,&local_148);
                local_4c = (int *)0x74f605;
                uVar5 = (**(code **)(*local_148 + 0x34))(local_148,u_xtid_0074fa58);
                local_4c = (int *)0x74f60f;
                local_20 = (undefined1 *)FUN_0074db90(local_8);
                if (local_20 == (undefined1 *)0x0) {
                  local_4c = (int *)0x74f625;
                  local_20 = (undefined1 *)FUN_00753374(local_8,3);
                  if (local_20 == (undefined1 *)0xffffffff) {
                    local_4c = (int *)0x74f639;
                    FUN_0074d00c(local_8,local_1c);
                    break;
                  }
                  local_4c = (int *)0x74f64b;
                  cVar4 = FUN_007507e4(local_8,local_20,1);
                  if (cVar4 == '\0') {
                    local_4c = (int *)0x74f65a;
                    FUN_0074d00c(local_8,local_1c);
                    break;
                  }
                }
                iVar8 = (int)local_28 - local_24;
                if (-1 < iVar8 + -1) {
                  do {
                    local_48 = 1;
                    local_4c = (int *)0x74f677;
                    FUN_007510bc(local_8,uVar5,local_20);
                    local_4c = (int *)0x74f681;
                    FUN_00750e94(local_8,uVar5);
                    iVar8 = iVar8 + -1;
                  } while (iVar8 != 0);
                }
                break;
              }
              iVar8 = iVar8 + -1;
            } while (iVar8 != 0);
          }
        }
        local_4c = (int *)0x74f69b;
        FUN_0074d330(local_8,local_1c,0xffffffff);
        break;
      case 8:
        local_4c = (int *)0x74f6a8;
        FUN_0074d00c(local_8,local_1c);
        break;
      case 9:
        if ((bool)cVar4) {
          local_4c = (int *)0x74f6bc;
          FUN_0074d330(local_8,local_1c,0xffffffff);
        }
        else {
          local_4c = (int *)0x74f6c9;
          FUN_0074d00c(local_8,local_1c);
        }
        break;
      case 10:
        if ((bool)cVar4) {
          local_4c = (int *)0x74f6dd;
          FUN_0074d330(local_8,local_1c,0xffffffff);
        }
        else {
          local_4c = (int *)0x74f6e7;
          cVar4 = FUN_007548a0(local_8);
          if (cVar4 != '\0') {
            local_4c = (int *)0x74f6f6;
            FUN_0074d00c(local_8,local_1c);
          }
        }
      }
      iVar9 = iVar9 + 1;
      local_50 = local_50 + -1;
    } while (local_50 != (undefined1 *)0x0);
  }
  piVar2 = local_40;
  piVar1 = local_44;
  *in_FS_OFFSET = local_48;
  local_40 = (int *)&LAB_0074f725;
  local_44 = (int *)0x74f715;
  FUN_004043ac(piVar1,local_48,piVar2);
  local_44 = (int *)0x74f71d;
  FUN_004043ac(local_40);
  return;
}

