// rea decompile_all
// name: FUN_006d2aac
// address: 0x6d2aac
// body: available
// range: 0x6d2aac-0x6d2b8a inclusive
// range: 0x6d2bf3-0x6d2ccc inclusive
// range: 0x6d2d0d-0x6d4179 inclusive
// range: 0x6d4184-0x6d4346 inclusive
// range: 0x6d4351-0x6d44e7 inclusive
// range: 0x6d44f2-0x6d7b8d inclusive
// range: 0x6d7bca-0x6d82c0 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6d2afc (push 0x6d82c1 followed by fs-segment stack chaining); handler 0x6d82c1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6d2b2d (push 0x6d7b8e followed by fs-segment stack chaining); handler 0x6d7b8e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6d4079 (push 0x6d417a followed by fs-segment stack chaining); handler 0x6d417a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6d429a (push 0x6d4347 followed by fs-segment stack chaining); handler 0x6d4347 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6d443b (push 0x6d44e8 followed by fs-segment stack chaining); handler 0x6d44e8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006d2aac(undefined4 param_1,ushort param_2,undefined4 param_3,int *param_4)

{
  int ***pppiVar1;
  undefined1 *puVar2;
  char cVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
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
  int extraout_EDX_17;
  int extraout_EDX_18;
  int extraout_EDX_19;
  int extraout_EDX_20;
  int extraout_EDX_21;
  int extraout_EDX_22;
  int extraout_EDX_23;
  int extraout_EDX_24;
  int extraout_EDX_25;
  int extraout_EDX_26;
  int extraout_EDX_27;
  int extraout_EDX_28;
  int extraout_EDX_29;
  int extraout_EDX_30;
  int extraout_EDX_31;
  int extraout_EDX_32;
  int extraout_EDX_33;
  int extraout_EDX_34;
  int extraout_EDX_35;
  int extraout_EDX_36;
  int extraout_EDX_37;
  int extraout_EDX_38;
  int extraout_EDX_39;
  int extraout_EDX_40;
  int extraout_EDX_41;
  int extraout_EDX_42;
  int extraout_EDX_43;
  int extraout_EDX_44;
  int extraout_EDX_45;
  int extraout_EDX_46;
  int extraout_EDX_47;
  int extraout_EDX_48;
  int extraout_EDX_49;
  int extraout_EDX_50;
  int extraout_EDX_51;
  int extraout_EDX_52;
  int extraout_EDX_53;
  int iVar8;
  undefined4 *puVar9;
  uint uVar10;
  int **ppiVar11;
  int *in_FS_OFFSET;
  bool bVar12;
  undefined1 uVar13;
  undefined1 local_5c8 [4];
  undefined1 local_5c4 [4];
  undefined4 local_5c0;
  undefined4 local_5bc;
  undefined4 local_5b8;
  undefined4 local_5b4 [2];
  int ***local_5ac;
  undefined1 local_5a8;
  undefined4 *local_5a4;
  undefined1 local_5a0;
  undefined4 *local_59c;
  undefined1 local_598;
  undefined4 *local_594;
  undefined1 local_590;
  undefined4 *local_58c;
  undefined1 local_588;
  undefined4 local_584 [2];
  undefined4 local_57c [2];
  undefined4 local_574 [2];
  int local_56c;
  undefined1 local_568;
  undefined4 *local_564;
  undefined1 local_560;
  undefined4 *local_55c;
  undefined1 local_558;
  undefined4 *local_554;
  undefined1 local_550;
  undefined4 local_54c;
  undefined4 local_548;
  undefined4 local_544;
  undefined4 local_540;
  undefined4 local_53c;
  undefined4 local_538;
  undefined4 local_534;
  undefined4 *local_530;
  int ***local_52c;
  int ***local_528;
  undefined4 *local_524;
  int ***local_520;
  int ***local_51c;
  int local_518;
  int ***local_514;
  int ***local_510;
  int local_50c;
  int ***local_508;
  int ***local_504;
  int *local_500;
  int *local_4fc;
  int *local_4f8;
  int *local_4f4;
  undefined4 local_4f0;
  int ***local_4ec;
  int ***local_4e8;
  undefined4 local_4e4;
  undefined4 local_4e0;
  undefined4 local_4dc;
  int **local_4d8;
  undefined4 *local_4d4;
  int ***local_4d0;
  undefined4 *local_4cc;
  int ***local_4c8;
  int *local_4c4;
  int *local_4c0;
  undefined4 local_4bc;
  undefined4 local_4b8;
  int **local_4b4;
  int *local_4b0;
  int local_4ac;
  int ***local_4a8;
  int local_4a4;
  int ***local_4a0;
  int *local_49c;
  int *local_498;
  int *local_494;
  int *local_490;
  int ***local_48c;
  int ***local_488;
  int ***local_484;
  int ***local_480;
  int *local_47c;
  int *local_478;
  int *local_474;
  undefined4 local_470;
  undefined4 local_46c;
  undefined4 local_468;
  int ***local_464;
  int ***local_460;
  undefined4 local_45c;
  int ***local_458;
  undefined4 local_454;
  int **local_450;
  int ***local_44c;
  int ***local_448;
  undefined4 local_444;
  int ***local_440;
  int ***local_43c;
  int *local_438;
  undefined4 local_434;
  undefined4 local_430;
  int ***local_42c;
  undefined4 local_428;
  int ***local_424;
  int ***local_420;
  undefined4 local_41c;
  int ***local_418;
  int ***local_414;
  undefined4 local_410;
  undefined4 local_40c;
  undefined4 local_408;
  int **local_404;
  int ***local_400;
  undefined4 local_3fc;
  undefined4 local_3f8;
  int ***local_3f4;
  undefined4 local_3f0;
  undefined4 local_3ec;
  undefined4 local_3e8;
  undefined4 local_3e4;
  undefined4 *local_3e0;
  int ***local_3dc;
  undefined4 local_3d8;
  undefined4 *local_3d4;
  int ***local_3d0;
  int ***local_3cc;
  undefined4 local_3c8;
  undefined4 local_3c4;
  int *local_3c0;
  int local_3bc;
  undefined4 *local_3b8;
  int ***local_3b4;
  undefined4 local_3b0;
  undefined4 *local_3ac;
  int ***local_3a8;
  undefined4 local_3a4;
  undefined4 *local_3a0;
  int ***local_39c;
  int ***local_398;
  int *local_394;
  undefined4 local_390;
  int *local_38c;
  undefined4 local_388;
  int *local_384;
  int *local_380;
  int *local_37c;
  int *local_378;
  int *local_374;
  int *local_370;
  int local_36c;
  int *local_368;
  int *local_364;
  undefined4 *local_360;
  int ***local_35c;
  int *local_358;
  int *local_354;
  int *local_350;
  int *local_34c;
  int *local_348;
  undefined4 *local_344;
  int ***local_340;
  int ***local_33c;
  int local_338;
  int ***local_334;
  int ***local_330;
  int *local_32c;
  int *local_328;
  int *local_324;
  int *local_320;
  int *local_31c;
  undefined4 *local_318;
  int ***local_314;
  int ***local_310;
  int local_30c;
  int ***local_308;
  int ***local_304;
  int *local_300;
  int *local_2fc;
  int *local_2f8;
  int *local_2f4;
  int *local_2f0;
  undefined4 *local_2ec;
  int ***local_2e8;
  int ***local_2e4;
  int local_2e0;
  int ***local_2dc;
  int ***local_2d8;
  int *local_2d4;
  int *local_2d0;
  int *local_2cc;
  int *local_2c8;
  int *local_2c4;
  int ***local_2c0;
  int ***local_2bc;
  undefined4 local_2b8;
  undefined4 local_2b4;
  undefined4 local_2b0;
  undefined4 local_2ac;
  int ***local_2a8;
  int ***local_2a4;
  undefined4 local_2a0;
  undefined4 local_29c;
  undefined4 local_298;
  undefined4 local_294;
  undefined4 local_290;
  undefined4 local_28c;
  undefined4 local_288;
  undefined4 local_284;
  undefined4 local_280;
  undefined4 local_27c;
  undefined4 local_278;
  undefined4 local_274;
  undefined4 local_270;
  int ***local_26c;
  int ***local_268;
  undefined4 local_264;
  int ***local_260;
  int ***local_25c;
  int *local_258;
  int *local_254;
  undefined4 local_250;
  int *local_24c;
  int *local_248;
  int *local_244;
  int *local_240;
  undefined4 local_23c;
  undefined4 local_238;
  undefined4 local_234;
  int local_230;
  int ***local_22c;
  int ***local_228;
  undefined4 local_224;
  undefined4 local_220;
  undefined4 local_21c;
  undefined4 local_218;
  undefined4 local_214;
  int local_210;
  int ***local_20c;
  int ***local_208;
  undefined4 local_204;
  int *local_200;
  undefined4 local_1fc;
  int *local_1f8;
  undefined4 local_1f4;
  undefined4 local_1f0;
  int *local_1ec;
  int local_1e8;
  int ***local_1e4;
  int ***local_1e0;
  int *local_1dc;
  undefined4 local_1d8;
  int *local_1d4;
  int *local_1d0;
  int *local_1cc;
  int *local_1c8;
  undefined4 local_1c4;
  int local_1c0;
  int ***local_1bc;
  int ***local_1b8;
  undefined4 local_1b4;
  int local_1b0;
  int ***local_1ac;
  int ***local_1a8;
  int *local_1a4;
  int local_1a0;
  int *local_19c;
  int *local_198;
  int *local_194;
  int *local_190;
  int *local_18c;
  int *local_188;
  undefined4 local_184;
  undefined4 local_180;
  undefined4 *local_17c;
  int ***local_178;
  int ***local_174;
  undefined4 local_170;
  undefined4 *local_16c;
  int ***local_168;
  int ***local_164;
  int local_160;
  int *local_15c;
  undefined4 local_158;
  undefined4 *local_154;
  int ***local_150;
  int ***local_14c;
  undefined4 local_148;
  undefined4 *local_144;
  int ***local_140;
  int ***local_13c;
  int *local_138;
  int local_134;
  int *local_130;
  int *local_12c;
  int *local_128;
  int *local_124;
  int *local_120;
  int *local_11c;
  int *local_118;
  int local_114;
  int ***local_110;
  int ***local_10c;
  int local_108;
  int ***local_104;
  int ***local_100;
  int local_fc;
  int ***local_f8;
  int ***local_f4;
  undefined4 local_f0;
  int ***local_ec;
  int ***local_e8;
  undefined4 local_e4;
  int ***local_e0;
  int ***local_dc;
  undefined4 local_d8;
  undefined *local_d4;
  int ***local_d0;
  int ***local_cc;
  int ***local_c8;
  int *local_c4;
  int *local_c0;
  int ***local_bc;
  int ***local_b8;
  undefined *local_b4;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined4 local_a8;
  int *local_a4 [2];
  int ***local_9c;
  int ***local_98;
  int local_84;
  int local_80;
  int local_6c;
  undefined4 uStack_60;
  undefined4 uStack_5c;
  undefined *puStack_58;
  undefined4 *local_54;
  int ***local_50;
  int ***local_4c;
  int ***local_48;
  int ***local_44;
  int ***local_40;
  undefined4 uStack_3c;
  int ***local_38;
  int ***local_34;
  int ***local_30;
  int ***local_2c;
  int local_28;
  int local_24;
  undefined1 *local_20;
  uint uVar14;
  uint uVar15;
  int local_10;
  int **appiStack_c [2];
  
  iVar7 = 0xb8;
  do {
    iVar7 = iVar7 + -1;
  } while (iVar7 != 0);
  LOCK();
  UNLOCK();
  puVar9 = (undefined4 *)0x0;
  ppiVar11 = local_a4;
  for (iVar7 = 0x14; iVar7 != 0; iVar7 = iVar7 + -1) {
    *ppiVar11 = (int *)*puVar9;
    puVar9 = puVar9 + 1;
    ppiVar11 = ppiVar11 + 1;
  }
  local_20 = (undefined1 *)0x6d2ae9;
  FUN_0040604c(local_a4,PTR_DAT_006cc4e0);
  local_20 = (undefined1 *)0x6d2af1;
  FUN_00407374(param_4);
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_28;
  uVar10 = 0;
  iVar8 = 0;
  uStack_3c = (int ***)((uint)uStack_3c & 0xffffff);
  uVar15 = 0;
  iVar7 = -1;
  uVar14 = 0;
  local_20 = (undefined1 *)0x0;
  local_24 = 0;
  local_30 = (int ***)&LAB_006d7b8e;
  local_34 = (int ***)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_34;
  local_38 = (int ***)0x6d2b41;
  local_2c = appiStack_c + 2;
  (**(code **)(*param_4 + 0x8c))(param_4,&local_a8);
  bVar12 = true;
  local_38 = (int ***)0x6d2b4e;
  FUN_00405cb0(local_a8);
  if (bVar12) {
    *in_FS_OFFSET = (int)local_34;
    goto LAB_006d7bd2;
  }
  if (param_2 < 0x51) {
    if (param_2 == 0x50) {
      local_38 = (int ***)0x6d31d2;
      (**(code **)(*param_4 + 0x24))(param_4,&DAT_006d83dc,&local_e4);
      local_38 = (int ***)0x6d31e0;
      FUN_00407318(&param_4,local_e4);
      local_38 = (int ***)0x6d31ed;
      uVar15 = (**(code **)(*param_4 + 0x34))(param_4,u_tmpexp_006d83e8);
      local_38 = (int ***)0x6d31fd;
      iVar8 = (**(code **)(*param_4 + 0x5c))(param_4,u_farmlandstatus_006d842c);
      if (-1 < *(int *)(iVar8 + 8) + -1) {
        local_10 = 0;
        local_54 = (undefined4 *)*(int *)(iVar8 + 8);
        do {
          local_38 = (int ***)0x6d3221;
          uVar5 = (**(code **)(*param_4 + 0x5c))(param_4,u_farmlandstatus_006d842c);
          local_38 = (int ***)0x6d322c;
          FUN_005ecadc(uVar5,local_10,&local_40);
          local_38 = (int ***)0x6d3239;
          iVar7 = (*(code *)(*local_40)[0xd])(local_40,u_landid_006d8458);
          *(undefined1 *)(*(int *)(*(int *)PTR_DAT_0078692c + 0xa4) + -0x4f + iVar7 * 0x68) = 0;
          local_38 = (int ***)&LAB_006d8470;
          uStack_3c = (int ***)0x6d3266;
          FUN_0040d0a8(iVar7,&local_e8);
          uStack_3c = local_e8;
          local_40 = (int ***)&DAT_006d84a8;
          local_44 = (int ***)0x6d327f;
          FUN_0040d0a8(uVar15,&local_ec);
          local_44 = local_ec;
          local_48 = (int ***)0x6d3292;
          FUN_0040565c(&local_44,4);
          local_38 = (int ***)0x6d32a4;
          FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff0000);
          local_10 = local_10 + 1;
          local_54 = (undefined4 *)((int)local_54 + -1);
        } while (local_54 != (undefined4 *)0x0);
        local_54 = (undefined4 *)0x0;
      }
    }
    else if (param_2 < 0x1b) {
      if (param_2 == 0x1a) {
        local_38 = (int ***)0x6d4d51;
        iVar8 = (**(code **)(*param_4 + 0x90))();
        if (iVar8 == 0) {
          local_38 = (int ***)0x6d4f19;
          iVar8 = (**(code **)(*param_4 + 0x34))(param_4,u_code_006d8508);
          if ((extraout_EDX_07 == 0) && (iVar8 == 1)) {
            local_38 = (int ***)0x6d4f39;
            FUN_00405374(&local_38,local_a4[0]);
            local_38 = (int ***)0x6d4f46;
            uVar15 = (**(code **)(*param_4 + 0x34))(param_4,&DAT_006d8558);
            local_38 = (int ***)0x6d4f58;
            uVar14 = (**(code **)(*param_4 + 0x34))(param_4,u_money_006d8738);
            local_38 = (int ***)0x6d4f6a;
            iVar7 = (**(code **)(*param_4 + 0x34))(param_4,u_farmlandIndex_006d8538);
            iVar7 = iVar7 + 1;
            local_38 = (int ***)0x6d4f7d;
            (**(code **)(*param_4 + 0x2c))(param_4,u_levelUp_006d8578);
            local_38 = (int ***)&DAT_006d874c;
            uStack_3c = (int ***)&DAT_006d874c;
            local_40 = (int ***)&DAT_006d875c;
            local_44 = (int ***)0x6d4f9b;
            FUN_0040d0a8(iVar7,&local_2e4);
            local_44 = local_2e4;
            local_48 = (int ***)&DAT_006d8770;
            local_4c = (int ***)0x6d4fb3;
            FUN_0040d0a8(uVar15,&local_2e8);
            local_4c = local_2e8;
            local_50 = (int ***)&DAT_006d84fc;
            local_54 = (undefined4 *)0x6d4fcb;
            FUN_0040d0a8(uVar14,&local_2ec);
            local_54 = local_2ec;
            puStack_58 = (undefined *)0x6d4fde;
            FUN_0040565c(&local_44,8);
            local_38 = (int ***)0x6d4ff0;
            FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff0000);
          }
        }
        else {
          local_38 = (int ***)0x6d4d64;
          iVar8 = (**(code **)(*param_4 + 0x90))();
          if (-1 < *(int *)(iVar8 + 8) + -1) {
            local_10 = 0;
            local_54 = (undefined4 *)*(int *)(iVar8 + 8);
            do {
              local_38 = (int ***)0x6d4d86;
              uVar5 = (**(code **)(*param_4 + 0x90))();
              local_38 = (int ***)0x6d4d94;
              FUN_005ecadc(uVar5,local_10,&local_2c4);
              local_38 = (int ***)0x6d4da4;
              iVar8 = (**(code **)(*local_2c4 + 0x34))(local_2c4,u_code_006d8508);
              if ((extraout_EDX_06 == 0) && (iVar8 == 1)) {
                local_38 = (int ***)0x6d4dc4;
                FUN_00405374(&local_38,local_a4[0]);
                local_38 = (int ***)0x6d4dcf;
                uVar5 = (**(code **)(*param_4 + 0x90))();
                local_38 = (int ***)0x6d4ddd;
                FUN_005ecadc(uVar5,local_10,&local_2c8);
                local_38 = (int ***)0x6d4ded;
                iVar8 = (**(code **)(*local_2c8 + 0x34))(local_2c8,&DAT_006d8558);
                uVar15 = uVar15 + iVar8;
                local_38 = (int ***)0x6d4dfd;
                uVar5 = (**(code **)(*param_4 + 0x90))();
                local_38 = (int ***)0x6d4e0b;
                FUN_005ecadc(uVar5,local_10,&local_2cc);
                local_38 = (int ***)0x6d4e1b;
                iVar6 = (**(code **)(*local_2cc + 0x34))(local_2cc,u_money_006d8738);
                uVar14 = uVar14 + iVar6;
                local_38 = (int ***)0x6d4e2b;
                uVar5 = (**(code **)(*param_4 + 0x90))();
                local_38 = (int ***)0x6d4e39;
                FUN_005ecadc(uVar5,local_10,&local_2d0);
                local_38 = (int ***)0x6d4e49;
                iVar7 = (**(code **)(*local_2d0 + 0x34))(local_2d0,u_farmlandIndex_006d8538);
                iVar7 = iVar7 + 1;
                if (uStack_3c._3_1_ == '\0') {
                  local_38 = (int ***)0x6d4e60;
                  uVar5 = (**(code **)(*param_4 + 0x90))();
                  local_38 = (int ***)0x6d4e6e;
                  FUN_005ecadc(uVar5,local_10,&local_2d4);
                  local_38 = (int ***)0x6d4e7e;
                  (**(code **)(*local_2d4 + 0x2c))(local_2d4,u_levelUp_006d8578);
                }
                local_38 = (int ***)&DAT_006d874c;
                uStack_3c = (int ***)&DAT_006d874c;
                local_40 = (int ***)&DAT_006d875c;
                local_44 = (int ***)0x6d4ea6;
                FUN_0040d0a8(iVar7,&local_2d8);
                local_44 = local_2d8;
                local_48 = (int ***)&DAT_006d8770;
                local_4c = (int ***)0x6d4ebe;
                FUN_0040d0a8(iVar8,&local_2dc);
                local_4c = local_2dc;
                local_50 = (int ***)&DAT_006d84fc;
                local_54 = (undefined4 *)0x6d4ed6;
                FUN_0040d0a8(iVar6,&local_2e0);
                local_54 = (undefined4 *)local_2e0;
                puStack_58 = (undefined *)0x6d4ee9;
                FUN_0040565c(&local_44,8);
                local_38 = (int ***)0x6d4efb;
                FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff0000);
              }
              local_10 = local_10 + 1;
              local_54 = (undefined4 *)((int)local_54 + -1);
            } while (local_54 != (undefined4 *)0x0);
            local_54 = (undefined4 *)0x0;
          }
        }
      }
      else {
        uVar13 = param_2 == 0x19;
        switch(param_2) {
        case 1:
          local_38 = (int ***)0x6d62db;
          iVar8 = (**(code **)(*param_4 + 0x34))(param_4,u_code_006d8508);
          if ((extraout_EDX_21 == 0) && (iVar8 == 1)) {
            local_38 = (int ***)0x6d62fa;
            uVar5 = (**(code **)(*param_4 + 0x5c))(param_4,u_seeds_006d8998);
            local_38 = (int ***)0x6d6307;
            FUN_005ecadc(uVar5,0,&local_438);
            local_38 = (int ***)0x6d631d;
            (**(code **)(*local_438 + 0x4c))(local_438,u_cName_006d89a8,&local_434);
            local_38 = (int ***)0x6d632b;
            FUN_00405564(&local_2c,local_434);
            local_38 = (int ***)0x6d6338;
            uVar5 = (**(code **)(*param_4 + 0x34))(param_4,u_total_006d89b8);
            local_38 = (int ***)0x6d6347;
            local_28 = (**(code **)(*param_4 + 0x34))(param_4,&PTR_LAB_006d8318);
            local_38 = (int ***)&DAT_006d89cc;
            uStack_3c = local_2c;
            local_40 = (int ***)&DAT_006d8360;
            local_44 = (int ***)0x6d6365;
            FUN_0040d0a8(local_28,&local_43c);
            local_44 = local_43c;
            local_48 = (int ***)&DAT_006d89ec;
            local_4c = (int ***)0x6d637d;
            FUN_0040d0a8(uVar5,&local_440);
            local_4c = local_440;
            local_50 = (int ***)0x6d6390;
            FUN_0040565c(&local_44,6);
            local_38 = (int ***)0x6d63a2;
            FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff);
          }
          break;
        case 2:
          local_38 = (int ***)0x6d4514;
          iVar8 = (**(code **)(*param_4 + 0x90))();
          if (iVar8 == 0) {
            local_38 = (int ***)0x6d478f;
            iVar8 = (**(code **)(*param_4 + 0x34))(param_4,u_code_006d8508);
            if ((extraout_EDX_04 == 0) && (iVar8 == 1)) {
              local_38 = (int ***)0x6d47ae;
              uVar5 = (**(code **)(*param_4 + 0x34))(param_4,&DAT_006d852c);
              local_38 = (int ***)0x6d47bd;
              iVar7 = (**(code **)(*param_4 + 0x34))(param_4,u_farmlandIndex_006d8538);
              local_38 = (int ***)0x6d47ce;
              uVar4 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,uVar5);
              *(undefined4 *)(*(int *)(*(int *)PTR_DAT_0078692c + 0xa0) + 0xc + iVar7 * 0x68) =
                   uVar4;
              *(undefined1 *)(*(int *)(*(int *)PTR_DAT_0078692c + 0xa0) + 0x19 + iVar7 * 0x68) = 1;
              iVar7 = iVar7 + 1;
              local_38 = (int ***)0x6d4807;
              iVar8 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,uVar5);
              local_38 = (int ***)0x6d4812;
              FUN_00405374(&local_2c,*(undefined4 *)(iVar8 + 0x10));
              local_38 = (int ***)0x6d481f;
              uVar15 = (**(code **)(*param_4 + 0x34))(param_4,&DAT_006d8558);
              uVar13 = uVar15 == 0;
              local_38 = (int ***)0x6d4837;
              (**(code **)(*param_4 + 0x4c))(param_4,&DAT_006d8558,&local_264);
              local_38 = (int ***)0x6d4847;
              FUN_00405cb0(local_264,&DAT_006d85e0);
              if ((bool)uVar13) {
                local_38 = (int ***)0x6d485f;
                (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x30))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_NCToday_FreshExp_006d86b4,1)
                ;
              }
              else {
                local_38 = (int ***)0x6d4877;
                (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x30))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_NCToday_FreshExp_006d86b4,0)
                ;
              }
              local_38 = (int ***)0x6d4884;
              (**(code **)(*param_4 + 0x2c))(param_4,u_levelUp_006d8578);
              local_38 = (int ***)&DAT_006d85b8;
              uStack_3c = (int ***)0x6d489a;
              FUN_0040d0a8(iVar7,&local_268);
              uStack_3c = local_268;
              local_40 = (int ***)&DAT_006d8484;
              local_44 = local_2c;
              local_48 = (int ***)&DAT_006d8498;
              local_4c = (int ***)0x6d48ba;
              FUN_0040d0a8(uVar15,&local_26c);
              local_4c = local_26c;
              local_50 = (int ***)0x6d48cd;
              FUN_0040565c(&local_44,6);
              if (local_30 != (int ***)0x0) {
                local_38 = local_44;
                uStack_3c = (int ***)&DAT_006d863c;
                local_40 = local_30;
                local_44 = (int ***)0x6d48eb;
                FUN_0040565c(&local_44,3);
              }
              local_38 = (int ***)0x6d48fd;
              FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff0000);
            }
            else if (-1 < (int)DAT_007861d0 + -1) {
              local_54 = DAT_007861d0;
              local_10 = 0;
              do {
                local_38 = (int ***)0x6d4929;
                FUN_0040d0a8(local_10,&local_274);
                local_38 = (int ***)0x6d4939;
                FUN_004055a4(&local_274,s__code_006d86e0);
                local_38 = (int ***)0x6d494a;
                FUN_00405b74(&local_270,local_274);
                local_38 = (int ***)0x6d4958;
                iVar8 = (**(code **)(*param_4 + 0x34))(param_4,local_270);
                if ((extraout_EDX_05 == 0) && (iVar8 == 1)) {
                  local_38 = (int ***)0x6d4978;
                  FUN_0040d0a8(local_10,&local_27c);
                  local_38 = (int ***)0x6d4988;
                  FUN_004055a4(&local_27c,&DAT_006d86f0);
                  local_38 = (int ***)0x6d4999;
                  FUN_00405b74(&local_278,local_27c);
                  local_38 = (int ***)0x6d49a7;
                  uVar5 = (**(code **)(*param_4 + 0x34))(param_4,local_278);
                  local_38 = (int ***)0x6d49b7;
                  FUN_0040d0a8(local_10,&local_284);
                  local_38 = (int ***)0x6d49c7;
                  FUN_004055a4(&local_284,s__farmlandIndex_006d8700);
                  local_38 = (int ***)0x6d49d8;
                  FUN_00405b74(&local_280,local_284);
                  local_38 = (int ***)0x6d49e6;
                  iVar7 = (**(code **)(*param_4 + 0x34))(param_4,local_280);
                  local_38 = (int ***)0x6d49f7;
                  uVar4 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,uVar5);
                  *(undefined4 *)(*(int *)(*(int *)PTR_DAT_0078692c + 0xa0) + 0xc + iVar7 * 0x68) =
                       uVar4;
                  *(undefined1 *)(*(int *)(*(int *)PTR_DAT_0078692c + 0xa0) + 0x19 + iVar7 * 0x68) =
                       1;
                  iVar7 = iVar7 + 1;
                  local_38 = (int ***)0x6d4a30;
                  iVar8 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,uVar5);
                  local_38 = (int ***)0x6d4a3b;
                  FUN_00405374(&local_2c,*(undefined4 *)(iVar8 + 0x10));
                  local_38 = (int ***)0x6d4a49;
                  FUN_0040d0a8(local_10,&local_28c);
                  local_38 = (int ***)0x6d4a59;
                  FUN_004055a4(&local_28c,&DAT_006d8718);
                  local_38 = (int ***)0x6d4a6a;
                  FUN_00405b74(&local_288,local_28c);
                  local_38 = (int ***)0x6d4a78;
                  iVar8 = (**(code **)(*param_4 + 0x34))(param_4,local_288);
                  uVar15 = uVar15 + iVar8;
                  uVar13 = uVar15 == 0;
                  local_38 = (int ***)0x6d4a8b;
                  FUN_0040d0a8(local_10,&local_298);
                  local_38 = (int ***)0x6d4a9b;
                  FUN_004055a4(&local_298,&DAT_006d8718);
                  local_38 = (int ***)0x6d4aac;
                  FUN_00405b74(&local_294,local_298);
                  local_38 = (int ***)0x6d4ac0;
                  (**(code **)(*param_4 + 0x4c))(param_4,local_294,&local_290);
                  local_38 = (int ***)0x6d4ad0;
                  FUN_00405cb0(local_290,&DAT_006d85e0);
                  if ((bool)uVar13) {
                    local_38 = (int ***)0x6d4ae8;
                    (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x30))
                              (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),
                               u_NCToday_FreshExp_006d86b4,1);
                  }
                  else {
                    local_38 = (int ***)0x6d4b00;
                    (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x30))
                              (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),
                               u_NCToday_FreshExp_006d86b4,0);
                  }
                  local_38 = (int ***)0x6d4b0e;
                  FUN_0040d0a8(local_10,&local_2a0);
                  local_38 = (int ***)0x6d4b1e;
                  FUN_004055a4(&local_2a0,s__levelUp_006d8728);
                  local_38 = (int ***)0x6d4b2f;
                  FUN_00405b74(&local_29c,local_2a0);
                  local_38 = (int ***)0x6d4b3d;
                  (**(code **)(*param_4 + 0x2c))(param_4,local_29c);
                  local_38 = (int ***)&DAT_006d85b8;
                  uStack_3c = (int ***)0x6d4b53;
                  FUN_0040d0a8(iVar7,&local_2a4);
                  uStack_3c = local_2a4;
                  local_40 = (int ***)&DAT_006d8484;
                  local_44 = local_2c;
                  local_48 = (int ***)&DAT_006d8498;
                  local_4c = (int ***)0x6d4b73;
                  FUN_0040d0a8(iVar8,&local_2a8);
                  local_4c = local_2a8;
                  local_50 = (int ***)0x6d4b86;
                  FUN_0040565c(&local_44,6);
                  if (local_30 != (int ***)0x0) {
                    local_38 = local_44;
                    uStack_3c = (int ***)&DAT_006d863c;
                    local_40 = local_30;
                    local_44 = (int ***)0x6d4ba4;
                    FUN_0040565c(&local_44,3);
                  }
                  local_38 = (int ***)0x6d4bb6;
                  FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff0000);
                }
                local_10 = local_10 + 1;
                local_54 = (undefined4 *)((int)local_54 + -1);
              } while (local_54 != (undefined4 *)0x0);
            }
          }
          else {
            local_38 = (int ***)0x6d4527;
            iVar8 = (**(code **)(*param_4 + 0x90))();
            if (-1 < *(int *)(iVar8 + 8) + -1) {
              local_10 = 0;
              local_54 = (undefined4 *)*(int *)(iVar8 + 8);
              do {
                local_38 = (int ***)0x6d4549;
                uVar5 = (**(code **)(*param_4 + 0x90))();
                local_38 = (int ***)0x6d4557;
                FUN_005ecadc(uVar5,local_10,&local_240);
                local_38 = (int ***)0x6d4567;
                iVar8 = (**(code **)(*local_240 + 0x34))(local_240,u_code_006d8508);
                if ((extraout_EDX_03 == 0) && (iVar8 == 1)) {
                  local_38 = (int ***)0x6d4584;
                  uVar5 = (**(code **)(*param_4 + 0x90))();
                  local_38 = (int ***)0x6d4592;
                  FUN_005ecadc(uVar5,local_10,&local_244);
                  local_38 = (int ***)0x6d45a2;
                  uVar5 = (**(code **)(*local_244 + 0x34))(local_244,&DAT_006d852c);
                  local_38 = (int ***)0x6d45af;
                  uVar4 = (**(code **)(*param_4 + 0x90))();
                  local_38 = (int ***)0x6d45bd;
                  FUN_005ecadc(uVar4,local_10,&local_248);
                  local_38 = (int ***)0x6d45cd;
                  iVar7 = (**(code **)(*local_248 + 0x34))(local_248,u_farmlandIndex_006d8538);
                  local_38 = (int ***)0x6d45de;
                  uVar4 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,uVar5);
                  *(undefined4 *)(*(int *)(*(int *)PTR_DAT_0078692c + 0xa0) + 0xc + iVar7 * 0x68) =
                       uVar4;
                  *(undefined1 *)(*(int *)(*(int *)PTR_DAT_0078692c + 0xa0) + 0x19 + iVar7 * 0x68) =
                       1;
                  iVar7 = iVar7 + 1;
                  local_38 = (int ***)0x6d4617;
                  iVar8 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,uVar5);
                  local_38 = (int ***)0x6d4622;
                  FUN_00405374(&local_2c,*(undefined4 *)(iVar8 + 0x10));
                  local_38 = (int ***)0x6d462d;
                  uVar5 = (**(code **)(*param_4 + 0x90))();
                  local_38 = (int ***)0x6d463b;
                  FUN_005ecadc(uVar5,local_10,&local_24c);
                  local_38 = (int ***)0x6d464b;
                  iVar8 = (**(code **)(*local_24c + 0x34))(local_24c,&DAT_006d8558);
                  uVar15 = uVar15 + iVar8;
                  uVar13 = uVar15 == 0;
                  local_38 = (int ***)0x6d465b;
                  uVar5 = (**(code **)(*param_4 + 0x90))();
                  local_38 = (int ***)0x6d4669;
                  FUN_005ecadc(uVar5,local_10,&local_254);
                  local_38 = (int ***)0x6d467f;
                  (**(code **)(*local_254 + 0x4c))(local_254,&DAT_006d8558,&local_250);
                  local_38 = (int ***)0x6d468f;
                  FUN_00405cb0(local_250,&DAT_006d85e0);
                  if ((bool)uVar13) {
                    local_38 = (int ***)0x6d46a7;
                    (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x30))
                              (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),
                               u_NCToday_FreshExp_006d86b4,1);
                  }
                  else {
                    local_38 = (int ***)0x6d46bf;
                    (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x30))
                              (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),
                               u_NCToday_FreshExp_006d86b4,0);
                  }
                  if (uStack_3c._3_1_ == '\0') {
                    local_38 = (int ***)0x6d46d0;
                    uVar5 = (**(code **)(*param_4 + 0x90))();
                    local_38 = (int ***)0x6d46de;
                    FUN_005ecadc(uVar5,local_10,&local_258);
                    local_38 = (int ***)0x6d46ee;
                    (**(code **)(*local_258 + 0x2c))(local_258,u_levelUp_006d8578);
                  }
                  local_38 = (int ***)&DAT_006d85b8;
                  uStack_3c = (int ***)0x6d470e;
                  FUN_0040d0a8(iVar7,&local_25c);
                  uStack_3c = local_25c;
                  local_40 = (int ***)&DAT_006d8484;
                  local_44 = local_2c;
                  local_48 = (int ***)&DAT_006d8498;
                  local_4c = (int ***)0x6d472e;
                  FUN_0040d0a8(iVar8,&local_260);
                  local_4c = local_260;
                  local_50 = (int ***)0x6d4741;
                  FUN_0040565c(&local_44,6);
                  if (local_30 != (int ***)0x0) {
                    local_38 = local_44;
                    uStack_3c = (int ***)&DAT_006d863c;
                    local_40 = local_30;
                    local_44 = (int ***)0x6d475f;
                    FUN_0040565c(&local_44,3);
                  }
                  local_38 = (int ***)0x6d4771;
                  FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff0000);
                }
                local_10 = local_10 + 1;
                local_54 = (undefined4 *)((int)local_54 + -1);
              } while (local_54 != (undefined4 *)0x0);
              local_54 = (undefined4 *)0x0;
            }
          }
          if (local_44 == (int ***)0x0) {
            local_38 = (int ***)0x6d4bdd;
            (**(code **)(*param_4 + 0x8c))(param_4,&local_2b0);
            local_38 = (int ***)0x6d4bee;
            FUN_00405564(&local_2ac,local_2b0);
            local_38 = (int ***)0x6d4c00;
            FUN_006d28f8(PTR_DAT_006cc754,local_2ac,0);
          }
          break;
        case 3:
          local_38 = (int ***)0x6d3ec0;
          iVar8 = (**(code **)(*param_4 + 0x90))();
          if (iVar8 == 0) {
            local_38 = (int ***)0x6d41b4;
            iVar8 = (**(code **)(*param_4 + 0x34))(param_4,u_code_006d8508);
            if ((extraout_EDX_02 == 0) && (iVar8 == 1)) {
              local_38 = (int ***)0x6d41d3;
              uVar15 = (**(code **)(*param_4 + 0x34))(param_4,&DAT_006d8558);
              local_38 = (int ***)0x6d41e5;
              iVar7 = (**(code **)(*param_4 + 0x34))(param_4,u_farmlandIndex_006d8538);
              *(undefined1 *)(*(int *)(*(int *)PTR_DAT_0078692c + 0xa0) + 0x19 + iVar7 * 0x68) = 0;
              iVar7 = iVar7 + 1;
              local_38 = (int ***)0x6d420f;
              uVar13 = (**(code **)(*param_4 + 0x2c))(param_4,u_levelUp_006d8578);
              uStack_3c = (int ***)CONCAT13(uVar13,(uint3)uStack_3c);
              local_38 = (int ***)0x6d4225;
              (**(code **)(*param_4 + 0x4c))(param_4,u_direction_006d8620,&local_204);
              local_38 = (int ***)0x6d4233;
              FUN_00405564(&local_30,local_204);
              local_38 = (int ***)&DAT_006d85b8;
              uStack_3c = (int ***)0x6d4246;
              FUN_0040d0a8(iVar7,&local_208);
              uStack_3c = local_208;
              local_40 = (int ***)&DAT_006d84a8;
              local_44 = (int ***)0x6d425e;
              FUN_0040d0a8(uVar15,&local_20c);
              local_44 = local_20c;
              local_48 = (int ***)0x6d4271;
              FUN_0040565c(&local_44,4);
              if (local_30 != (int ***)0x0) {
                local_48 = local_44;
                local_4c = (int ***)&DAT_006d863c;
                local_50 = local_30;
                local_54 = (undefined4 *)0x6d428f;
                FUN_0040565c(&local_44,3);
              }
              local_4c = (int ***)&LAB_006d4347;
              local_50 = (int ***)*in_FS_OFFSET;
              *in_FS_OFFSET = (int)&local_50;
              local_54 = (undefined4 *)0x6d42b0;
              local_48 = appiStack_c + 2;
              (**(code **)(*param_4 + 0x24))(param_4,u_randsend_006d8644,&local_210);
              if (local_210 != 0) {
                local_48 = (int ***)&DAT_006d8660;
                local_4c = (int ***)0x6d42d2;
                uVar5 = (**(code **)(*param_4 + 0x34))(param_4,u_randsend_id_006d8678);
                local_4c = (int ***)0x6d42e0;
                iVar8 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,uVar5);
                local_4c = *(int ****)(iVar8 + 0x10);
                local_50 = (int ***)&DAT_006d8360;
                local_54 = (undefined4 *)0x6d42f8;
                FUN_0040565c(&local_218,4);
                local_54 = (undefined4 *)0x6d4309;
                FUN_00405b74(&local_214,local_218);
                local_54 = &local_214;
                puStack_58 = (undefined *)0x6d4323;
                (**(code **)(*param_4 + 0x4c))(param_4,u_randsend_num_006d8694,&local_21c);
                pppiVar1 = local_44;
                local_44 = (int ***)0x6d432f;
                FUN_00405ba0(pppiVar1,local_21c);
                local_44 = (int ***)0x6d433d;
                FUN_00405564(&local_44,local_214);
              }
              *in_FS_OFFSET = (int)local_40;
              local_38 = (int ***)0x6d4363;
              FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff0000);
            }
          }
          else {
            local_38 = (int ***)0x6d3ed3;
            iVar8 = (**(code **)(*param_4 + 0x90))();
            if (-1 < (int)*(undefined4 **)(iVar8 + 8) + -1) {
              local_10 = 0;
              local_54 = *(undefined4 **)(iVar8 + 8);
              do {
                local_38 = (int ***)0x6d3ef5;
                uVar5 = (**(code **)(*param_4 + 0x90))();
                local_38 = (int ***)0x6d3f03;
                FUN_005ecadc(uVar5,local_10,&local_1c8);
                local_38 = (int ***)0x6d3f13;
                iVar8 = (**(code **)(*local_1c8 + 0x34))(local_1c8,u_code_006d8508);
                if ((extraout_EDX_01 == 0) && (iVar8 == 1)) {
                  local_38 = (int ***)0x6d3f30;
                  uVar5 = (**(code **)(*param_4 + 0x90))();
                  local_38 = (int ***)0x6d3f3e;
                  FUN_005ecadc(uVar5,local_10,&local_1cc);
                  local_38 = (int ***)0x6d3f4e;
                  iVar8 = (**(code **)(*local_1cc + 0x34))(local_1cc,&DAT_006d8558);
                  uVar15 = uVar15 + iVar8;
                  local_38 = (int ***)0x6d3f5e;
                  uVar5 = (**(code **)(*param_4 + 0x90))();
                  local_38 = (int ***)0x6d3f6c;
                  FUN_005ecadc(uVar5,local_10,&local_1d0);
                  local_38 = (int ***)0x6d3f7c;
                  iVar7 = (**(code **)(*local_1d0 + 0x34))(local_1d0,u_farmlandIndex_006d8538);
                  *(undefined1 *)(*(int *)(*(int *)PTR_DAT_0078692c + 0xa0) + 0x19 + iVar7 * 0x68) =
                       0;
                  iVar7 = iVar7 + 1;
                  if (uStack_3c._3_1_ == '\0') {
                    local_38 = (int ***)0x6d3faa;
                    uVar5 = (**(code **)(*param_4 + 0x90))();
                    local_38 = (int ***)0x6d3fb8;
                    FUN_005ecadc(uVar5,local_10,&local_1d4);
                    local_38 = (int ***)0x6d3fc8;
                    cVar3 = (**(code **)(*local_1d4 + 0x2c))(local_1d4,u_levelUp_006d8578);
                    if (cVar3 != '\0') goto LAB_006d3fd0;
                    uVar13 = 0;
                  }
                  else {
LAB_006d3fd0:
                    uVar13 = 1;
                  }
                  uStack_3c = (int ***)CONCAT13(uVar13,(uint3)uStack_3c);
                  local_38 = (int ***)0x6d3fe0;
                  uVar5 = (**(code **)(*param_4 + 0x90))();
                  local_38 = (int ***)0x6d3fee;
                  FUN_005ecadc(uVar5,local_10,&local_1dc);
                  local_38 = (int ***)0x6d4004;
                  (**(code **)(*local_1dc + 0x4c))(local_1dc,u_direction_006d8620,&local_1d8);
                  local_38 = (int ***)0x6d4012;
                  FUN_00405564(&local_30,local_1d8);
                  local_38 = (int ***)&DAT_006d85b8;
                  uStack_3c = (int ***)0x6d4025;
                  FUN_0040d0a8(iVar7,&local_1e0);
                  uStack_3c = local_1e0;
                  local_40 = (int ***)&DAT_006d84a8;
                  local_44 = (int ***)0x6d403d;
                  FUN_0040d0a8(iVar8,&local_1e4);
                  local_44 = local_1e4;
                  local_48 = (int ***)0x6d4050;
                  FUN_0040565c(&local_44,4);
                  if (local_30 != (int ***)0x0) {
                    local_48 = local_44;
                    local_4c = (int ***)&DAT_006d863c;
                    local_50 = local_30;
                    local_54 = (undefined4 *)0x6d406e;
                    FUN_0040565c(&local_44,3);
                  }
                  local_4c = (int ***)&LAB_006d417a;
                  local_50 = (int ***)*in_FS_OFFSET;
                  *in_FS_OFFSET = (int)&local_50;
                  local_54 = (undefined4 *)0x6d4087;
                  local_48 = appiStack_c + 2;
                  uVar5 = (**(code **)(*param_4 + 0x90))();
                  local_54 = (undefined4 *)0x6d4095;
                  FUN_005ecadc(uVar5,local_10,&local_1ec);
                  local_54 = (undefined4 *)0x6d40ab;
                  (**(code **)(*local_1ec + 0x24))(local_1ec,u_randsend_006d8644,&local_1e8);
                  if (local_1e8 != 0) {
                    local_48 = (int ***)&DAT_006d8660;
                    local_4c = (int ***)0x6d40cb;
                    uVar5 = (**(code **)(*param_4 + 0x90))();
                    local_4c = (int ***)0x6d40d9;
                    FUN_005ecadc(uVar5,local_10,&local_1f8);
                    local_4c = (int ***)0x6d40e9;
                    uVar5 = (**(code **)(*local_1f8 + 0x34))(local_1f8,u_randsend_id_006d8678);
                    local_4c = (int ***)0x6d40f7;
                    iVar8 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,uVar5);
                    local_4c = *(int ****)(iVar8 + 0x10);
                    local_50 = (int ***)&DAT_006d8360;
                    local_54 = (undefined4 *)0x6d410f;
                    FUN_0040565c(&local_1f4,4);
                    local_54 = (undefined4 *)0x6d4120;
                    FUN_00405b74(&local_1f0,local_1f4);
                    local_54 = &local_1f0;
                    puStack_58 = (undefined *)0x6d4132;
                    uVar5 = (**(code **)(*param_4 + 0x90))();
                    puStack_58 = (undefined *)0x6d4140;
                    FUN_005ecadc(uVar5,local_10,&local_200);
                    puStack_58 = (undefined *)0x6d4156;
                    (**(code **)(*local_200 + 0x4c))(local_200,u_randsend_num_006d8694,&local_1fc);
                    pppiVar1 = local_44;
                    local_44 = (int ***)0x6d4162;
                    FUN_00405ba0(pppiVar1,local_1fc);
                    local_44 = (int ***)0x6d4170;
                    FUN_00405564(&local_44,local_1f0);
                  }
                  *in_FS_OFFSET = (int)local_40;
                  local_38 = (int ***)0x6d4196;
                  FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff0000);
                }
                local_10 = local_10 + 1;
                local_54 = (undefined4 *)((int)local_54 + -1);
              } while (local_54 != (undefined4 *)0x0);
              local_54 = (undefined4 *)0x0;
            }
          }
          break;
        case 4:
          local_38 = (int ***)0x6d3577;
          iVar8 = (**(code **)(*param_4 + 0x90))();
          if (iVar8 == 0) {
            local_38 = (int ***)0x6d3918;
            iVar8 = (**(code **)(*param_4 + 0x34))(param_4,u_code_006d8508);
            if ((extraout_EDX_00 == 0) && (iVar8 == 1)) {
              local_38 = (int ***)0x6d393d;
              (**(code **)(*param_4 + 0x24))(param_4,u_status_006d8518,&local_15c);
              local_38 = (int ***)0x6d394d;
              uVar5 = (**(code **)(*local_15c + 0x34))(local_15c,&DAT_006d852c);
              local_38 = (int ***)0x6d395d;
              local_48 = (int ***)FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,uVar5);
              if (local_48 == (int ***)0x0) {
                *in_FS_OFFSET = (int)local_34;
                local_48 = (int ***)0x0;
                goto LAB_006d7bd2;
              }
              local_38 = (int ***)0x6d3981;
              FUN_00405374(&local_2c,*(undefined4 *)((int)local_48 + 0x10));
              local_38 = (int ***)0x6d398e;
              iVar7 = (**(code **)(*param_4 + 0x34))(param_4,u_farmlandIndex_006d8538);
              if (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0xa0) + 0x10 + iVar7 * 0x68) ==
                  *(int *)(*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0xa0) + 0xc + iVar7 * 0x68)
                          + 0x58)) {
                *(undefined1 *)(*(int *)(*(int *)PTR_DAT_0078692c + 0xa0) + 0x19 + iVar7 * 0x68) = 3
                ;
              }
              iVar7 = iVar7 + 1;
              local_38 = (int ***)0x6d39e1;
              uVar15 = (**(code **)(*param_4 + 0x34))(param_4,&DAT_006d8558);
              local_38 = (int ***)0x6d39f3;
              local_28 = (**(code **)(*param_4 + 0x34))(param_4,u_harvest_006d8564);
              if (*(char *)((int)local_48 + 0x154) == '\0') {
                uVar14 = *(int *)((int)local_48 + 0x50) * local_28;
              }
              else {
                local_24 = *(int *)((int)local_48 + 0x50) * local_28;
                local_20 = (undefined1 *)((int)local_20 + local_24);
              }
              local_38 = (int ***)0x6d3a30;
              uVar13 = (**(code **)(*param_4 + 0x2c))(param_4,u_levelUp_006d8578);
              uStack_3c = (int ***)CONCAT13(uVar13,(uint3)uStack_3c);
              local_38 = (int ***)0x6d3a46;
              (**(code **)(*param_4 + 0x24))(param_4,u_gift_006d858c,&local_160);
              if (local_160 != 0) {
                local_38 = (int ***)0x6d3a5c;
                FUN_00405374(&local_30,&LAB_006d85a0);
              }
              if (*(char *)((int)local_48 + 0x154) == '\0') {
                local_38 = (int ***)&DAT_006d85b8;
                uStack_3c = (int ***)0x6d3af5;
                FUN_0040d0a8(iVar7,&local_174);
                uStack_3c = local_174;
                local_40 = (int ***)&LAB_006d84c8;
                local_44 = local_2c;
                local_48 = (int ***)&DAT_006d84dc;
                local_4c = (int ***)0x6d3b16;
                FUN_0040d0a8(local_28,&local_178);
                local_4c = local_178;
                local_50 = (int ***)&DAT_006d85c4;
                local_54 = (undefined4 *)0x6d3b2e;
                FUN_0040d0a8(uVar15,&local_17c);
                local_54 = local_17c;
                puStack_58 = &DAT_006d84fc;
                uStack_5c = 0x6d3b46;
                FUN_0040d0a8(uVar14,&local_180);
                uStack_5c = local_180;
                uStack_60 = 0x6d3b59;
                FUN_0040565c(&local_44,10);
              }
              else {
                local_38 = (int ***)&DAT_006d85b8;
                uStack_3c = (int ***)0x6d3a7b;
                FUN_0040d0a8(iVar7,&local_164);
                uStack_3c = local_164;
                local_40 = (int ***)&LAB_006d84c8;
                local_44 = local_2c;
                local_48 = (int ***)&DAT_006d84dc;
                local_4c = (int ***)0x6d3a9c;
                FUN_0040d0a8(local_28,&local_168);
                local_4c = local_168;
                local_50 = (int ***)&DAT_006d85c4;
                local_54 = (undefined4 *)0x6d3ab4;
                FUN_0040d0a8(uVar15,&local_16c);
                local_54 = local_16c;
                puStack_58 = &DAT_006d84ec;
                uStack_5c = 0x6d3acd;
                FUN_0040d0a8(local_24,&local_170);
                uStack_5c = local_170;
                uStack_60 = 0x6d3ae0;
                FUN_0040565c(&local_44,10);
              }
              if (local_30 == (int ***)0x0) {
                local_38 = (int ***)0x6d3b93;
                FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff0000);
              }
              else {
                local_38 = (int ***)0x6d3b6a;
                FUN_004055a4(&local_44,local_30);
                local_38 = (int ***)0x6d3b7c;
                FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff);
              }
            }
          }
          else {
            local_38 = (int ***)0x6d358a;
            iVar8 = (**(code **)(*param_4 + 0x90))();
            if (-1 < (int)*(undefined4 **)(iVar8 + 8) + -1) {
              local_10 = 0;
              local_54 = *(undefined4 **)(iVar8 + 8);
              do {
                local_38 = (int ***)0x6d35ac;
                uVar5 = (**(code **)(*param_4 + 0x90))();
                local_38 = (int ***)0x6d35ba;
                FUN_005ecadc(uVar5,local_10,&local_118);
                local_38 = (int ***)0x6d35ca;
                iVar8 = (**(code **)(*local_118 + 0x34))(local_118,u_code_006d8508);
                if ((extraout_EDX == 0) && (iVar8 == 1)) {
                  local_38 = (int ***)0x6d35e7;
                  uVar5 = (**(code **)(*param_4 + 0x90))();
                  local_38 = (int ***)0x6d35f5;
                  FUN_005ecadc(uVar5,local_10,&local_120);
                  local_38 = (int ***)0x6d360b;
                  (**(code **)(*local_120 + 0x24))(local_120,u_status_006d8518,&local_11c);
                  local_38 = (int ***)0x6d361b;
                  uVar5 = (**(code **)(*local_11c + 0x34))(local_11c,&DAT_006d852c);
                  local_38 = (int ***)0x6d362b;
                  local_48 = (int ***)FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,uVar5);
                  if (local_48 == (int ***)0x0) {
                    *in_FS_OFFSET = (int)local_34;
                    local_48 = (int ***)0x0;
                    goto LAB_006d7bd2;
                  }
                  local_38 = (int ***)0x6d364f;
                  FUN_00405374(&local_2c,*(undefined4 *)((int)local_48 + 0x10));
                  local_38 = (int ***)0x6d365a;
                  uVar5 = (**(code **)(*param_4 + 0x90))();
                  local_38 = (int ***)0x6d3668;
                  FUN_005ecadc(uVar5,local_10,&local_124);
                  local_38 = (int ***)0x6d3678;
                  iVar7 = (**(code **)(*local_124 + 0x34))(local_124,u_farmlandIndex_006d8538);
                  if (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0xa0) + 0x10 + iVar7 * 0x68) ==
                      *(int *)(*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0xa0) + 0xc +
                                       iVar7 * 0x68) + 0x58)) {
                    *(undefined1 *)(*(int *)(*(int *)PTR_DAT_0078692c + 0xa0) + 0x19 + iVar7 * 0x68)
                         = 3;
                  }
                  iVar7 = iVar7 + 1;
                  local_38 = (int ***)0x6d36c9;
                  uVar5 = (**(code **)(*param_4 + 0x90))();
                  local_38 = (int ***)0x6d36d7;
                  FUN_005ecadc(uVar5,local_10,&local_128);
                  local_38 = (int ***)0x6d36e7;
                  iVar8 = (**(code **)(*local_128 + 0x34))(local_128,&DAT_006d8558);
                  uVar15 = uVar15 + iVar8;
                  local_38 = (int ***)0x6d36f7;
                  uVar5 = (**(code **)(*param_4 + 0x90))();
                  local_38 = (int ***)0x6d3705;
                  FUN_005ecadc(uVar5,local_10,&local_12c);
                  local_38 = (int ***)0x6d3715;
                  local_28 = (**(code **)(*local_12c + 0x34))(local_12c,u_harvest_006d8564);
                  if (*(char *)((int)local_48 + 0x154) == '\0') {
                    uVar10 = *(int *)((int)local_48 + 0x50) * local_28;
                    uVar14 = uVar14 + uVar10;
                  }
                  else {
                    local_24 = *(int *)((int)local_48 + 0x50) * local_28;
                    local_20 = (undefined1 *)((int)local_20 + local_24);
                  }
                  if (uStack_3c._3_1_ == '\0') {
                    local_38 = (int ***)0x6d3756;
                    uVar5 = (**(code **)(*param_4 + 0x90))();
                    local_38 = (int ***)0x6d3764;
                    FUN_005ecadc(uVar5,local_10,&local_130);
                    local_38 = (int ***)0x6d3774;
                    cVar3 = (**(code **)(*local_130 + 0x2c))(local_130,u_levelUp_006d8578);
                    if (cVar3 != '\0') goto LAB_006d377c;
                    uVar13 = 0;
                  }
                  else {
LAB_006d377c:
                    uVar13 = 1;
                  }
                  uStack_3c = (int ***)CONCAT13(uVar13,(uint3)uStack_3c);
                  local_38 = (int ***)0x6d378c;
                  uVar5 = (**(code **)(*param_4 + 0x90))();
                  local_38 = (int ***)0x6d379a;
                  FUN_005ecadc(uVar5,local_10,&local_138);
                  local_38 = (int ***)0x6d37b0;
                  (**(code **)(*local_138 + 0x24))(local_138,u_gift_006d858c,&local_134);
                  if (local_134 != 0) {
                    local_38 = (int ***)0x6d37c6;
                    FUN_00405374(&local_30,&LAB_006d85a0);
                  }
                  if (*(char *)((int)local_48 + 0x154) == '\0') {
                    local_38 = (int ***)&DAT_006d85b8;
                    uStack_3c = (int ***)0x6d385f;
                    FUN_0040d0a8(iVar7,&local_14c);
                    uStack_3c = local_14c;
                    local_40 = (int ***)&LAB_006d84c8;
                    local_44 = local_2c;
                    local_48 = (int ***)&DAT_006d84dc;
                    local_4c = (int ***)0x6d3880;
                    FUN_0040d0a8(local_28,&local_150);
                    local_4c = local_150;
                    local_50 = (int ***)&DAT_006d85c4;
                    local_54 = (undefined4 *)0x6d3898;
                    FUN_0040d0a8(iVar8,&local_154);
                    local_54 = local_154;
                    puStack_58 = &DAT_006d84fc;
                    uStack_5c = 0x6d38b0;
                    FUN_0040d0a8(uVar10,&local_158);
                    uStack_5c = local_158;
                    uStack_60 = 0x6d38c3;
                    FUN_0040565c(&local_44,10);
                  }
                  else {
                    local_38 = (int ***)&DAT_006d85b8;
                    uStack_3c = (int ***)0x6d37e5;
                    FUN_0040d0a8(iVar7,&local_13c);
                    uStack_3c = local_13c;
                    local_40 = (int ***)&LAB_006d84c8;
                    local_44 = local_2c;
                    local_48 = (int ***)&DAT_006d84dc;
                    local_4c = (int ***)0x6d3806;
                    FUN_0040d0a8(local_28,&local_140);
                    local_4c = local_140;
                    local_50 = (int ***)&DAT_006d85c4;
                    local_54 = (undefined4 *)0x6d381e;
                    FUN_0040d0a8(iVar8,&local_144);
                    local_54 = local_144;
                    puStack_58 = &DAT_006d84ec;
                    uStack_5c = 0x6d3837;
                    FUN_0040d0a8(local_24,&local_148);
                    uStack_5c = local_148;
                    uStack_60 = 0x6d384a;
                    FUN_0040565c(&local_44,10);
                  }
                  if (local_30 == (int ***)0x0) {
                    local_38 = (int ***)0x6d38fa;
                    FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff0000);
                  }
                  else {
                    local_38 = (int ***)0x6d38d4;
                    FUN_004055a4(&local_44,local_30);
                    local_38 = (int ***)0x6d38e6;
                    FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff);
                  }
                }
                local_10 = local_10 + 1;
                local_54 = (undefined4 *)((int)local_54 + -1);
              } while (local_54 != (undefined4 *)0x0);
            }
          }
          break;
        case 7:
          local_38 = (int ***)0x6d4c18;
          (**(code **)(*param_4 + 0x4c))(param_4,u_ecode_006d85d0,&local_2b4);
          local_38 = (int ***)0x6d4c28;
          FUN_00405cb0(local_2b4,&DAT_006d85e0);
          if ((bool)uVar13) {
            local_38 = (int ***)0x6d4c3b;
            uVar5 = (**(code **)(*param_4 + 0x34))(param_4,&DAT_006d852c);
            local_38 = (int ***)0x6d4c4a;
            iVar7 = (**(code **)(*param_4 + 0x34))(param_4,u_landid_006d8458);
            local_38 = (int ***)0x6d4c5b;
            iVar8 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,uVar5);
            local_38 = (int ***)0x6d4c66;
            FUN_00405374(&local_2c,*(undefined4 *)(iVar8 + 0x10));
            local_38 = (int ***)0x6d4c73;
            uVar15 = (**(code **)(*param_4 + 0x34))(param_4,&DAT_006d8558);
            uVar13 = uVar15 == 0;
            local_38 = (int ***)0x6d4c8b;
            (**(code **)(*param_4 + 0x4c))(param_4,&DAT_006d8558,&local_2b8);
            local_38 = (int ***)0x6d4c9b;
            FUN_00405cb0(local_2b8,&DAT_006d85e0);
            if ((bool)uVar13) {
              local_38 = (int ***)0x6d4cb3;
              (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x30))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_NCToday_FreshExp_006d86b4,1);
            }
            else {
              local_38 = (int ***)0x6d4ccb;
              (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x30))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_NCToday_FreshExp_006d86b4,0);
            }
            local_38 = (int ***)&DAT_006d8614;
            uStack_3c = (int ***)0x6d4cde;
            FUN_0040d0a8(iVar7,&local_2bc);
            uStack_3c = local_2bc;
            local_40 = (int ***)&DAT_006d8484;
            local_44 = local_2c;
            local_48 = (int ***)&DAT_006d8498;
            local_4c = (int ***)0x6d4cfe;
            FUN_0040d0a8(uVar15,&local_2c0);
            local_4c = local_2c0;
            local_50 = (int ***)0x6d4d11;
            FUN_0040565c(&local_44,6);
            if (local_30 != (int ***)0x0) {
              local_38 = local_44;
              uStack_3c = (int ***)&DAT_006d863c;
              local_40 = local_30;
              local_44 = (int ***)0x6d4d2f;
              FUN_0040565c(&local_44,3);
            }
            local_38 = (int ***)0x6d4d41;
            FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff0000);
          }
          break;
        case 9:
          local_38 = (int ***)0x6d3bab;
          (**(code **)(*param_4 + 0x4c))(param_4,u_ecode_006d85d0,&local_184);
          local_38 = (int ***)0x6d3bbb;
          FUN_00405cb0(local_184,&DAT_006d85e0);
          if ((bool)uVar13) {
            local_38 = (int ***)0x6d3bce;
            iVar8 = (**(code **)(*param_4 + 0x5c))(param_4,u_harvest_006d8564);
            if (-1 < (int)*(undefined4 **)(iVar8 + 8) + -1) {
              local_10 = 0;
              local_54 = *(undefined4 **)(iVar8 + 8);
              do {
                local_38 = (int ***)0x6d3bf2;
                uVar5 = (**(code **)(*param_4 + 0x5c))(param_4,u_harvest_006d8564);
                local_38 = (int ***)0x6d3c00;
                FUN_005ecadc(uVar5,local_10,&local_18c);
                local_38 = (int ***)0x6d3c16;
                (**(code **)(*local_18c + 0x24))(local_18c,u_status_006d8518,&local_188);
                local_38 = (int ***)0x6d3c26;
                uVar5 = (**(code **)(*local_188 + 0x34))(local_188,u_cropId_006d85e8);
                local_38 = (int ***)0x6d3c36;
                local_48 = (int ***)FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,uVar5);
                if (local_48 == (int ***)0x0) {
                  *in_FS_OFFSET = (int)local_34;
                  local_48 = (int ***)0x0;
                  goto LAB_006d7bd2;
                }
                local_38 = (int ***)0x6d3c5a;
                FUN_00405374(&local_2c,*(undefined4 *)((int)local_48 + 0x10));
                local_38 = (int ***)0x6d3c67;
                uVar5 = (**(code **)(*param_4 + 0x5c))(param_4,u_harvest_006d8564);
                local_38 = (int ***)0x6d3c75;
                FUN_005ecadc(uVar5,local_10,&local_190);
                local_38 = (int ***)0x6d3c85;
                iVar7 = (**(code **)(*local_190 + 0x34))(local_190,u_landid_006d8458);
                local_38 = (int ***)0x6d3c95;
                uVar5 = (**(code **)(*param_4 + 0x5c))(param_4,u_harvest_006d8564);
                local_38 = (int ***)0x6d3ca3;
                FUN_005ecadc(uVar5,local_10,&local_194);
                local_38 = (int ***)0x6d3cb3;
                iVar8 = (**(code **)(*local_194 + 0x34))(local_194,&DAT_006d8558);
                uVar15 = uVar15 + iVar8;
                local_38 = (int ***)0x6d3cc5;
                uVar5 = (**(code **)(*param_4 + 0x5c))(param_4,u_harvest_006d8564);
                local_38 = (int ***)0x6d3cd3;
                FUN_005ecadc(uVar5,local_10,&local_19c);
                local_38 = (int ***)0x6d3ce9;
                (**(code **)(*local_19c + 0x24))(local_19c,u_status_006d8518,&local_198);
                local_38 = (int ***)0x6d3cf9;
                local_28 = (**(code **)(*local_198 + 0x34))(local_198,u_output_006d85fc);
                if (*(char *)((int)local_48 + 0x154) == '\0') {
                  uVar10 = *(int *)((int)local_48 + 0x50) * local_28;
                  uVar14 = uVar14 + uVar10;
                }
                else {
                  local_24 = *(int *)((int)local_48 + 0x50) * local_28;
                  local_20 = (undefined1 *)((int)local_20 + local_24);
                }
                local_38 = (int ***)0x6d3d36;
                uVar5 = (**(code **)(*param_4 + 0x5c))(param_4,u_harvest_006d8564);
                local_38 = (int ***)0x6d3d44;
                FUN_005ecadc(uVar5,local_10,&local_1a4);
                local_38 = (int ***)0x6d3d5a;
                (**(code **)(*local_1a4 + 0x24))(local_1a4,u_gift_006d858c,&local_1a0);
                if (local_1a0 != 0) {
                  local_38 = (int ***)0x6d3d70;
                  FUN_00405374(&local_30,&LAB_006d85a0);
                }
                if (*(char *)((int)local_48 + 0x154) == '\0') {
                  local_38 = (int ***)&DAT_006d8614;
                  uStack_3c = (int ***)0x6d3e09;
                  FUN_0040d0a8(iVar7,&local_1b8);
                  uStack_3c = local_1b8;
                  local_40 = (int ***)&LAB_006d84c8;
                  local_44 = local_2c;
                  local_48 = (int ***)&DAT_006d84dc;
                  local_4c = (int ***)0x6d3e2a;
                  FUN_0040d0a8(local_28,&local_1bc);
                  local_4c = local_1bc;
                  local_50 = (int ***)&DAT_006d85c4;
                  local_54 = (undefined4 *)0x6d3e42;
                  FUN_0040d0a8(iVar8,&local_1c0);
                  local_54 = (undefined4 *)local_1c0;
                  puStack_58 = &DAT_006d84fc;
                  uStack_5c = 0x6d3e5a;
                  FUN_0040d0a8(uVar10,&local_1c4);
                  uStack_5c = local_1c4;
                  uStack_60 = 0x6d3e6d;
                  FUN_0040565c(&local_44,10);
                }
                else {
                  local_38 = (int ***)&DAT_006d8614;
                  uStack_3c = (int ***)0x6d3d8f;
                  FUN_0040d0a8(iVar7,&local_1a8);
                  uStack_3c = local_1a8;
                  local_40 = (int ***)&LAB_006d84c8;
                  local_44 = local_2c;
                  local_48 = (int ***)&DAT_006d84dc;
                  local_4c = (int ***)0x6d3db0;
                  FUN_0040d0a8(local_28,&local_1ac);
                  local_4c = local_1ac;
                  local_50 = (int ***)&DAT_006d85c4;
                  local_54 = (undefined4 *)0x6d3dc8;
                  FUN_0040d0a8(iVar8,&local_1b0);
                  local_54 = (undefined4 *)local_1b0;
                  puStack_58 = &DAT_006d84ec;
                  uStack_5c = 0x6d3de1;
                  FUN_0040d0a8(local_24,&local_1b4);
                  uStack_5c = local_1b4;
                  uStack_60 = 0x6d3df4;
                  FUN_0040565c(&local_44,10);
                }
                if (local_30 == (int ***)0x0) {
                  local_38 = (int ***)0x6d3ea4;
                  FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff0000);
                }
                else {
                  local_38 = (int ***)0x6d3e7e;
                  FUN_004055a4(&local_44,local_30);
                  local_38 = (int ***)0x6d3e90;
                  FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff);
                }
                local_10 = local_10 + 1;
                local_54 = (undefined4 *)((int)local_54 + -1);
              } while (local_54 != (undefined4 *)0x0);
            }
          }
          break;
        case 10:
          local_38 = (int ***)0x6d437b;
          (**(code **)(*param_4 + 0x4c))(param_4,u_ecode_006d85d0,&local_220);
          local_38 = (int ***)0x6d438b;
          FUN_00405cb0(local_220,&DAT_006d85e0);
          if ((bool)uVar13) {
            local_38 = (int ***)0x6d439e;
            uVar15 = (**(code **)(*param_4 + 0x34))(param_4,&DAT_006d8558);
            local_38 = (int ***)0x6d43b0;
            iVar7 = (**(code **)(*param_4 + 0x34))(param_4,u_landid_006d8458);
            local_38 = (int ***)0x6d43c6;
            (**(code **)(*param_4 + 0x4c))(param_4,u_direction_006d8620,&local_224);
            local_38 = (int ***)0x6d43d4;
            FUN_00405564(&local_30,local_224);
            local_38 = (int ***)&DAT_006d8614;
            uStack_3c = (int ***)0x6d43e7;
            FUN_0040d0a8(iVar7,&local_228);
            uStack_3c = local_228;
            local_40 = (int ***)&DAT_006d84a8;
            local_44 = (int ***)0x6d43ff;
            FUN_0040d0a8(uVar15,&local_22c);
            local_44 = local_22c;
            local_48 = (int ***)0x6d4412;
            FUN_0040565c(&local_44,4);
            if (local_30 != (int ***)0x0) {
              local_48 = local_44;
              local_4c = (int ***)&DAT_006d863c;
              local_50 = local_30;
              local_54 = (undefined4 *)0x6d4430;
              FUN_0040565c(&local_44,3);
            }
            local_4c = (int ***)&LAB_006d44e8;
            local_50 = (int ***)*in_FS_OFFSET;
            *in_FS_OFFSET = (int)&local_50;
            local_54 = (undefined4 *)0x6d4451;
            local_48 = appiStack_c + 2;
            (**(code **)(*param_4 + 0x24))(param_4,u_randsend_006d8644,&local_230);
            if (local_230 != 0) {
              local_48 = (int ***)&DAT_006d8660;
              local_4c = (int ***)0x6d4473;
              uVar5 = (**(code **)(*param_4 + 0x34))(param_4,u_randsend_id_006d8678);
              local_4c = (int ***)0x6d4481;
              iVar8 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,uVar5);
              local_4c = *(int ****)(iVar8 + 0x10);
              local_50 = (int ***)&DAT_006d8360;
              local_54 = (undefined4 *)0x6d4499;
              FUN_0040565c(&local_238,4);
              local_54 = (undefined4 *)0x6d44aa;
              FUN_00405b74(&local_234,local_238);
              local_54 = &local_234;
              puStack_58 = (undefined *)0x6d44c4;
              (**(code **)(*param_4 + 0x4c))(param_4,u_randsend_num_006d8694,&local_23c);
              pppiVar1 = local_44;
              local_44 = (int ***)0x6d44d0;
              FUN_00405ba0(pppiVar1,local_23c);
              local_44 = (int ***)0x6d44de;
              FUN_00405564(&local_44,local_234);
            }
            *in_FS_OFFSET = (int)local_40;
            local_38 = (int ***)0x6d4504;
            FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff0000);
          }
          break;
        case 0x18:
          local_38 = (int ***)0x6d555e;
          iVar6 = (**(code **)(*param_4 + 0x90))();
          if (iVar6 == 0) {
            local_38 = (int ***)0x6d5ba4;
            iVar6 = (**(code **)(*param_4 + 0x34))(param_4,u_code_006d8508);
            if ((extraout_EDX_16 == 0) && (iVar6 == 1)) {
              local_38 = (int ***)0x6d5bc3;
              iVar7 = (**(code **)(*param_4 + 0x34))(param_4,u_isTerm24Seed_006d87b4);
              if ((extraout_EDX_17 == 0) && (iVar7 == 1)) {
                local_38 = (int ***)0x6d5be3;
                FUN_00405374(&local_38,local_a4[0]);
                local_38 = (int ***)0x6d5bf0;
                uVar5 = (**(code **)(*param_4 + 0x34))(param_4,u_seedId_006d87d4);
                local_38 = (int ***)0x6d5c00;
                local_48 = (int ***)FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,uVar5);
                if (local_48 == (int ***)0x0) {
                  *in_FS_OFFSET = (int)local_34;
                  local_48 = (int ***)0x0;
                }
                else {
                  local_38 = (int ***)0x6d5c24;
                  FUN_00405374(&local_2c,*(undefined4 *)((int)local_48 + 0x10));
                  local_38 = (int ***)0x6d5c31;
                  iVar7 = (**(code **)(*param_4 + 0x34))(param_4,u_farmlandIndex_006d8538);
                  local_38 = (int ***)0x6d5c44;
                  local_28 = (**(code **)(*param_4 + 0x34))(param_4,u_harvest_006d8564);
                  local_38 = (int ***)&DAT_006d874c;
                  uStack_3c = (int ***)&DAT_006d874c;
                  local_40 = (int ***)&DAT_006d875c;
                  local_44 = (int ***)0x6d5c62;
                  FUN_0040d0a8(iVar7 + 1,&local_3b4);
                  local_44 = local_3b4;
                  local_48 = (int ***)&DAT_006d87ec;
                  local_4c = local_2c;
                  local_50 = (int ***)&DAT_006d84dc;
                  local_54 = (undefined4 *)0x6d5c83;
                  FUN_0040d0a8(local_28,&local_3b8);
                  local_54 = local_3b8;
                  puStack_58 = (undefined *)0x6d5c96;
                  FUN_0040565c(&local_44,8);
                  local_38 = (int ***)0x6d5ca8;
                  FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff0000);
                  local_38 = (int ***)0x6d5cb4;
                  FUN_006fc5f0(*(undefined4 *)PTR_DAT_0078692c);
                  *(undefined1 *)(*(int *)PTR_DAT_0078692c + 0x24c) = 0;
                  *in_FS_OFFSET = (int)local_34;
                }
                goto LAB_006d7bd2;
              }
              local_38 = (int ***)0x6d5cdc;
              iVar7 = (**(code **)(*param_4 + 0x34))(param_4,u_poptype_006d8804);
              if (extraout_EDX_18 != 0 || iVar7 != 3) {
                local_38 = (int ***)0x6d5cf7;
                iVar7 = (**(code **)(*param_4 + 0x34))(param_4,u_poptype_006d8804);
                if (extraout_EDX_19 != 0 || iVar7 != 1) {
                  local_38 = (int ***)0x6d5d14;
                  (**(code **)(*param_4 + 0x24))(param_4,u_status_006d8518,&local_3bc);
                  if (local_3bc != 0) {
                    local_38 = (int ***)0x6d5d30;
                    (**(code **)(*param_4 + 0x24))(param_4,u_status_006d8518,&local_3c0);
                    local_38 = (int ***)0x6d5d40;
                    iVar8 = (**(code **)(*local_3c0 + 0x34))(local_3c0,&DAT_006d852c);
                    local_38 = (int ***)0x6d5d50;
                    local_48 = (int ***)FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,iVar8);
                    if (local_48 == (int ***)0x0) {
                      *in_FS_OFFSET = (int)local_34;
                      local_48 = (int ***)0x0;
                      goto LAB_006d7bd2;
                    }
                    local_38 = (int ***)0x6d5d74;
                    FUN_00405374(&local_2c,*(undefined4 *)((int)local_48 + 0x10));
                  }
                }
              }
              local_38 = (int ***)0x6d5d82;
              FUN_00405374(&local_38,local_a4[0]);
              local_38 = (int ***)0x6d5d8f;
              iVar7 = (**(code **)(*param_4 + 0x34))(param_4,u_farmlandIndex_006d8538);
              iVar7 = iVar7 + 1;
              local_38 = (int ***)0x6d5da2;
              local_28 = (**(code **)(*param_4 + 0x34))(param_4,u_harvest_006d8564);
              if (0 < iVar8) {
                local_38 = (int ***)0x6d5db7;
                local_4c = (int ***)FUN_007087d8(*(undefined4 *)PTR_DAT_0078692c,iVar8);
                if (local_4c != (int ***)0x0) {
                  local_4c[2] = (int **)((int)local_4c[2] + local_28);
                }
                if (*(char *)((int)local_48 + 0x154) == '\0') {
                  uVar10 = *(int *)((int)local_48 + 0x50) * local_28;
                  if (0 < (int)uVar10) {
                    uVar14 = uVar10;
                  }
                }
                else {
                  local_24 = *(int *)((int)local_48 + 0x50) * local_28;
                  if (0 < local_24) {
                    local_20 = (undefined1 *)((int)local_20 + local_24);
                  }
                }
              }
              local_38 = (int ***)0x6d5e0d;
              uVar13 = (**(code **)(*param_4 + 0x2c))(param_4,u_levelUp_006d8578);
              uStack_3c = (int ***)CONCAT13(uVar13,(uint3)uStack_3c);
              local_38 = (int ***)0x6d5e23;
              (**(code **)(*param_4 + 0x4c))(param_4,u_direction_006d8620,&local_3c4);
              local_38 = (int ***)0x6d5e31;
              FUN_00405564(&local_30,local_3c4);
              local_38 = (int ***)0x6d5e44;
              (**(code **)(*param_4 + 0x4c))(param_4,u_plus_006d8818,&local_3c8);
              local_38 = (int ***)0x6d5e52;
              FUN_00405564(&local_34,local_3c8);
              if (iVar8 == 0) {
                local_38 = (int ***)&DAT_006d874c;
                uStack_3c = (int ***)&DAT_006d874c;
                local_40 = (int ***)&DAT_006d875c;
                local_44 = (int ***)0x6d5e71;
                FUN_0040d0a8(iVar7,&local_3cc);
                local_44 = local_3cc;
                local_48 = (int ***)&DAT_006d882c;
                local_4c = (int ***)0x6d5e89;
                FUN_0040565c(&local_44,5);
              }
              else if (*(char *)((int)local_48 + 0x154) == '\0') {
                local_38 = (int ***)&DAT_006d874c;
                uStack_3c = (int ***)&DAT_006d874c;
                local_40 = (int ***)&DAT_006d875c;
                local_44 = (int ***)0x6d5f1f;
                FUN_0040d0a8(iVar7,&local_3dc);
                local_44 = local_3dc;
                local_48 = (int ***)&DAT_006d8844;
                local_4c = local_2c;
                local_50 = (int ***)&DAT_006d84dc;
                local_54 = (undefined4 *)0x6d5f40;
                FUN_0040d0a8(local_28,&local_3e0);
                local_54 = local_3e0;
                puStack_58 = &DAT_006d84fc;
                uStack_5c = 0x6d5f58;
                FUN_0040d0a8(uVar10,&local_3e4);
                uStack_5c = local_3e4;
                uStack_60 = 0x6d5f6b;
                FUN_0040565c(&local_44,10);
              }
              else {
                local_38 = (int ***)&DAT_006d874c;
                uStack_3c = (int ***)&DAT_006d874c;
                local_40 = (int ***)&DAT_006d875c;
                local_44 = (int ***)0x6d5eb5;
                FUN_0040d0a8(iVar7,&local_3d0);
                local_44 = local_3d0;
                local_48 = (int ***)&DAT_006d8844;
                local_4c = local_2c;
                local_50 = (int ***)&DAT_006d84dc;
                local_54 = (undefined4 *)0x6d5ed6;
                FUN_0040d0a8(local_28,&local_3d4);
                local_54 = local_3d4;
                puStack_58 = &DAT_006d84ec;
                uStack_5c = 0x6d5eef;
                FUN_0040d0a8(local_24,&local_3d8);
                uStack_5c = local_3d8;
                uStack_60 = 0x6d5f02;
                FUN_0040565c(&local_44,10);
              }
              if (local_30 == (int ***)0x0) {
                if (local_34 == (int ***)0x0) {
                  local_38 = (int ***)0x6d5fe7;
                  FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff0000);
                }
                else {
                  local_38 = local_44;
                  uStack_3c = (int ***)&DAT_006d863c;
                  local_40 = local_34;
                  local_44 = (int ***)0x6d5fbe;
                  FUN_0040565c(&local_44,3);
                  local_38 = (int ***)0x6d5fd0;
                  FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff);
                }
              }
              else {
                local_38 = local_44;
                uStack_3c = (int ***)&DAT_006d863c;
                local_40 = local_30;
                local_44 = (int ***)0x6d5f89;
                FUN_0040565c(&local_44,3);
                local_38 = (int ***)0x6d5f9b;
                FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff);
              }
            }
          }
          else {
            uStack_3c._0_3_ = (uint3)(ushort)uStack_3c;
            local_38 = (int ***)0x6d5575;
            iVar8 = (**(code **)(*param_4 + 0x90))();
            if (-1 < (int)*(undefined4 **)(iVar8 + 8) + -1) {
              local_10 = 0;
              local_54 = *(undefined4 **)(iVar8 + 8);
              do {
                local_38 = (int ***)0x6d5597;
                uVar5 = (**(code **)(*param_4 + 0x90))();
                local_38 = (int ***)0x6d55a5;
                FUN_005ecadc(uVar5,local_10,&local_348);
                local_38 = (int ***)0x6d55b5;
                iVar8 = (**(code **)(*local_348 + 0x34))(local_348,u_code_006d8508);
                if ((extraout_EDX_12 == 0) && (iVar8 == 1)) {
                  local_38 = (int ***)0x6d55d2;
                  uVar5 = (**(code **)(*param_4 + 0x90))();
                  local_38 = (int ***)0x6d55e0;
                  FUN_005ecadc(uVar5,local_10,&local_34c);
                  local_38 = (int ***)0x6d55f0;
                  iVar7 = (**(code **)(*local_34c + 0x34))(local_34c,u_isTerm24Seed_006d87b4);
                  if ((extraout_EDX_13 == 0) && (iVar7 == 1)) {
                    uStack_3c._0_3_ = CONCAT12(1,(ushort)uStack_3c);
                    local_38 = (int ***)0x6d5614;
                    FUN_00405374(&local_38,local_a4[0]);
                    local_38 = (int ***)0x6d561f;
                    uVar5 = (**(code **)(*param_4 + 0x90))();
                    local_38 = (int ***)0x6d562d;
                    FUN_005ecadc(uVar5,local_10,&local_350);
                    local_38 = (int ***)0x6d563d;
                    uVar5 = (**(code **)(*local_350 + 0x34))(local_350,u_seedId_006d87d4);
                    local_38 = (int ***)0x6d564d;
                    local_48 = (int ***)FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,uVar5);
                    if (local_48 == (int ***)0x0) {
                      *in_FS_OFFSET = (int)local_34;
                      local_48 = (int ***)0x0;
                      goto LAB_006d7bd2;
                    }
                    local_38 = (int ***)0x6d5671;
                    FUN_00405374(&local_2c,*(undefined4 *)((int)local_48 + 0x10));
                    local_38 = (int ***)0x6d567c;
                    uVar5 = (**(code **)(*param_4 + 0x90))();
                    local_38 = (int ***)0x6d568a;
                    FUN_005ecadc(uVar5,local_10,&local_354);
                    local_38 = (int ***)0x6d569a;
                    iVar7 = (**(code **)(*local_354 + 0x34))(local_354,u_farmlandIndex_006d8538);
                    iVar7 = iVar7 + 1;
                    local_38 = (int ***)0x6d56ab;
                    uVar5 = (**(code **)(*param_4 + 0x90))();
                    local_38 = (int ***)0x6d56b9;
                    FUN_005ecadc(uVar5,local_10,&local_358);
                    local_38 = (int ***)0x6d56c9;
                    local_28 = (**(code **)(*local_358 + 0x34))(local_358,u_harvest_006d8564);
                    local_38 = (int ***)&DAT_006d874c;
                    uStack_3c = (int ***)&DAT_006d874c;
                    local_40 = (int ***)&DAT_006d875c;
                    local_44 = (int ***)0x6d56e7;
                    FUN_0040d0a8(iVar7,&local_35c);
                    local_44 = local_35c;
                    local_48 = (int ***)&DAT_006d87ec;
                    local_4c = local_2c;
                    local_50 = (int ***)&DAT_006d84dc;
                    local_54 = (undefined4 *)0x6d5708;
                    FUN_0040d0a8(local_28,&local_360);
                    local_54 = local_360;
                    puStack_58 = (undefined *)0x6d571b;
                    FUN_0040565c(&local_44,8);
                    local_38 = (int ***)0x6d572d;
                    FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff0000);
                    local_38 = (int ***)0x6d5739;
                    FUN_006fc5f0(*(undefined4 *)PTR_DAT_0078692c);
                    *(undefined1 *)(*(int *)PTR_DAT_0078692c + 0x24c) = 0;
                  }
                  else {
                    iVar8 = 0;
                    local_38 = (int ***)0x6d5759;
                    uVar5 = (**(code **)(*param_4 + 0x90))();
                    local_38 = (int ***)0x6d5767;
                    FUN_005ecadc(uVar5,local_10,&local_364);
                    local_38 = (int ***)0x6d5777;
                    iVar7 = (**(code **)(*local_364 + 0x34))(local_364,u_poptype_006d8804);
                    if (extraout_EDX_14 != 0 || iVar7 != 3) {
                      local_38 = (int ***)0x6d5790;
                      uVar5 = (**(code **)(*param_4 + 0x90))();
                      local_38 = (int ***)0x6d579e;
                      FUN_005ecadc(uVar5,local_10,&local_368);
                      local_38 = (int ***)0x6d57ae;
                      iVar7 = (**(code **)(*local_368 + 0x34))(local_368,u_poptype_006d8804);
                      if (extraout_EDX_15 != 0 || iVar7 != 1) {
                        local_38 = (int ***)0x6d57c7;
                        uVar5 = (**(code **)(*param_4 + 0x90))();
                        local_38 = (int ***)0x6d57d5;
                        FUN_005ecadc(uVar5,local_10,&local_370);
                        local_38 = (int ***)0x6d57eb;
                        (**(code **)(*local_370 + 0x24))(local_370,u_status_006d8518,&local_36c);
                        if (local_36c != 0) {
                          local_38 = (int ***)0x6d57ff;
                          uVar5 = (**(code **)(*param_4 + 0x90))();
                          local_38 = (int ***)0x6d580d;
                          FUN_005ecadc(uVar5,local_10,&local_378);
                          local_38 = (int ***)0x6d5823;
                          (**(code **)(*local_378 + 0x24))(local_378,u_status_006d8518,&local_374);
                          local_38 = (int ***)0x6d5833;
                          iVar8 = (**(code **)(*local_374 + 0x34))(local_374,&DAT_006d852c);
                          local_38 = (int ***)0x6d5843;
                          local_48 = (int ***)FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,iVar8);
                          if (local_48 == (int ***)0x0) {
                            *in_FS_OFFSET = (int)local_34;
                            local_48 = (int ***)0x0;
                            goto LAB_006d7bd2;
                          }
                          local_38 = (int ***)0x6d5867;
                          FUN_00405374(&local_2c,*(undefined4 *)((int)local_48 + 0x10));
                        }
                      }
                    }
                    local_38 = (int ***)0x6d5875;
                    FUN_00405374(&local_38,local_a4[0]);
                    local_38 = (int ***)0x6d5880;
                    uVar5 = (**(code **)(*param_4 + 0x90))();
                    local_38 = (int ***)0x6d588e;
                    FUN_005ecadc(uVar5,local_10,&local_37c);
                    local_38 = (int ***)0x6d589e;
                    iVar7 = (**(code **)(*local_37c + 0x34))(local_37c,u_farmlandIndex_006d8538);
                    iVar7 = iVar7 + 1;
                    local_38 = (int ***)0x6d58af;
                    uVar5 = (**(code **)(*param_4 + 0x90))();
                    local_38 = (int ***)0x6d58bd;
                    FUN_005ecadc(uVar5,local_10,&local_380);
                    local_38 = (int ***)0x6d58cd;
                    local_28 = (**(code **)(*local_380 + 0x34))(local_380,u_harvest_006d8564);
                    if (0 < iVar8) {
                      local_38 = (int ***)0x6d58e2;
                      local_4c = (int ***)FUN_007087d8(*(undefined4 *)PTR_DAT_0078692c,iVar8);
                      if (local_4c != (int ***)0x0) {
                        local_4c[2] = (int **)((int)local_4c[2] + local_28);
                      }
                      if (*(char *)((int)local_48 + 0x154) == '\0') {
                        uVar10 = *(int *)((int)local_48 + 0x50) * local_28;
                        if (0 < (int)uVar10) {
                          uVar14 = uVar14 + uVar10;
                        }
                      }
                      else {
                        local_24 = *(int *)((int)local_48 + 0x50) * local_28;
                        if (0 < local_24) {
                          local_20 = (undefined1 *)((int)local_20 + local_24);
                        }
                      }
                    }
                    if (uStack_3c._3_1_ == '\0') {
                      local_38 = (int ***)0x6d593c;
                      uVar5 = (**(code **)(*param_4 + 0x90))();
                      local_38 = (int ***)0x6d594a;
                      FUN_005ecadc(uVar5,local_10,&local_384);
                      local_38 = (int ***)0x6d595a;
                      cVar3 = (**(code **)(*local_384 + 0x2c))(local_384,u_levelUp_006d8578);
                      if (cVar3 != '\0') goto LAB_006d5962;
                      uVar13 = 0;
                    }
                    else {
LAB_006d5962:
                      uVar13 = 1;
                    }
                    uStack_3c = (int ***)CONCAT13(uVar13,(uint3)uStack_3c);
                    local_38 = (int ***)0x6d5972;
                    uVar5 = (**(code **)(*param_4 + 0x90))();
                    local_38 = (int ***)0x6d5980;
                    FUN_005ecadc(uVar5,local_10,&local_38c);
                    local_38 = (int ***)0x6d5996;
                    (**(code **)(*local_38c + 0x4c))(local_38c,u_direction_006d8620,&local_388);
                    local_38 = (int ***)0x6d59a4;
                    FUN_00405564(&local_30,local_388);
                    local_38 = (int ***)0x6d59af;
                    uVar5 = (**(code **)(*param_4 + 0x90))();
                    local_38 = (int ***)0x6d59bd;
                    FUN_005ecadc(uVar5,local_10,&local_394);
                    local_38 = (int ***)0x6d59d3;
                    (**(code **)(*local_394 + 0x4c))(local_394,u_plus_006d8818,&local_390);
                    local_38 = (int ***)0x6d59e1;
                    FUN_00405564(&local_34,local_390);
                    if (iVar8 == 0) {
                      local_38 = (int ***)&DAT_006d874c;
                      uStack_3c = (int ***)&DAT_006d874c;
                      local_40 = (int ***)&DAT_006d875c;
                      local_44 = (int ***)0x6d5a00;
                      FUN_0040d0a8(iVar7,&local_398);
                      local_44 = local_398;
                      local_48 = (int ***)&DAT_006d882c;
                      local_4c = (int ***)0x6d5a18;
                      FUN_0040565c(&local_44,5);
                    }
                    else if (*(char *)((int)local_48 + 0x154) == '\0') {
                      local_38 = (int ***)&DAT_006d874c;
                      uStack_3c = (int ***)&DAT_006d874c;
                      local_40 = (int ***)&DAT_006d875c;
                      local_44 = (int ***)0x6d5aae;
                      FUN_0040d0a8(iVar7,&local_3a8);
                      local_44 = local_3a8;
                      local_48 = (int ***)&DAT_006d8844;
                      local_4c = local_2c;
                      local_50 = (int ***)&DAT_006d84dc;
                      local_54 = (undefined4 *)0x6d5acf;
                      FUN_0040d0a8(local_28,&local_3ac);
                      local_54 = local_3ac;
                      puStack_58 = &DAT_006d84fc;
                      uStack_5c = 0x6d5ae7;
                      FUN_0040d0a8(uVar10,&local_3b0);
                      uStack_5c = local_3b0;
                      uStack_60 = 0x6d5afa;
                      FUN_0040565c(&local_44,10);
                    }
                    else {
                      local_38 = (int ***)&DAT_006d874c;
                      uStack_3c = (int ***)&DAT_006d874c;
                      local_40 = (int ***)&DAT_006d875c;
                      local_44 = (int ***)0x6d5a44;
                      FUN_0040d0a8(iVar7,&local_39c);
                      local_44 = local_39c;
                      local_48 = (int ***)&DAT_006d8844;
                      local_4c = local_2c;
                      local_50 = (int ***)&DAT_006d84dc;
                      local_54 = (undefined4 *)0x6d5a65;
                      FUN_0040d0a8(local_28,&local_3a0);
                      local_54 = local_3a0;
                      puStack_58 = &DAT_006d84ec;
                      uStack_5c = 0x6d5a7e;
                      FUN_0040d0a8(local_24,&local_3a4);
                      uStack_5c = local_3a4;
                      uStack_60 = 0x6d5a91;
                      FUN_0040565c(&local_44,10);
                    }
                    if (local_30 == (int ***)0x0) {
                      if (local_34 == (int ***)0x0) {
                        local_38 = (int ***)0x6d5b70;
                        FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff0000);
                      }
                      else {
                        local_38 = local_44;
                        uStack_3c = (int ***)&DAT_006d863c;
                        local_40 = local_34;
                        local_44 = (int ***)0x6d5b4a;
                        FUN_0040565c(&local_44,3);
                        local_38 = (int ***)0x6d5b5c;
                        FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff);
                      }
                    }
                    else {
                      local_38 = local_44;
                      uStack_3c = (int ***)&DAT_006d863c;
                      local_40 = local_30;
                      local_44 = (int ***)0x6d5b18;
                      FUN_0040565c(&local_44,3);
                      local_38 = (int ***)0x6d5b2a;
                      FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff);
                    }
                  }
                }
                local_10 = local_10 + 1;
                local_54 = (undefined4 *)((int)local_54 + -1);
              } while (local_54 != (undefined4 *)0x0);
            }
            if (uStack_3c._2_1_ != '\0') {
              local_38 = (int ***)0x6d5b92;
              FUN_006fc5f0(*(undefined4 *)PTR_DAT_0078692c);
            }
          }
          break;
        case 0x19:
          local_38 = (int ***)0x6d5000;
          iVar8 = (**(code **)(*param_4 + 0x90))();
          if (iVar8 == 0) {
            local_38 = (int ***)0x6d51c8;
            iVar8 = (**(code **)(*param_4 + 0x34))(param_4,u_code_006d8508);
            if ((extraout_EDX_09 == 0) && (iVar8 == 1)) {
              local_38 = (int ***)0x6d51e8;
              FUN_00405374(&local_38,local_a4[0]);
              local_38 = (int ***)0x6d51f5;
              uVar15 = (**(code **)(*param_4 + 0x34))(param_4,&DAT_006d8558);
              local_38 = (int ***)0x6d5207;
              uVar14 = (**(code **)(*param_4 + 0x34))(param_4,u_money_006d8738);
              local_38 = (int ***)0x6d5219;
              iVar7 = (**(code **)(*param_4 + 0x34))(param_4,u_farmlandIndex_006d8538);
              iVar7 = iVar7 + 1;
              local_38 = (int ***)0x6d522c;
              (**(code **)(*param_4 + 0x2c))(param_4,u_levelUp_006d8578);
              local_38 = (int ***)&DAT_006d874c;
              uStack_3c = (int ***)&DAT_006d874c;
              local_40 = (int ***)&DAT_006d875c;
              local_44 = (int ***)0x6d524a;
              FUN_0040d0a8(iVar7,&local_310);
              local_44 = local_310;
              local_48 = (int ***)&DAT_006d8788;
              local_4c = (int ***)0x6d5262;
              FUN_0040d0a8(uVar15,&local_314);
              local_4c = local_314;
              local_50 = (int ***)&DAT_006d84fc;
              local_54 = (undefined4 *)0x6d527a;
              FUN_0040d0a8(uVar14,&local_318);
              local_54 = local_318;
              puStack_58 = (undefined *)0x6d528d;
              FUN_0040565c(&local_44,8);
              local_38 = (int ***)0x6d529f;
              FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff0000);
            }
          }
          else {
            local_38 = (int ***)0x6d5013;
            iVar8 = (**(code **)(*param_4 + 0x90))();
            if (-1 < *(int *)(iVar8 + 8) + -1) {
              local_10 = 0;
              local_54 = (undefined4 *)*(int *)(iVar8 + 8);
              do {
                local_38 = (int ***)0x6d5035;
                uVar5 = (**(code **)(*param_4 + 0x90))();
                local_38 = (int ***)0x6d5043;
                FUN_005ecadc(uVar5,local_10,&local_2f0);
                local_38 = (int ***)0x6d5053;
                iVar8 = (**(code **)(*local_2f0 + 0x34))(local_2f0,u_code_006d8508);
                if ((extraout_EDX_08 == 0) && (iVar8 == 1)) {
                  local_38 = (int ***)0x6d5073;
                  FUN_00405374(&local_38,local_a4[0]);
                  local_38 = (int ***)0x6d507e;
                  uVar5 = (**(code **)(*param_4 + 0x90))();
                  local_38 = (int ***)0x6d508c;
                  FUN_005ecadc(uVar5,local_10,&local_2f4);
                  local_38 = (int ***)0x6d509c;
                  iVar8 = (**(code **)(*local_2f4 + 0x34))(local_2f4,&DAT_006d8558);
                  uVar15 = uVar15 + iVar8;
                  local_38 = (int ***)0x6d50ac;
                  uVar5 = (**(code **)(*param_4 + 0x90))();
                  local_38 = (int ***)0x6d50ba;
                  FUN_005ecadc(uVar5,local_10,&local_2f8);
                  local_38 = (int ***)0x6d50ca;
                  iVar6 = (**(code **)(*local_2f8 + 0x34))(local_2f8,u_money_006d8738);
                  uVar14 = uVar14 + iVar6;
                  local_38 = (int ***)0x6d50da;
                  uVar5 = (**(code **)(*param_4 + 0x90))();
                  local_38 = (int ***)0x6d50e8;
                  FUN_005ecadc(uVar5,local_10,&local_2fc);
                  local_38 = (int ***)0x6d50f8;
                  iVar7 = (**(code **)(*local_2fc + 0x34))(local_2fc,u_farmlandIndex_006d8538);
                  iVar7 = iVar7 + 1;
                  if (uStack_3c._3_1_ == '\0') {
                    local_38 = (int ***)0x6d510f;
                    uVar5 = (**(code **)(*param_4 + 0x90))();
                    local_38 = (int ***)0x6d511d;
                    FUN_005ecadc(uVar5,local_10,&local_300);
                    local_38 = (int ***)0x6d512d;
                    (**(code **)(*local_300 + 0x2c))(local_300,u_levelUp_006d8578);
                  }
                  local_38 = (int ***)&DAT_006d874c;
                  uStack_3c = (int ***)&DAT_006d874c;
                  local_40 = (int ***)&DAT_006d875c;
                  local_44 = (int ***)0x6d5155;
                  FUN_0040d0a8(iVar7,&local_304);
                  local_44 = local_304;
                  local_48 = (int ***)&DAT_006d8788;
                  local_4c = (int ***)0x6d516d;
                  FUN_0040d0a8(iVar8,&local_308);
                  local_4c = local_308;
                  local_50 = (int ***)&DAT_006d84fc;
                  local_54 = (undefined4 *)0x6d5185;
                  FUN_0040d0a8(iVar6,&local_30c);
                  local_54 = (undefined4 *)local_30c;
                  puStack_58 = (undefined *)0x6d5198;
                  FUN_0040565c(&local_44,8);
                  local_38 = (int ***)0x6d51aa;
                  FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff0000);
                }
                local_10 = local_10 + 1;
                local_54 = (undefined4 *)((int)local_54 + -1);
              } while (local_54 != (undefined4 *)0x0);
              local_54 = (undefined4 *)0x0;
            }
          }
        }
      }
    }
    else if (param_2 < 0x26) {
      if (param_2 == 0x25) {
        local_38 = (int ***)0x6d660c;
        iVar8 = (**(code **)(*param_4 + 0x34))(param_4,u_code_006d8508);
        if ((extraout_EDX_25 == 0) && (iVar8 == 1)) {
          local_38 = (int ***)0x6d662b;
          iVar8 = (**(code **)(*param_4 + 0x34))(param_4,u_money_006d8738);
          if (extraout_EDX_26 < 0) {
            iVar8 = -iVar8;
          }
          local_38 = (int ***)0x6d6645;
          FUN_0040d0a8(iVar8,&local_46c);
          local_38 = (int ***)0x6d6658;
          FUN_004055e8(&local_44,&DAT_006d8a6c,local_46c);
          local_38 = (int ***)0x6d666a;
          FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff);
        }
      }
      else if (param_2 == 0x1b) {
        local_38 = (int ***)0x6d52af;
        iVar8 = (**(code **)(*param_4 + 0x90))();
        if (iVar8 == 0) {
          local_38 = (int ***)0x6d5477;
          iVar8 = (**(code **)(*param_4 + 0x34))(param_4,u_code_006d8508);
          if ((extraout_EDX_11 == 0) && (iVar8 == 1)) {
            local_38 = (int ***)0x6d5497;
            FUN_00405374(&local_38,local_a4[0]);
            local_38 = (int ***)0x6d54a4;
            uVar15 = (**(code **)(*param_4 + 0x34))(param_4,&DAT_006d8558);
            local_38 = (int ***)0x6d54b6;
            uVar14 = (**(code **)(*param_4 + 0x34))(param_4,u_money_006d8738);
            local_38 = (int ***)0x6d54c8;
            iVar7 = (**(code **)(*param_4 + 0x34))(param_4,u_farmlandIndex_006d8538);
            iVar7 = iVar7 + 1;
            local_38 = (int ***)0x6d54db;
            (**(code **)(*param_4 + 0x2c))(param_4,u_levelUp_006d8578);
            local_38 = (int ***)&DAT_006d874c;
            uStack_3c = (int ***)&DAT_006d874c;
            local_40 = (int ***)&DAT_006d875c;
            local_44 = (int ***)0x6d54f9;
            FUN_0040d0a8(iVar7,&local_33c);
            local_44 = local_33c;
            local_48 = (int ***)&DAT_006d87a0;
            local_4c = (int ***)0x6d5511;
            FUN_0040d0a8(uVar15,&local_340);
            local_4c = local_340;
            local_50 = (int ***)&DAT_006d84fc;
            local_54 = (undefined4 *)0x6d5529;
            FUN_0040d0a8(uVar14,&local_344);
            local_54 = local_344;
            puStack_58 = (undefined *)0x6d553c;
            FUN_0040565c(&local_44,8);
            local_38 = (int ***)0x6d554e;
            FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff0000);
          }
        }
        else {
          local_38 = (int ***)0x6d52c2;
          iVar8 = (**(code **)(*param_4 + 0x90))();
          if (-1 < *(int *)(iVar8 + 8) + -1) {
            local_10 = 0;
            local_54 = (undefined4 *)*(int *)(iVar8 + 8);
            do {
              local_38 = (int ***)0x6d52e4;
              uVar5 = (**(code **)(*param_4 + 0x90))();
              local_38 = (int ***)0x6d52f2;
              FUN_005ecadc(uVar5,local_10,&local_31c);
              local_38 = (int ***)0x6d5302;
              iVar8 = (**(code **)(*local_31c + 0x34))(local_31c,u_code_006d8508);
              if ((extraout_EDX_10 == 0) && (iVar8 == 1)) {
                local_38 = (int ***)0x6d5322;
                FUN_00405374(&local_38,local_a4[0]);
                local_38 = (int ***)0x6d532d;
                uVar5 = (**(code **)(*param_4 + 0x90))();
                local_38 = (int ***)0x6d533b;
                FUN_005ecadc(uVar5,local_10,&local_320);
                local_38 = (int ***)0x6d534b;
                iVar8 = (**(code **)(*local_320 + 0x34))(local_320,&DAT_006d8558);
                uVar15 = uVar15 + iVar8;
                local_38 = (int ***)0x6d535b;
                uVar5 = (**(code **)(*param_4 + 0x90))();
                local_38 = (int ***)0x6d5369;
                FUN_005ecadc(uVar5,local_10,&local_324);
                local_38 = (int ***)0x6d5379;
                iVar6 = (**(code **)(*local_324 + 0x34))(local_324,u_money_006d8738);
                uVar14 = uVar14 + iVar6;
                local_38 = (int ***)0x6d5389;
                uVar5 = (**(code **)(*param_4 + 0x90))();
                local_38 = (int ***)0x6d5397;
                FUN_005ecadc(uVar5,local_10,&local_328);
                local_38 = (int ***)0x6d53a7;
                iVar7 = (**(code **)(*local_328 + 0x34))(local_328,u_farmlandIndex_006d8538);
                iVar7 = iVar7 + 1;
                if (uStack_3c._3_1_ == '\0') {
                  local_38 = (int ***)0x6d53be;
                  uVar5 = (**(code **)(*param_4 + 0x90))();
                  local_38 = (int ***)0x6d53cc;
                  FUN_005ecadc(uVar5,local_10,&local_32c);
                  local_38 = (int ***)0x6d53dc;
                  (**(code **)(*local_32c + 0x2c))(local_32c,u_levelUp_006d8578);
                }
                local_38 = (int ***)&DAT_006d874c;
                uStack_3c = (int ***)&DAT_006d874c;
                local_40 = (int ***)&DAT_006d875c;
                local_44 = (int ***)0x6d5404;
                FUN_0040d0a8(iVar7,&local_330);
                local_44 = local_330;
                local_48 = (int ***)&DAT_006d87a0;
                local_4c = (int ***)0x6d541c;
                FUN_0040d0a8(iVar8,&local_334);
                local_4c = local_334;
                local_50 = (int ***)&DAT_006d84fc;
                local_54 = (undefined4 *)0x6d5434;
                FUN_0040d0a8(iVar6,&local_338);
                local_54 = (undefined4 *)local_338;
                puStack_58 = (undefined *)0x6d5447;
                FUN_0040565c(&local_44,8);
                local_38 = (int ***)0x6d5459;
                FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff0000);
              }
              local_10 = local_10 + 1;
              local_54 = (undefined4 *)((int)local_54 + -1);
            } while (local_54 != (undefined4 *)0x0);
            local_54 = (undefined4 *)0x0;
          }
        }
      }
      else if (param_2 == 0x1e) {
        local_38 = (int ***)0x6d63b4;
        iVar8 = (**(code **)(*param_4 + 0x34))(param_4,u_code_006d8508);
        if ((extraout_EDX_22 == 0) && (iVar8 == 1)) {
          local_38 = (int ***)0x6d63d9;
          (**(code **)(*param_4 + 0x4c))(param_4,u_cName_006d89a8,&local_444);
          local_38 = (int ***)0x6d63e7;
          FUN_00405564(&local_2c,local_444);
          local_38 = (int ***)0x6d63f4;
          uVar5 = (**(code **)(*param_4 + 0x34))(param_4,u_money_006d8738);
          local_28 = local_6c;
          local_38 = (int ***)&DAT_006d89fc;
          uStack_3c = local_2c;
          local_40 = (int ***)&DAT_006d8360;
          local_44 = (int ***)0x6d6417;
          FUN_0040d0a8(local_6c,&local_448);
          local_44 = local_448;
          local_48 = (int ***)&DAT_006d84fc;
          local_4c = (int ***)0x6d642f;
          FUN_0040d0a8(uVar5,&local_44c);
          local_4c = local_44c;
          local_50 = (int ***)0x6d6442;
          FUN_0040565c(&local_44,6);
          local_38 = (int ***)0x6d6454;
          FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff0000);
        }
      }
      else if (param_2 == 0x1f) {
        local_38 = (int ***)0x6d6466;
        iVar8 = (**(code **)(*param_4 + 0x34))(param_4,u_code_006d8508);
        if ((extraout_EDX_23 == 0) && (iVar8 == 1)) {
          local_38 = (int ***)0x6d6489;
          iVar8 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,local_84);
          local_38 = (int ***)0x6d6494;
          FUN_00405374(&local_2c,*(undefined4 *)(iVar8 + 0x10));
          local_38 = (int ***)0x6d64a1;
          uVar5 = (**(code **)(*param_4 + 0x34))(param_4,u_money_006d8738);
          local_28 = local_6c;
          local_38 = (int ***)0x6d64b7;
          iVar8 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,local_84);
          if (*(char *)(iVar8 + 0x154) == '\0') {
            local_38 = (int ***)&DAT_006d8a18;
            uStack_3c = local_2c;
            local_40 = (int ***)&DAT_006d8360;
            local_44 = (int ***)0x6d6558;
            FUN_0040d0a8(local_28,&local_460);
            local_44 = local_460;
            local_48 = (int ***)&DAT_006d84fc;
            local_4c = (int ***)0x6d6570;
            FUN_0040d0a8(uVar5,&local_464);
            local_4c = local_464;
            local_50 = (int ***)0x6d6583;
            FUN_0040565c(&local_44,6);
          }
          else {
            local_38 = (int ***)&DAT_006d8a18;
            uStack_3c = local_2c;
            local_40 = (int ***)&DAT_006d8360;
            local_44 = (int ***)0x6d64db;
            FUN_0040d0a8(local_28,&local_458);
            local_44 = local_458;
            local_48 = (int ***)&DAT_006d84ec;
            local_4c = (int ***)0x6d64f6;
            FUN_0040565c(&local_454,5);
            local_4c = (int ***)0x6d6507;
            FUN_00405b74(&local_450,local_454);
            local_4c = &local_450;
            local_50 = (int ***)0x6d6521;
            (**(code **)(*param_4 + 0x4c))(param_4,u_coupon_006d8a30,&local_45c);
            pppiVar1 = local_38;
            local_38 = (int ***)0x6d652d;
            FUN_00405ba0(pppiVar1,local_45c);
            local_38 = (int ***)0x6d653b;
            FUN_00405564(&local_44,local_450);
          }
          local_38 = (int ***)0x6d6595;
          FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff0000);
        }
      }
      else if (param_2 == 0x24) {
        local_38 = (int ***)0x6d65a7;
        iVar8 = (**(code **)(*param_4 + 0x34))(param_4,u_code_006d8508);
        if ((extraout_EDX_24 == 0) && (iVar8 == 1)) {
          local_38 = (int ***)0x6d65c6;
          uVar5 = (**(code **)(*param_4 + 0x34))(param_4,u_money_006d8738);
          local_38 = (int ***)0x6d65d5;
          FUN_0040d0a8(uVar5,&local_468);
          local_38 = (int ***)0x6d65e8;
          FUN_004055e8(&local_44,&LAB_006d8a48,local_468);
          local_38 = (int ***)0x6d65fa;
          FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff0000);
        }
      }
    }
    else if (param_2 == 0x28) {
      local_38 = (int ***)0x6d667c;
      iVar8 = (**(code **)(*param_4 + 0x34))(param_4,u_code_006d8508);
      if ((extraout_EDX_27 == 0) && (iVar8 == 1)) {
        local_38 = (int ***)0x6d669b;
        iVar8 = (**(code **)(*param_4 + 0x34))(param_4,u_money_006d8738);
        if (extraout_EDX_28 < 0) {
          iVar8 = -iVar8;
        }
        local_38 = (int ***)0x6d66b5;
        FUN_0040d0a8(iVar8,&local_470);
        local_38 = (int ***)0x6d66c8;
        FUN_004055e8(&local_44,&DAT_006d8a88,local_470);
        local_38 = (int ***)0x6d66da;
        FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff);
      }
    }
    else if (param_2 == 0x2b) {
      local_38 = (int ***)0x6d61f7;
      iVar8 = (**(code **)(*param_4 + 0x34))(param_4,u_code_006d8508);
      if ((extraout_EDX_20 == 0) && (iVar8 == 1)) {
        local_38 = (int ***)0x6d6216;
        uVar15 = (**(code **)(*param_4 + 0x34))(param_4,&DAT_006d8558);
        local_38 = (int ***)0x6d6226;
        uVar5 = (**(code **)(*param_4 + 0x34))(param_4,u_money_006d8738);
        local_38 = (int ***)&DAT_006d8948;
        uStack_3c = (int ***)0x6d6240;
        (**(code **)(*param_4 + 0x4c))(param_4,u_itemName_006d8964,&local_420);
        uStack_3c = local_420;
        local_40 = (int ***)&DAT_006d897c;
        local_44 = (int ***)0x6d6259;
        FUN_0040d0a8(uVar15,&local_428);
        local_44 = (int ***)0x6d626a;
        FUN_00405b74(&local_424,local_428);
        local_44 = local_424;
        local_48 = (int ***)&DAT_006d898c;
        local_4c = (int ***)0x6d6282;
        FUN_0040d0a8(uVar5,&local_430);
        local_4c = (int ***)0x6d6293;
        FUN_00405b74(&local_42c,local_430);
        local_4c = local_42c;
        local_50 = (int ***)0x6d62a9;
        FUN_00405c68(&local_41c,6);
        local_38 = (int ***)0x6d62b7;
        FUN_00405564(&local_44,local_41c);
        local_38 = (int ***)0x6d62c9;
        FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff);
      }
    }
    else {
      uVar13 = param_2 == 0x2d;
      if ((bool)uVar13) {
        local_38 = (int ***)0x6d5fff;
        (**(code **)(*param_4 + 0x4c))(param_4,u_ecode_006d85d0,&local_3e8);
        local_38 = (int ***)0x6d600f;
        FUN_00405cb0(local_3e8,&DAT_006d85e0);
        if ((bool)uVar13) {
          uVar15 = 2;
          local_38 = (int ***)0x6d6029;
          cVar3 = (**(code **)(*param_4 + 0x2c))(param_4,u_isReBack_006d8854);
          if (cVar3 == '\0') {
            local_38 = (int ***)&LAB_006d88b0;
            uStack_3c = (int ***)0x6d60a0;
            (**(code **)(*param_4 + 0x4c))(param_4,u_nickName_006d8880,&local_400);
            uStack_3c = local_400;
            local_40 = (int ***)&DAT_006d88c0;
            local_44 = (int ***)0x6d60be;
            (**(code **)(*param_4 + 0x4c))(param_4,u_giftName_006d88d4,&local_404);
            local_44 = (int ***)local_404;
            local_48 = (int ***)&DAT_006d8898;
            local_4c = (int ***)0x6d60d9;
            FUN_00405c68(&local_3fc,5);
            local_44 = (int ***)0x6d60ea;
            FUN_00405564(&local_3f8,local_3fc);
            local_44 = (int ***)0x6d60ff;
            FUN_006d28f8(PTR_DAT_006cc754,local_3f8,0xff0000);
          }
          else {
            local_38 = (int ***)&DAT_006d886c;
            uStack_3c = (int ***)0x6d6045;
            (**(code **)(*param_4 + 0x4c))(param_4,u_nickName_006d8880,&local_3f4);
            uStack_3c = local_3f4;
            local_40 = (int ***)&DAT_006d8898;
            local_44 = (int ***)0x6d6060;
            FUN_00405c68(&local_3f0,3);
            local_44 = (int ***)0x6d6071;
            FUN_00405564(&local_3ec,local_3f0);
            local_44 = (int ***)0x6d6086;
            FUN_006d28f8(PTR_DAT_006cc754,local_3ec,0xff0000);
          }
          local_44 = (int ***)0x6d610c;
          iVar8 = (**(code **)(*param_4 + 0x34))(param_4,u_Sender_006d88ec);
          *(undefined1 *)(iVar8 + 0x114) = 1;
        }
        else {
          local_38 = (int ***)0x6d612b;
          (**(code **)(*param_4 + 0x4c))(param_4,&PTR_s__0073002c_0x41_006d8900,&local_408);
          local_38 = (int ***)0x6d613b;
          iVar8 = FUN_00405d80(&DAT_006d890c,local_408);
          if ((iVar8 < 1) || (*(char *)(*(int *)PTR_DAT_0078692c + 0x62e) != '\0')) {
            local_38 = (int ***)&LAB_006d88b0;
            uStack_3c = (int ***)0x6d618e;
            (**(code **)(*param_4 + 0x4c))(param_4,u_nickName_006d8880,&local_414);
            uStack_3c = local_414;
            local_40 = (int ***)&DAT_006d8934;
            local_44 = (int ***)0x6d61ac;
            (**(code **)(*param_4 + 0x4c))(param_4,&PTR_s__0073002c_0x41_006d8900,&local_418);
            local_44 = local_418;
            local_48 = (int ***)0x6d61c2;
            FUN_00405c68(&local_410,4);
            local_38 = (int ***)0x6d61d3;
            FUN_00405564(&local_40c,local_410);
            local_38 = (int ***)0x6d61e5;
            FUN_006d28f8(PTR_DAT_006cc754,local_40c,0);
          }
          else {
            *(undefined1 *)(*(int *)PTR_DAT_0078692c + 0x62e) = 1;
            local_38 = (int ***)0x6d6171;
            FUN_006d28f8(PTR_DAT_006cc754,&LAB_006d891c,0xff);
          }
        }
      }
      else if (param_2 == 0x4f) {
        local_38 = (int ***)0x6d32c8;
        (**(code **)(*param_4 + 0x24))(param_4,&DAT_006d83dc,&local_f0);
        local_38 = (int ***)0x6d32d6;
        FUN_00407318(&param_4,local_f0);
        local_38 = (int ***)0x6d32e3;
        uVar15 = (**(code **)(*param_4 + 0x34))(param_4,u_tmpexp_006d83e8);
        local_38 = (int ***)0x6d32f3;
        iVar8 = (**(code **)(*param_4 + 0x5c))(param_4,u_farmlandstatus_006d842c);
        if (-1 < (int)*(undefined4 **)(iVar8 + 8) + -1) {
          local_10 = 0;
          local_54 = *(undefined4 **)(iVar8 + 8);
          do {
            local_38 = (int ***)0x6d3317;
            uVar5 = (**(code **)(*param_4 + 0x5c))(param_4,u_farmlandstatus_006d842c);
            local_38 = (int ***)0x6d3322;
            FUN_005ecadc(uVar5,local_10,&local_40);
            local_38 = (int ***)0x6d332f;
            uVar5 = (*(code *)(*local_40)[0xd])(local_40,&DAT_006d8450);
            local_38 = (int ***)0x6d333f;
            local_48 = (int ***)FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,uVar5);
            if (local_48 == (int ***)0x0) {
              *in_FS_OFFSET = (int)local_34;
              local_48 = (int ***)0x0;
              goto LAB_006d7bd2;
            }
            local_38 = (int ***)0x6d3363;
            FUN_00405374(&local_2c,*(undefined4 *)((int)local_48 + 0x10));
            local_38 = (int ***)0x6d3370;
            iVar7 = (*(code *)(*local_40)[0xd])(local_40,u_landid_006d8458);
            if (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0xa4) + -0x58 + iVar7 * 0x68) ==
                *(int *)(*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0xa4) + -0x5c + iVar7 * 0x68)
                        + 0x58)) {
              *(undefined1 *)(*(int *)(*(int *)PTR_DAT_0078692c + 0xa4) + -0x4f + iVar7 * 0x68) = 3;
            }
            local_38 = (int ***)0x6d33c0;
            local_28 = (*(code *)(*local_40)[0xd])(local_40,&DAT_006d84bc);
            if (*(char *)((int)local_48 + 0x154) == '\0') {
              iVar8 = *(int *)((int)local_48 + 0x50) * local_28;
              uVar14 = uVar14 + iVar8;
              if (*(char *)((int)local_48 + 0x25) == '\0') {
                local_38 = (int ***)&LAB_006d8470;
                uStack_3c = (int ***)0x6d34d8;
                FUN_0040d0a8(iVar7,&local_10c);
                uStack_3c = local_10c;
                local_40 = (int ***)&LAB_006d84c8;
                local_44 = local_2c;
                local_48 = (int ***)&DAT_006d84dc;
                local_4c = (int ***)0x6d34f9;
                FUN_0040d0a8(local_28,&local_110);
                local_4c = local_110;
                local_50 = (int ***)&DAT_006d84fc;
                local_54 = (undefined4 *)0x6d3511;
                FUN_0040d0a8(iVar8,&local_114);
                local_54 = (undefined4 *)local_114;
                puStack_58 = (undefined *)0x6d3524;
                FUN_0040565c(&local_44,8);
              }
              else {
                local_38 = (int ***)&LAB_006d8470;
                uStack_3c = (int ***)0x6d3477;
                FUN_0040d0a8(iVar7,&local_100);
                uStack_3c = local_100;
                local_40 = (int ***)&LAB_006d84c8;
                local_44 = local_2c;
                local_48 = (int ***)&DAT_006d84dc;
                local_4c = (int ***)0x6d3498;
                FUN_0040d0a8(local_28,&local_104);
                local_4c = local_104;
                local_50 = (int ***)&DAT_006d836c;
                local_54 = (undefined4 *)0x6d34b0;
                FUN_0040d0a8(iVar8,&local_108);
                local_54 = (undefined4 *)local_108;
                puStack_58 = (undefined *)0x6d34c3;
                FUN_0040565c(&local_44,8);
              }
            }
            else {
              local_24 = *(int *)((int)local_48 + 0x50) * local_28;
              local_20 = (undefined1 *)((int)local_20 + local_24);
              local_38 = (int ***)&LAB_006d8470;
              uStack_3c = (int ***)0x6d3409;
              FUN_0040d0a8(iVar7,&local_f4);
              uStack_3c = local_f4;
              local_40 = (int ***)&LAB_006d84c8;
              local_44 = local_2c;
              local_48 = (int ***)&DAT_006d84dc;
              local_4c = (int ***)0x6d342a;
              FUN_0040d0a8(local_28,&local_f8);
              local_4c = local_f8;
              local_50 = (int ***)&DAT_006d84ec;
              local_54 = (undefined4 *)0x6d3443;
              FUN_0040d0a8(local_24,&local_fc);
              local_54 = (undefined4 *)local_fc;
              puStack_58 = (undefined *)0x6d3456;
              FUN_0040565c(&local_44,8);
            }
            if (local_30 == (int ***)0x0) {
              local_38 = (int ***)0x6d355b;
              FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff0000);
            }
            else {
              local_38 = (int ***)0x6d3535;
              FUN_004055a4(&local_44,local_30);
              local_38 = (int ***)0x6d3547;
              FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff);
            }
            local_10 = local_10 + 1;
            local_54 = (undefined4 *)((int)local_54 + -1);
          } while (local_54 != (undefined4 *)0x0);
        }
      }
    }
  }
  else if (param_2 < 0xfb) {
    if (param_2 == 0xfa) {
      local_38 = local_98;
      uStack_3c = local_9c;
      local_40 = (int ***)0x6d6910;
      iVar8 = FUN_006fdd18(*(undefined4 *)PTR_DAT_0078692c);
      local_38 = (int ***)0x6d691d;
      iVar6 = (**(code **)(*param_4 + 0x90))();
      if (iVar6 == 0) {
        local_38 = (int ***)0x6d6c34;
        iVar6 = (**(code **)(*param_4 + 0x34))(param_4,u_code_006d8508);
        if ((extraout_EDX_33 == 0) && (iVar6 == 1)) {
          local_38 = (int ***)0x6d6c54;
          FUN_00405374(&local_38,local_a4[0]);
          local_38 = (int ***)0x6d6c61;
          local_28 = (**(code **)(*param_4 + 0x34))(param_4,u_harvest_006d8564);
          if (local_28 == 0) {
            local_38 = (int ***)0x6d6c77;
            iVar7 = (**(code **)(*param_4 + 0x34))(param_4,u_index_006d8ae0);
            *(undefined1 *)(*(int *)(iVar8 + 0xc0) + 0x22 + iVar7 * 0x40) = 1;
            *in_FS_OFFSET = (int)local_34;
            goto LAB_006d7bd2;
          }
          local_38 = (int ***)0x6d6c9f;
          iVar8 = (**(code **)(*param_4 + 0x34))(param_4,u_status_fid_006d8af0);
          local_38 = (int ***)0x6d6caf;
          local_50 = (int ***)FUN_006c2724(*(undefined4 *)PTR_DAT_00787630,iVar8);
          if (local_50 != (int ***)0x0) {
            if (0 < iVar8) {
              if (*(char *)(local_50 + 0x19) == '\0') {
                uVar10 = (int)local_50[8] * local_28;
                if (0 < (int)uVar10) {
                  uVar14 = uVar10;
                }
              }
              else {
                local_24 = (int)local_50[8] * local_28;
                if (0 < local_24) {
                  local_20 = (undefined1 *)((int)local_20 + local_24);
                }
              }
            }
            if (*(char *)(local_50 + 0x19) == '\0') {
              local_38 = (int ***)&DAT_006d874c;
              uStack_3c = (int ***)&DAT_006d874c;
              local_40 = (int ***)&DAT_006d8b10;
              local_44 = (int ***)local_50[1];
              local_48 = (int ***)&DAT_006d8360;
              local_4c = (int ***)0x6d6d77;
              FUN_0040d0a8(local_28,&local_4d0);
              local_4c = local_4d0;
              local_50 = (int ***)&DAT_006d8b38;
              local_54 = (undefined4 *)0x6d6d8f;
              FUN_0040d0a8(uVar10,&local_4d4);
              local_54 = local_4d4;
              puStack_58 = (undefined *)0x6d6da2;
              FUN_0040565c(&local_44,8);
            }
            else {
              local_38 = (int ***)&DAT_006d874c;
              uStack_3c = (int ***)&DAT_006d874c;
              local_40 = (int ***)&DAT_006d8b10;
              local_44 = (int ***)local_50[1];
              local_48 = (int ***)&DAT_006d8360;
              local_4c = (int ***)0x6d6d23;
              FUN_0040d0a8(local_28,&local_4c8);
              local_4c = local_4c8;
              local_50 = (int ***)&DAT_006d8b28;
              local_54 = (undefined4 *)0x6d6d3c;
              FUN_0040d0a8(local_24,&local_4cc);
              local_54 = local_4cc;
              puStack_58 = (undefined *)0x6d6d4f;
              FUN_0040565c(&local_44,8);
            }
            puStack_58 = (undefined *)0x6d6daf;
            iVar8 = (**(code **)(*param_4 + 0x34))(param_4,u_pearl_006d8b44);
            if (extraout_EDX_34 == 0) {
              if (iVar8 != 0) {
LAB_006d6dbd:
                local_38 = (int ***)0x6d6dd0;
                FUN_004055e8(&local_4dc,local_44,&DAT_006d8b58);
                local_38 = (int ***)0x6d6de1;
                FUN_00405b74(&local_4d8,local_4dc);
                local_38 = &local_4d8;
                uStack_3c = (int ***)0x6d6dfb;
                (**(code **)(*param_4 + 0x4c))(param_4,u_pearl_006d8b44,&local_4e0);
                pppiVar1 = local_38;
                local_38 = (int ***)0x6d6e07;
                FUN_00405ba0(pppiVar1,local_4e0);
                local_38 = (int ***)0x6d6e15;
                FUN_00405564(&local_44,local_4d8);
              }
            }
            else if (0 < extraout_EDX_34) goto LAB_006d6dbd;
            local_38 = (int ***)0x6d6e27;
            FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff0000);
          }
        }
        else {
          local_38 = (int ***)0x6d6e37;
          iVar6 = FUN_00406858(*(undefined4 *)(iVar8 + 0xc0));
          if (-1 < iVar6 + -1) {
            local_10 = 0;
            local_54 = (undefined4 *)iVar6;
            do {
              *(undefined1 *)(*(int *)(iVar8 + 0xc0) + 0x22 + local_10 * 0x40) = 1;
              local_10 = local_10 + 1;
              local_54 = (undefined4 *)((int)local_54 + -1);
            } while (local_54 != (undefined4 *)0x0);
            local_54 = (undefined4 *)0x0;
          }
        }
      }
      else {
        local_38 = (int ***)0x6d6930;
        iVar6 = (**(code **)(*param_4 + 0x90))();
        if (-1 < *(int *)(iVar6 + 8) + -1) {
          local_10 = 0;
          local_54 = (undefined4 *)*(int *)(iVar6 + 8);
          do {
            local_38 = (int ***)0x6d6952;
            uVar5 = (**(code **)(*param_4 + 0x90))();
            local_38 = (int ***)0x6d6960;
            FUN_005ecadc(uVar5,local_10,&local_490);
            local_38 = (int ***)0x6d6970;
            iVar6 = (**(code **)(*local_490 + 0x34))(local_490,u_code_006d8508);
            if ((extraout_EDX_31 == 0) && (iVar6 == 1)) {
              local_38 = (int ***)0x6d6990;
              FUN_00405374(&local_38,local_a4[0]);
              local_38 = (int ***)0x6d699b;
              uVar5 = (**(code **)(*param_4 + 0x90))();
              local_38 = (int ***)0x6d69a9;
              FUN_005ecadc(uVar5,local_10,&local_494);
              local_38 = (int ***)0x6d69b9;
              local_28 = (**(code **)(*local_494 + 0x34))(local_494,u_harvest_006d8564);
              if (local_28 == 0) {
                local_38 = (int ***)0x6d69cd;
                uVar5 = (**(code **)(*param_4 + 0x90))();
                local_38 = (int ***)0x6d69db;
                FUN_005ecadc(uVar5,local_10,&local_498);
                local_38 = (int ***)0x6d69eb;
                iVar6 = (**(code **)(*local_498 + 0x34))(local_498,u_index_006d8ae0);
                *(undefined1 *)(*(int *)(iVar8 + 0xc0) + 0x22 + iVar6 * 0x40) = 1;
              }
              else {
                local_38 = (int ***)0x6d6a09;
                uVar5 = (**(code **)(*param_4 + 0x90))();
                local_38 = (int ***)0x6d6a17;
                FUN_005ecadc(uVar5,local_10,&local_49c);
                local_38 = (int ***)0x6d6a27;
                iVar6 = (**(code **)(*local_49c + 0x34))(local_49c,u_status_fid_006d8af0);
                local_38 = (int ***)0x6d6a37;
                local_50 = (int ***)FUN_006c2724(*(undefined4 *)PTR_DAT_00787630,iVar6);
                if (0 < iVar6) {
                  if (*(char *)(local_50 + 0x19) == '\0') {
                    uVar10 = (int)local_50[8] * local_28;
                    if (0 < (int)uVar10) {
                      uVar14 = uVar14 + uVar10;
                    }
                  }
                  else {
                    local_24 = (int)local_50[8] * local_28;
                    if (0 < local_24) {
                      local_20 = (undefined1 *)((int)local_20 + local_24);
                    }
                  }
                }
                if (*(char *)(local_50 + 0x19) == '\0') {
                  local_38 = (int ***)&DAT_006d874c;
                  uStack_3c = (int ***)&DAT_006d874c;
                  local_40 = (int ***)&DAT_006d8b10;
                  local_44 = (int ***)local_50[1];
                  local_48 = (int ***)&DAT_006d8360;
                  local_4c = (int ***)0x6d6af5;
                  FUN_0040d0a8(local_28,&local_4a8);
                  local_4c = local_4a8;
                  local_50 = (int ***)&DAT_006d8b38;
                  local_54 = (undefined4 *)0x6d6b0d;
                  FUN_0040d0a8(uVar10,&local_4ac);
                  local_54 = (undefined4 *)local_4ac;
                  puStack_58 = (undefined *)0x6d6b20;
                  FUN_0040565c(&local_44,8);
                }
                else {
                  local_38 = (int ***)&DAT_006d874c;
                  uStack_3c = (int ***)&DAT_006d874c;
                  local_40 = (int ***)&DAT_006d8b10;
                  local_44 = (int ***)local_50[1];
                  local_48 = (int ***)&DAT_006d8360;
                  local_4c = (int ***)0x6d6aa1;
                  FUN_0040d0a8(local_28,&local_4a0);
                  local_4c = local_4a0;
                  local_50 = (int ***)&DAT_006d8b28;
                  local_54 = (undefined4 *)0x6d6aba;
                  FUN_0040d0a8(local_24,&local_4a4);
                  local_54 = (undefined4 *)local_4a4;
                  puStack_58 = (undefined *)0x6d6acd;
                  FUN_0040565c(&local_44,8);
                }
                puStack_58 = (undefined *)0x6d6b2b;
                uVar5 = (**(code **)(*param_4 + 0x90))();
                puStack_58 = (undefined *)0x6d6b39;
                FUN_005ecadc(uVar5,local_10,&local_4b0);
                puStack_58 = (undefined *)0x6d6b49;
                iVar6 = (**(code **)(*local_4b0 + 0x34))(local_4b0,u_pearl_006d8b44);
                if (extraout_EDX_32 == 0) {
                  if (iVar6 != 0) {
LAB_006d6b57:
                    local_38 = (int ***)0x6d6b6a;
                    FUN_004055e8(&local_4b8,local_44,&DAT_006d8b58);
                    local_38 = (int ***)0x6d6b7b;
                    FUN_00405b74(&local_4b4,local_4b8);
                    local_38 = &local_4b4;
                    uStack_3c = (int ***)0x6d6b8d;
                    uVar5 = (**(code **)(*param_4 + 0x90))();
                    uStack_3c = (int ***)0x6d6b9b;
                    FUN_005ecadc(uVar5,local_10,&local_4c0);
                    uStack_3c = (int ***)0x6d6bb1;
                    (**(code **)(*local_4c0 + 0x4c))(local_4c0,u_pearl_006d8b44,&local_4bc);
                    pppiVar1 = local_38;
                    local_38 = (int ***)0x6d6bbd;
                    FUN_00405ba0(pppiVar1,local_4bc);
                    local_38 = (int ***)0x6d6bcb;
                    FUN_00405564(&local_44,local_4b4);
                  }
                }
                else if (0 < extraout_EDX_32) goto LAB_006d6b57;
                local_38 = (int ***)0x6d6bdd;
                FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff0000);
              }
            }
            else {
              local_38 = (int ***)0x6d6bea;
              uVar5 = (**(code **)(*param_4 + 0x90))();
              local_38 = (int ***)0x6d6bf8;
              FUN_005ecadc(uVar5,local_10,&local_4c4);
              local_38 = (int ***)0x6d6c08;
              iVar6 = (**(code **)(*local_4c4 + 0x34))(local_4c4,u_index_006d8ae0);
              *(undefined1 *)(*(int *)(iVar8 + 0xc0) + 0x22 + iVar6 * 0x40) = 1;
            }
            local_10 = local_10 + 1;
            local_54 = (undefined4 *)((int)local_54 + -1);
          } while (local_54 != (undefined4 *)0x0);
          local_54 = (undefined4 *)0x0;
        }
      }
    }
    else {
      uVar13 = param_2 == 0xb1;
      if (param_2 < 0xb2) {
        if ((bool)uVar13) {
          local_38 = (int ***)0x6d7887;
          (**(code **)(*param_4 + 0x4c))(param_4,u_ecode_006d85d0,&local_5bc);
          local_38 = (int ***)0x6d7897;
          FUN_00405cb0(local_5bc,&DAT_006d85e0);
          if ((bool)uVar13) {
            local_38 = (int ***)0x6d78ad;
            iVar8 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                              (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoSaleNPCEdt_006d8dd4);
            if (iVar8 == 0) {
              local_38 = (int ***)0x6d78c3;
              local_20 = (undefined1 *)(**(code **)(*param_4 + 0x34))(param_4,u_money_006d8738);
            }
            else if (iVar8 == 1) {
              local_38 = (int ***)0x6d78d5;
              uVar14 = (**(code **)(*param_4 + 0x34))(param_4,u_money_006d8738);
            }
          }
        }
        else if (param_2 == 0x52) {
          local_38 = (int ***)0x6d3031;
          (**(code **)(*param_4 + 0x24))(param_4,&DAT_006d83dc,&local_d8);
          local_38 = (int ***)0x6d303f;
          FUN_00407318(&param_4,local_d8);
          local_38 = (int ***)0x6d304c;
          uVar15 = (**(code **)(*param_4 + 0x34))(param_4,u_tmpexp_006d83e8);
          if (uVar15 == 0) {
            local_38 = (int ***)0x6d306b;
            (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x30))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_NCToday_FreshTimeExp_006d83fc,1)
            ;
          }
          else {
            local_38 = (int ***)0x6d3083;
            (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x30))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_NCToday_FreshTimeExp_006d83fc,0)
            ;
          }
          local_38 = (int ***)0x6d3090;
          iVar8 = (**(code **)(*param_4 + 0x5c))(param_4,u_farmlandstatus_006d842c);
          if (-1 < (int)*(undefined4 **)(iVar8 + 8) + -1) {
            local_10 = 0;
            local_54 = *(undefined4 **)(iVar8 + 8);
            do {
              local_38 = (int ***)0x6d30b4;
              uVar5 = (**(code **)(*param_4 + 0x5c))(param_4,u_farmlandstatus_006d842c);
              local_38 = (int ***)0x6d30bf;
              FUN_005ecadc(uVar5,local_10,&local_40);
              local_38 = (int ***)0x6d30cc;
              uVar5 = (*(code *)(*local_40)[0xd])(local_40,&DAT_006d8450);
              local_38 = (int ***)0x6d30db;
              iVar7 = (*(code *)(*local_40)[0xd])(local_40,u_landid_006d8458);
              local_38 = (int ***)0x6d30ec;
              uVar4 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,uVar5);
              *(undefined4 *)(*(int *)(*(int *)PTR_DAT_0078692c + 0xa4) + -0x5c + iVar7 * 0x68) =
                   uVar4;
              *(undefined1 *)(*(int *)(*(int *)PTR_DAT_0078692c + 0xa4) + -0x4f + iVar7 * 0x68) = 1;
              local_38 = (int ***)0x6d3122;
              local_48 = (int ***)FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,uVar5);
              if (local_48 == (int ***)0x0) {
                *in_FS_OFFSET = (int)local_34;
                local_48 = (int ***)0x0;
                goto LAB_006d7bd2;
              }
              local_38 = (int ***)0x6d3146;
              FUN_00405374(&local_2c,*(undefined4 *)((int)local_48 + 0x10));
              if (*(char *)((int)local_48 + 0x25) != '\0') {
                *(int *)((int)local_48 + 0xc) = *(int *)((int)local_48 + 0xc) + 1;
              }
              local_38 = (int ***)&LAB_006d8470;
              uStack_3c = (int ***)0x6d3168;
              FUN_0040d0a8(iVar7,&local_dc);
              uStack_3c = local_dc;
              local_40 = (int ***)&DAT_006d8484;
              local_44 = local_2c;
              local_48 = (int ***)&DAT_006d8498;
              local_4c = (int ***)0x6d3189;
              FUN_0040d0a8(uVar15,&local_e0);
              local_4c = local_e0;
              local_50 = (int ***)0x6d319c;
              FUN_0040565c(&local_44,6);
              local_38 = (int ***)0x6d31ae;
              FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff0000);
              local_10 = local_10 + 1;
              local_54 = (undefined4 *)((int)local_54 + -1);
            } while (local_54 != (undefined4 *)0x0);
          }
        }
        else if (param_2 == 0x54) {
          local_38 = (int ***)0x6d2e05;
          local_48 = (int ***)FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,local_84);
          if (local_48 == (int ***)0x0) {
            *in_FS_OFFSET = (int)local_34;
            local_48 = (int ***)0x0;
            goto LAB_006d7bd2;
          }
          local_38 = (int ***)0x6d2e29;
          FUN_00405374(&local_2c,*(undefined4 *)((int)local_48 + 0x10));
          local_28 = local_6c;
          iVar8 = *(int *)((int)local_48 + 0x50);
          local_38 = (int ***)&LAB_006d8340;
          uStack_3c = local_2c;
          local_40 = (int ***)&DAT_006d8360;
          local_44 = (int ***)0x6d2e54;
          FUN_0040d0a8(local_6c,&local_b8);
          local_44 = local_b8;
          local_48 = (int ***)&DAT_006d836c;
          local_4c = (int ***)0x6d2e6c;
          FUN_0040d0a8(iVar8 * local_6c,&local_bc);
          local_4c = local_bc;
          local_50 = (int ***)0x6d2e7f;
          FUN_0040565c(&local_44,6);
          local_38 = (int ***)0x6d2e91;
          FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff0000);
        }
        else if (param_2 == 0x55) {
          local_38 = (int ***)0x6d2ea6;
          (**(code **)(*param_4 + 0x24))(param_4,&PTR_DAT_006d82d8,&local_40);
          local_38 = (int ***)0x6d2eb1;
          iVar8 = (*(code *)(*local_40)[0x24])();
          if (-1 < (int)*(undefined4 **)(iVar8 + 8) + -1) {
            local_10 = 0;
            local_54 = *(undefined4 **)(iVar8 + 8);
            do {
              local_38 = (int ***)0x6d2ed3;
              uVar5 = (*(code *)(*local_40)[0x24])();
              local_38 = (int ***)0x6d2ee1;
              FUN_005ecadc(uVar5,local_10,&local_c0);
              local_38 = (int ***)0x6d2ef1;
              uVar5 = (**(code **)(*local_c0 + 0x34))(local_c0,&DAT_006d8378);
              local_38 = (int ***)0x6d2f01;
              local_48 = (int ***)FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,uVar5);
              if (local_48 == (int ***)0x0) {
                *in_FS_OFFSET = (int)local_34;
                local_48 = (int ***)0x0;
                goto LAB_006d7bd2;
              }
              local_38 = (int ***)0x6d2f25;
              FUN_00405374(&local_2c,*(undefined4 *)((int)local_48 + 0x10));
              local_38 = (int ***)0x6d2f30;
              uVar5 = (*(code *)(*local_40)[0x24])();
              local_38 = (int ***)0x6d2f3e;
              FUN_005ecadc(uVar5,local_10,&local_c4);
              local_38 = (int ***)0x6d2f4e;
              local_28 = (**(code **)(*local_c4 + 0x34))(local_c4,&PTR_LAB_006d8318);
              iVar8 = *(int *)((int)local_48 + 0x28) * local_28;
              local_38 = (int ***)&LAB_006d8388;
              uStack_3c = local_2c;
              local_40 = (int ***)&DAT_006d8360;
              local_44 = (int ***)0x6d2f76;
              FUN_0040d0a8(local_28,&local_c8);
              local_44 = local_c8;
              local_48 = (int ***)&DAT_006d83b0;
              local_4c = (int ***)0x6d2f8e;
              FUN_0040d0a8(iVar8,&local_cc);
              local_4c = local_cc;
              local_50 = (int ***)0x6d2fa1;
              FUN_0040565c(&local_44,6);
              if (0 < *(int *)((int)local_48 + 8)) {
                *(int *)((int)local_48 + 0xc) = *(int *)((int)local_48 + 0xc) + local_28;
                local_38 = local_44;
                uStack_3c = (int ***)&LAB_006d83c0;
                local_40 = (int ***)0x6d2fcc;
                FUN_0040d0a8(*(undefined4 *)((int)local_48 + 0xc),&local_d0);
                local_40 = local_d0;
                local_44 = (int ***)&DAT_006d83d4;
                puVar9 = (undefined4 *)((int)local_48 + 8);
                local_48 = (int ***)0x6d2fe8;
                FUN_0040d0a8(*puVar9,&local_d4);
                local_48 = (int ***)local_d4;
                local_4c = (int ***)0x6d2ffb;
                FUN_0040565c(&local_44,5);
              }
              local_38 = (int ***)0x6d300d;
              FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff0000);
              local_10 = local_10 + 1;
              local_54 = (undefined4 *)((int)local_54 + -1);
            } while (local_54 != (undefined4 *)0x0);
          }
        }
        else if (param_2 == 0x56) {
          local_38 = (int ***)0x6d2d20;
          (**(code **)(*param_4 + 0x24))(param_4,&PTR_DAT_006d82d8,&local_ac);
          local_38 = (int ***)0x6d2d2e;
          FUN_00407318(&param_4,local_ac);
          local_38 = (int ***)0x6d2d3b;
          FUN_00405374(&local_44,&LAB_006d82e8);
          local_38 = (int ***)0x6d2d46;
          iVar8 = (**(code **)(*param_4 + 0x90))();
          if (-1 < (int)*(undefined4 **)(iVar8 + 8) + -1) {
            local_10 = 0;
            local_54 = *(undefined4 **)(iVar8 + 8);
            do {
              local_38 = (int ***)0x6d2d68;
              uVar5 = (**(code **)(*param_4 + 0x90))();
              local_38 = (int ***)0x6d2d73;
              FUN_005ecadc(uVar5,local_10,&local_40);
              local_38 = (int ***)0x6d2d86;
              (*(code *)(*local_40)[0x13])(local_40,u_name_006d8308,&local_b0);
              local_38 = (int ***)0x6d2d94;
              FUN_00405564(&local_2c,local_b0);
              local_38 = (int ***)0x6d2da1;
              local_28 = (*(code *)(*local_40)[0xd])(local_40,&PTR_LAB_006d8318);
              local_38 = local_44;
              uStack_3c = (int ***)&DAT_006d8328;
              local_40 = local_2c;
              local_44 = (int ***)&DAT_006d8334;
              local_48 = (int ***)0x6d2dc2;
              FUN_0040d0a8(local_28,&local_b4);
              local_48 = (int ***)local_b4;
              local_4c = (int ***)0x6d2dd5;
              FUN_0040565c(&local_44,5);
              local_10 = local_10 + 1;
              local_54 = (undefined4 *)((int)local_54 + -1);
            } while (local_54 != (undefined4 *)0x0);
          }
          local_38 = (int ***)0x6d2def;
          FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff);
        }
      }
      else {
        uVar13 = param_2 == 0xd8;
        if ((bool)uVar13) {
          local_38 = (int ***)0x6d781e;
          (**(code **)(*param_4 + 0x4c))(param_4,u_ecode_006d85d0,&local_5b8);
          local_38 = (int ***)0x6d782e;
          FUN_00405cb0(local_5b8,&DAT_006d85e0);
          if ((bool)uVar13) {
            local_38 = (int ***)0x6d7841;
            iVar8 = (**(code **)(*param_4 + 0x34))(param_4,u_gift_type_006d8da4);
            if (iVar8 == 6) {
              local_38 = (int ***)0x6d785d;
              uVar14 = (**(code **)(*param_4 + 0x34))(param_4,u_gift_num_006d8dbc);
            }
            else if (iVar8 == 0x1e) {
              local_38 = (int ***)0x6d786f;
              uVar15 = (**(code **)(*param_4 + 0x34))(param_4,u_gift_num_006d8dbc);
            }
          }
        }
        else if (param_2 == 0xe5) {
          local_20 = (undefined1 *)(*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x1c8) + 4) * 0x28)
          ;
        }
        else if (param_2 == 0xe8) {
          local_38 = (int ***)0x6d6e94;
          iVar8 = (**(code **)(*param_4 + 0x34))(param_4,&DAT_006d8b64);
          local_20 = (undefined1 *)
                     ((iVar8 + *(int *)(*(int *)PTR_DAT_0078692c + 0x1b4)) *
                     *(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x1b0) + 8));
        }
        else if (param_2 == 0xf5) {
          if ((local_80 == 0) && (local_84 == 1)) {
            local_38 = (int ***)0x6d6f53;
            uVar15 = (**(code **)(*param_4 + 0x34))(param_4,&DAT_006d8558);
            local_38 = (int ***)&DAT_006d8bb4;
            uStack_3c = (int ***)0x6d6f70;
            (**(code **)(*param_4 + 0x4c))(param_4,u_fishName_006d8bc8,&local_4e8);
            uStack_3c = local_4e8;
            local_40 = (int ***)&DAT_006d897c;
            local_44 = (int ***)0x6d6f88;
            FUN_0040d0a8(uVar15,&local_4f0);
            local_44 = (int ***)0x6d6f99;
            FUN_00405b74(&local_4ec,local_4f0);
            local_44 = local_4ec;
            local_48 = (int ***)0x6d6faf;
            FUN_00405c68(&local_4e4,4);
            local_38 = (int ***)0x6d6fbd;
            FUN_00405564(&local_44,local_4e4);
            local_38 = (int ***)0x6d6fcf;
            FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff);
          }
          else {
            local_38 = (int ***)0x6d6fdf;
            iVar8 = (**(code **)(*param_4 + 0x90))();
            if (iVar8 == 0) {
              local_38 = (int ***)0x6d7210;
              iVar8 = (**(code **)(*param_4 + 0x34))(param_4,u_code_006d8508);
              if ((extraout_EDX_37 == 0) && (iVar8 == 1)) {
                local_38 = (int ***)0x6d722f;
                local_28 = (**(code **)(*param_4 + 0x34))(param_4,&DAT_006d8be0);
                local_38 = (int ***)0x6d723f;
                uVar15 = (**(code **)(*param_4 + 0x34))(param_4,&DAT_006d8558);
                local_38 = (int ***)0x6d7251;
                iVar8 = (**(code **)(*param_4 + 0x34))(param_4,&PTR_DAT_006d8b70);
                local_38 = (int ***)0x6d7261;
                local_50 = (int ***)FUN_006c2724(*(undefined4 *)PTR_DAT_00787630,iVar8);
                if (0 < iVar8) {
                  if (*(char *)(local_50 + 0x19) == '\0') {
                    uVar10 = (int)local_50[8] * local_28;
                    if (0 < (int)uVar10) {
                      uVar14 = uVar10;
                    }
                  }
                  else {
                    local_24 = (int)local_50[8] * local_28;
                    if (0 < local_24) {
                      local_20 = (undefined1 *)((int)local_20 + local_24);
                    }
                  }
                }
                if (*(char *)(local_50 + 0x19) == '\0') {
                  local_38 = (int ***)&LAB_006d8bec;
                  uStack_3c = (int ***)local_50[1];
                  local_40 = (int ***)&DAT_006d8360;
                  local_44 = (int ***)0x6d7327;
                  FUN_0040d0a8(local_28,&local_528);
                  local_44 = local_528;
                  local_48 = (int ***)&DAT_006d8b38;
                  local_4c = (int ***)0x6d733f;
                  FUN_0040d0a8(uVar10,&local_52c);
                  local_4c = local_52c;
                  local_50 = (int ***)&DAT_006d8c04;
                  local_54 = (undefined4 *)0x6d7357;
                  FUN_0040d0a8(uVar15,&local_530);
                  local_54 = local_530;
                  puStack_58 = (undefined *)0x6d736a;
                  FUN_0040565c(&local_44,8);
                }
                else {
                  local_38 = (int ***)&LAB_006d8bec;
                  uStack_3c = (int ***)local_50[1];
                  local_40 = (int ***)&DAT_006d8360;
                  local_44 = (int ***)0x6d72c3;
                  FUN_0040d0a8(local_28,&local_51c);
                  local_44 = local_51c;
                  local_48 = (int ***)&DAT_006d8b28;
                  local_4c = (int ***)0x6d72dc;
                  FUN_0040d0a8(local_24,&local_520);
                  local_4c = local_520;
                  local_50 = (int ***)&DAT_006d8c04;
                  local_54 = (undefined4 *)0x6d72f4;
                  FUN_0040d0a8(uVar15,&local_524);
                  local_54 = local_524;
                  puStack_58 = (undefined *)0x6d7307;
                  FUN_0040565c(&local_44,8);
                }
                local_38 = (int ***)0x6d737c;
                FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff0000);
              }
            }
            else {
              local_38 = (int ***)0x6d6ff2;
              iVar8 = (**(code **)(*param_4 + 0x90))();
              if (-1 < *(int *)(iVar8 + 8) + -1) {
                local_10 = 0;
                local_54 = (undefined4 *)*(int *)(iVar8 + 8);
                do {
                  local_38 = (int ***)0x6d7014;
                  uVar5 = (**(code **)(*param_4 + 0x90))();
                  local_38 = (int ***)0x6d7022;
                  FUN_005ecadc(uVar5,local_10,&local_4f4);
                  local_38 = (int ***)0x6d7032;
                  iVar8 = (**(code **)(*local_4f4 + 0x34))(local_4f4,u_code_006d8508);
                  if ((extraout_EDX_36 == 0) && (iVar8 == 1)) {
                    local_38 = (int ***)0x6d704f;
                    uVar5 = (**(code **)(*param_4 + 0x90))();
                    local_38 = (int ***)0x6d705d;
                    FUN_005ecadc(uVar5,local_10,&local_4f8);
                    local_38 = (int ***)0x6d706d;
                    local_28 = (**(code **)(*local_4f8 + 0x34))(local_4f8,&DAT_006d8be0);
                    local_38 = (int ***)0x6d707b;
                    uVar5 = (**(code **)(*param_4 + 0x90))();
                    local_38 = (int ***)0x6d7089;
                    FUN_005ecadc(uVar5,local_10,&local_4fc);
                    local_38 = (int ***)0x6d7099;
                    iVar8 = (**(code **)(*local_4fc + 0x34))(local_4fc,&DAT_006d8558);
                    uVar15 = uVar15 + iVar8;
                    local_38 = (int ***)0x6d70a9;
                    uVar5 = (**(code **)(*param_4 + 0x90))();
                    local_38 = (int ***)0x6d70b7;
                    FUN_005ecadc(uVar5,local_10,&local_500);
                    local_38 = (int ***)0x6d70c7;
                    iVar6 = (**(code **)(*local_500 + 0x34))(local_500,&PTR_DAT_006d8b70);
                    local_38 = (int ***)0x6d70d7;
                    local_50 = (int ***)FUN_006c2724(*(undefined4 *)PTR_DAT_00787630,iVar6);
                    if (0 < iVar6) {
                      if (*(char *)(local_50 + 0x19) == '\0') {
                        uVar10 = (int)local_50[8] * local_28;
                        if (0 < (int)uVar10) {
                          uVar14 = uVar14 + uVar10;
                        }
                      }
                      else {
                        local_24 = (int)local_50[8] * local_28;
                        if (0 < local_24) {
                          local_20 = (undefined1 *)((int)local_20 + local_24);
                        }
                      }
                    }
                    if (*(char *)(local_50 + 0x19) == '\0') {
                      local_38 = (int ***)&LAB_006d8bec;
                      uStack_3c = (int ***)local_50[1];
                      local_40 = (int ***)&DAT_006d8360;
                      local_44 = (int ***)0x6d719d;
                      FUN_0040d0a8(local_28,&local_510);
                      local_44 = local_510;
                      local_48 = (int ***)&DAT_006d8b38;
                      local_4c = (int ***)0x6d71b5;
                      FUN_0040d0a8(uVar10,&local_514);
                      local_4c = local_514;
                      local_50 = (int ***)&DAT_006d8c04;
                      local_54 = (undefined4 *)0x6d71cd;
                      FUN_0040d0a8(iVar8,&local_518);
                      local_54 = (undefined4 *)local_518;
                      puStack_58 = (undefined *)0x6d71e0;
                      FUN_0040565c(&local_44,8);
                    }
                    else {
                      local_38 = (int ***)&LAB_006d8bec;
                      uStack_3c = (int ***)local_50[1];
                      local_40 = (int ***)&DAT_006d8360;
                      local_44 = (int ***)0x6d7139;
                      FUN_0040d0a8(local_28,&local_504);
                      local_44 = local_504;
                      local_48 = (int ***)&DAT_006d8b28;
                      local_4c = (int ***)0x6d7152;
                      FUN_0040d0a8(local_24,&local_508);
                      local_4c = local_508;
                      local_50 = (int ***)&DAT_006d8c04;
                      local_54 = (undefined4 *)0x6d716a;
                      FUN_0040d0a8(iVar8,&local_50c);
                      local_54 = (undefined4 *)local_50c;
                      puStack_58 = (undefined *)0x6d717d;
                      FUN_0040565c(&local_44,8);
                    }
                    local_38 = (int ***)0x6d71f2;
                    FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff0000);
                  }
                  local_10 = local_10 + 1;
                  local_54 = (undefined4 *)((int)local_54 + -1);
                } while (local_54 != (undefined4 *)0x0);
                local_54 = (undefined4 *)0x0;
              }
            }
          }
        }
      }
    }
  }
  else {
    switch(param_2) {
    case 0xfb:
      local_38 = (int ***)0x6d66ea;
      iVar8 = (**(code **)(*param_4 + 0x90))();
      if (iVar8 == 0) {
        local_38 = (int ***)0x6d6843;
        iVar8 = (**(code **)(*param_4 + 0x34))(param_4,u_code_006d8508);
        if ((extraout_EDX_30 == 0) && (iVar8 == 1)) {
          local_38 = (int ***)0x6d6863;
          FUN_00405374(&local_38,local_a4[0]);
          local_38 = (int ***)0x6d6870;
          iVar7 = (**(code **)(*param_4 + 0x34))(param_4,u_farmlandIndex_006d8538);
          iVar7 = iVar7 + 1;
          local_38 = (int ***)0x6d6883;
          local_28 = (**(code **)(*param_4 + 0x34))(param_4,u_canbad_006d8aa4);
          if (local_28 < 1) {
            *(undefined1 *)(*(int *)PTR_DAT_0078692c + 0x62f) = 1;
          }
          local_38 = (int ***)&DAT_006d874c;
          uStack_3c = (int ***)&DAT_006d874c;
          local_40 = (int ***)&DAT_006d875c;
          local_44 = (int ***)0x6d68b5;
          FUN_0040d0a8(iVar7,&local_488);
          local_44 = local_488;
          local_48 = (int ***)&DAT_006d8abc;
          local_4c = (int ***)0x6d68ce;
          FUN_0040d0a8(local_28,&local_48c);
          local_4c = local_48c;
          local_50 = (int ***)0x6d68e1;
          FUN_0040565c(&local_44,6);
          local_38 = (int ***)0x6d68f3;
          FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff0000);
        }
      }
      else {
        local_38 = (int ***)0x6d66fd;
        iVar8 = (**(code **)(*param_4 + 0x90))();
        if (-1 < *(int *)(iVar8 + 8) + -1) {
          local_10 = 0;
          local_54 = (undefined4 *)*(int *)(iVar8 + 8);
          do {
            local_38 = (int ***)0x6d671f;
            uVar5 = (**(code **)(*param_4 + 0x90))();
            local_38 = (int ***)0x6d672d;
            FUN_005ecadc(uVar5,local_10,&local_474);
            local_38 = (int ***)0x6d673d;
            iVar8 = (**(code **)(*local_474 + 0x34))(local_474,u_code_006d8508);
            if ((extraout_EDX_29 == 0) && (iVar8 == 1)) {
              local_38 = (int ***)0x6d675d;
              FUN_00405374(&local_38,local_a4[0]);
              local_38 = (int ***)0x6d6768;
              uVar5 = (**(code **)(*param_4 + 0x90))();
              local_38 = (int ***)0x6d6776;
              FUN_005ecadc(uVar5,local_10,&local_478);
              local_38 = (int ***)0x6d6786;
              iVar7 = (**(code **)(*local_478 + 0x34))(local_478,u_farmlandIndex_006d8538);
              iVar7 = iVar7 + 1;
              local_38 = (int ***)0x6d6797;
              uVar5 = (**(code **)(*param_4 + 0x90))();
              local_38 = (int ***)0x6d67a5;
              FUN_005ecadc(uVar5,local_10,&local_47c);
              local_38 = (int ***)0x6d67b5;
              local_28 = (**(code **)(*local_47c + 0x34))(local_47c,u_canbad_006d8aa4);
              if (local_28 < 1) {
                *(undefined1 *)(*(int *)PTR_DAT_0078692c + 0x62f) = 1;
              }
              local_38 = (int ***)&DAT_006d874c;
              uStack_3c = (int ***)&DAT_006d874c;
              local_40 = (int ***)&DAT_006d875c;
              local_44 = (int ***)0x6d67e7;
              FUN_0040d0a8(iVar7,&local_480);
              local_44 = local_480;
              local_48 = (int ***)&DAT_006d8abc;
              local_4c = (int ***)0x6d6800;
              FUN_0040d0a8(local_28,&local_484);
              local_4c = local_484;
              local_50 = (int ***)0x6d6813;
              FUN_0040565c(&local_44,6);
              local_38 = (int ***)0x6d6825;
              FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff0000);
            }
            local_10 = local_10 + 1;
            local_54 = (undefined4 *)((int)local_54 + -1);
          } while (local_54 != (undefined4 *)0x0);
          local_54 = (undefined4 *)0x0;
        }
      }
      break;
    case 0xff:
      local_38 = (int ***)0x6d6ec8;
      iVar8 = (**(code **)(*param_4 + 0x34))(param_4,u_code_006d8508);
      if ((extraout_EDX_35 == 0) && (iVar8 == 1)) {
        local_38 = (int ***)0x6d6ee7;
        uVar5 = (**(code **)(*param_4 + 0x34))(param_4,&PTR_DAT_006d8b70);
        local_38 = (int ***)0x6d6ef5;
        local_50 = (int ***)FUN_006c2724(*(undefined4 *)PTR_DAT_00787630,uVar5);
        if (local_50 != (int ***)0x0) {
          local_38 = (int ***)&LAB_006d8b80;
          uStack_3c = (int ***)local_50[1];
          local_40 = (int ***)&LAB_006d8b9c;
          local_44 = (int ***)0x6d6f1b;
          FUN_0040565c(&local_44,3);
        }
        local_38 = (int ***)0x6d6f2d;
        FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff);
      }
      break;
    case 0x102:
      local_38 = (int ***)0x6d7478;
      iVar8 = (**(code **)(*param_4 + 0x34))(param_4,u_code_006d8508);
      if ((extraout_EDX_39 == 0) && (iVar8 == 1)) {
        local_38 = (int ***)0x6d7497;
        iVar8 = (**(code **)(*param_4 + 0x34))(param_4,u_money_006d8738);
        if (extraout_EDX_40 < 0) {
          iVar8 = -iVar8;
        }
        local_38 = (int ***)0x6d74b1;
        FUN_0040d0a8(iVar8,&local_544);
        local_38 = (int ***)0x6d74c4;
        FUN_004055e8(&local_44,&DAT_006d8c44,local_544);
        local_38 = (int ***)0x6d74d6;
        FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff);
      }
      break;
    case 0x103:
      local_38 = (int ***)0x6d74e8;
      iVar8 = (**(code **)(*param_4 + 0x34))(param_4,u_code_006d8508);
      if ((extraout_EDX_41 == 0) && (iVar8 == 1)) {
        local_38 = (int ***)0x6d7507;
        iVar8 = (**(code **)(*param_4 + 0x34))(param_4,u_money_006d8738);
        if (extraout_EDX_42 < 0) {
          iVar8 = -iVar8;
        }
        local_38 = (int ***)0x6d7521;
        FUN_0040d0a8(iVar8,&local_548);
        local_38 = (int ***)0x6d7534;
        FUN_004055e8(&local_44,&DAT_006d8c64,local_548);
        local_38 = (int ***)0x6d7546;
        FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff);
      }
      break;
    case 0x104:
      local_38 = (int ***)0x6d7558;
      iVar8 = (**(code **)(*param_4 + 0x34))(param_4,u_code_006d8508);
      if ((extraout_EDX_43 == 0) && (iVar8 == 1)) {
        local_38 = (int ***)0x6d7577;
        local_24 = (**(code **)(*param_4 + 0x34))(param_4,u_coupon_006d8a30);
        if (extraout_EDX_44 < 0) {
          local_24 = -local_24;
        }
        local_38 = (int ***)0x6d7593;
        FUN_0040d0a8(local_24,&local_54c);
        local_38 = (int ***)0x6d75a6;
        FUN_004055e8(&local_44,&DAT_006d8c84,local_54c);
        local_38 = (int ***)0x6d75b8;
        FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff);
      }
      break;
    case 0x105:
      local_38 = (int ***)0x6d75ca;
      iVar8 = (**(code **)(*param_4 + 0x34))(param_4,u_code_006d8508);
      if ((extraout_EDX_45 == 0) && (iVar8 == 1)) {
        local_38 = (int ***)0x6d75e9;
        local_56c = (**(code **)(*param_4 + 0x34))(param_4,u_coupon_006d8a30);
        if (extraout_EDX_46 < 0) {
          local_56c = -local_56c;
        }
        local_38 = (int ***)&local_44;
        local_568 = 0;
        uStack_3c = (int ***)0x6d7618;
        local_24 = local_56c;
        local_574[0] = (**(code **)(*param_4 + 0x34))(param_4,&DAT_006d8ca0);
        local_564 = local_574;
        local_560 = 0x10;
        uStack_3c = (int ***)0x6d7644;
        local_57c[0] = (**(code **)(*param_4 + 0x34))(param_4,u_huang_006d8cac);
        local_55c = local_57c;
        local_558 = 0x10;
        uStack_3c = (int ***)0x6d7670;
        local_584[0] = (**(code **)(*param_4 + 0x34))(param_4,&DAT_006d8cbc);
        local_554 = local_584;
        local_550 = 0x10;
        uStack_3c = (int ***)0x6d76a4;
        FUN_0040e878(&DAT_006d8ccc,&local_56c,3);
        local_38 = (int ***)0x6d76b6;
        FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff);
      }
      break;
    case 0x106:
      local_38 = (int ***)0x6d76c8;
      iVar8 = (**(code **)(*param_4 + 0x34))(param_4,u_code_006d8508);
      if ((extraout_EDX_47 == 0) && (iVar8 == 1)) {
        local_38 = (int ***)0x6d76e7;
        uVar5 = (**(code **)(*param_4 + 0x34))(param_4,u_cropid_006d8d14);
        local_38 = (int ***)0x6d76f7;
        local_48 = (int ***)FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,uVar5);
        if (local_48 == (int ***)0x0) {
          *in_FS_OFFSET = (int)local_34;
          local_48 = (int ***)0x0;
          goto LAB_006d7bd2;
        }
        local_38 = (int ***)0x6d771b;
        FUN_00405374(&local_2c,*(undefined4 *)((int)local_48 + 0x10));
        local_38 = (int ***)&local_44;
        local_5ac = local_2c;
        local_5a8 = 0xb;
        uStack_3c = (int ***)0x6d773c;
        local_574[0] = (**(code **)(*param_4 + 0x34))(param_4,u_qicai_006d8d28);
        local_5a4 = local_574;
        local_5a0 = 0x10;
        uStack_3c = (int ***)0x6d7768;
        local_57c[0] = (**(code **)(*param_4 + 0x34))(param_4,u_sanse_006d8d38);
        local_59c = local_57c;
        local_598 = 0x10;
        uStack_3c = (int ***)0x6d7794;
        local_584[0] = (**(code **)(*param_4 + 0x34))(param_4,&DAT_006d8cbc);
        local_594 = local_584;
        local_590 = 0x10;
        uStack_3c = (int ***)0x6d77c0;
        local_5b4[0] = (**(code **)(*param_4 + 0x34))(param_4,&DAT_006d8d48);
        local_58c = local_5b4;
        local_588 = 0x10;
        uStack_3c = (int ***)0x6d77f4;
        FUN_0040e878(&DAT_006d8d58,&local_5ac,4);
        local_38 = (int ***)0x6d7806;
        FUN_006d28f8(PTR_DAT_006cc754,local_44,0xff);
      }
      break;
    case 0x10a:
      local_38 = (int ***)0x6d738e;
      iVar8 = (**(code **)(*param_4 + 0x34))(param_4,u_code_006d8508);
      if ((extraout_EDX_38 == 0) && (iVar8 == 1)) {
        local_38 = (int ***)0x6d73ad;
        iVar8 = (**(code **)(*param_4 + 0x34))(param_4,&DAT_006d852c);
        if (iVar8 < 1) {
          local_38 = (int ***)0x6d742c;
          uVar5 = (**(code **)(*param_4 + 0x34))(param_4,u_money_006d8738);
          local_38 = (int ***)0x6d743b;
          FUN_0040d0a8(uVar5,&local_540);
          local_38 = (int ***)0x6d7451;
          FUN_004055e8(&local_53c,&DAT_006d8c2c,local_540);
          local_38 = (int ***)0x6d7466;
          FUN_006d28f8(PTR_DAT_006cc754,local_53c,0xff);
        }
        else {
          local_38 = (int ***)0x6d73c1;
          local_50 = (int ***)FUN_006c2724(*(undefined4 *)PTR_DAT_00787630,iVar8);
          if (*(char *)(local_50 + 0x19) != '\0') {
            local_38 = (int ***)0x6d73de;
            local_24 = (**(code **)(*param_4 + 0x34))(param_4,u_coupon_006d8a30);
            local_38 = (int ***)0x6d73ef;
            FUN_0040d0a8(local_24,&local_538);
            local_38 = (int ***)0x6d7405;
            FUN_004055e8(&local_534,&DAT_006d8c14,local_538);
            local_38 = (int ***)0x6d741a;
            FUN_006d28f8(PTR_DAT_006cc754,local_534,0xff);
          }
        }
      }
    }
  }
  if (((*(int ****)(*(int *)PTR_DAT_0078692c + 0x24) != local_98 ||
        *(int ****)(*(int *)PTR_DAT_0078692c + 0x20) != local_9c) && ((ushort)(param_2 - 0x19) < 3))
     && (iVar7 != -1)) {
    if (uVar15 == 0) {
      local_38 = local_98;
      uStack_3c = local_9c;
      local_40 = (int ***)0x6d7931;
      FUN_0040d194(&local_5c0);
      local_38 = (int ***)0x6d794e;
      FUN_0042afa4(*(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x66c),local_5c0,&DAT_006d8dfc);
    }
    else {
      local_38 = (int ***)0x6d7962;
      (**(code **)(**(int **)(*(int *)PTR_DAT_0078692c + 0x66c) + 0x44))();
    }
    local_38 = (int ***)0x6d7974;
    iVar7 = (**(code **)(**(int **)(*(int *)PTR_DAT_0078692c + 0x66c) + 0x14))();
    if ((3 < iVar7) && (*(char *)(*(int *)PTR_DAT_0078692c + 0x62c) == '\0')) {
      local_38 = (int ***)0x6d7997;
      FUN_00708868(*(undefined4 *)PTR_DAT_0078692c,1);
      local_38 = (int ***)0x6d79ab;
      FUN_006d28f8(PTR_DAT_006cc754,&LAB_006d8e08,0xff);
    }
  }
  if (uStack_3c._3_1_ != '\0') {
    local_38 = (int ***)0x6d79c5;
    FUN_006d28f8(PTR_DAT_006cc754,&DAT_006d8e24,0xff);
  }
  local_38 = (int ***)0x6d79d4;
  FUN_0070045c(*(undefined4 *)PTR_DAT_0078692c,uVar15);
  local_38 = (int ***)0x6d79e0;
  FUN_006f1008(*(undefined4 *)PTR_DAT_0078692c);
  bVar12 = param_2 < 0xf7;
  if (param_2 < 0xf8) {
    bVar12 = ((byte)(&DAT_006d8e38)[(int)(param_2 & 0xff) >> 3] >> (param_2 & 7) & 1) != 0;
  }
  if (bVar12) {
    local_38 = (int ***)0x6d7a10;
    uVar10 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x34))
                       (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_NCToday_HExp_006d8e5c);
    uStack_3c = (int ***)(uVar15 + uVar10);
    local_38 = (int ***)(((int)uVar15 >> 0x1f) + extraout_EDX_48 + (uint)CARRY4(uVar15,uVar10));
    local_40 = (int ***)0x6d7a36;
    (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x38))
              (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_NCToday_HExp_006d8e5c);
    local_40 = (int ***)0x6d7a4a;
    uVar10 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x34))
                       (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_NCToday_HMoney_006d8e7c);
    local_44 = (int ***)(uVar14 + uVar10);
    local_40 = (int ***)(((int)uVar14 >> 0x1f) + extraout_EDX_49 + (uint)CARRY4(uVar14,uVar10));
    local_48 = (int ***)0x6d7a70;
    (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x38))
              (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_NCToday_HMoney_006d8e7c);
    local_48 = (int ***)0x6d7a84;
    uVar14 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x34))
                       (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_NCToday_HDQ_006d8ea0);
    local_4c = (int ***)((int)local_20 + uVar14);
    local_48 = (int ***)(((int)local_20 >> 0x1f) + extraout_EDX_50 +
                        (uint)CARRY4((uint)local_20,uVar14));
    local_50 = (int ***)0x6d7aaa;
    (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x38))
              (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_NCToday_HDQ_006d8ea0);
  }
  else {
    local_38 = (int ***)0x6d7ac3;
    uVar10 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x34))
                       (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_NCToday_Exp_006d8ebc);
    uStack_3c = (int ***)(uVar15 + uVar10);
    local_38 = (int ***)(((int)uVar15 >> 0x1f) + extraout_EDX_51 + (uint)CARRY4(uVar15,uVar10));
    local_40 = (int ***)0x6d7ae9;
    (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x38))
              (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_NCToday_Exp_006d8ebc);
    local_40 = (int ***)0x6d7afd;
    uVar10 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x34))
                       (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_NCToday_Money_006d8ed8);
    local_44 = (int ***)(uVar14 + uVar10);
    local_40 = (int ***)(((int)uVar14 >> 0x1f) + extraout_EDX_52 + (uint)CARRY4(uVar14,uVar10));
    local_48 = (int ***)0x6d7b23;
    (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x38))
              (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_NCToday_Money_006d8ed8);
    local_48 = (int ***)0x6d7b37;
    uVar14 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x34))
                       (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_NCToday_DQ_006d8ef8);
    local_4c = (int ***)((int)local_20 + uVar14);
    local_48 = (int ***)(((int)local_20 >> 0x1f) + extraout_EDX_53 +
                        (uint)CARRY4((uint)local_20,uVar14));
    local_50 = (int ***)0x6d7b5d;
    (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x38))
              (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_NCToday_DQ_006d8ef8);
  }
  local_38 = (int ***)0x6d7b69;
  FUN_0075fc9c(*(undefined4 *)PTR_DAT_00786710);
  local_38 = (int ***)0x6d7b78;
  FUN_0075fcb8(*(undefined4 *)PTR_DAT_00786710,uVar15);
  local_38 = (int ***)0x6d7b84;
  FUN_006c0e10(*(undefined4 *)PTR_DAT_00786530);
  pppiVar1 = local_2c;
  *in_FS_OFFSET = (int)local_34;
  local_2c = (int ***)0x6d7bd2;
  FUN_00407300(&param_4,local_34,pppiVar1);
LAB_006d7bd2:
  puVar2 = local_20;
  *in_FS_OFFSET = local_28;
  local_20 = &LAB_006d82cb;
  local_24 = 0x6d7bea;
  FUN_004059e8(local_5c8,local_28,puVar2);
  local_24 = 0x6d7bfa;
  FUN_00405300(local_5c4,2);
  local_24 = 0x6d7c0a;
  FUN_00405a00(&local_5bc,2);
  local_24 = 0x6d7c1a;
  FUN_00405300(&local_54c,0x13);
  local_24 = 0x6d7c30;
  FUN_00405f54(&local_500,PTR_DAT_005e53f8,4);
  local_24 = 0x6d7c3b;
  FUN_004052dc(&local_4f0);
  local_24 = 0x6d7c4b;
  FUN_00405a00(&local_4ec,4);
  local_24 = 0x6d7c56;
  FUN_004052dc(&local_4dc);
  local_24 = 0x6d7c61;
  FUN_004059e8(&local_4d8);
  local_24 = 0x6d7c71;
  FUN_00405300(&local_4d4,4);
  local_24 = 0x6d7c87;
  FUN_00405f54(&local_4c4,PTR_DAT_005e53f8,2);
  local_24 = 0x6d7c92;
  FUN_004059e8(&local_4bc);
  local_24 = 0x6d7c9d;
  FUN_004052dc(&local_4b8);
  local_24 = 0x6d7ca8;
  FUN_004059e8(&local_4b4);
  local_24 = 0x6d7cb3;
  FUN_00407300(&local_4b0);
  local_24 = 0x6d7cc3;
  FUN_00405300(&local_4ac,4);
  local_24 = 0x6d7cd9;
  FUN_00405f54(&local_49c,PTR_DAT_005e53f8,4);
  local_24 = 0x6d7ce9;
  FUN_00405300(&local_48c,4);
  local_24 = 0x6d7cff;
  FUN_00405f54(&local_47c,PTR_DAT_005e53f8,3);
  local_24 = 0x6d7d0f;
  FUN_00405300(&local_470,5);
  local_24 = 0x6d7d1a;
  FUN_004059e8(&local_45c);
  local_24 = 0x6d7d2a;
  FUN_00405300(&local_458,2);
  local_24 = 0x6d7d35;
  FUN_004059e8(&local_450);
  local_24 = 0x6d7d45;
  FUN_00405300(&local_44c,2);
  local_24 = 0x6d7d50;
  FUN_004059e8(&local_444);
  local_24 = 0x6d7d60;
  FUN_00405300(&local_440,2);
  local_24 = 0x6d7d6b;
  FUN_00407300(&local_438);
  local_24 = 0x6d7d76;
  FUN_004059e8(&local_434);
  local_24 = 0x6d7d81;
  FUN_004052dc(&local_430);
  local_24 = 0x6d7d8c;
  FUN_004059e8(&local_42c);
  local_24 = 0x6d7d97;
  FUN_004052dc(&local_428);
  local_24 = 0x6d7da7;
  FUN_00405a00(&local_424,6);
  local_24 = 0x6d7db2;
  FUN_004052dc(&local_40c);
  local_24 = 0x6d7dc2;
  FUN_00405a00(&local_408,4);
  local_24 = 0x6d7dcd;
  FUN_004052dc(&local_3f8);
  local_24 = 0x6d7ddd;
  FUN_00405a00(&local_3f4,2);
  local_24 = 0x6d7de8;
  FUN_004052dc(&local_3ec);
  local_24 = 0x6d7df3;
  FUN_004059e8(&local_3e8);
  local_24 = 0x6d7e03;
  FUN_00405300(&local_3e4,3);
  local_24 = 0x6d7e13;
  FUN_00405300(&local_3d4,2);
  local_24 = 0x6d7e1e;
  FUN_004052dc(&local_3d8);
  local_24 = 0x6d7e29;
  FUN_004052dc(&local_3cc);
  local_24 = 0x6d7e39;
  FUN_00405a00(&local_3c8,2);
  local_24 = 0x6d7e4f;
  FUN_00405f54(&local_3c0,PTR_DAT_005e53f8,2);
  local_24 = 0x6d7e5f;
  FUN_00405300(&local_3b8,9);
  local_24 = 0x6d7e6a;
  FUN_00407300(&local_394);
  local_24 = 0x6d7e75;
  FUN_004059e8(&local_390);
  local_24 = 0x6d7e80;
  FUN_00407300(&local_38c);
  local_24 = 0x6d7e8b;
  FUN_004059e8(&local_388);
  local_24 = 0x6d7ea1;
  FUN_00405f54(&local_384,PTR_DAT_005e53f8,9);
  local_24 = 0x6d7eb1;
  FUN_00405300(&local_360,2);
  local_24 = 0x6d7ec7;
  FUN_00405f54(&local_358,PTR_DAT_005e53f8,5);
  local_24 = 0x6d7ed7;
  FUN_00405300(&local_344,6);
  local_24 = 0x6d7eed;
  FUN_00405f54(&local_32c,PTR_DAT_005e53f8,5);
  local_24 = 0x6d7efd;
  FUN_00405300(&local_318,6);
  local_24 = 0x6d7f13;
  FUN_00405f54(&local_300,PTR_DAT_005e53f8,5);
  local_24 = 0x6d7f23;
  FUN_00405300(&local_2ec,6);
  local_24 = 0x6d7f39;
  FUN_00405f54(&local_2d4,PTR_DAT_005e53f8,5);
  local_24 = 0x6d7f49;
  FUN_00405300(&local_2c0,2);
  local_24 = 0x6d7f59;
  FUN_00405a00(&local_2b8,3);
  local_24 = 0x6d7f69;
  FUN_00405300(&local_2ac,4);
  local_24 = 0x6d7f74;
  FUN_004059e8(&local_29c);
  local_24 = 0x6d7f7f;
  FUN_004052dc(&local_298);
  local_24 = 0x6d7f8f;
  FUN_00405a00(&local_294,2);
  local_24 = 0x6d7f9a;
  FUN_004052dc(&local_28c);
  local_24 = 0x6d7fa5;
  FUN_004059e8(&local_288);
  local_24 = 0x6d7fb0;
  FUN_004052dc(&local_284);
  local_24 = 0x6d7fbb;
  FUN_004059e8(&local_280);
  local_24 = 0x6d7fc6;
  FUN_004052dc(&local_27c);
  local_24 = 0x6d7fd1;
  FUN_004059e8(&local_278);
  local_24 = 0x6d7fdc;
  FUN_004052dc(&local_274);
  local_24 = 0x6d7fe7;
  FUN_004059e8(&local_270);
  local_24 = 0x6d7ff7;
  FUN_00405300(&local_26c,2);
  local_24 = 0x6d8002;
  FUN_004059e8(&local_264);
  local_24 = 0x6d8012;
  FUN_00405300(&local_260,2);
  local_24 = 0x6d8028;
  FUN_00405f54(&local_258,PTR_DAT_005e53f8,2);
  local_24 = 0x6d8033;
  FUN_004059e8(&local_250);
  local_24 = 0x6d8049;
  FUN_00405f54(&local_24c,PTR_DAT_005e53f8,3);
  local_24 = 0x6d8054;
  FUN_00407300(&local_240);
  local_24 = 0x6d805f;
  FUN_004059e8(&local_23c);
  local_24 = 0x6d806a;
  FUN_004052dc(&local_238);
  local_24 = 0x6d8075;
  FUN_004059e8(&local_234);
  local_24 = 0x6d8080;
  FUN_00407300(&local_230);
  local_24 = 0x6d8090;
  FUN_00405300(&local_22c,2);
  local_24 = 0x6d80a0;
  FUN_00405a00(&local_224,3);
  local_24 = 0x6d80ab;
  FUN_004052dc(&local_218);
  local_24 = 0x6d80b6;
  FUN_004059e8(&local_214);
  local_24 = 0x6d80c1;
  FUN_00407300(&local_210);
  local_24 = 0x6d80d1;
  FUN_00405300(&local_20c,2);
  local_24 = 0x6d80dc;
  FUN_004059e8(&local_204);
  local_24 = 0x6d80e7;
  FUN_00407300(&local_200);
  local_24 = 0x6d80f2;
  FUN_004059e8(&local_1fc);
  local_24 = 0x6d80fd;
  FUN_00407300(&local_1f8);
  local_24 = 0x6d8108;
  FUN_004052dc(&local_1f4);
  local_24 = 0x6d8113;
  FUN_004059e8(&local_1f0);
  local_24 = 0x6d8129;
  FUN_00405f54(&local_1ec,PTR_DAT_005e53f8,2);
  local_24 = 0x6d8139;
  FUN_00405300(&local_1e4,2);
  local_24 = 0x6d8144;
  FUN_00407300(&local_1dc);
  local_24 = 0x6d814f;
  FUN_004059e8(&local_1d8);
  local_24 = 0x6d8165;
  FUN_00405f54(&local_1d4,PTR_DAT_005e53f8,4);
  local_24 = 0x6d8175;
  FUN_00405300(&local_1c4,8);
  local_24 = 0x6d818b;
  FUN_00405f54(&local_1a4,PTR_DAT_005e53f8,8);
  local_24 = 0x6d8196;
  FUN_004059e8(&local_184);
  local_24 = 0x6d81a6;
  FUN_00405300(&local_180,8);
  local_24 = 0x6d81bc;
  FUN_00405f54(&local_160,PTR_DAT_005e53f8,2);
  local_24 = 0x6d81cc;
  FUN_00405300(&local_158,8);
  local_24 = 0x6d81e2;
  FUN_00405f54(&local_138,PTR_DAT_005e53f8,9);
  local_24 = 0x6d81f2;
  FUN_00405300(&local_114,9);
  local_24 = 0x6d81fd;
  FUN_00407300(&local_f0);
  local_24 = 0x6d820d;
  FUN_00405300(&local_ec,2);
  local_24 = 0x6d8218;
  FUN_00407300(&local_e4);
  local_24 = 0x6d8228;
  FUN_00405300(&local_e0,2);
  local_24 = 0x6d8233;
  FUN_00407300(&local_d8);
  local_24 = 0x6d8243;
  FUN_00405300(&local_d4,4);
  local_24 = 0x6d8259;
  FUN_00405f54(&local_c4,PTR_DAT_005e53f8,2);
  local_24 = 0x6d8269;
  FUN_00405300(&local_bc,3);
  local_24 = 0x6d8274;
  FUN_004059e8(&local_b0);
  local_24 = 0x6d827f;
  FUN_00407300(&local_ac);
  local_24 = 0x6d828a;
  FUN_004059e8(&local_a8);
  local_24 = 0x6d829b;
  FUN_00405f08(local_a4,PTR_DAT_006cc4e0);
  local_24 = 0x6d82a3;
  FUN_004052dc(&local_44);
  local_24 = 0x6d82ab;
  FUN_00407300(&local_40);
  local_24 = 0x6d82b8;
  FUN_00405300(&local_38,4);
  local_24 = 0x6d82c0;
  FUN_00407300(&param_4);
  return;
}

