// rea decompile_all
// name: FUN_00733410
// address: 0x733410
// body: available
// range: 0x733410-0x7338cf inclusive
// range: 0x7338da-0x7341f3 inclusive
// range: 0x7341fe-0x7348ca inclusive
// range: 0x7348d5-0x734bda inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x733441 (push 0x734bdb followed by fs-segment stack chaining); handler 0x734bdb lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x733453 (push 0x7348cb followed by fs-segment stack chaining); handler 0x7348cb lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7336ee (push 0x7338d0 followed by fs-segment stack chaining); handler 0x7338d0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x734012 (push 0x7341f4 followed by fs-segment stack chaining); handler 0x7341f4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x00734552) */
/* WARNING: Removing unreachable block (ram,0x00733c9f) */

void FUN_00733410(int param_1,int param_2)

{
  undefined1 *puVar1;
  undefined *puVar2;
  int *piVar3;
  char cVar4;
  undefined4 uVar5;
  int iVar6;
  undefined2 extraout_var;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  int extraout_EDX_03;
  int extraout_EDX_04;
  int extraout_EDX_05;
  int extraout_EDX_06;
  int extraout_EDX_07;
  int iVar7;
  undefined4 unaff_ESI;
  int iVar8;
  undefined1 *unaff_EDI;
  int *in_FS_OFFSET;
  undefined1 uVar9;
  undefined1 *local_21c;
  int local_218;
  undefined4 local_214;
  undefined1 *local_210;
  undefined4 local_20c;
  undefined4 local_208;
  undefined4 local_204;
  int *local_200;
  int *local_1fc;
  undefined4 local_1f8;
  undefined4 local_1f4;
  int *local_1f0;
  int *local_1ec;
  undefined4 local_1e8;
  undefined4 local_1e4;
  int *local_1e0;
  int *local_1dc;
  int local_1d8;
  undefined4 local_1d4;
  undefined1 *local_1d0;
  undefined4 local_1cc;
  int local_1c8;
  undefined4 local_1c4;
  undefined1 *local_1c0;
  undefined4 local_1bc;
  undefined4 local_1b8;
  undefined4 local_1b4;
  undefined4 local_1b0;
  int *local_1ac;
  int *local_1a8;
  undefined4 local_1a4;
  undefined4 local_1a0;
  int *local_19c;
  int *local_198;
  undefined4 local_194;
  undefined4 local_190;
  int *local_18c;
  int *local_188;
  int local_184;
  int local_180;
  undefined4 local_17c;
  undefined1 *local_178;
  undefined4 local_174;
  int *local_170;
  int *local_16c;
  undefined4 local_168;
  undefined4 local_164;
  undefined1 *local_160;
  int local_15c;
  undefined4 local_158;
  undefined1 *local_154;
  undefined4 local_150;
  undefined4 local_14c;
  undefined4 local_148;
  int *local_144;
  int *local_140;
  undefined4 local_13c;
  undefined4 local_138;
  int *local_134;
  int *local_130;
  undefined4 local_12c;
  undefined4 local_128;
  int *local_124;
  int *local_120;
  int local_11c;
  undefined4 local_118;
  undefined1 *local_114;
  undefined4 local_110;
  int local_10c;
  undefined4 local_108;
  undefined1 *local_104;
  undefined4 local_100;
  undefined4 local_fc;
  undefined4 local_f8;
  undefined4 local_f4;
  int *local_f0;
  int *local_ec;
  undefined4 local_e8;
  undefined4 local_e4;
  int *local_e0;
  int *local_dc;
  undefined4 local_d8;
  undefined4 local_d4;
  int *local_d0;
  int *local_cc;
  int local_c8;
  int local_c4;
  undefined4 local_c0;
  undefined1 *local_bc;
  undefined4 local_b8;
  undefined4 local_b4 [2];
  int *local_ac;
  int *local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined1 local_9c;
  undefined4 *local_98;
  undefined1 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined1 local_84 [8];
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  int local_64;
  int local_60;
  undefined1 *puStack_5c;
  undefined1 *puStack_58;
  int iStack_54;
  undefined1 *puStack_50;
  undefined *puStack_4c;
  int *piStack_48;
  undefined *puStack_44;
  undefined1 *puStack_40;
  int *piStack_3c;
  undefined1 *puStack_38;
  int local_34;
  int local_30;
  undefined1 *local_2c;
  undefined4 uStack_28;
  int local_24;
  int *local_20;
  undefined4 local_1c;
  
  iVar6 = 0x43;
  do {
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  local_1c = (undefined1 *)0x733436;
  FUN_00405e38(local_84,PTR_DAT_006cc4e0);
  local_20 = (int *)&LAB_00734bdb;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_24;
  uVar9 = 1;
  local_2c = &LAB_007348cb;
  local_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_30;
  local_7c = 0;
  local_78 = 0;
  local_74 = 0;
  local_70 = 0;
  local_60 = param_2 >> 0x1f;
  local_34 = 0x733484;
  local_64 = param_2;
  uStack_28 = local_84 + 0x80;
  local_1c = local_84 + 0x80;
  FUN_004052dc(local_84 + 0x6c);
  local_34 = 0x733493;
  FUN_006ccbd0(PTR_DAT_006cc700,1000);
  local_34 = 0x7334a9;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCMPTowerDig_00734c3c,
               s_http___nc_qzone_qq_com_cgi_bin_m_00734bf8);
  local_34 = 1;
  puStack_38 = local_84 + 0x70;
  piStack_3c = (int *)0x7334be;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0xaa),local_84);
  piStack_3c = (int *)0x7334cc;
  FUN_00405b74(&local_88,unaff_ESI);
  piStack_3c = (int *)0x7334da;
  FUN_005e5b04(local_88,&local_20);
  piStack_3c = (int *)0x7334ed;
  (**(code **)(*local_20 + 0x4c))(local_20,u_ecode_00734c50,&local_8c);
  piStack_3c = (int *)0x7334fd;
  FUN_00405cb0(local_8c,&DAT_00734c60);
  if ((bool)uVar9) {
    piStack_3c = (int *)0x733510;
    uVar5 = (**(code **)(*local_20 + 0x34))(local_20,u_vt1133_00734c68);
    *(undefined4 *)(param_1 + 0x35c) = uVar5;
    piStack_3c = (int *)0x733526;
    iVar6 = (**(code **)(*local_20 + 0x34))(local_20,u_type_00734c7c);
    if (iVar6 == 0) {
      piStack_3c = (int *)0x733552;
      iVar6 = (**(code **)(*local_20 + 0x5c))(local_20,&PTR_DAT_00734c8c);
      if (-1 < *(int *)(iVar6 + 8) + -1) {
        iVar7 = 0;
        local_30 = *(int *)(iVar6 + 8);
        do {
          piStack_3c = &local_90;
          puStack_40 = (undefined1 *)0x733578;
          uVar5 = (**(code **)(*local_20 + 0x5c))(local_20,&PTR_DAT_00734c8c);
          puStack_40 = (undefined1 *)0x733585;
          FUN_005ecadc(uVar5,iVar7,&local_a8);
          puStack_40 = (undefined1 *)0x73359b;
          (**(code **)(*local_a8 + 0x4c))(local_a8,u_name_00734c98,&local_a4);
          local_a0 = local_a4;
          local_9c = 0xf;
          puStack_40 = (undefined1 *)0x7335bb;
          uVar5 = (**(code **)(*local_20 + 0x5c))(local_20,&PTR_DAT_00734c8c);
          puStack_40 = (undefined1 *)0x7335c8;
          FUN_005ecadc(uVar5,iVar7,&local_ac);
          puStack_40 = (undefined1 *)0x7335d8;
          local_b4[0] = (**(code **)(*local_ac + 0x34))(local_ac,&DAT_00734ca8);
          local_98 = local_b4;
          local_94 = 0x10;
          puStack_40 = (undefined1 *)0x73360c;
          FUN_0040e878(&DAT_00734cb8,&local_a0,1);
          piStack_3c = (int *)0x73361a;
          FUN_004055a4(local_84 + 0x6c,local_90);
          iVar7 = iVar7 + 1;
          local_30 = local_30 + -1;
        } while (local_30 != 0);
      }
      if (unaff_EDI != (undefined1 *)0x0) {
        piStack_3c = (int *)0x73363a;
        FUN_004055e8(local_84 + 0x6c,&DAT_00734cc8,unaff_EDI);
      }
      piStack_3c = (int *)&DAT_00734ce0;
      puStack_40 = (undefined1 *)0x733653;
      FUN_0040d0a8(*(undefined4 *)(param_1 + 0x358),&local_bc);
      puStack_40 = local_bc;
      puStack_44 = &DAT_00734cec;
      piStack_48 = (int *)0x733672;
      FUN_0040d0a8(*(undefined4 *)(param_1 + 0x35c),&local_c0);
      piStack_48 = (int *)local_c0;
      puStack_4c = &DAT_00734cfc;
      puStack_50 = &LAB_00734d08;
      iStack_54 = 0x733690;
      FUN_0040d0a8(param_2,&local_c4);
      iStack_54 = local_c4;
      puStack_5c = (undefined1 *)0x7336a9;
      puStack_58 = unaff_EDI;
      FUN_0040565c(&local_b8,8);
      piStack_3c = (int *)0x7336be;
      FUN_006d28f8(PTR_DAT_006cc754,local_b8,0xff);
    }
    else if (iVar6 == 2) {
      piStack_3c = (int *)0x7336d6;
      (**(code **)(*local_20 + 0x24))(local_20,u_history_00734d20,&local_c8);
      if (local_c8 != 0) {
        puStack_40 = &LAB_007338d0;
        puStack_44 = (undefined *)*in_FS_OFFSET;
        *in_FS_OFFSET = (int)&puStack_44;
        piStack_48 = (int *)0x7336fe;
        piStack_3c = (int *)(local_84 + 0x80);
        iVar6 = (**(code **)(*local_20 + 0x5c))(local_20,u_history_roundList_00734d34);
        if (-1 < *(int *)(iVar6 + 8) + -1) {
          iVar7 = 0;
          local_30 = *(int *)(iVar6 + 8);
          do {
            piStack_48 = (int *)0x73371d;
            uVar5 = (**(code **)(*local_20 + 0x5c))(local_20,u_history_roundList_00734d34);
            piStack_48 = (int *)0x73372a;
            FUN_005ecadc(uVar5,iVar7,&local_cc);
            piStack_48 = (int *)0x73373a;
            iVar6 = (**(code **)(*local_cc + 0x34))(local_cc,u_flag_00734d5c);
            if ((extraout_EDX == 0) && (iVar6 == 1)) {
              piStack_48 = (int *)0x733751;
              FUN_00405374(&local_1c,&DAT_00734d70);
            }
            else {
              piStack_48 = (int *)0x733760;
              FUN_00405374(&local_1c,&DAT_00734d7c);
            }
            piStack_48 = (int *)0x73376d;
            uVar5 = (**(code **)(*local_20 + 0x5c))(local_20,u_history_roundList_00734d34);
            piStack_48 = (int *)0x73377a;
            FUN_005ecadc(uVar5,iVar7,&local_d0);
            piStack_48 = local_d0;
            puStack_4c = (undefined *)0x733794;
            FUN_004055e8(&local_d8,s_endData_heroList_00734d88,local_1c);
            puStack_4c = (undefined *)0x7337a5;
            FUN_00405b74(&local_d4,local_d8);
            piVar3 = piStack_48;
            iVar6 = *piStack_48;
            piStack_48 = (int *)0x7337b1;
            iVar6 = (**(code **)(iVar6 + 0x5c))(piVar3,local_d4);
            if (-1 < *(int *)(iVar6 + 8) + -1) {
              iVar8 = 0;
              local_34 = *(int *)(iVar6 + 8);
              do {
                piStack_48 = (int *)0x7337d0;
                uVar5 = (**(code **)(*local_20 + 0x5c))(local_20,u_history_roundList_00734d34);
                piStack_48 = (int *)0x7337dd;
                FUN_005ecadc(uVar5,iVar7,&local_e0);
                piStack_48 = local_e0;
                puStack_4c = (undefined *)0x7337f7;
                FUN_004055e8(&local_e8,s_endData_heroList_00734d88,local_1c);
                puStack_4c = (undefined *)0x733808;
                FUN_00405b74(&local_e4,local_e8);
                piVar3 = piStack_48;
                iVar6 = *piStack_48;
                piStack_48 = (int *)0x733814;
                uVar5 = (**(code **)(iVar6 + 0x5c))(piVar3,local_e4);
                piStack_48 = (int *)0x733821;
                FUN_005ecadc(uVar5,iVar8,&local_dc);
                piStack_48 = (int *)0x733831;
                uVar5 = (**(code **)(*local_dc + 0x34))(local_dc,u_heroIndex_00734da0);
                piStack_48 = (int *)0x73383b;
                local_24 = FUN_00735650(param_1,uVar5);
                piStack_48 = (int *)0x73384b;
                uVar5 = (**(code **)(*local_20 + 0x5c))(local_20,u_history_roundList_00734d34);
                piStack_48 = (int *)0x733858;
                FUN_005ecadc(uVar5,iVar7,&local_f0);
                piStack_48 = local_f0;
                puStack_4c = (undefined *)0x733872;
                FUN_004055e8(&local_f8,s_endData_heroList_00734d88,local_1c);
                puStack_4c = (undefined *)0x733883;
                FUN_00405b74(&local_f4,local_f8);
                piVar3 = piStack_48;
                iVar6 = *piStack_48;
                piStack_48 = (int *)0x73388f;
                uVar5 = (**(code **)(iVar6 + 0x5c))(piVar3,local_f4);
                piStack_48 = (int *)0x73389c;
                FUN_005ecadc(uVar5,iVar8,&local_ec);
                piStack_48 = (int *)0x7338ac;
                uVar5 = (**(code **)(*local_ec + 0x34))(local_ec,u_leftBlood_00734db8);
                *(undefined4 *)(local_24 + 0x14) = uVar5;
                iVar8 = iVar8 + 1;
                local_34 = local_34 + -1;
              } while (local_34 != 0);
            }
            iVar7 = iVar7 + 1;
            local_30 = local_30 + -1;
          } while (local_30 != 0);
        }
        *in_FS_OFFSET = (int)puStack_44;
      }
      piStack_3c = (int *)0x7338e7;
      iVar6 = (**(code **)(*local_20 + 0x34))(local_20,u_status_00734dd0);
      uVar9 = iVar6 == 1;
      if ((bool)uVar9) {
        piStack_3c = (int *)0x733909;
        (**(code **)(*local_20 + 0x4c))(local_20,u_isSucc_00734de4,&local_fc);
        piStack_3c = (int *)0x733919;
        FUN_00405cb0(local_fc,&DAT_00734c60);
        if ((bool)uVar9) {
          piStack_3c = (int *)&DAT_00734ce0;
          puStack_40 = (undefined1 *)0x733938;
          FUN_0040d0a8(*(undefined4 *)(param_1 + 0x358),&local_104);
          puStack_40 = local_104;
          puStack_44 = &DAT_00734cec;
          piStack_48 = (int *)0x733957;
          FUN_0040d0a8(*(undefined4 *)(param_1 + 0x35c),&local_108);
          piStack_48 = (int *)local_108;
          puStack_4c = &DAT_00734cfc;
          puStack_50 = &LAB_00734dfc;
          iStack_54 = 0x733975;
          FUN_0040d0a8(param_2,&local_10c);
          iStack_54 = local_10c;
          puStack_58 = &LAB_00734e1c;
          puStack_5c = (undefined1 *)0x733990;
          FUN_0040565c(&local_100,8);
          puStack_5c = (undefined1 *)0x7339a5;
          FUN_006d28f8(PTR_DAT_006cc754,local_100,0xff);
          iVar6 = *(int *)(param_1 + 0x358);
          if (iVar6 < 6) {
            puStack_5c = (undefined1 *)0x7339f8;
            FUN_006d28f8(PTR_DAT_006cc754,&DAT_00734e70,0xff);
            puStack_5c = (undefined1 *)0x733a0e;
            (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x30))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoMPTower_00734eb4,0);
            *(undefined4 *)(param_1 + 0x35c) = 0;
            *in_FS_OFFSET = local_60;
          }
          else {
            puStack_5c = (undefined1 *)(iVar6 >> 0x1f);
            local_64 = 0x7339cc;
            local_60 = iVar6;
            (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x38))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoDown5Edt_00734e34);
            local_64 = 0x7339e2;
            (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x30))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoDown5_00734e54,1);
            *in_FS_OFFSET = local_60;
          }
          goto LAB_007348dd;
        }
        piStack_3c = (int *)&DAT_00734ce0;
        puStack_40 = (undefined1 *)0x733a50;
        FUN_0040d0a8(*(undefined4 *)(param_1 + 0x358),&local_114);
        puStack_40 = local_114;
        puStack_44 = &DAT_00734cec;
        piStack_48 = (int *)0x733a6f;
        FUN_0040d0a8(*(undefined4 *)(param_1 + 0x35c),&local_118);
        piStack_48 = (int *)local_118;
        puStack_4c = &DAT_00734cfc;
        puStack_50 = &LAB_00734ed4;
        iStack_54 = 0x733a8d;
        FUN_0040d0a8(param_2,&local_11c);
        iStack_54 = local_11c;
        puStack_58 = (undefined1 *)0x733aa3;
        FUN_0040565c(&local_110,7);
        piStack_3c = (int *)0x733ab8;
        FUN_006d28f8(PTR_DAT_006cc754,local_110,0xff);
        piStack_3c = (int *)0x733ac3;
        FUN_00733410(param_1,param_2);
      }
      else if (iVar6 == 2) {
        local_2c = (undefined1 *)0x0;
        uStack_28 = (undefined1 *)((uint)uStack_28 & 0xffffff);
        piStack_3c = (int *)0x733ae1;
        iVar6 = (**(code **)(*local_20 + 0x5c))(local_20,u_history_roundList_00734d34);
        if (-1 < *(int *)(iVar6 + 8) + -1) {
          iVar7 = 0;
          local_30 = *(int *)(iVar6 + 8);
          do {
            piStack_3c = (int *)0x733b00;
            uVar5 = (**(code **)(*local_20 + 0x5c))(local_20,u_history_roundList_00734d34);
            piStack_3c = (int *)0x733b0d;
            FUN_005ecadc(uVar5,iVar7,&local_120);
            piStack_3c = (int *)0x733b1d;
            iVar6 = (**(code **)(*local_120 + 0x34))(local_120,u_flag_00734d5c);
            if ((extraout_EDX_00 == 0) && (iVar6 == 1)) {
              piStack_3c = (int *)0x733b34;
              FUN_00405374(&local_1c,&DAT_00734d70);
            }
            else {
              piStack_3c = (int *)0x733b43;
              FUN_00405374(&local_1c,&DAT_00734d7c);
            }
            piStack_3c = (int *)0x733b50;
            uVar5 = (**(code **)(*local_20 + 0x5c))(local_20,u_history_roundList_00734d34);
            piStack_3c = (int *)0x733b5d;
            FUN_005ecadc(uVar5,iVar7,&local_124);
            piStack_3c = local_124;
            puStack_40 = (undefined1 *)0x733b77;
            FUN_004055e8(&local_12c,s_endData_heroList_00734d88,local_1c);
            puStack_40 = (undefined1 *)0x733b88;
            FUN_00405b74(&local_128,local_12c);
            piVar3 = piStack_3c;
            iVar6 = *piStack_3c;
            piStack_3c = (int *)0x733b94;
            iVar6 = (**(code **)(iVar6 + 0x5c))(piVar3,local_128);
            if (-1 < *(int *)(iVar6 + 8) + -1) {
              iVar8 = 0;
              local_34 = *(int *)(iVar6 + 8);
              do {
                piStack_3c = (int *)0x733bb3;
                uVar5 = (**(code **)(*local_20 + 0x5c))(local_20,u_history_roundList_00734d34);
                piStack_3c = (int *)0x733bc0;
                FUN_005ecadc(uVar5,iVar7,&local_134);
                piStack_3c = local_134;
                puStack_40 = (undefined1 *)0x733bda;
                FUN_004055e8(&local_13c,s_endData_heroList_00734d88,local_1c);
                puStack_40 = (undefined1 *)0x733beb;
                FUN_00405b74(&local_138,local_13c);
                piVar3 = piStack_3c;
                iVar6 = *piStack_3c;
                piStack_3c = (int *)0x733bf7;
                uVar5 = (**(code **)(iVar6 + 0x5c))(piVar3,local_138);
                piStack_3c = (int *)0x733c04;
                FUN_005ecadc(uVar5,iVar8,&local_130);
                piStack_3c = (int *)0x733c14;
                iVar6 = (**(code **)(*local_130 + 0x34))(local_130,u_lostBlood_00734ef0);
                local_2c = local_2c + iVar6;
                if ((uStack_28._3_1_ == '\0') && (-1 < (int)local_2c)) {
                  piStack_3c = (int *)0x733c34;
                  uVar5 = (**(code **)(*local_20 + 0x5c))(local_20,u_history_roundList_00734d34);
                  piStack_3c = (int *)0x733c41;
                  FUN_005ecadc(uVar5,iVar7,&local_144);
                  piStack_3c = local_144;
                  puStack_40 = (undefined1 *)0x733c5b;
                  FUN_004055e8(&local_14c,s_endData_heroList_00734d88,local_1c);
                  puStack_40 = (undefined1 *)0x733c6c;
                  FUN_00405b74(&local_148,local_14c);
                  piVar3 = piStack_3c;
                  iVar6 = *piStack_3c;
                  piStack_3c = (int *)0x733c78;
                  uVar5 = (**(code **)(iVar6 + 0x5c))(piVar3,local_148);
                  piStack_3c = (int *)0x733c85;
                  FUN_005ecadc(uVar5,iVar8,&local_140);
                  piStack_3c = (int *)0x733c95;
                  (**(code **)(*local_140 + 0x34))(local_140,u_lostBlood_00734ef0);
                  if ((extraout_EDX_01 != 0) && (extraout_EDX_01 < 0)) goto LAB_00733ca3;
                }
                else {
LAB_00733ca3:
                  uStack_28 = (undefined1 *)CONCAT13(1,(undefined3)uStack_28);
                }
                iVar8 = iVar8 + 1;
                local_34 = local_34 + -1;
              } while (local_34 != 0);
            }
            iVar7 = iVar7 + 1;
            local_30 = local_30 + -1;
          } while (local_30 != 0);
        }
        *(int *)(param_1 + 0x350) = *(int *)(param_1 + 0x350) + 1;
        piStack_3c = (int *)&DAT_00734ce0;
        puStack_40 = (undefined1 *)0x733cdd;
        FUN_0040d0a8(*(undefined4 *)(param_1 + 0x358),&local_154);
        puStack_40 = local_154;
        puStack_44 = &DAT_00734cec;
        piStack_48 = (int *)0x733cfc;
        FUN_0040d0a8(*(undefined4 *)(param_1 + 0x35c),&local_158);
        piStack_48 = (int *)local_158;
        puStack_4c = &DAT_00734cfc;
        puStack_50 = &LAB_00734f0c;
        iStack_54 = 0x733d1a;
        FUN_0040d0a8(local_2c,&local_15c);
        iStack_54 = local_15c;
        puStack_58 = &DAT_00734f30;
        puStack_5c = (undefined1 *)0x733d33;
        FUN_0040d0a8(param_2,&local_160);
        puStack_5c = local_160;
        local_60 = 0x733d49;
        FUN_0040565c(&local_150,9);
        local_60 = 0x733d5e;
        FUN_006d28f8(PTR_DAT_006cc754,local_150,0xff);
        if (uStack_28._3_1_ == '\0') {
          local_60 = 0x733d78;
          cVar4 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                            (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPTowerNOFeed_00734f3c);
          if (cVar4 == '\0') {
            local_60 = 0x733d84;
            FUN_00736914(param_1);
          }
        }
        local_60 = 0x733d98;
        cVar4 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoDown5Blood_00734f5c);
        if (cVar4 != '\0') {
          piStack_3c = (int *)0x733db4;
          puStack_40 = (undefined1 *)
                       (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                                 (*(int **)(*(int *)PTR_DAT_00786530 + 4),
                                  u_AutoDown5BloodEdt_00734f80);
          if ((int)local_2c >> 0x1f == extraout_EDX_02) {
            if (puStack_40 <= local_2c) {
LAB_00733dd5:
              if (*(int *)(param_1 + 0x358) < 6) {
                piStack_3c = (int *)0x733e32;
                FUN_006d28f8(PTR_DAT_006cc754,&DAT_00734e70,0xff);
                piStack_3c = (int *)0x733e48;
                (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x30))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoMPTower_00734eb4,0);
                *(undefined4 *)(param_1 + 0x35c) = 0;
                *in_FS_OFFSET = local_60;
              }
              else {
                piStack_3c = (int *)0x733def;
                puStack_40 = (undefined1 *)FUN_0043db50(6,*(int *)(param_1 + 0x358));
                piStack_3c = (int *)((int)puStack_40 >> 0x1f);
                puStack_44 = (undefined *)0x733e06;
                (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x38))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoDown5Edt_00734e34);
                puStack_44 = (undefined *)0x733e1c;
                (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x30))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoDown5_00734e54,1);
                *in_FS_OFFSET = local_60;
              }
              goto LAB_007348dd;
            }
          }
          else if (extraout_EDX_02 <= (int)local_2c >> 0x1f) goto LAB_00733dd5;
        }
      }
    }
    else if (iVar6 == 3) {
      *(int *)(param_1 + 0x354) = *(int *)(param_1 + 0x354) + 1;
      piStack_3c = (int *)0x733e87;
      iVar6 = (**(code **)(*local_20 + 0x5c))(local_20,&PTR_DAT_00734c8c);
      if (-1 < *(int *)(iVar6 + 8) + -1) {
        iVar7 = 0;
        local_30 = *(int *)(iVar6 + 8);
        do {
          piStack_3c = &local_164;
          puStack_40 = (undefined1 *)0x733ead;
          uVar5 = (**(code **)(*local_20 + 0x5c))(local_20,&PTR_DAT_00734c8c);
          puStack_40 = (undefined1 *)0x733eba;
          FUN_005ecadc(uVar5,iVar7,&local_16c);
          puStack_40 = (undefined1 *)0x733ed0;
          (**(code **)(*local_16c + 0x4c))(local_16c,u_name_00734c98,&local_168);
          local_a0 = local_168;
          local_9c = 0xf;
          puStack_40 = (undefined1 *)0x733ef0;
          uVar5 = (**(code **)(*local_20 + 0x5c))(local_20,&PTR_DAT_00734c8c);
          puStack_40 = (undefined1 *)0x733efd;
          FUN_005ecadc(uVar5,iVar7,&local_170);
          puStack_40 = (undefined1 *)0x733f0d;
          local_b4[0] = (**(code **)(*local_170 + 0x34))(local_170,&DAT_00734ca8);
          local_98 = local_b4;
          local_94 = 0x10;
          puStack_40 = (undefined1 *)0x733f41;
          FUN_0040e878(&DAT_00734cb8,&local_a0,1);
          piStack_3c = (int *)0x733f4f;
          FUN_004055a4(local_84 + 0x6c,local_164);
          iVar7 = iVar7 + 1;
          local_30 = local_30 + -1;
        } while (local_30 != 0);
      }
      piStack_3c = (int *)&DAT_00734ce0;
      puStack_40 = (undefined1 *)0x733f72;
      FUN_0040d0a8(*(undefined4 *)(param_1 + 0x358),&local_178);
      puStack_40 = local_178;
      puStack_44 = &DAT_00734cec;
      piStack_48 = (int *)0x733f91;
      FUN_0040d0a8(*(undefined4 *)(param_1 + 0x35c),&local_17c);
      piStack_48 = (int *)local_17c;
      puStack_4c = &DAT_00734cfc;
      puStack_50 = &LAB_00734d08;
      iStack_54 = 0x733faf;
      FUN_0040d0a8(param_2,&local_180);
      iStack_54 = local_180;
      puStack_58 = &LAB_00734fac;
      local_60 = 0x733fcd;
      puStack_5c = unaff_EDI;
      FUN_0040565c(&local_174,9);
      piStack_3c = (int *)0x733fe2;
      FUN_006d28f8(PTR_DAT_006cc754,local_174,0xff);
    }
    else if (iVar6 == 4) {
      piStack_3c = (int *)0x733ffa;
      (**(code **)(*local_20 + 0x24))(local_20,u_history_00734d20,&local_184);
      if (local_184 != 0) {
        puStack_40 = &LAB_007341f4;
        puStack_44 = (undefined *)*in_FS_OFFSET;
        *in_FS_OFFSET = (int)&puStack_44;
        piStack_48 = (int *)0x734022;
        piStack_3c = (int *)(local_84 + 0x80);
        iVar6 = (**(code **)(*local_20 + 0x5c))(local_20,u_history_roundList_00734d34);
        if (-1 < *(int *)(iVar6 + 8) + -1) {
          iVar7 = 0;
          local_30 = *(int *)(iVar6 + 8);
          do {
            piStack_48 = (int *)0x734041;
            uVar5 = (**(code **)(*local_20 + 0x5c))(local_20,u_history_roundList_00734d34);
            piStack_48 = (int *)0x73404e;
            FUN_005ecadc(uVar5,iVar7,&local_188);
            piStack_48 = (int *)0x73405e;
            iVar6 = (**(code **)(*local_188 + 0x34))(local_188,u_flag_00734d5c);
            if ((extraout_EDX_03 == 0) && (iVar6 == 1)) {
              piStack_48 = (int *)0x734075;
              FUN_00405374(&local_1c,&DAT_00734d70);
            }
            else {
              piStack_48 = (int *)0x734084;
              FUN_00405374(&local_1c,&DAT_00734d7c);
            }
            piStack_48 = (int *)0x734091;
            uVar5 = (**(code **)(*local_20 + 0x5c))(local_20,u_history_roundList_00734d34);
            piStack_48 = (int *)0x73409e;
            FUN_005ecadc(uVar5,iVar7,&local_18c);
            piStack_48 = local_18c;
            puStack_4c = (undefined *)0x7340b8;
            FUN_004055e8(&local_194,s_endData_heroList_00734d88,local_1c);
            puStack_4c = (undefined *)0x7340c9;
            FUN_00405b74(&local_190,local_194);
            piVar3 = piStack_48;
            iVar6 = *piStack_48;
            piStack_48 = (int *)0x7340d5;
            iVar6 = (**(code **)(iVar6 + 0x5c))(piVar3,local_190);
            if (-1 < *(int *)(iVar6 + 8) + -1) {
              iVar8 = 0;
              local_34 = *(int *)(iVar6 + 8);
              do {
                piStack_48 = (int *)0x7340f4;
                uVar5 = (**(code **)(*local_20 + 0x5c))(local_20,u_history_roundList_00734d34);
                piStack_48 = (int *)0x734101;
                FUN_005ecadc(uVar5,iVar7,&local_19c);
                piStack_48 = local_19c;
                puStack_4c = (undefined *)0x73411b;
                FUN_004055e8(&local_1a4,s_endData_heroList_00734d88,local_1c);
                puStack_4c = (undefined *)0x73412c;
                FUN_00405b74(&local_1a0,local_1a4);
                piVar3 = piStack_48;
                iVar6 = *piStack_48;
                piStack_48 = (int *)0x734138;
                uVar5 = (**(code **)(iVar6 + 0x5c))(piVar3,local_1a0);
                piStack_48 = (int *)0x734145;
                FUN_005ecadc(uVar5,iVar8,&local_198);
                piStack_48 = (int *)0x734155;
                uVar5 = (**(code **)(*local_198 + 0x34))(local_198,u_heroIndex_00734da0);
                piStack_48 = (int *)0x73415f;
                local_24 = FUN_00735650(param_1,uVar5);
                piStack_48 = (int *)0x73416f;
                uVar5 = (**(code **)(*local_20 + 0x5c))(local_20,u_history_roundList_00734d34);
                piStack_48 = (int *)0x73417c;
                FUN_005ecadc(uVar5,iVar7,&local_1ac);
                piStack_48 = local_1ac;
                puStack_4c = (undefined *)0x734196;
                FUN_004055e8(&local_1b4,s_endData_heroList_00734d88,local_1c);
                puStack_4c = (undefined *)0x7341a7;
                FUN_00405b74(&local_1b0,local_1b4);
                piVar3 = piStack_48;
                iVar6 = *piStack_48;
                piStack_48 = (int *)0x7341b3;
                uVar5 = (**(code **)(iVar6 + 0x5c))(piVar3,local_1b0);
                piStack_48 = (int *)0x7341c0;
                FUN_005ecadc(uVar5,iVar8,&local_1a8);
                piStack_48 = (int *)0x7341d0;
                uVar5 = (**(code **)(*local_1a8 + 0x34))(local_1a8,u_leftBlood_00734db8);
                *(undefined4 *)(local_24 + 0x14) = uVar5;
                iVar8 = iVar8 + 1;
                local_34 = local_34 + -1;
              } while (local_34 != 0);
            }
            iVar7 = iVar7 + 1;
            local_30 = local_30 + -1;
          } while (local_30 != 0);
        }
        *in_FS_OFFSET = (int)puStack_44;
      }
      piStack_3c = (int *)0x73420b;
      iVar6 = (**(code **)(*local_20 + 0x34))(local_20,u_status_00734dd0);
      uVar9 = iVar6 == 1;
      if ((bool)uVar9) {
        piStack_3c = (int *)0x73422d;
        (**(code **)(*local_20 + 0x4c))(local_20,u_isSucc_00734de4,&local_1b8);
        piStack_3c = (int *)0x73423d;
        FUN_00405cb0(local_1b8,&DAT_00734c60);
        if ((bool)uVar9) {
          piStack_3c = (int *)&DAT_00734ce0;
          puStack_40 = (undefined1 *)0x73425c;
          FUN_0040d0a8(*(undefined4 *)(param_1 + 0x358),&local_1c0);
          puStack_40 = local_1c0;
          puStack_44 = &DAT_00734cec;
          piStack_48 = (int *)0x73427b;
          FUN_0040d0a8(*(undefined4 *)(param_1 + 0x35c),&local_1c4);
          piStack_48 = (int *)local_1c4;
          puStack_4c = &DAT_00734cfc;
          puStack_50 = &LAB_00734fc0;
          iStack_54 = 0x734299;
          FUN_0040d0a8(param_2,&local_1c8);
          iStack_54 = local_1c8;
          puStack_58 = &LAB_00734e1c;
          puStack_5c = (undefined1 *)0x7342b4;
          FUN_0040565c(&local_1bc,8);
          puStack_5c = (undefined1 *)0x7342c9;
          FUN_006d28f8(PTR_DAT_006cc754,local_1bc,0xff);
          iVar6 = *(int *)(param_1 + 0x358);
          if (iVar6 < 6) {
            puStack_5c = (undefined1 *)0x73431c;
            FUN_006d28f8(PTR_DAT_006cc754,&DAT_00734e70,0xff);
            puStack_5c = (undefined1 *)0x734332;
            (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x30))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoMPTower_00734eb4,0);
            *(undefined4 *)(param_1 + 0x35c) = 0;
            *in_FS_OFFSET = local_60;
          }
          else {
            puStack_5c = (undefined1 *)(iVar6 >> 0x1f);
            local_64 = 0x7342f0;
            local_60 = iVar6;
            (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x38))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoDown5Edt_00734e34);
            local_64 = 0x734306;
            (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x30))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoDown5_00734e54,1);
            *in_FS_OFFSET = local_60;
          }
          goto LAB_007348dd;
        }
        piStack_3c = (int *)&DAT_00734ce0;
        puStack_40 = (undefined1 *)0x734374;
        FUN_0040d0a8(*(undefined4 *)(param_1 + 0x358),&local_1d0);
        puStack_40 = local_1d0;
        puStack_44 = &DAT_00734cec;
        piStack_48 = (int *)0x734393;
        FUN_0040d0a8(*(undefined4 *)(param_1 + 0x35c),&local_1d4);
        piStack_48 = (int *)local_1d4;
        puStack_4c = &DAT_00734cfc;
        puStack_50 = &LAB_00734fe0;
        iStack_54 = 0x7343b1;
        FUN_0040d0a8(param_2,&local_1d8);
        iStack_54 = local_1d8;
        puStack_58 = (undefined1 *)0x7343c7;
        FUN_0040565c(&local_1cc,7);
        piStack_3c = (int *)0x7343dc;
        FUN_006d28f8(PTR_DAT_006cc754,local_1cc,0xff);
        piStack_3c = (int *)0x7343e7;
        FUN_00733410(param_1,param_2);
      }
      else if (iVar6 == 2) {
        local_2c = (undefined1 *)0x0;
        uStack_28 = (undefined1 *)((uint)uStack_28 & 0xffffff);
        piStack_3c = (int *)0x734405;
        iVar6 = (**(code **)(*local_20 + 0x5c))(local_20,u_history_roundList_00734d34);
        if (-1 < *(int *)(iVar6 + 8) + -1) {
          iVar7 = 0;
          local_30 = *(int *)(iVar6 + 8);
          do {
            piStack_3c = (int *)0x734424;
            uVar5 = (**(code **)(*local_20 + 0x5c))(local_20,u_history_roundList_00734d34);
            piStack_3c = (int *)0x734431;
            FUN_005ecadc(uVar5,iVar7,&local_1dc);
            piStack_3c = (int *)0x734441;
            iVar6 = (**(code **)(*local_1dc + 0x34))(local_1dc,u_flag_00734d5c);
            if ((extraout_EDX_04 == 0) && (iVar6 == 1)) {
              piStack_3c = (int *)0x734458;
              FUN_00405374(&local_1c,&DAT_00734d70);
            }
            else {
              piStack_3c = (int *)0x734467;
              FUN_00405374(&local_1c,&DAT_00734d7c);
            }
            piStack_3c = (int *)0x734474;
            uVar5 = (**(code **)(*local_20 + 0x5c))(local_20,u_history_roundList_00734d34);
            piStack_3c = (int *)0x734481;
            FUN_005ecadc(uVar5,iVar7,&local_1e0);
            piStack_3c = local_1e0;
            puStack_40 = (undefined1 *)0x73449b;
            FUN_004055e8(&local_1e8,s_endData_heroList_00734d88,local_1c);
            puStack_40 = (undefined1 *)0x7344ac;
            FUN_00405b74(&local_1e4,local_1e8);
            piVar3 = piStack_3c;
            iVar6 = *piStack_3c;
            piStack_3c = (int *)0x7344b8;
            iVar6 = (**(code **)(iVar6 + 0x5c))(piVar3,local_1e4);
            if (-1 < *(int *)(iVar6 + 8) + -1) {
              iVar8 = 0;
              local_34 = *(int *)(iVar6 + 8);
              do {
                if ((uStack_28._3_1_ == '\0') && (-1 < (int)local_2c)) {
                  piStack_3c = (int *)0x7344e7;
                  uVar5 = (**(code **)(*local_20 + 0x5c))(local_20,u_history_roundList_00734d34);
                  piStack_3c = (int *)0x7344f4;
                  FUN_005ecadc(uVar5,iVar7,&local_1f0);
                  piStack_3c = local_1f0;
                  puStack_40 = (undefined1 *)0x73450e;
                  FUN_004055e8(&local_1f8,s_endData_heroList_00734d88,local_1c);
                  puStack_40 = (undefined1 *)0x73451f;
                  FUN_00405b74(&local_1f4,local_1f8);
                  piVar3 = piStack_3c;
                  iVar6 = *piStack_3c;
                  piStack_3c = (int *)0x73452b;
                  uVar5 = (**(code **)(iVar6 + 0x5c))(piVar3,local_1f4);
                  piStack_3c = (int *)0x734538;
                  FUN_005ecadc(uVar5,iVar8,&local_1ec);
                  piStack_3c = (int *)0x734548;
                  (**(code **)(*local_1ec + 0x34))(local_1ec,u_lostBlood_00734ef0);
                  if ((extraout_EDX_05 != 0) && (extraout_EDX_05 < 0)) goto LAB_00734556;
                }
                else {
LAB_00734556:
                  uStack_28 = (undefined1 *)CONCAT13(1,(undefined3)uStack_28);
                }
                piStack_3c = (int *)0x734567;
                uVar5 = (**(code **)(*local_20 + 0x5c))(local_20,u_history_roundList_00734d34);
                piStack_3c = (int *)0x734574;
                FUN_005ecadc(uVar5,iVar7,&local_200);
                piStack_3c = local_200;
                puStack_40 = (undefined1 *)0x73458e;
                FUN_004055e8(&local_208,s_endData_heroList_00734d88,local_1c);
                puStack_40 = (undefined1 *)0x73459f;
                FUN_00405b74(&local_204,local_208);
                piVar3 = piStack_3c;
                iVar6 = *piStack_3c;
                piStack_3c = (int *)0x7345ab;
                uVar5 = (**(code **)(iVar6 + 0x5c))(piVar3,local_204);
                piStack_3c = (int *)0x7345b8;
                FUN_005ecadc(uVar5,iVar8,&local_1fc);
                piStack_3c = (int *)0x7345c8;
                iVar6 = (**(code **)(*local_1fc + 0x34))(local_1fc,u_lostBlood_00734ef0);
                local_2c = local_2c + iVar6;
                iVar8 = iVar8 + 1;
                local_34 = local_34 + -1;
              } while (local_34 != 0);
            }
            iVar7 = iVar7 + 1;
            local_30 = local_30 + -1;
          } while (local_30 != 0);
        }
        piStack_3c = (int *)&DAT_00734ce0;
        puStack_40 = (undefined1 *)0x7345f8;
        FUN_0040d0a8(*(undefined4 *)(param_1 + 0x358),&local_210);
        puStack_40 = local_210;
        puStack_44 = &DAT_00734cec;
        piStack_48 = (int *)0x734617;
        FUN_0040d0a8(*(undefined4 *)(param_1 + 0x35c),&local_214);
        piStack_48 = (int *)local_214;
        puStack_4c = &DAT_00734cfc;
        puStack_50 = &LAB_00735000;
        iStack_54 = 0x734635;
        FUN_0040d0a8(local_2c,&local_218);
        iStack_54 = local_218;
        puStack_58 = &DAT_00734f30;
        puStack_5c = (undefined1 *)0x73464e;
        FUN_0040d0a8(param_2,&local_21c);
        puStack_5c = local_21c;
        local_60 = 0x734664;
        FUN_0040565c(&local_20c,9);
        local_60 = 0x734679;
        FUN_006d28f8(PTR_DAT_006cc754,local_20c,0xff);
        *(undefined1 *)(param_1 + 0x34c) = 1;
        if (uStack_28._3_1_ == '\0') {
          local_60 = 0x73469d;
          cVar4 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                            (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPTowerNOFeed_00734f3c);
          if (cVar4 == '\0') {
            local_60 = 0x7346a9;
            FUN_00736914(param_1);
          }
        }
        local_60 = 0x7346bd;
        cVar4 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoDown5Blood_00734f5c);
        if (cVar4 != '\0') {
          piStack_3c = (int *)0x7346d9;
          puStack_40 = (undefined1 *)
                       (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                                 (*(int **)(*(int *)PTR_DAT_00786530 + 4),
                                  u_AutoDown5BloodEdt_00734f80);
          if ((int)local_2c >> 0x1f == extraout_EDX_06) {
            if (puStack_40 <= local_2c) {
LAB_007346fa:
              if (*(int *)(param_1 + 0x358) < 6) {
                piStack_3c = (int *)0x734757;
                FUN_006d28f8(PTR_DAT_006cc754,&DAT_00734e70,0xff);
                piStack_3c = (int *)0x73476d;
                (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x30))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoMPTower_00734eb4,0);
                *(undefined4 *)(param_1 + 0x35c) = 0;
                *in_FS_OFFSET = local_60;
              }
              else {
                piStack_3c = (int *)0x734714;
                puStack_40 = (undefined1 *)FUN_0043db50(6,*(int *)(param_1 + 0x358));
                piStack_3c = (int *)((int)puStack_40 >> 0x1f);
                puStack_44 = (undefined *)0x73472b;
                (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x38))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoDown5Edt_00734e34);
                puStack_44 = (undefined *)0x734741;
                (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x30))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoDown5_00734e54,1);
                *in_FS_OFFSET = local_60;
              }
              goto LAB_007348dd;
            }
          }
          else if (extraout_EDX_06 <= (int)local_2c >> 0x1f) goto LAB_007346fa;
        }
      }
    }
    piStack_3c = (int *)0x7347a3;
    uVar5 = (**(code **)(*local_20 + 0x34))(local_20,u_status_00734dd0);
    *(undefined4 *)(param_1 + 0x354 + param_2 * 0x10) = uVar5;
    piStack_3c = (int *)0x7347bf;
    uVar5 = (**(code **)(*local_20 + 0x34))(local_20,u_type_00734c7c);
    *(undefined4 *)(param_1 + 0x358 + param_2 * 0x10) = uVar5;
    *(undefined1 *)(param_1 + 0x35c + param_2 * 0x10) = 0;
    if ((param_2 % 6 != 0) && (param_2 + 1 < 0x25)) {
      *(bool *)(param_1 + 0x36c + param_2 * 0x10) = *(int *)(param_1 + 0x364 + param_2 * 0x10) == 0;
    }
    if ((param_2 % 6 != 1) && (0 < param_2 + -1)) {
      *(bool *)(param_1 + 0x34c + param_2 * 0x10) = *(int *)(param_1 + 0x344 + param_2 * 0x10) == 0;
    }
    if (param_2 + 6 < 0x25) {
      *(bool *)(param_1 + 0x3bc + param_2 * 0x10) = *(int *)(param_1 + 0x3b4 + param_2 * 0x10) == 0;
    }
    if (0 < param_2 + -6) {
      *(bool *)(param_1 + 0x2fc + param_2 * 0x10) = *(int *)(param_1 + 0x2f4 + param_2 * 0x10) == 0;
    }
  }
  else {
    piStack_3c = (int *)0x7348ac;
    iVar6 = (**(code **)(*local_20 + 0x34))(local_20,u_ecode_00734c50);
    if ((extraout_EDX_07 == -1) && (iVar6 == -10)) {
      *(undefined4 *)(param_1 + 0x35c) = 0;
    }
  }
  puVar1 = puStack_58;
  *in_FS_OFFSET = local_60;
  puStack_58 = (undefined1 *)0x7348dd;
  FUN_00407300(&local_20,local_60,puVar1);
LAB_007348dd:
  puVar2 = puStack_4c;
  *in_FS_OFFSET = iStack_54;
  puStack_4c = &LAB_00734be5;
  puStack_50 = (undefined1 *)0x7348fa;
  FUN_00405300(&local_21c,6,puVar2);
  puStack_50 = (undefined1 *)0x734905;
  FUN_004059e8(&local_204);
  puStack_50 = (undefined1 *)0x73491b;
  FUN_00405f54(&local_200,PTR_DAT_005e53f8,2);
  puStack_50 = (undefined1 *)0x734926;
  FUN_004052dc(&local_1f8);
  puStack_50 = (undefined1 *)0x734931;
  FUN_004059e8(&local_1f4);
  puStack_50 = (undefined1 *)0x734947;
  FUN_00405f54(&local_1f0,PTR_DAT_005e53f8,2);
  puStack_50 = (undefined1 *)0x734952;
  FUN_004052dc(&local_1e8);
  puStack_50 = (undefined1 *)0x73495d;
  FUN_004059e8(&local_1e4);
  puStack_50 = (undefined1 *)0x734973;
  FUN_00405f54(&local_1e0,PTR_DAT_005e53f8,2);
  puStack_50 = (undefined1 *)0x734983;
  FUN_00405300(&local_1d8,8);
  puStack_50 = (undefined1 *)0x73498e;
  FUN_004059e8(&local_1b8);
  puStack_50 = (undefined1 *)0x734999;
  FUN_004052dc(&local_1b4);
  puStack_50 = (undefined1 *)0x7349a4;
  FUN_004059e8(&local_1b0);
  puStack_50 = (undefined1 *)0x7349ba;
  FUN_00405f54(&local_1ac,PTR_DAT_005e53f8,2);
  puStack_50 = (undefined1 *)0x7349c5;
  FUN_004052dc(&local_1a4);
  puStack_50 = (undefined1 *)0x7349d0;
  FUN_004059e8(&local_1a0);
  puStack_50 = (undefined1 *)0x7349e6;
  FUN_00405f54(&local_19c,PTR_DAT_005e53f8,2);
  puStack_50 = (undefined1 *)0x7349f1;
  FUN_004052dc(&local_194);
  puStack_50 = (undefined1 *)0x7349fc;
  FUN_004059e8(&local_190);
  puStack_50 = (undefined1 *)0x734a12;
  FUN_00405f54(&local_18c,PTR_DAT_005e53f8,3);
  puStack_50 = (undefined1 *)0x734a22;
  FUN_00405300(&local_180,4);
  puStack_50 = (undefined1 *)0x734a38;
  FUN_00405f54(&local_170,PTR_DAT_005e53f8,2);
  puStack_50 = (undefined1 *)0x734a43;
  FUN_004059e8(&local_168);
  puStack_50 = (undefined1 *)0x734a53;
  FUN_00405300(&local_164,7);
  puStack_50 = (undefined1 *)0x734a5e;
  FUN_004059e8(&local_148);
  puStack_50 = (undefined1 *)0x734a74;
  FUN_00405f54(&local_144,PTR_DAT_005e53f8,2);
  puStack_50 = (undefined1 *)0x734a7f;
  FUN_004052dc(&local_13c);
  puStack_50 = (undefined1 *)0x734a8a;
  FUN_004059e8(&local_138);
  puStack_50 = (undefined1 *)0x734aa0;
  FUN_00405f54(&local_134,PTR_DAT_005e53f8,2);
  puStack_50 = (undefined1 *)0x734aab;
  FUN_004052dc(&local_12c);
  puStack_50 = (undefined1 *)0x734ab6;
  FUN_004059e8(&local_128);
  puStack_50 = (undefined1 *)0x734acc;
  FUN_00405f54(&local_124,PTR_DAT_005e53f8,2);
  puStack_50 = (undefined1 *)0x734adc;
  FUN_00405300(&local_11c,8);
  puStack_50 = (undefined1 *)0x734ae7;
  FUN_004059e8(&local_fc);
  puStack_50 = (undefined1 *)0x734af2;
  FUN_004052dc(&local_f8);
  puStack_50 = (undefined1 *)0x734afd;
  FUN_004059e8(&local_f4);
  puStack_50 = (undefined1 *)0x734b13;
  FUN_00405f54(&local_f0,PTR_DAT_005e53f8,2);
  puStack_50 = (undefined1 *)0x734b1e;
  FUN_004052dc(&local_e8);
  puStack_50 = (undefined1 *)0x734b29;
  FUN_004059e8(&local_e4);
  puStack_50 = (undefined1 *)0x734b3f;
  FUN_00405f54(&local_e0,PTR_DAT_005e53f8,2);
  puStack_50 = (undefined1 *)0x734b4a;
  FUN_004052dc(&local_d8);
  puStack_50 = (undefined1 *)0x734b55;
  FUN_004059e8(&local_d4);
  puStack_50 = (undefined1 *)0x734b6b;
  FUN_00405f54(&local_d0,PTR_DAT_005e53f8,3);
  puStack_50 = (undefined1 *)0x734b7b;
  FUN_00405300(&local_c4,4);
  puStack_50 = (undefined1 *)0x734b91;
  FUN_00405f54(&local_ac,PTR_DAT_005e53f8,2);
  puStack_50 = (undefined1 *)0x734b9c;
  FUN_004059e8(&local_a4);
  puStack_50 = (undefined1 *)0x734ba7;
  FUN_004052dc(&local_90);
  puStack_50 = (undefined1 *)0x734bb7;
  FUN_00405a00(&local_8c,2);
  puStack_50 = (undefined1 *)0x734bc5;
  FUN_00405f08(local_84,PTR_DAT_006cc4e0);
  puStack_50 = (undefined1 *)0x734bd2;
  FUN_00405300(&local_1c,3);
  puStack_50 = (undefined1 *)0x734bda;
  FUN_00407300(&local_20);
  return;
}

