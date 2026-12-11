// rea decompile_all
// name: FUN_006e2554
// address: 0x6e2554
// body: available
// range: 0x6e2554-0x6e25d9 inclusive
// range: 0x6e2687-0x6e2e2c inclusive
// range: 0x6e2e37-0x6e30ac inclusive
// range: 0x6e3141-0x6e4362 inclusive
// range: 0x6e43a1-0x6e4658 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e259a (push 0x6e4659 followed by fs-segment stack chaining); handler 0x6e4659 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e25a8 (push 0x6e4363 followed by fs-segment stack chaining); handler 0x6e4363 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e2c8f (push 0x6e2e2d followed by fs-segment stack chaining); handler 0x6e2e2d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e2e42 (push 0x6e30ad followed by fs-segment stack chaining); handler 0x6e30ad lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x006e2c0c) */
/* WARNING: Removing unreachable block (ram,0x006e26b9) */

void FUN_006e2554(undefined4 param_1,byte param_2,undefined4 param_3,int *param_4)

{
  int *piVar1;
  undefined4 *puVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  uint uVar8;
  int iVar9;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  int extraout_EDX_03;
  int extraout_EDX_04;
  int extraout_EDX_05;
  int extraout_EDX_06;
  int extraout_EDX_07;
  int extraout_EDX_08;
  int extraout_EDX_09;
  int extraout_EDX_10;
  int extraout_EDX_11;
  int extraout_EDX_12;
  int extraout_EDX_13;
  int extraout_EDX_14;
  int extraout_EDX_15;
  int extraout_EDX_16;
  undefined1 *puVar10;
  undefined4 **ppuVar11;
  int *in_FS_OFFSET;
  bool bVar12;
  undefined1 uVar13;
  undefined1 local_260 [4];
  undefined1 local_25c [4];
  undefined4 local_258;
  undefined4 local_254;
  undefined4 local_250;
  undefined4 *local_24c;
  undefined4 *local_248;
  undefined4 local_244;
  undefined4 *local_240;
  undefined4 local_23c;
  undefined4 local_238;
  undefined4 local_234;
  undefined4 local_230;
  undefined4 local_22c;
  undefined4 *local_228;
  undefined4 local_224;
  undefined4 *local_220;
  undefined4 local_21c;
  undefined4 local_218;
  undefined4 local_214;
  undefined4 *local_210;
  undefined4 local_20c;
  undefined4 local_208;
  undefined4 *local_204;
  undefined4 *local_200;
  undefined4 local_1fc;
  undefined4 local_1f8;
  undefined4 local_1f4;
  undefined4 local_1f0;
  undefined4 *local_1ec;
  undefined4 local_1e8;
  undefined4 local_1e4;
  undefined4 *local_1e0;
  undefined4 local_1dc;
  undefined4 local_1d8;
  undefined4 local_1d4;
  undefined4 *local_1d0;
  undefined4 *local_1cc;
  undefined4 local_1c8;
  undefined4 local_1c4;
  undefined4 local_1c0;
  undefined4 local_1bc;
  undefined4 local_1b8;
  undefined4 local_1b4;
  undefined4 local_1b0;
  undefined4 local_1ac;
  undefined4 local_1a8;
  undefined4 local_1a4;
  undefined4 *local_1a0;
  undefined4 *local_19c;
  undefined4 *local_198;
  undefined4 local_194;
  undefined4 *local_190;
  undefined4 local_18c;
  undefined4 *local_188;
  undefined4 *local_184;
  undefined4 local_180;
  undefined4 *local_17c;
  undefined4 *local_178;
  undefined4 *local_174;
  undefined4 *local_170;
  undefined4 *local_16c;
  undefined4 *local_168;
  undefined4 local_164;
  int *local_160;
  int *local_15c;
  undefined4 *local_158;
  undefined4 *local_154;
  undefined4 *local_150;
  undefined4 *local_14c [4];
  undefined4 *local_13c;
  undefined4 *local_138;
  undefined4 local_134;
  undefined4 local_130;
  undefined4 local_12c;
  undefined4 local_128;
  undefined4 local_124;
  undefined4 local_120;
  undefined4 local_11c;
  undefined4 local_118;
  int local_114;
  int *local_110;
  int *local_10c;
  int *local_108;
  int *local_104;
  int *local_100;
  int *local_fc;
  int *local_f8;
  int *local_f4;
  int *local_f0;
  int *local_ec;
  undefined4 *local_e8;
  undefined4 *local_e4;
  undefined4 *local_e0;
  undefined4 *local_dc;
  int *local_d8;
  int *local_d4;
  int *local_d0;
  int *local_cc;
  int *local_c8;
  int *local_c4;
  int *local_c0;
  int *local_bc;
  undefined *local_b8;
  undefined4 *local_b4;
  undefined *local_b0;
  undefined4 *local_ac;
  int *local_a8;
  int *local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  int *local_98;
  int *local_94;
  undefined4 local_90;
  int *local_8c;
  int *local_88;
  undefined4 *local_84 [6];
  undefined4 uStack_6c;
  undefined *local_68;
  undefined4 *puStack_64;
  undefined *puStack_60;
  undefined4 uStack_5c;
  undefined *puStack_58;
  undefined4 *local_54;
  undefined4 *puStack_50;
  undefined4 *puStack_4c;
  undefined4 *local_48;
  undefined4 *local_44;
  undefined4 *local_40;
  int *local_3c;
  undefined4 *local_38;
  undefined4 *local_34;
  undefined4 *local_30;
  undefined4 *local_2c;
  undefined4 *local_28;
  undefined1 *local_24;
  undefined1 *local_20;
  uint uVar14;
  undefined4 *puVar15;
  uint local_10;
  uint local_c;
  undefined4 *local_8;
  
  iVar9 = 0x4b;
  do {
    iVar9 = iVar9 + -1;
  } while (iVar9 != 0);
  LOCK();
  UNLOCK();
  puVar15 = (undefined4 *)0x0;
  ppuVar11 = local_84;
  for (iVar9 = 0xe; iVar9 != 0; iVar9 = iVar9 + -1) {
    *ppuVar11 = (undefined4 *)*puVar15;
    puVar15 = puVar15 + 1;
    ppuVar11 = ppuVar11 + 1;
  }
  local_20 = (undefined1 *)0x6e2587;
  FUN_0040604c(local_84,PTR_DAT_006cc510);
  local_20 = (undefined1 *)0x6e258f;
  FUN_00407374(param_4);
  local_24 = &LAB_006e4659;
  local_28 = (undefined4 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_28;
  local_30 = (undefined4 *)&LAB_006e4363;
  local_34 = (undefined4 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_34;
  local_10 = 0;
  uVar14 = 0;
  local_20 = (undefined1 *)0x0;
  puVar15 = (undefined4 *)0x0;
  uVar13 = param_2 == 0x5c;
  local_2c = local_84 + 0x20;
  switch(param_2) {
  case 1:
    local_38 = (undefined4 *)0x6e341e;
    local_2c = local_84 + 0x20;
    local_40 = (undefined4 *)FUN_00698d4c(*(undefined4 *)PTR_DAT_007871f4,local_68);
    local_38 = (undefined4 *)0x6e342f;
    FUN_00405374(&local_2c,local_40[2]);
    local_38 = (undefined4 *)0x6e343c;
    local_10 = (**(code **)(*param_4 + 0x34))(param_4,u_addExp_006e47e4);
    uVar13 = local_10 == 0;
    local_38 = (undefined4 *)0x6e3458;
    (**(code **)(*param_4 + 0x4c))(param_4,u_addExp_006e47e4,&local_164);
    local_38 = (undefined4 *)0x6e3468;
    FUN_00405cb0(local_164,&DAT_006e490c);
    if ((bool)uVar13) {
      local_38 = (undefined4 *)0x6e3480;
      (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x30))
                (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_MCToday_FreshExp_006e4914,1);
    }
    else {
      local_38 = (undefined4 *)0x6e3498;
      (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x30))
                (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_MCToday_FreshExp_006e4914,0);
    }
    local_38 = (undefined4 *)0x6e34a5;
    uVar7 = (**(code **)(*param_4 + 0x34))(param_4,u_money_006e493c);
    local_38 = (undefined4 *)0x6e34b5;
    puVar15 = (undefined4 *)(**(code **)(*param_4 + 0x34))(param_4,&PTR_LAB_006e47f8);
    if (*(char *)(local_40 + 0x22) == '\0') {
      local_38 = (undefined4 *)&DAT_006e4968;
      local_3c = local_2c;
      local_40 = (undefined4 *)&DAT_006e46ec;
      local_44 = (undefined4 *)0x6e3551;
      FUN_0040d0a8(puVar15,&local_174);
      local_44 = local_174;
      local_48 = (undefined4 *)&DAT_006e498c;
      puStack_4c = (undefined4 *)0x6e356a;
      FUN_0040d0a8(uVar7,&local_178);
      puStack_4c = local_178;
      puStack_50 = (undefined4 *)&DAT_006e4824;
      local_54 = (undefined4 *)0x6e3583;
      FUN_0040d0a8(local_10,&local_17c);
      local_54 = local_17c;
      puStack_58 = (undefined *)0x6e3596;
      FUN_0040565c(&local_28,8);
    }
    else {
      local_38 = (undefined4 *)0x6e34d1;
      uVar7 = (**(code **)(*param_4 + 0x34))(param_4,u_goldprice_006e494c);
      local_38 = (undefined4 *)&DAT_006e4968;
      local_3c = local_2c;
      local_40 = (undefined4 *)&DAT_006e46ec;
      local_44 = (undefined4 *)0x6e34ef;
      FUN_0040d0a8(puVar15,&local_168);
      local_44 = local_168;
      local_48 = (undefined4 *)&DAT_006e4978;
      puStack_4c = (undefined4 *)0x6e3508;
      FUN_0040d0a8(uVar7,&local_16c);
      puStack_4c = local_16c;
      puStack_50 = (undefined4 *)&DAT_006e4824;
      local_54 = (undefined4 *)0x6e3521;
      FUN_0040d0a8(local_10,&local_170);
      local_54 = local_170;
      puStack_58 = (undefined *)0x6e3534;
      FUN_0040565c(&local_28,8);
    }
    if (0 < (int)puVar15) {
      local_38 = (undefined4 *)0x6e35b2;
      FUN_006e23a0(PTR_DAT_006cc7a8,local_28,0xff);
    }
    break;
  case 2:
    local_38 = (undefined4 *)0x6e2c02;
    local_2c = local_84 + 0x20;
    (**(code **)(*param_4 + 0x34))(param_4,u_ecode_006e4670);
    if ((extraout_EDX_01 == 0) || (-1 < extraout_EDX_01)) {
      local_38 = (undefined4 *)0x6e2c28;
      uVar7 = (**(code **)(*param_4 + 0x90))();
      local_38 = (undefined4 *)0x6e2c35;
      FUN_005ecadc(uVar7,0,&local_ec);
      local_38 = (undefined4 *)0x6e2c43;
      (**(code **)(*local_ec + 0x80))();
      local_38 = (undefined4 *)0x6e2c51;
      uVar7 = (**(code **)(*param_4 + 0x90))();
      local_38 = (undefined4 *)0x6e2c61;
      FUN_005ecadc(uVar7,1,&local_f0);
      local_38 = (undefined4 *)0x6e2c6f;
      iVar9 = (**(code **)(*local_f0 + 0x90))();
      local_24 = *(undefined1 **)(iVar9 + 8);
      local_38 = (undefined4 *)0x6e2c81;
      FUN_0040437c(PTR_PTR_00426744,1);
      local_3c = (int *)&LAB_006e2e2d;
      local_40 = (undefined4 *)*in_FS_OFFSET;
      *in_FS_OFFSET = (int)&local_40;
      local_44 = (undefined4 *)0x6e2c9d;
      local_38 = local_84 + 0x20;
      uVar7 = (**(code **)(*param_4 + 0x90))();
      local_44 = (undefined4 *)0x6e2cad;
      FUN_005ecadc(uVar7,3,&local_f4);
      local_44 = (undefined4 *)0x6e2cbd;
      iVar9 = (**(code **)(*local_f4 + 0x34))(local_f4,u_newanimal_006e4764);
      if (extraout_EDX_02 == 0 && iVar9 == 0) {
        local_44 = (undefined4 *)0x6e2d25;
        uVar7 = (**(code **)(*param_4 + 0x90))();
        local_44 = (undefined4 *)0x6e2d35;
        FUN_005ecadc(uVar7,3,&local_fc);
        local_44 = (undefined4 *)0x6e2d45;
        iVar9 = (**(code **)(*local_fc + 0x34))(local_fc,u_newstart3_006e477c);
        if (extraout_EDX_03 == 0 && iVar9 == 0) {
          local_44 = (undefined4 *)0x6e2dad;
          uVar7 = (**(code **)(*param_4 + 0x90))();
          local_44 = (undefined4 *)0x6e2dbd;
          FUN_005ecadc(uVar7,3,&local_104);
          local_44 = (undefined4 *)0x6e2dcd;
          iVar9 = (**(code **)(*local_104 + 0x34))(local_104,u_newseries_006e4794);
          if (extraout_EDX_04 != 0 || iVar9 != 0) {
            local_44 = (undefined4 *)0x6e2de2;
            uVar7 = (**(code **)(*param_4 + 0x90))();
            local_44 = (undefined4 *)0x6e2df2;
            FUN_005ecadc(uVar7,3,&local_108);
            local_44 = (undefined4 *)0x6e2e02;
            uVar7 = (**(code **)(*local_108 + 0x34))(local_108,u_newseries_006e4794);
            local_44 = (undefined4 *)0x6e2e10;
            FUN_006ac644(*(undefined4 *)PTR_DAT_00786c48);
            local_44 = (undefined4 *)0x6e2e23;
            FUN_006adda0(*(undefined4 *)PTR_DAT_00786c48,uVar7,2);
          }
        }
        else {
          local_44 = (undefined4 *)0x6e2d5a;
          uVar7 = (**(code **)(*param_4 + 0x90))();
          local_44 = (undefined4 *)0x6e2d6a;
          FUN_005ecadc(uVar7,3,&local_100);
          local_44 = (undefined4 *)0x6e2d7a;
          iVar9 = (**(code **)(*local_100 + 0x34))(local_100,u_newstart3_006e477c);
          if (9999 < iVar9) {
            iVar9 = iVar9 + -10000;
          }
          local_44 = (undefined4 *)0x6e2d9d;
          FUN_006adda0(*(undefined4 *)PTR_DAT_00786c48,iVar9,3);
        }
      }
      else {
        local_44 = (undefined4 *)0x6e2cd2;
        uVar7 = (**(code **)(*param_4 + 0x90))();
        local_44 = (undefined4 *)0x6e2ce2;
        FUN_005ecadc(uVar7,3,&local_f8);
        local_44 = (undefined4 *)0x6e2cf2;
        iVar9 = (**(code **)(*local_f8 + 0x34))(local_f8,u_newanimal_006e4764);
        if (9999 < iVar9) {
          iVar9 = iVar9 + -10000;
        }
        local_44 = (undefined4 *)0x6e2d15;
        FUN_006adda0(*(undefined4 *)PTR_DAT_00786c48,iVar9,1);
      }
      *in_FS_OFFSET = (int)local_40;
      local_3c = (int *)&LAB_006e30ad;
      local_40 = (undefined4 *)*in_FS_OFFSET;
      *in_FS_OFFSET = (int)&local_40;
      local_38 = local_84 + 0x20;
      if (-1 < (int)local_24 + -1) {
        iVar9 = 0;
        puVar10 = local_24;
        local_38 = local_84 + 0x20;
        do {
          local_44 = (undefined4 *)0x6e2e5f;
          uVar7 = (**(code **)(*param_4 + 0x90))();
          local_44 = (undefined4 *)0x6e2e6f;
          FUN_005ecadc(uVar7,1,&local_110);
          local_44 = (undefined4 *)0x6e2e7d;
          uVar7 = (**(code **)(*local_110 + 0x90))();
          local_44 = (undefined4 *)0x6e2e8a;
          FUN_005ecadc(uVar7,iVar9,&local_10c);
          local_44 = (undefined4 *)0x6e2e98;
          uVar7 = (**(code **)(*local_10c + 0x80))();
          local_44 = (undefined4 *)0x6e2ea8;
          local_48 = (undefined4 *)FUN_0069f1d8(*(undefined4 *)PTR_DAT_00786c48,uVar7);
          local_40 = *(undefined4 **)((int)local_48 + 4);
          local_44 = (undefined4 *)0x6e2ec2;
          FUN_00405374(&local_2c,local_40[2]);
          local_44 = (undefined4 *)0x6e2ed0;
          FUN_00405374(&local_38,local_40[0xc]);
          if (local_40[7] == 0) {
            local_44 = (undefined4 *)0x6e2ee5;
            FUN_006a4930(*(undefined4 *)PTR_DAT_00786c48);
          }
          if (*(char *)(local_40 + 0x22) != '\0') {
            local_20 = (undefined1 *)((int)local_20 + local_40[7]);
          }
          local_44 = (undefined4 *)&DAT_006e471c;
          local_48 = local_2c;
          puStack_4c = (undefined4 *)&DAT_006e47b0;
          puStack_50 = (undefined4 *)0x6e2f28;
          FUN_0040565c(&local_118,3);
          puStack_50 = (undefined4 *)0x6e2f3c;
          FUN_0042a880(local_3c,local_118,&local_114);
          if (local_114 == 0) {
            puStack_50 = (undefined4 *)&DAT_006e471c;
            local_54 = local_2c;
            puStack_58 = &DAT_006e47b0;
            uStack_5c = 0x6e2f62;
            FUN_0040565c(&local_11c,3);
            local_44 = (undefined4 *)0x6e2f75;
            FUN_0042afa4(local_3c,local_11c,&DAT_006e47bc);
          }
          else {
            puStack_50 = (undefined4 *)&DAT_006e471c;
            local_54 = local_2c;
            puStack_58 = &DAT_006e47b0;
            uStack_5c = 0x6e2f97;
            FUN_0040565c(&local_128,3);
            uStack_5c = 0x6e2fab;
            FUN_0042a880(local_3c,local_128,&local_124);
            uStack_5c = 0x6e2fbb;
            iVar5 = FUN_0040d250(local_124,1);
            uStack_5c = 0x6e2fc7;
            FUN_0040d0a8(iVar5 + 1,&local_120);
            uStack_5c = local_120;
            puStack_60 = &DAT_006e471c;
            puStack_64 = local_2c;
            local_68 = &DAT_006e47b0;
            uStack_6c = 0x6e2feb;
            FUN_0040565c(&local_12c,3);
            puVar15 = local_44;
            local_44 = (undefined4 *)0x6e2ffa;
            FUN_0042afa4(local_3c,local_12c,puVar15);
          }
          iVar9 = iVar9 + 1;
          puVar10 = (undefined1 *)((int)puVar10 + -1);
        } while (puVar10 != (undefined1 *)0x0);
      }
      local_44 = (undefined4 *)0x6e300a;
      iVar9 = (**(code **)(*local_3c + 0x14))();
      if (-1 < iVar9 + -1) {
        iVar5 = 0;
        do {
          local_44 = (undefined4 *)0x6e3028;
          FUN_0042a698(local_3c,iVar5,&local_134);
          local_44 = (undefined4 *)0x6e303c;
          FUN_0042a880(local_3c,local_134,&local_130);
          local_44 = (undefined4 *)0x6e304c;
          uVar7 = FUN_0040d250(local_130,1);
          local_44 = local_28;
          local_48 = (undefined4 *)0x6e3062;
          FUN_0042a698(local_3c,iVar5,&local_138);
          local_48 = local_138;
          puStack_4c = (undefined4 *)&DAT_006e47c8;
          puStack_50 = (undefined4 *)0x6e307b;
          FUN_0040d0a8(uVar7,&local_13c);
          puStack_50 = local_13c;
          local_54 = (undefined4 *)&DAT_006e4734;
          puStack_58 = (undefined *)0x6e3093;
          FUN_0040565c(&local_28,5);
          iVar5 = iVar5 + 1;
          iVar9 = iVar9 + -1;
        } while (iVar9 != 0);
      }
      puVar15 = local_38;
      piVar1 = local_3c;
      *in_FS_OFFSET = (int)local_40;
      local_38 = (undefined4 *)&DAT_006e30b4;
      local_3c = (int *)0x6e30ac;
      FUN_004043ac(piVar1,local_40,puVar15);
      return;
    }
    *in_FS_OFFSET = (int)local_34;
    goto LAB_006e43a9;
  case 3:
    local_38 = (undefined4 *)0x6e297a;
    local_2c = local_84 + 0x20;
    iVar9 = (**(code **)(*param_4 + 0x90))();
    if (iVar9 == 0) {
      *in_FS_OFFSET = (int)local_34;
      goto LAB_006e43a9;
    }
    local_38 = (undefined4 *)0x6e2996;
    uVar7 = (**(code **)(*param_4 + 0x90))();
    local_38 = (undefined4 *)0x6e29a3;
    FUN_005ecadc(uVar7,0,&local_bc);
    local_38 = (undefined4 *)0x6e29b1;
    local_10 = (**(code **)(*local_bc + 0x80))();
    local_38 = (undefined4 *)0x6e29bf;
    uVar7 = (**(code **)(*param_4 + 0x90))();
    local_38 = (undefined4 *)0x6e29cf;
    FUN_005ecadc(uVar7,2,&local_c0);
    local_38 = (undefined4 *)0x6e29dd;
    iVar9 = (**(code **)(*local_c0 + 0x90))();
    puVar10 = *(undefined1 **)(iVar9 + 8);
    local_24 = puVar10;
    if (-1 < (int)(puVar10 + -1)) {
      iVar9 = 0;
      do {
        local_38 = (undefined4 *)0x6e29fd;
        uVar7 = (**(code **)(*param_4 + 0x90))();
        local_38 = (undefined4 *)0x6e2a0d;
        FUN_005ecadc(uVar7,2,&local_cc);
        local_38 = (undefined4 *)0x6e2a1b;
        uVar7 = (**(code **)(*local_cc + 0x90))();
        local_38 = (undefined4 *)0x6e2a28;
        FUN_005ecadc(uVar7,iVar9,&local_c8);
        local_38 = (undefined4 *)0x6e2a36;
        uVar7 = (**(code **)(*local_c8 + 0x90))();
        local_38 = (undefined4 *)0x6e2a43;
        FUN_005ecadc(uVar7,0,&local_c4);
        local_38 = (undefined4 *)0x6e2a51;
        uVar7 = (**(code **)(*local_c4 + 0x80))();
        local_38 = (undefined4 *)0x6e2a61;
        local_40 = (undefined4 *)FUN_00698d4c(*(undefined4 *)PTR_DAT_007871f4,uVar7);
        local_38 = (undefined4 *)0x6e2a72;
        FUN_00405374(&local_30,local_40[3]);
        local_38 = (undefined4 *)0x6e2a80;
        FUN_00405374(&local_38,local_40[0xc]);
        local_38 = (undefined4 *)0x6e2a8b;
        uVar7 = (**(code **)(*param_4 + 0x90))();
        local_38 = (undefined4 *)0x6e2a9b;
        FUN_005ecadc(uVar7,2,&local_d8);
        local_38 = (undefined4 *)0x6e2aa9;
        uVar7 = (**(code **)(*local_d8 + 0x90))();
        local_38 = (undefined4 *)0x6e2ab6;
        FUN_005ecadc(uVar7,iVar9,&local_d4);
        local_38 = (undefined4 *)0x6e2ac4;
        uVar7 = (**(code **)(*local_d4 + 0x90))();
        local_38 = (undefined4 *)0x6e2ad4;
        FUN_005ecadc(uVar7,1,&local_d0);
        local_38 = (undefined4 *)0x6e2ae2;
        puVar15 = (undefined4 *)(**(code **)(*local_d0 + 0x80))();
        if (local_40[8] == 0) {
          local_38 = (undefined4 *)0x6e2afa;
          FUN_006a4930(*(undefined4 *)PTR_DAT_00786c48);
        }
        if (*(char *)(local_40 + 0x22) == '\0') {
          uVar14 = uVar14 + local_40[8] * (int)puVar15;
        }
        else {
          local_20 = (undefined1 *)((int)local_20 + local_40[8] * (int)puVar15);
        }
        local_38 = local_28;
        local_3c = (int *)&DAT_006e471c;
        local_40 = local_30;
        local_44 = (undefined4 *)&DAT_006e4728;
        local_48 = (undefined4 *)0x6e2b45;
        FUN_0040d0a8(puVar15,&local_dc);
        local_48 = local_dc;
        puStack_4c = local_38;
        puStack_50 = (undefined4 *)&DAT_006e4734;
        local_54 = (undefined4 *)0x6e2b60;
        FUN_0040565c(&local_28,7);
        iVar9 = iVar9 + 1;
        puVar10 = puVar10 + -1;
      } while (puVar10 != (undefined1 *)0x0);
    }
    local_38 = (undefined4 *)&DAT_006e4740;
    local_3c = local_28;
    local_40 = (undefined4 *)&DAT_006e4758;
    local_44 = (undefined4 *)0x6e2b83;
    FUN_0040d0a8(local_10,&local_e0);
    local_44 = local_e0;
    local_48 = (undefined4 *)&DAT_006e470c;
    puStack_4c = (undefined4 *)0x6e2b9c;
    FUN_0040d0a8(uVar14,&local_e4);
    puStack_4c = local_e4;
    puStack_50 = (undefined4 *)0x6e2baf;
    FUN_0040565c(&local_28,6);
    if (0 < (int)local_20) {
      local_38 = local_28;
      local_3c = (int *)&DAT_006e46fc;
      local_40 = (undefined4 *)0x6e2bcb;
      FUN_0040d0a8(local_20,&local_e8);
      local_40 = local_e8;
      local_44 = (undefined4 *)0x6e2bde;
      FUN_0040565c(&local_28,3);
    }
    local_38 = (undefined4 *)0x6e2bf0;
    FUN_006e23a0(PTR_DAT_006cc7a8,local_28,0xff0000);
    break;
  case 0x17:
    local_38 = (undefined4 *)0x6e3f7e;
    local_2c = local_84 + 0x20;
    local_10 = (**(code **)(*param_4 + 0x34))(param_4,&DAT_006e4d08);
    break;
  case 0x30:
    local_38 = (undefined4 *)0x6e2694;
    local_2c = local_84 + 0x20;
    (**(code **)(*param_4 + 0x34))(param_4,u_ecode_006e4670);
    if ((extraout_EDX == 0) || (-1 < extraout_EDX)) {
      local_38 = (undefined4 *)0x6e26af;
      (**(code **)(*param_4 + 0x34))(param_4,u_errorCode_006e4680);
      if ((extraout_EDX_00 == 0) || (-1 < extraout_EDX_00)) {
        local_38 = (undefined4 *)0x6e26d5;
        iVar9 = (**(code **)(*param_4 + 0x90))();
        puVar10 = *(undefined1 **)(iVar9 + 8);
        local_24 = puVar10;
        if (-1 < (int)(puVar10 + -1)) {
          iVar9 = 0;
          do {
            local_38 = (undefined4 *)0x6e26f5;
            FUN_00405374(&local_34,local_84[0]);
            local_38 = (undefined4 *)0x6e2700;
            uVar7 = (**(code **)(*param_4 + 0x90))();
            local_38 = (undefined4 *)0x6e270d;
            FUN_005ecadc(uVar7,iVar9,&local_8c);
            local_38 = (undefined4 *)0x6e271b;
            uVar7 = (**(code **)(*local_8c + 0x90))();
            local_38 = (undefined4 *)0x6e2728;
            FUN_005ecadc(uVar7,0,&local_88);
            local_38 = (undefined4 *)0x6e2736;
            iVar5 = (**(code **)(*local_88 + 0x80))();
            if (iVar5 < 0) {
              local_38 = (undefined4 *)0x6e274b;
              uVar7 = (**(code **)(*param_4 + 0x90))();
              local_38 = (undefined4 *)0x6e2758;
              FUN_005ecadc(uVar7,iVar9,&local_98);
              local_38 = (undefined4 *)0x6e2766;
              uVar7 = (**(code **)(*local_98 + 0x90))();
              local_38 = (undefined4 *)0x6e2776;
              FUN_005ecadc(uVar7,1,&local_94);
              local_38 = (undefined4 *)0x6e278a;
              (**(code **)(*local_94 + 0x8c))(local_94,&local_90);
              local_38 = (undefined4 *)0x6e2798;
              uVar7 = FUN_00405564(&local_28,local_90);
              local_38 = (undefined4 *)CONCAT31((int3)((uint)uVar7 >> 8),DAT_006e4694);
              local_3c = &local_9c;
              local_40 = (undefined4 *)&DAT_006e46a0;
              local_44 = local_34;
              local_48 = (undefined4 *)&DAT_006e46b0;
              puStack_4c = (undefined4 *)0x6e27c2;
              FUN_0040565c(&local_a0,3);
              local_38 = (undefined4 *)0x6e27d5;
              FUN_00413aa4(local_28,&DAT_006e46c4,local_a0);
              local_38 = (undefined4 *)0x6e27e3;
              FUN_00405374(&local_28,local_9c);
              local_38 = (undefined4 *)0x6e27f5;
              FUN_006e23a0(PTR_DAT_006cc7a8,local_28,0xff);
            }
            else {
              local_38 = (undefined4 *)0x6e2808;
              local_40 = (undefined4 *)FUN_00698d4c(*(undefined4 *)PTR_DAT_007871f4,iVar5);
              local_38 = (undefined4 *)0x6e2819;
              FUN_00405374(&local_30,local_40[3]);
              local_38 = (undefined4 *)0x6e2827;
              FUN_00405374(&local_38,local_40[0xc]);
              local_38 = (undefined4 *)0x6e2832;
              uVar7 = (**(code **)(*param_4 + 0x90))();
              local_38 = (undefined4 *)0x6e283f;
              FUN_005ecadc(uVar7,iVar9,&local_a8);
              local_38 = (undefined4 *)0x6e284d;
              uVar7 = (**(code **)(*local_a8 + 0x90))();
              local_38 = (undefined4 *)0x6e285d;
              FUN_005ecadc(uVar7,1,&local_a4);
              local_38 = (undefined4 *)0x6e286b;
              puVar15 = (undefined4 *)(**(code **)(*local_a4 + 0x80))();
              if (local_40[8] == 0) {
                local_38 = (undefined4 *)0x6e2883;
                FUN_006a4930(*(undefined4 *)PTR_DAT_00786c48);
              }
              if (*(char *)(local_40 + 0x22) == '\0') {
                iVar5 = local_40[8];
                uVar14 = uVar14 + iVar5 * (int)puVar15;
                local_38 = (undefined4 *)&DAT_006e46a0;
                local_3c = local_34;
                local_40 = (undefined4 *)&DAT_006e46d4;
                local_44 = local_30;
                local_48 = (undefined4 *)&DAT_006e46ec;
                puStack_4c = (undefined4 *)0x6e2921;
                FUN_0040d0a8(puVar15,&local_b4);
                puStack_4c = local_b4;
                puStack_50 = local_38;
                local_54 = (undefined4 *)&DAT_006e470c;
                puStack_58 = (undefined *)0x6e293d;
                FUN_0040d0a8(iVar5 * (int)puVar15,&local_b8);
                puStack_58 = local_b8;
                uStack_5c = 0x6e2950;
                FUN_0040565c(&local_28,9);
              }
              else {
                iVar5 = local_40[8];
                local_38 = (undefined4 *)&DAT_006e46a0;
                local_3c = local_34;
                local_40 = (undefined4 *)&DAT_006e46d4;
                local_44 = local_30;
                local_48 = (undefined4 *)&DAT_006e46ec;
                puStack_4c = (undefined4 *)0x6e28bc;
                FUN_0040d0a8(puVar15,&local_ac);
                puStack_4c = local_ac;
                puStack_50 = local_38;
                local_54 = (undefined4 *)&DAT_006e46fc;
                puStack_58 = (undefined *)0x6e28d7;
                FUN_0040d0a8(iVar5 * (int)puVar15,&local_b0);
                puStack_58 = local_b0;
                uStack_5c = 0x6e28ea;
                FUN_0040565c(&local_28,9);
              }
              local_38 = (undefined4 *)0x6e2962;
              FUN_006e23a0(PTR_DAT_006cc7a8,local_28,0xff0000);
            }
            iVar9 = iVar9 + 1;
            puVar10 = puVar10 + -1;
          } while (puVar10 != (undefined1 *)0x0);
        }
        break;
      }
    }
    *in_FS_OFFSET = (int)local_34;
    goto LAB_006e43a9;
  case 0x31:
    local_38 = (undefined4 *)0x6e31e5;
    local_2c = local_84 + 0x20;
    FUN_00405374(&local_34,local_84[0]);
    local_38 = (undefined4 *)0x6e31f2;
    puVar15 = (undefined4 *)(**(code **)(*param_4 + 0x34))(param_4,u_repNum_006e4830);
    uVar14 = (int)puVar15 * 0x1e;
    local_38 = (undefined4 *)&DAT_006e46a0;
    local_3c = local_34;
    local_40 = (undefined4 *)&DAT_006e4848;
    local_44 = (undefined4 *)0x6e321d;
    FUN_0040d0a8(puVar15,&local_154);
    local_44 = local_154;
    local_48 = (undefined4 *)&DAT_006e470c;
    puStack_4c = (undefined4 *)0x6e3236;
    FUN_0040d0a8(uVar14,&local_158);
    puStack_4c = local_158;
    puStack_50 = (undefined4 *)0x6e3249;
    FUN_0040565c(&local_28,6);
    if (0 < (int)uVar14) {
      local_38 = (undefined4 *)0x6e3265;
      FUN_006e23a0(PTR_DAT_006cc7a8,local_28,0xff0000);
    }
    break;
  case 0x32:
    local_38 = (undefined4 *)0x6e314c;
    local_2c = local_84 + 0x20;
    FUN_00405374(&local_34,local_84[0]);
    local_38 = (undefined4 *)0x6e3159;
    local_10 = (**(code **)(*param_4 + 0x34))(param_4,u_addExp_006e47e4);
    local_38 = (undefined4 *)0x6e316f;
    puVar15 = (undefined4 *)(**(code **)(*param_4 + 0x34))(param_4,&PTR_LAB_006e47f8);
    local_38 = (undefined4 *)&DAT_006e46a0;
    local_3c = local_34;
    local_40 = (undefined4 *)&DAT_006e4808;
    local_44 = (undefined4 *)0x6e318d;
    FUN_0040d0a8(puVar15,local_14c);
    local_44 = local_14c[0];
    local_48 = (undefined4 *)&DAT_006e4824;
    puStack_4c = (undefined4 *)0x6e31a6;
    FUN_0040d0a8(local_10,&local_150);
    puStack_4c = local_150;
    puStack_50 = (undefined4 *)0x6e31b9;
    FUN_0040565c(&local_28,6);
    if (0 < (int)local_10) {
      local_38 = (undefined4 *)0x6e31d5;
      FUN_006e23a0(PTR_DAT_006cc7a8,local_28,0xff0000);
    }
    break;
  case 0x35:
    local_38 = (undefined4 *)0x6e3277;
    local_2c = local_84 + 0x20;
    iVar9 = (**(code **)(*param_4 + 0x34))(param_4,u_code_006e4864);
    if ((extraout_EDX_05 == 0) && (iVar9 == 1)) {
      local_38 = (undefined4 *)0x6e3294;
      FUN_00405374(&local_34,local_84[0]);
      local_38 = (undefined4 *)0x6e32a1;
      local_10 = (**(code **)(*param_4 + 0x34))(param_4,u_addExp_006e47e4);
      local_38 = (undefined4 *)0x6e32b7;
      iVar9 = (**(code **)(*param_4 + 0x5c))(param_4,u_animal_006e4874);
      if (iVar9 == 0) {
        local_38 = (undefined4 *)&DAT_006e46a0;
        local_3c = local_34;
        local_40 = (undefined4 *)&DAT_006e488c;
        local_44 = (undefined4 *)0x6e32d5;
        FUN_0040565c(&local_28,3);
        local_38 = (undefined4 *)0x6e32e7;
        FUN_006e23a0(PTR_DAT_006cc7a8,local_28,0xff0000);
      }
      else {
        local_38 = (undefined4 *)0x6e32f9;
        iVar9 = (**(code **)(*param_4 + 0x5c))(param_4,u_animal_006e4874);
        iVar9 = *(int *)(iVar9 + 8);
        if (-1 < iVar9 + -1) {
          iVar5 = 0;
          local_c = local_10;
          do {
            local_38 = (undefined4 *)0x6e3315;
            uVar7 = (**(code **)(*param_4 + 0x5c))(param_4,u_animal_006e4874);
            local_38 = (undefined4 *)0x6e3322;
            FUN_005ecadc(uVar7,iVar5,&local_15c);
            local_38 = (undefined4 *)0x6e3332;
            iVar4 = (**(code **)(*local_15c + 0x34))(local_15c,u_status_006e48a4);
            if (extraout_EDX_06 == 0 && iVar4 == 4) {
              local_38 = (undefined4 *)0x6e334d;
              uVar7 = (**(code **)(*param_4 + 0x5c))(param_4,u_animal_006e4874);
              local_38 = (undefined4 *)0x6e335a;
              FUN_005ecadc(uVar7,iVar5,&local_160);
              local_38 = (undefined4 *)0x6e336a;
              uVar7 = (**(code **)(*local_160 + 0x34))(local_160,&DAT_006e48b8);
              local_38 = (undefined4 *)0x6e337a;
              iVar4 = FUN_00698d4c(*(undefined4 *)PTR_DAT_007871f4,uVar7);
              local_38 = (undefined4 *)0x6e3385;
              FUN_00405374(&local_2c,*(undefined4 *)(iVar4 + 8));
              local_38 = (undefined4 *)&DAT_006e46a0;
              local_3c = local_34;
              local_40 = (undefined4 *)&DAT_006e48c8;
              local_44 = local_2c;
              local_48 = (undefined4 *)&DAT_006e48e0;
              puStack_4c = (undefined4 *)0x6e33a7;
              FUN_0040565c(&local_28,5);
              if ((*(undefined4 **)(*(int *)PTR_DAT_00786c48 + 0x24) == local_84[3]) &&
                 (*(undefined4 **)(*(int *)PTR_DAT_00786c48 + 0x20) == local_84[2])) {
                local_c = local_c - 5;
                if (-1 < (int)local_c) {
                  local_38 = (undefined4 *)0x6e33d5;
                  FUN_004055a4(&local_28,&DAT_006e48f0);
                }
              }
              else {
                local_c = local_c - 2;
                if (-1 < (int)local_c) {
                  local_38 = (undefined4 *)0x6e33ee;
                  FUN_004055a4(&local_28,&DAT_006e4900);
                }
              }
              local_38 = (undefined4 *)0x6e3400;
              FUN_006e23a0(PTR_DAT_006cc7a8,local_28,0xff0000);
            }
            iVar5 = iVar5 + 1;
            iVar9 = iVar9 + -1;
          } while (iVar9 != 0);
        }
      }
    }
    break;
  case 0x38:
    if (local_68 == (undefined *)0x5e2) {
      local_38 = (undefined4 *)0x6e36bb;
      local_2c = local_84 + 0x20;
      FUN_00405374(&local_2c,&DAT_006e49e0);
      local_38 = (undefined4 *)0x6e36c8;
      FUN_00405374(&local_38,&DAT_006e49f0);
    }
    else {
      local_38 = (undefined4 *)0x6e36d8;
      local_2c = local_84 + 0x20;
      local_44 = (undefined4 *)FUN_006ad938(*(undefined4 *)PTR_DAT_00786c48,local_68);
      if (local_44 == (undefined4 *)0x0) {
        *in_FS_OFFSET = (int)local_34;
        local_44 = (undefined4 *)0x0;
        goto LAB_006e43a9;
      }
      local_38 = (undefined4 *)0x6e36fc;
      FUN_00405374(&local_2c,local_44[1]);
    }
    local_38 = (undefined4 *)0x6e3709;
    iVar9 = (**(code **)(*param_4 + 0x34))(param_4,u_money_006e493c);
    local_38 = (undefined4 *)0x6e3719;
    iVar5 = (**(code **)(*param_4 + 0x34))(param_4,u_goldDiamond_006e49f8);
    puVar15 = local_54;
    if ((0 < iVar5) && (iVar9 == 0)) {
      iVar9 = iVar5;
    }
    local_38 = (undefined4 *)&DAT_006e4a18;
    local_3c = local_2c;
    local_40 = (undefined4 *)&DAT_006e46ec;
    local_44 = (undefined4 *)0x6e3749;
    FUN_0040d0a8(local_54,&local_198);
    local_44 = local_198;
    local_48 = (undefined4 *)&DAT_006e470c;
    puStack_4c = (undefined4 *)0x6e3762;
    FUN_0040d0a8(iVar9,&local_19c);
    puStack_4c = local_19c;
    puStack_50 = (undefined4 *)0x6e3775;
    FUN_0040565c(&local_28,6);
    if (0 < iVar5) {
      local_38 = local_28;
      local_3c = (int *)&DAT_006e46fc;
      local_40 = (undefined4 *)0x6e378e;
      FUN_0040d0a8(iVar5,&local_1a0);
      local_40 = local_1a0;
      local_44 = (undefined4 *)0x6e37a1;
      FUN_0040565c(&local_28,3);
    }
    if (iVar9 < 1) {
      local_38 = (undefined4 *)0x6e37d1;
      (**(code **)(*param_4 + 0x4c))(param_4,u_errorContent_006e4a24,&local_1ac);
      local_38 = (undefined4 *)0x6e37e7;
      FUN_00405c00(&local_1a8,&DAT_006e4a44,local_1ac);
      local_38 = (undefined4 *)0x6e37f8;
      FUN_00405564(&local_1a4,local_1a8);
      local_38 = (undefined4 *)0x6e380a;
      FUN_006e23a0(PTR_DAT_006cc7a8,local_1a4,0);
    }
    else {
      local_38 = (undefined4 *)0x6e37b9;
      FUN_006e23a0(PTR_DAT_006cc7a8,local_28,0xff0000);
    }
    break;
  case 0x39:
    local_38 = (undefined4 *)0x6e381c;
    local_2c = local_84 + 0x20;
    iVar9 = (**(code **)(*param_4 + 0x34))(param_4,u_money_006e493c);
    local_38 = (undefined4 *)0x6e382d;
    FUN_0040d0a8(iVar9,&local_1b0);
    local_38 = (undefined4 *)0x6e3840;
    FUN_004055e8(&local_28,&DAT_006e4a5c,local_1b0);
    if (iVar9 < 1) {
      local_38 = (undefined4 *)0x6e3870;
      (**(code **)(*param_4 + 0x4c))(param_4,u_errorContent_006e4a24,&local_1b8);
      local_38 = (undefined4 *)0x6e3881;
      FUN_00405564(&local_1b4,local_1b8);
      local_38 = (undefined4 *)0x6e3893;
      FUN_006e23a0(PTR_DAT_006cc7a8,local_1b4,0);
    }
    else {
      local_38 = (undefined4 *)0x6e3858;
      FUN_006e23a0(PTR_DAT_006cc7a8,local_28,0xff0000);
    }
    break;
  case 0x3d:
    local_38 = (undefined4 *)0x6e3a31;
    local_2c = local_84 + 0x20;
    (**(code **)(*param_4 + 0x4c))(param_4,u_ecode_006e4670,&local_1d4);
    local_38 = (undefined4 *)0x6e3a41;
    FUN_00405cb0(local_1d4,&DAT_006e490c);
    if ((bool)uVar13) {
      local_10 = 2;
      local_38 = (undefined4 *)0x6e3a5b;
      cVar3 = (**(code **)(*param_4 + 0x2c))(param_4,u_isReBack_006e4ac0);
      if (cVar3 == '\0') {
        local_38 = (undefined4 *)&LAB_006e4b1c;
        local_3c = (int *)0x6e3ad2;
        (**(code **)(*param_4 + 0x4c))(param_4,u_nickName_006e4aec,&local_1ec);
        local_3c = local_1ec;
        local_40 = (undefined4 *)&DAT_006e4b2c;
        local_44 = (undefined4 *)0x6e3af0;
        (**(code **)(*param_4 + 0x4c))(param_4,u_giftName_006e4b40,&local_1f0);
        local_44 = (undefined4 *)local_1f0;
        local_48 = (undefined4 *)&DAT_006e4b04;
        puStack_4c = (undefined4 *)0x6e3b0b;
        FUN_00405c68(&local_1e8,5);
        local_44 = (undefined4 *)0x6e3b1c;
        FUN_00405564(&local_1e4,local_1e8);
        local_44 = (undefined4 *)0x6e3b31;
        FUN_006e23a0(PTR_DAT_006cc7a8,local_1e4,0xff0000);
      }
      else {
        local_38 = (undefined4 *)&DAT_006e4ad8;
        local_3c = (int *)0x6e3a77;
        (**(code **)(*param_4 + 0x4c))(param_4,u_nickName_006e4aec,&local_1e0);
        local_3c = local_1e0;
        local_40 = (undefined4 *)&DAT_006e4b04;
        local_44 = (undefined4 *)0x6e3a92;
        FUN_00405c68(&local_1dc,3);
        local_44 = (undefined4 *)0x6e3aa3;
        FUN_00405564(&local_1d8,local_1dc);
        local_44 = (undefined4 *)0x6e3ab8;
        FUN_006e23a0(PTR_DAT_006cc7a8,local_1d8,0xff0000);
      }
      local_44 = (undefined4 *)0x6e3b3e;
      iVar9 = (**(code **)(*param_4 + 0x34))(param_4,u_Sender_006e4b58);
      *(undefined1 *)(iVar9 + 0xcd) = 1;
    }
    else {
      local_38 = (undefined4 *)0x6e3b5d;
      (**(code **)(*param_4 + 0x4c))(param_4,&PTR_s__0073002c_0x41_006e4b6c,&local_1f4);
      local_38 = (undefined4 *)0x6e3b6d;
      iVar9 = FUN_00405d80(&DAT_006e4b78,local_1f4);
      if ((iVar9 < 1) || (*(char *)(*(int *)PTR_DAT_00786c48 + 0x1e0) != '\0')) {
        local_38 = (undefined4 *)&LAB_006e4b1c;
        local_3c = (int *)0x6e3bc0;
        (**(code **)(*param_4 + 0x4c))(param_4,u_nickName_006e4aec,&local_200);
        local_3c = local_200;
        local_40 = (undefined4 *)&DAT_006e4ba0;
        local_44 = (undefined4 *)0x6e3bde;
        (**(code **)(*param_4 + 0x4c))(param_4,&PTR_s__0073002c_0x41_006e4b6c,&local_204);
        local_44 = local_204;
        local_48 = (undefined4 *)0x6e3bf4;
        FUN_00405c68(&local_1fc,4);
        local_38 = (undefined4 *)0x6e3c05;
        FUN_00405564(&local_1f8,local_1fc);
        local_38 = (undefined4 *)0x6e3c17;
        FUN_006e23a0(PTR_DAT_006cc7a8,local_1f8,0);
      }
      else {
        *(undefined1 *)(*(int *)PTR_DAT_00786c48 + 0x1e0) = 1;
        local_38 = (undefined4 *)0x6e3ba3;
        FUN_006e23a0(PTR_DAT_006cc7a8,&LAB_006e4b88,0xff);
      }
    }
    break;
  case 0x45:
    local_38 = (undefined4 *)0x6e3932;
    local_2c = local_84 + 0x20;
    iVar9 = FUN_00698d4c(*(undefined4 *)PTR_DAT_007871f4,local_68);
    local_38 = (undefined4 *)0x6e393d;
    FUN_00405374(&local_2c,*(undefined4 *)(iVar9 + 8));
    local_38 = (undefined4 *)0x6e394a;
    local_10 = (**(code **)(*param_4 + 0x34))(param_4,u_addExp_006e47e4);
    local_38 = (undefined4 *)0x6e3960;
    (**(code **)(*param_4 + 0x4c))(param_4,u_addExp_006e47e4,&local_1c8);
    local_38 = (undefined4 *)0x6e3970;
    FUN_00405cb0(local_1c8,&DAT_006e490c);
    if ((bool)uVar13) {
      local_38 = (undefined4 *)0x6e3988;
      (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x30))
                (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_MCToday_FreshExp_006e4914,1);
    }
    else {
      local_38 = (undefined4 *)0x6e39a0;
      (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x30))
                (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_MCToday_FreshExp_006e4914,0);
    }
    local_38 = (undefined4 *)0x6e39b3;
    puVar15 = (undefined4 *)(**(code **)(*param_4 + 0x34))(param_4,&PTR_LAB_006e47f8);
    local_38 = (undefined4 *)&DAT_006e4a98;
    local_3c = local_2c;
    local_40 = (undefined4 *)&DAT_006e46ec;
    local_44 = (undefined4 *)0x6e39d1;
    FUN_0040d0a8(puVar15,&local_1cc);
    local_44 = local_1cc;
    local_48 = (undefined4 *)&DAT_006e4ab0;
    puStack_4c = (undefined4 *)0x6e39ea;
    FUN_0040d0a8(local_10,&local_1d0);
    puStack_4c = local_1d0;
    puStack_50 = (undefined4 *)0x6e39fd;
    FUN_0040565c(&local_28,6);
    if (0 < (int)puVar15) {
      local_38 = (undefined4 *)0x6e3a19;
      FUN_006e23a0(PTR_DAT_006cc7a8,local_28,0xff0000);
    }
    break;
  case 0x46:
    local_38 = (undefined4 *)0x6e3f99;
    local_2c = local_84 + 0x20;
    (**(code **)(*param_4 + 0x4c))(param_4,u_ecode_006e4670,&local_234);
    local_38 = (undefined4 *)0x6e3fa9;
    FUN_00405cb0(local_234,&DAT_006e490c);
    if ((bool)uVar13) {
      local_38 = (undefined4 *)0x6e3fbc;
      uVar7 = (**(code **)(*param_4 + 0x34))(param_4,u_money_006e493c);
      local_38 = (undefined4 *)0x6e3fd2;
      (**(code **)(*param_4 + 0x4c))(param_4,u_name_006e4d14,&local_238);
      local_38 = (undefined4 *)0x6e3fe0;
      FUN_00405564(&local_2c,local_238);
      local_38 = (undefined4 *)&DAT_006e4d28;
      local_3c = local_2c;
      local_40 = (undefined4 *)&DAT_006e47c8;
      local_44 = (undefined4 *)0x6e3ffd;
      FUN_0040565c(&local_244,3);
      local_44 = (undefined4 *)0x6e400e;
      FUN_00405b74(&local_240,local_244);
      local_44 = local_240;
      local_48 = (undefined4 *)0x6e4027;
      (**(code **)(*param_4 + 0x4c))(param_4,&PTR_LAB_006e47f8,&local_248);
      local_48 = local_248;
      puStack_4c = (undefined4 *)&DAT_006e4d38;
      puStack_50 = (undefined4 *)0x6e4040;
      FUN_0040d0a8(uVar7,&local_250);
      puStack_50 = (undefined4 *)0x6e4051;
      FUN_00405b74(&local_24c,local_250);
      puStack_50 = local_24c;
      local_54 = (undefined4 *)0x6e4067;
      FUN_00405c68(&local_23c,4);
      local_38 = (undefined4 *)0x6e4075;
      FUN_00405564(&local_28,local_23c);
      local_38 = (undefined4 *)0x6e4087;
      FUN_006e23a0(PTR_DAT_006cc7a8,local_28,0xff);
    }
    break;
  case 0x47:
    local_38 = (undefined4 *)0x6e38a5;
    local_2c = local_84 + 0x20;
    iVar9 = (**(code **)(*param_4 + 0x34))(param_4,u_money_006e493c);
    local_38 = (undefined4 *)0x6e38b6;
    FUN_0040d0a8(iVar9,&local_1bc);
    local_38 = (undefined4 *)0x6e38c9;
    FUN_004055e8(&local_28,&LAB_006e4a78,local_1bc);
    if (iVar9 < 1) {
      local_38 = (undefined4 *)0x6e38f9;
      (**(code **)(*param_4 + 0x4c))(param_4,u_errorContent_006e4a24,&local_1c4);
      local_38 = (undefined4 *)0x6e390a;
      FUN_00405564(&local_1c0,local_1c4);
      local_38 = (undefined4 *)0x6e391c;
      FUN_006e23a0(PTR_DAT_006cc7a8,local_1c0,0);
    }
    else {
      local_38 = (undefined4 *)0x6e38e1;
      FUN_006e23a0(PTR_DAT_006cc7a8,local_28,0xff0000);
    }
    break;
  case 0x49:
    local_38 = (undefined4 *)0x6e3c29;
    local_2c = local_84 + 0x20;
    iVar9 = (**(code **)(*param_4 + 0x34))(param_4,u_code_006e4864);
    if ((extraout_EDX_08 == 0) && (iVar9 == 1)) {
      local_38 = (undefined4 *)0x6e3c4b;
      uVar7 = (**(code **)(*param_4 + 0x34))(param_4,u_money_006e493c);
      local_38 = (undefined4 *)0x6e3c5b;
      uVar6 = (**(code **)(*param_4 + 0x34))(param_4,u_2_lv_006e4bb4);
      *(undefined4 *)(*(int *)PTR_DAT_00786c48 + 0xb8) = uVar6;
      local_38 = (undefined4 *)0x6e3c76;
      uVar6 = (**(code **)(*param_4 + 0x34))(param_4,u_3_lv_006e4bc4);
      *(undefined4 *)(*(int *)PTR_DAT_00786c48 + 0xb4) = uVar6;
      if (local_68 == (undefined *)0x1) {
        local_38 = (undefined4 *)0x6e3c95;
        FUN_0040d0a8(uVar7,&local_208);
        local_38 = (undefined4 *)0x6e3ca8;
        FUN_004055e8(&local_28,&DAT_006e4bd8,local_208);
      }
      else {
        local_38 = (undefined4 *)0x6e3cb8;
        FUN_0040d0a8(uVar7,&local_20c);
        local_38 = (undefined4 *)0x6e3ccb;
        FUN_004055e8(&local_28,&DAT_006e4bf4,local_20c);
      }
      local_38 = (undefined4 *)0x6e3cdd;
      FUN_006e23a0(PTR_DAT_006cc7a8,local_28,0xff);
    }
    break;
  case 0x4a:
    local_38 = (undefined4 *)0x6e3d85;
    local_2c = local_84 + 0x20;
    iVar9 = (**(code **)(*param_4 + 0x34))(param_4,u_code_006e4864);
    if ((extraout_EDX_09 == 0) && (iVar9 == 1)) {
      local_38 = (undefined4 *)0x6e3daa;
      (**(code **)(*param_4 + 0x4c))(param_4,u_direction_006e4c2c,&local_214);
      local_38 = (undefined4 *)0x6e3db8;
      FUN_00405564(&local_28,local_214);
      local_38 = (undefined4 *)0x6e3dcb;
      FUN_006cc8a8(PTR_DAT_006cc700,local_28,&local_218);
      local_38 = (undefined4 *)0x6e3dd9;
      FUN_00405374(&local_28,local_218);
      if (local_28 != (undefined4 *)0x0) {
        local_38 = (undefined4 *)0x6e3df5;
        FUN_006e23a0(PTR_DAT_006cc7a8,local_28,0xff);
      }
    }
    break;
  case 0x4b:
    local_38 = (undefined4 *)0x6e3e07;
    local_2c = local_84 + 0x20;
    iVar9 = (**(code **)(*param_4 + 0x34))(param_4,u_code_006e4864);
    if ((extraout_EDX_10 == 0) && (iVar9 == 1)) {
      local_38 = (undefined4 *)0x6e3e24;
      FUN_00405374(&local_34,local_84[0]);
      local_38 = (undefined4 *)&DAT_006e46a0;
      local_3c = local_34;
      local_40 = (undefined4 *)&DAT_006e4c48;
      local_44 = (undefined4 *)0x6e3e41;
      FUN_0040565c(&local_224,3);
      local_44 = (undefined4 *)0x6e3e52;
      FUN_00405b74(&local_220,local_224);
      local_44 = local_220;
      local_48 = (undefined4 *)0x6e3e6b;
      (**(code **)(*param_4 + 0x4c))(param_4,u_added_006e4c60,&local_228);
      local_48 = local_228;
      puStack_4c = (undefined4 *)&DAT_006e4c70;
      puStack_50 = (undefined4 *)0x6e3e86;
      FUN_00405c68(&local_21c,3);
      local_38 = (undefined4 *)0x6e3e94;
      FUN_00405564(&local_28,local_21c);
      local_38 = (undefined4 *)0x6e3ea6;
      FUN_006e23a0(PTR_DAT_006cc7a8,local_28,0xff);
    }
    else {
      local_38 = (undefined4 *)&DAT_006e46a0;
      local_3c = local_34;
      local_40 = (undefined4 *)&DAT_006e4c80;
      local_44 = (undefined4 *)0x6e3ec5;
      FUN_0040565c(&local_28,3);
      local_44 = (undefined4 *)0x6e3ed3;
      FUN_00405b74(&local_22c,local_28);
      local_44 = &local_22c;
      local_48 = (undefined4 *)0x6e3eed;
      (**(code **)(*param_4 + 0x4c))(param_4,u_direction_006e4c2c,&local_230);
      puVar2 = local_38;
      local_38 = (undefined4 *)0x6e3ef9;
      FUN_00405ba0(puVar2,local_230);
      local_38 = (undefined4 *)0x6e3f07;
      FUN_00405564(&local_28,local_22c);
      local_38 = (undefined4 *)0x6e3f14;
      iVar9 = FUN_004058e0(&DAT_006e4ca0,local_28);
      if ((0 < iVar9) || (*(int *)(*(int *)PTR_DAT_00786c48 + 0x1c4) < 1000)) {
        local_38 = (undefined4 *)0x6e3f38;
        FUN_004055a4(&local_28,&DAT_006e4cbc);
        local_38 = (undefined4 *)0x6e3f4e;
        (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x30))
                  (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoFeed_006e4cf0,0);
        local_38 = (undefined4 *)0x6e3f5a;
        FUN_006c0e10(*(undefined4 *)PTR_DAT_00786530);
      }
      local_38 = (undefined4 *)0x6e3f6c;
      FUN_006e23a0(PTR_DAT_006cc7a8,local_28,0xff);
    }
    break;
  case 0x4e:
    local_38 = (undefined4 *)0x6e35c4;
    local_2c = local_84 + 0x20;
    iVar9 = (**(code **)(*param_4 + 0x34))(param_4,u_code_006e4864);
    if ((extraout_EDX_07 == 0) && (iVar9 == 1)) {
      local_38 = (undefined4 *)0x6e35e3;
      local_10 = (**(code **)(*param_4 + 0x34))(param_4,u_addExp_006e47e4);
      local_38 = (undefined4 *)0x6e35f9;
      uVar7 = (**(code **)(*param_4 + 0x34))(param_4,u_money_006e493c);
      local_38 = (undefined4 *)&DAT_006e499c;
      local_3c = (int *)0x6e3614;
      (**(code **)(*param_4 + 0x4c))(param_4,u_Name_006e49b0,&local_184);
      local_3c = local_184;
      local_40 = (undefined4 *)&DAT_006e49c0;
      local_44 = (undefined4 *)0x6e362d;
      FUN_0040d0a8(local_10,&local_18c);
      local_44 = (undefined4 *)0x6e363e;
      FUN_00405b74(&local_188,local_18c);
      local_44 = local_188;
      local_48 = (undefined4 *)&DAT_006e49d0;
      puStack_4c = (undefined4 *)0x6e3657;
      FUN_0040d0a8(uVar7,&local_194);
      puStack_4c = (undefined4 *)0x6e3668;
      FUN_00405b74(&local_190,local_194);
      puStack_4c = local_190;
      puStack_50 = (undefined4 *)0x6e367e;
      FUN_00405c68(&local_180,6);
      local_38 = (undefined4 *)0x6e368c;
      FUN_00405564(&local_28,local_180);
      local_38 = (undefined4 *)0x6e369e;
      FUN_006e23a0(PTR_DAT_006cc7a8,local_28,0xff);
    }
    break;
  case 0x5c:
    local_38 = (undefined4 *)0x6e3cef;
    local_2c = local_84 + 0x20;
    uVar7 = (**(code **)(*param_4 + 0x34))(param_4,&DAT_006e48b8);
    local_38 = (undefined4 *)0x6e3cff;
    iVar9 = FUN_00698d4c(*(undefined4 *)PTR_DAT_007871f4,uVar7);
    local_38 = (undefined4 *)0x6e3d0a;
    FUN_00405374(&local_2c,*(undefined4 *)(iVar9 + 8));
    local_38 = (undefined4 *)0x6e3d17;
    uVar14 = (**(code **)(*param_4 + 0x34))(param_4,u_money_006e493c);
    if (uVar14 == 0) {
      *in_FS_OFFSET = (int)local_34;
      goto LAB_006e43a9;
    }
    local_38 = (undefined4 *)&DAT_006e4c10;
    local_3c = local_2c;
    local_40 = (undefined4 *)&DAT_006e4c20;
    local_44 = (undefined4 *)0x6e3d4e;
    FUN_0040d0a8(uVar14,&local_210);
    local_44 = local_210;
    local_48 = (undefined4 *)0x6e3d61;
    FUN_0040565c(&local_28,4);
    local_38 = (undefined4 *)0x6e3d73;
    FUN_006e23a0(PTR_DAT_006cc7a8,local_28,0xff0000);
  }
  if (*(undefined4 **)(*(int *)PTR_DAT_00786c48 + 0x24) != local_84[3] ||
      *(undefined4 **)(*(int *)PTR_DAT_00786c48 + 0x20) != local_84[2]) {
    if (param_2 == 0x31) {
      if (puVar15 == (undefined4 *)0x0) {
        local_38 = (undefined4 *)0x6e4181;
        iVar9 = (**(code **)(*param_4 + 0x34))(param_4,&PTR_LAB_006e47f8);
        if (extraout_EDX_12 == 0) {
          if (iVar9 != 0) goto LAB_006e418f;
          goto LAB_006e41bf;
        }
        if (extraout_EDX_12 < 1) goto LAB_006e41bf;
LAB_006e418f:
        local_38 = local_84[3];
        local_3c = local_84[2];
        local_40 = (undefined4 *)0x6e41a0;
        FUN_0040d194(&local_258);
        local_38 = (undefined4 *)0x6e41bd;
        FUN_0042afa4(*(undefined4 *)(*(int *)PTR_DAT_00786c48 + 0x1dc),local_258,&DAT_006e4d4c);
      }
      else {
LAB_006e41bf:
        local_38 = (undefined4 *)0x6e41d1;
        (**(code **)(**(int **)(*(int *)PTR_DAT_00786c48 + 0x1dc) + 0x44))();
      }
      local_38 = (undefined4 *)0x6e41e3;
      iVar9 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786c48 + 0x1dc) + 0x14))();
      if (3 < iVar9) {
        local_38 = (undefined4 *)0x6e41f4;
        cVar3 = FUN_006adff4(*(undefined4 *)PTR_DAT_00786c48);
        if (cVar3 == '\0') {
          local_38 = (undefined4 *)0x6e4206;
          FUN_006ae064(*(undefined4 *)PTR_DAT_00786c48,1);
          local_38 = (undefined4 *)0x6e421a;
          FUN_006e23a0(PTR_DAT_006cc7a8,&LAB_006e4d74,0xff);
        }
      }
    }
    else {
      if (param_2 != 0x32) goto LAB_006e421a;
      if (local_10 == 0) {
        local_38 = (undefined4 *)0x6e40c8;
        iVar9 = (**(code **)(*param_4 + 0x34))(param_4,&PTR_LAB_006e47f8);
        if (extraout_EDX_11 == 0) {
          if (iVar9 != 0) goto LAB_006e40d6;
          goto LAB_006e4106;
        }
        if (extraout_EDX_11 < 1) goto LAB_006e4106;
LAB_006e40d6:
        local_38 = local_84[3];
        local_3c = local_84[2];
        local_40 = (undefined4 *)0x6e40e7;
        FUN_0040d194(&local_254);
        local_38 = (undefined4 *)0x6e4104;
        FUN_0042afa4(*(undefined4 *)(*(int *)PTR_DAT_00786c48 + 0x1d8),local_254,&DAT_006e4d4c);
      }
      else {
LAB_006e4106:
        local_38 = (undefined4 *)0x6e4118;
        (**(code **)(**(int **)(*(int *)PTR_DAT_00786c48 + 0x1d8) + 0x44))();
      }
      local_38 = (undefined4 *)0x6e412a;
      iVar9 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786c48 + 0x1d8) + 0x14))();
      if (3 < iVar9) {
        local_38 = (undefined4 *)0x6e413f;
        cVar3 = FUN_006ae0a0(*(undefined4 *)PTR_DAT_00786c48);
        if (cVar3 == '\0') {
          local_38 = (undefined4 *)0x6e4155;
          FUN_006ae114(*(undefined4 *)PTR_DAT_00786c48,1);
          local_38 = (undefined4 *)0x6e4169;
          FUN_006e23a0(PTR_DAT_006cc7a8,&LAB_006e4d58,0xff);
        }
      }
    }
  }
LAB_006e421a:
  local_38 = (undefined4 *)0x6e4229;
  FUN_0069e4c4(*(undefined4 *)PTR_DAT_00786c48,local_10);
  local_38 = (undefined4 *)0x6e4235;
  FUN_0069e650(*(undefined4 *)PTR_DAT_00786c48);
  bVar12 = param_2 < 0x4f;
  if (param_2 < 0x50) {
    bVar12 = ((byte)(&DAT_006e4d8c)[(int)(param_2 & 0x7f) >> 3] >> (param_2 & 7) & 1) != 0;
  }
  if (bVar12) {
    local_38 = (undefined4 *)0x6e425c;
    uVar8 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x34))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_MCToday_HExp_006e4d9c);
    local_3c = (int *)(local_10 + uVar8);
    local_38 = (undefined4 *)
               (((int)local_10 >> 0x1f) + extraout_EDX_13 + (uint)CARRY4(local_10,uVar8));
    local_40 = (undefined4 *)0x6e4282;
    (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x38))
              (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_MCToday_HExp_006e4d9c);
    local_40 = (undefined4 *)0x6e4296;
    uVar8 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x34))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_MCToday_HMoney_006e4dbc);
    local_44 = (undefined4 *)(uVar14 + uVar8);
    local_40 = (undefined4 *)(((int)uVar14 >> 0x1f) + extraout_EDX_14 + (uint)CARRY4(uVar14,uVar8));
    local_48 = (undefined4 *)0x6e42bc;
    (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x38))
              (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_MCToday_HMoney_006e4dbc);
  }
  else {
    local_38 = (undefined4 *)0x6e42d2;
    uVar8 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x34))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_MCToday_Exp_006e4de0);
    local_3c = (int *)(local_10 + uVar8);
    local_38 = (undefined4 *)
               (((int)local_10 >> 0x1f) + extraout_EDX_15 + (uint)CARRY4(local_10,uVar8));
    local_40 = (undefined4 *)0x6e42f8;
    (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x38))
              (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_MCToday_Exp_006e4de0);
    local_40 = (undefined4 *)0x6e430c;
    uVar8 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x34))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_MCToday_Money_006e4dfc);
    local_44 = (undefined4 *)(uVar14 + uVar8);
    local_40 = (undefined4 *)(((int)uVar14 >> 0x1f) + extraout_EDX_16 + (uint)CARRY4(uVar14,uVar8));
    local_48 = (undefined4 *)0x6e4332;
    (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x38))
              (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_MCToday_Money_006e4dfc);
  }
  local_38 = (undefined4 *)0x6e433e;
  FUN_00760c5c(*(undefined4 *)PTR_DAT_00786710);
  local_38 = (undefined4 *)0x6e434d;
  FUN_00760c78(*(undefined4 *)PTR_DAT_00786710,local_10);
  local_38 = (undefined4 *)0x6e4359;
  FUN_006c0e10(*(undefined4 *)PTR_DAT_00786530);
  puVar15 = local_2c;
  *in_FS_OFFSET = (int)local_34;
  local_2c = (undefined4 *)0x6e43a9;
  FUN_00407300(&param_4,local_34,puVar15);
LAB_006e43a9:
  puVar10 = local_20;
  *in_FS_OFFSET = (int)local_28;
  local_20 = &LAB_006e4663;
  local_24 = (undefined1 *)0x6e43c1;
  FUN_004059e8(local_260,local_28,puVar10);
  local_24 = (undefined1 *)0x6e43d1;
  FUN_00405300(local_25c,4);
  local_24 = (undefined1 *)0x6e43e1;
  FUN_00405a00(&local_24c,2);
  local_24 = (undefined1 *)0x6e43ec;
  FUN_004052dc(&local_244);
  local_24 = (undefined1 *)0x6e43fc;
  FUN_00405a00(&local_240,7);
  local_24 = (undefined1 *)0x6e4407;
  FUN_004052dc(&local_224);
  local_24 = (undefined1 *)0x6e4417;
  FUN_00405a00(&local_220,2);
  local_24 = (undefined1 *)0x6e4422;
  FUN_004052dc(&local_218);
  local_24 = (undefined1 *)0x6e442d;
  FUN_004059e8(&local_214);
  local_24 = (undefined1 *)0x6e443d;
  FUN_00405300(&local_210,3);
  local_24 = (undefined1 *)0x6e444d;
  FUN_00405a00(&local_204,3);
  local_24 = (undefined1 *)0x6e4458;
  FUN_004052dc(&local_1f8);
  local_24 = (undefined1 *)0x6e4468;
  FUN_00405a00(&local_1f4,4);
  local_24 = (undefined1 *)0x6e4473;
  FUN_004052dc(&local_1e4);
  local_24 = (undefined1 *)0x6e4483;
  FUN_00405a00(&local_1e0,2);
  local_24 = (undefined1 *)0x6e448e;
  FUN_004052dc(&local_1d8);
  local_24 = (undefined1 *)0x6e4499;
  FUN_004059e8(&local_1d4);
  local_24 = (undefined1 *)0x6e44a9;
  FUN_00405300(&local_1d0,2);
  local_24 = (undefined1 *)0x6e44b9;
  FUN_00405a00(&local_1c8,2);
  local_24 = (undefined1 *)0x6e44c9;
  FUN_00405300(&local_1c0,2);
  local_24 = (undefined1 *)0x6e44d4;
  FUN_004059e8(&local_1b8);
  local_24 = (undefined1 *)0x6e44e4;
  FUN_00405300(&local_1b4,2);
  local_24 = (undefined1 *)0x6e44f4;
  FUN_00405a00(&local_1ac,2);
  local_24 = (undefined1 *)0x6e4504;
  FUN_00405300(&local_1a4,5);
  local_24 = (undefined1 *)0x6e450f;
  FUN_004059e8(&local_190);
  local_24 = (undefined1 *)0x6e451a;
  FUN_004052dc(&local_18c);
  local_24 = (undefined1 *)0x6e452a;
  FUN_00405a00(&local_188,3);
  local_24 = (undefined1 *)0x6e453a;
  FUN_00405300(&local_17c,6);
  local_24 = (undefined1 *)0x6e4545;
  FUN_004059e8(&local_164);
  local_24 = (undefined1 *)0x6e455b;
  FUN_00405f54(&local_160,PTR_DAT_005e53f8,2);
  local_24 = (undefined1 *)0x6e456b;
  FUN_00405300(&local_158,0x12);
  local_24 = (undefined1 *)0x6e4581;
  FUN_00405f54(&local_110,PTR_DAT_005e53f8,10);
  local_24 = (undefined1 *)0x6e4591;
  FUN_00405300(&local_e8,4);
  local_24 = (undefined1 *)0x6e45a7;
  FUN_00405f54(&local_d4,PTR_DAT_005e53f8,2);
  local_24 = (undefined1 *)0x6e45b2;
  FUN_00407300(&local_d8);
  local_24 = (undefined1 *)0x6e45c8;
  FUN_00405f54(&local_cc,PTR_DAT_005e53f8,5);
  local_24 = (undefined1 *)0x6e45d8;
  FUN_00405300(&local_b8,4);
  local_24 = (undefined1 *)0x6e45ee;
  FUN_00405f54(&local_a8,PTR_DAT_005e53f8,2);
  local_24 = (undefined1 *)0x6e45fe;
  FUN_00405300(&local_a0,2);
  local_24 = (undefined1 *)0x6e4614;
  FUN_00405f54(&local_98,PTR_DAT_005e53f8,2);
  local_24 = (undefined1 *)0x6e461f;
  FUN_004059e8(&local_90);
  local_24 = (undefined1 *)0x6e4635;
  FUN_00405f54(&local_8c,PTR_DAT_005e53f8,2);
  local_24 = (undefined1 *)0x6e4643;
  FUN_00405f08(local_84,PTR_DAT_006cc510);
  local_24 = (undefined1 *)0x6e4650;
  FUN_00405300(&local_38,5);
  local_24 = (undefined1 *)0x6e4658;
  FUN_00407300(&param_4);
  return;
}

