// rea decompile_all
// name: FUN_006b43f0
// address: 0x6b43f0
// body: available
// range: 0x6b43f0-0x6b4598 inclusive
// range: 0x6b45a3-0x6b555b inclusive
// range: 0x6b5563-0x6b557a inclusive
// range: 0x6b5596-0x6b5721 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b441e (push 0x6b5722 followed by fs-segment stack chaining); handler 0x6b5722 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b442c (push 0x6b558c followed by fs-segment stack chaining); handler 0x6b558c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b445d (push 0x6b557b followed by fs-segment stack chaining); handler 0x6b557b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b4517 (push 0x6b4599 followed by fs-segment stack chaining); handler 0x6b4599 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b46c2 (push 0x6b555c followed by fs-segment stack chaining); handler 0x6b555c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006b43f0(int param_1)

{
  int iVar1;
  undefined4 *puVar2;
  undefined1 *puVar3;
  undefined4 uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int *unaff_EBX;
  int iVar8;
  int iVar9;
  int *in_FS_OFFSET;
  undefined1 uVar10;
  undefined1 uVar11;
  undefined4 local_1a4;
  undefined4 local_1a0;
  undefined4 local_19c;
  undefined4 local_198;
  undefined4 local_194;
  undefined4 local_190;
  undefined4 local_18c;
  undefined4 local_188;
  int *local_184;
  int *local_180;
  int *local_17c;
  int *local_178;
  int *local_174;
  undefined4 local_170;
  undefined4 local_16c;
  undefined4 local_168;
  undefined4 local_164;
  undefined4 local_160;
  undefined4 *local_15c;
  undefined4 local_158;
  undefined4 local_154;
  undefined4 local_150;
  undefined4 local_14c;
  undefined4 local_148;
  undefined4 local_144;
  undefined1 local_140;
  undefined4 local_13c;
  undefined1 local_138;
  undefined4 local_134;
  int *local_130;
  int *local_12c;
  int *local_128;
  int *local_124;
  int *local_120;
  int *local_11c;
  int *local_118;
  int *local_114;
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
  undefined4 local_e8;
  undefined4 local_e4;
  int *local_e0;
  int *local_dc;
  undefined4 local_d8;
  undefined4 local_d4;
  undefined4 local_d0;
  int *local_cc;
  int *local_c8;
  undefined4 local_c4;
  undefined4 local_c0;
  undefined4 local_bc [2];
  undefined4 local_b4 [2];
  undefined4 local_ac [2];
  undefined4 local_a4 [2];
  undefined4 *local_9c;
  undefined1 local_98;
  undefined4 *local_94;
  undefined1 local_90;
  undefined4 *local_8c;
  undefined1 local_88;
  undefined4 *local_84;
  undefined1 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  int *local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  int iStack_50;
  undefined4 *local_4c;
  int local_48;
  undefined4 **local_44;
  undefined *local_40;
  undefined4 *local_3c;
  undefined4 *local_38;
  undefined4 *puStack_34;
  undefined4 *puStack_30;
  undefined1 *local_2c;
  int iStack_28;
  int iStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  iVar7 = 0x34;
  do {
    iVar7 = iVar7 + -1;
  } while (iVar7 != 0);
  puStack_1c = (undefined1 *)0x6b4413;
  local_8 = param_1;
  FUN_00405e38(&local_54,PTR_DAT_006cc510);
  puStack_20 = &LAB_006b5722;
  iStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_24;
  local_2c = &LAB_006b558c;
  puStack_30 = (undefined4 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_30;
  if (*(char *)(local_8 + 0x160) != '\0') {
    *in_FS_OFFSET = (int)puStack_30;
    iStack_28 = (int)register0x00000010 + -4;
    puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
LAB_006b5596:
    puVar3 = puStack_1c;
    *in_FS_OFFSET = iStack_24;
    puStack_1c = &LAB_006b572c;
    puStack_20 = (undefined1 *)0x6b55ae;
    FUN_004052dc(&local_1a4,iStack_24,puVar3);
    puStack_20 = (undefined1 *)0x6b55be;
    FUN_00405a00(&local_1a0,2);
    puStack_20 = (undefined1 *)0x6b55c9;
    FUN_004052dc(&local_198);
    puStack_20 = (undefined1 *)0x6b55d4;
    FUN_004059e8(&local_194);
    puStack_20 = (undefined1 *)0x6b55df;
    FUN_004052dc(&local_190);
    puStack_20 = (undefined1 *)0x6b55ef;
    FUN_00405a00(&local_18c,2);
    puStack_20 = (undefined1 *)0x6b5605;
    FUN_00405f54(&local_184,PTR_DAT_005e53f8,5);
    puStack_20 = (undefined1 *)0x6b5615;
    FUN_00405300(&local_170,3);
    puStack_20 = (undefined1 *)0x6b5625;
    FUN_00405a00(&local_164,2);
    puStack_20 = (undefined1 *)0x6b5635;
    FUN_00405300(&local_15c,4);
    puStack_20 = (undefined1 *)0x6b5645;
    FUN_00405a00(&local_14c,2);
    puStack_20 = (undefined1 *)0x6b5650;
    FUN_004052dc(&local_134);
    puStack_20 = (undefined1 *)0x6b5666;
    FUN_00405f54(&local_130,PTR_DAT_005e53f8,0x12);
    puStack_20 = (undefined1 *)0x6b5671;
    FUN_004052dc(&local_e8);
    puStack_20 = (undefined1 *)0x6b567c;
    FUN_004059e8(&local_e4);
    puStack_20 = (undefined1 *)0x6b5692;
    FUN_00405f54(&local_e0,PTR_DAT_005e53f8,2);
    puStack_20 = (undefined1 *)0x6b569d;
    FUN_004052dc(&local_d8);
    puStack_20 = (undefined1 *)0x6b56ad;
    FUN_00405a00(&local_d4,2);
    puStack_20 = (undefined1 *)0x6b56c3;
    FUN_00405f54(&local_cc,PTR_DAT_005e53f8,2);
    puStack_20 = (undefined1 *)0x6b56ce;
    FUN_004052dc(&local_c4);
    puStack_20 = (undefined1 *)0x6b56d9;
    FUN_004059e8(&local_c0);
    puStack_20 = (undefined1 *)0x6b56e1;
    FUN_004052dc(&local_7c);
    puStack_20 = (undefined1 *)0x6b56ee;
    FUN_00405a00(&local_78,4);
    puStack_20 = (undefined1 *)0x6b56f6;
    FUN_00407300(&local_68);
    puStack_20 = (undefined1 *)0x6b5703;
    FUN_00405a00(&local_64,4);
    puStack_20 = (undefined1 *)0x6b5711;
    FUN_00405f08(&local_54,PTR_DAT_006cc510);
    puStack_20 = (undefined1 *)0x6b5719;
    FUN_00407300((int)register0x00000010 + -0x10);
    puStack_20 = (undefined1 *)0x6b5721;
    FUN_004052dc(&local_c);
    return;
  }
  *(undefined1 *)(local_8 + 0x160) = 1;
  local_38 = (undefined4 *)&LAB_006b557b;
  local_3c = (undefined4 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_3c;
  local_40 = (undefined *)0x6b4476;
  puStack_34 = (undefined4 *)((int)register0x00000010 + -4);
  iStack_28 = (int)register0x00000010 + -4;
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_MCGetSprite_006b5788,
               s_http___mc_qzone_qq_com_cgi_bin_c_006b573c);
  local_40 = (undefined *)0x6b448c;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_MCSpriteRank_006b57e8,
               s_http___mc_qzone_qq_com_cgi_bin_c_006b579c);
  local_4c = (undefined4 *)0x0;
  local_48 = 0;
  local_44 = (undefined4 **)0x0;
  uVar10 = 1;
  local_38 = (undefined4 *)0x0;
  local_40 = (undefined *)0x6b44b5;
  FUN_004052dc(&local_3c);
  local_40 = (undefined *)0x1;
  local_44 = (undefined4 **)&local_c;
  local_48 = 0x6b44c8;
  FUN_0069a0c4(local_8,6,&local_54);
  local_48 = 0x6b44d3;
  FUN_00405b74(&local_58,local_c);
  local_48 = 0x6b44de;
  FUN_005e5b04(local_58,(int)register0x00000010 + -0x10);
  local_48 = 0x6b44ee;
  (**(code **)(*unaff_EBX + 0x4c))(unaff_EBX,u_ecode_006b57fc,&local_5c);
  local_48 = 0x6b44fb;
  FUN_00405cb0(local_5c,&DAT_006b580c);
  uVar11 = 0;
  if ((bool)uVar10) {
    *(undefined4 *)(local_8 + 0x17c) = 0;
    local_4c = (undefined4 *)&LAB_006b4599;
    iStack_50 = *in_FS_OFFSET;
    *in_FS_OFFSET = (int)&iStack_50;
    local_54 = 0x6b4527;
    local_48 = (int)register0x00000010 + -4;
    iVar7 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_rankList_006b5814);
    iVar7 = *(int *)(iVar7 + 8);
    if (-1 < iVar7 + -1) {
      iVar8 = 0;
      uVar11 = true;
      do {
        local_54 = 0x6b4545;
        FUN_00405b74(&local_60,*(undefined4 *)PTR_DAT_0078762c);
        local_54 = local_60;
        local_58 = 0x6b4556;
        uVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_rankList_006b5814);
        local_58 = 0x6b4560;
        FUN_005ecadc(uVar4,iVar8,&local_68);
        local_58 = 0x6b4570;
        (**(code **)(*local_68 + 0x4c))(local_68,&DAT_006b582c,&local_64);
        uVar4 = local_54;
        local_54 = 0x6b4579;
        FUN_00405cb0(uVar4,local_64);
        if ((bool)uVar11) {
          *(int *)(local_8 + 0x17c) = iVar8 + 1;
          break;
        }
        iVar8 = iVar8 + 1;
        iVar7 = iVar7 + -1;
        uVar11 = iVar7 == 0;
      } while (!(bool)uVar11);
    }
    uVar11 = 1;
    *in_FS_OFFSET = iStack_50;
  }
  local_48 = 1;
  local_4c = &local_c;
  iStack_50 = 0x6b45b6;
  FUN_0069a0c4(local_8,5,&local_54);
  iStack_50 = 0x6b45c1;
  FUN_00405b74(&local_6c,local_c);
  iStack_50 = 0x6b45cc;
  FUN_005e5b04(local_6c,(int)register0x00000010 + -0x10);
  iStack_50 = 0x6b45dc;
  (**(code **)(*unaff_EBX + 0x4c))(unaff_EBX,u_ecode_006b57fc,&local_70);
  iStack_50 = 0x6b45e9;
  FUN_00405cb0(local_70,&DAT_006b580c);
  if (!(bool)uVar11) {
    *in_FS_OFFSET = (int)local_4c;
    *(undefined1 *)(local_8 + 0x160) = 0;
    return;
  }
  iStack_50 = 0x6b45ff;
  (**(code **)(*unaff_EBX + 0x4c))(unaff_EBX,u_regStamp_006b5838,&local_74);
  puStack_30 = (undefined4 *)0x6b460c;
  FUN_00405cb0(local_74,&DAT_006b580c);
  if ((bool)uVar11) {
    puStack_30 = (undefined4 *)0x1;
    puStack_34 = &local_c;
    local_38 = (undefined4 *)0x6b462c;
    FUN_0069a0c4(local_8,5,&local_54);
    local_38 = (undefined4 *)0x6b4637;
    FUN_00405b74(&local_78,local_c);
    local_38 = (undefined4 *)0x6b4642;
    FUN_005e5b04(local_78,(int)register0x00000010 + -0x10);
    local_38 = (undefined4 *)0x6b4653;
    iVar7 = FUN_00403acc(3);
    if (iVar7 == 0) {
      local_38 = (undefined4 *)0x6b466c;
      FUN_00405374(&local_3c,&DAT_006b5854);
    }
    else if (iVar7 == 1) {
      local_38 = (undefined4 *)0x6b467b;
      FUN_00405374(&local_3c,&DAT_006b5860);
    }
    else if (iVar7 == 2) {
      local_38 = (undefined4 *)0x6b468a;
      FUN_00405374(&local_3c,&DAT_006b586c);
    }
    local_38 = (undefined4 *)0x1;
    local_3c = &local_c;
    local_40 = (undefined *)0x6b469d;
    FUN_0069a0c4(local_8,5,&local_54);
    local_40 = (undefined *)0x6b46a5;
    FUN_006b43f0(local_8);
    local_40 = (undefined *)0x6b46aa;
    FUN_00404cfc();
    *in_FS_OFFSET = (int)puStack_30;
    goto LAB_006b5596;
  }
  puStack_34 = (undefined4 *)&LAB_006b555c;
  local_38 = (undefined4 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_38;
  local_3c = (undefined4 *)0x6b46cd;
  puStack_30 = (undefined4 *)((int)register0x00000010 + -4);
  FUN_006b60e8(local_8);
  local_3c = (undefined4 *)0x6b46da;
  iVar7 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_GiftGold_006b5874);
  if (extraout_EDX == 0) {
    if (iVar7 == 0) goto LAB_006b47c5;
  }
  else if (extraout_EDX < 1) goto LAB_006b47c5;
  local_3c = &local_7c;
  local_40 = (undefined *)0x6b4701;
  local_a4[0] = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_rankNo_006b588c);
  local_9c = local_a4;
  local_98 = 0x10;
  local_40 = (undefined *)0x6b472d;
  local_ac[0] = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,&PTR_DAT_006b58a0);
  local_94 = local_ac;
  local_90 = 0x10;
  local_40 = (undefined *)0x6b4759;
  local_b4[0] = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_GiftGold_006b5874);
  local_8c = local_b4;
  local_88 = 0x10;
  local_40 = (undefined *)0x6b4785;
  local_bc[0] = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_GiftRenqi_006b58b8);
  local_84 = local_bc;
  local_80 = 0x10;
  local_40 = (undefined *)0x6b47b3;
  FUN_0040e878(&DAT_006b58d4,&local_9c,3);
  local_3c = (undefined4 *)0x6b47c5;
  FUN_006e23a0(PTR_DAT_006cc7a8,local_7c,0xff);
LAB_006b47c5:
  local_3c = (undefined4 *)0x6b47d2;
  uVar4 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_level_006b5900);
  *(undefined4 *)(local_8 + 0x168) = uVar4;
  local_3c = (undefined4 *)0x6b47e8;
  uVar4 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_renqi_006b5910);
  *(undefined4 *)(local_8 + 0x16c) = uVar4;
  local_3c = (undefined4 *)0x6b47fe;
  uVar4 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_HouseExp_006b5920);
  *(undefined4 *)(local_8 + 0x170) = uVar4;
  local_3c = (undefined4 *)0x6b4820;
  FUN_0040d0a8(*(int *)(local_8 + 0x168) + 10000,&local_c4);
  local_3c = (undefined4 *)0x6b4830;
  FUN_004055a4(&local_c4,s__maxExp_006b593c);
  local_3c = (undefined4 *)0x6b4841;
  FUN_00405b74(&local_c0,local_c4);
  local_3c = (undefined4 *)0x6b4853;
  uVar4 = (**(code **)(**(int **)PTR_DAT_007869a8 + 0x34))(*(int **)PTR_DAT_007869a8,local_c0);
  *(undefined4 *)(local_8 + 0x174) = uVar4;
  local_3c = (undefined4 *)0x6b4869;
  uVar4 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_maxScore_006b5948);
  *(undefined4 *)(local_8 + 0x178) = uVar4;
  local_3c = (undefined4 *)0x6b487f;
  uVar4 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_pkTime_006b5960);
  *(undefined4 *)(local_8 + 0x180) = uVar4;
  local_3c = (undefined4 *)0x6b4895;
  uVar11 = (**(code **)(*unaff_EBX + 0x2c))(unaff_EBX,u_vipStatus_006b5974);
  *(undefined1 *)(local_8 + 0x194) = uVar11;
  *(undefined4 *)(local_8 + 0x184) = 0xf;
  local_3c = (undefined4 *)0x6b48b8;
  uVar4 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_pkTime_006b5960);
  *(undefined4 *)(local_8 + 0x188) = uVar4;
  local_3c = (undefined4 *)0x6b48ce;
  uVar4 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_pkTime2_006b598c);
  *(undefined4 *)(local_8 + 0x18c) = uVar4;
  local_3c = (undefined4 *)0x6b48e4;
  uVar4 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_pkTime3_006b59a0);
  *(undefined4 *)(local_8 + 400) = uVar4;
  iVar7 = 1;
  do {
    local_3c = (undefined4 *)0x6b48ff;
    local_40 = (undefined *)(**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_l_star_006b59b4);
    iVar8 = iVar7 * 9 >> 0x1f;
    if (iVar8 == extraout_EDX_00) {
      if ((uint)(iVar7 * 9) <= local_40) {
LAB_006b4918:
        local_3c = (undefined4 *)0x6b4925;
        uVar4 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_l_draw_006b59c8);
        local_3c = (undefined4 *)0x6b4931;
        FUN_006bc500(local_8,iVar7,uVar4);
      }
    }
    else if (iVar8 <= extraout_EDX_00) goto LAB_006b4918;
    iVar7 = iVar7 + 1;
    if (iVar7 == 6) {
      local_3c = (undefined4 *)0x6b4944;
      iVar7 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_spriteData_006b59dc);
      local_3c = *(undefined4 **)(iVar7 + 8);
      local_40 = (undefined *)0x6b4960;
      FUN_00406a34(local_8 + 0x164,PTR_DAT_00699c84,1);
      local_3c = (undefined4 *)0x6b4970;
      iVar7 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_spriteData_006b59dc);
      iVar7 = *(int *)(iVar7 + 8);
      if (-1 < iVar7 + -1) {
        iVar8 = 0;
        do {
          local_3c = (undefined4 *)0x6b498f;
          uVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_spriteData_006b59dc);
          local_3c = (undefined4 *)0x6b499c;
          FUN_005ecadc(uVar4,iVar8,&local_c8);
          local_3c = (undefined4 *)0x6b49ac;
          uVar11 = (**(code **)(*local_c8 + 0x34))(local_c8,u_spriteId_006b59f8);
          *(undefined1 *)(*(int *)(local_8 + 0x164) + iVar8 * 0x58) = uVar11;
          local_3c = (undefined4 *)0x6b49c8;
          uVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_spriteData_006b59dc);
          local_3c = (undefined4 *)0x6b49d5;
          FUN_005ecadc(uVar4,iVar8,&local_cc);
          local_3c = (undefined4 *)0x6b49e5;
          uVar11 = (**(code **)(*local_cc + 0x34))(local_cc,u_spriteLV_006b5a10);
          *(undefined1 *)(*(int *)(local_8 + 0x164) + 1 + iVar8 * 0x58) = uVar11;
          local_3c = (undefined4 *)0x6b4a0a;
          FUN_0040d0a8(*(undefined1 *)(*(int *)(local_8 + 0x164) + iVar8 * 0x58),&local_d8);
          local_3c = (undefined4 *)0x6b4a1a;
          FUN_004055a4(&local_d8,s__name_006b5a2c);
          local_3c = (undefined4 *)0x6b4a2b;
          FUN_00405b74(&local_d4,local_d8);
          local_3c = (undefined4 *)0x6b4a43;
          (**(code **)(**(int **)PTR_DAT_007869a8 + 0x4c))
                    (*(int **)PTR_DAT_007869a8,local_d4,&local_d0);
          local_3c = (undefined4 *)0x6b4a5b;
          FUN_00405564(*(int *)(local_8 + 0x164) + 4 + iVar8 * 0x58,local_d0);
          local_3c = (undefined4 *)0x6b4a68;
          uVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_spriteData_006b59dc);
          local_3c = (undefined4 *)0x6b4a75;
          FUN_005ecadc(uVar4,iVar8,&local_dc);
          local_3c = (undefined4 *)0x6b4a85;
          uVar5 = (**(code **)(*local_dc + 0x34))(local_dc,u_quality_006b5a38);
          iVar6 = uVar5 - 0x2332;
          if ((int)(extraout_EDX_01 - (uint)(uVar5 < 0x2332)) < 0) {
            iVar6 = -iVar6;
          }
          local_3c = (undefined4 *)0x6b4ab1;
          FUN_00405330(*(int *)(local_8 + 0x164) + 8 + iVar8 * 0x58,(&PTR_DAT_00785d64)[iVar6]);
          local_3c = (undefined4 *)0x6b4abe;
          uVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_spriteData_006b59dc);
          local_3c = (undefined4 *)0x6b4acb;
          FUN_005ecadc(uVar4,iVar8,&local_e0);
          local_3c = (undefined4 *)0x6b4adb;
          uVar4 = (**(code **)(*local_e0 + 0x34))(local_e0,&DAT_006b5a4c);
          *(undefined4 *)(*(int *)(local_8 + 0x164) + 0xc + iVar8 * 0x58) = uVar4;
          local_3c = (undefined4 *)0x6b4b06;
          FUN_0040d0a8(*(byte *)(*(int *)(local_8 + 0x164) + 1 + iVar8 * 0x58) + 20000,&local_e8);
          local_3c = (undefined4 *)0x6b4b16;
          FUN_004055a4(&local_e8,s__maxSpriteExp_006b5a5c);
          local_3c = (undefined4 *)0x6b4b27;
          FUN_00405b74(&local_e4,local_e8);
          local_3c = (undefined4 *)0x6b4b39;
          uVar4 = (**(code **)(**(int **)PTR_DAT_007869a8 + 0x34))
                            (*(int **)PTR_DAT_007869a8,local_e4);
          *(undefined4 *)(*(int *)(local_8 + 0x164) + 0x10 + iVar8 * 0x58) = uVar4;
          local_3c = (undefined4 *)0x6b4b53;
          uVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_spriteData_006b59dc);
          local_3c = (undefined4 *)0x6b4b60;
          FUN_005ecadc(uVar4,iVar8,&local_ec);
          local_3c = (undefined4 *)0x6b4b70;
          iVar6 = (**(code **)(*local_ec + 0x34))(local_ec,u_natureId_006b5a70);
          local_3c = (undefined4 *)0x6b4b91;
          FUN_00405330(*(int *)(local_8 + 0x164) + 0x14 + iVar8 * 0x58,
                       (&PTR_DAT_00785d8c)[iVar6 + -0x7d1]);
          local_3c = (undefined4 *)0x6b4b9e;
          uVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_spriteData_006b59dc);
          local_3c = (undefined4 *)0x6b4bab;
          FUN_005ecadc(uVar4,iVar8,&local_f0);
          local_3c = (undefined4 *)0x6b4bbb;
          uVar4 = (**(code **)(*local_f0 + 0x34))(local_f0,u_close_006b5a88);
          *(undefined4 *)(*(int *)(local_8 + 0x164) + 0x18 + iVar8 * 0x58) = uVar4;
          local_3c = (undefined4 *)0x6b4bd5;
          uVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_spriteData_006b59dc);
          local_3c = (undefined4 *)0x6b4be2;
          FUN_005ecadc(uVar4,iVar8,&local_f4);
          local_3c = (undefined4 *)0x6b4bf2;
          uVar4 = (**(code **)(*local_f4 + 0x34))(local_f4,u_mood_006b5a98);
          *(undefined4 *)(*(int *)(local_8 + 0x164) + 0x1c + iVar8 * 0x58) = uVar4;
          local_3c = (undefined4 *)0x6b4c0c;
          uVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_spriteData_006b59dc);
          local_3c = (undefined4 *)0x6b4c19;
          FUN_005ecadc(uVar4,iVar8,&local_f8);
          local_3c = (undefined4 *)0x6b4c29;
          uVar4 = (**(code **)(*local_f8 + 0x34))(local_f8,u_outlook_006b5aa8);
          *(undefined4 *)(*(int *)(local_8 + 0x164) + 0x20 + iVar8 * 0x58) = uVar4;
          local_3c = (undefined4 *)0x6b4c43;
          uVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_spriteData_006b59dc);
          local_3c = (undefined4 *)0x6b4c50;
          FUN_005ecadc(uVar4,iVar8,&local_fc);
          local_3c = (undefined4 *)0x6b4c60;
          uVar4 = (**(code **)(*local_fc + 0x34))(local_fc,u_performace_006b5abc);
          *(undefined4 *)(*(int *)(local_8 + 0x164) + 0x24 + iVar8 * 0x58) = uVar4;
          local_3c = (undefined4 *)0x6b4c7a;
          uVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_spriteData_006b59dc);
          local_3c = (undefined4 *)0x6b4c87;
          FUN_005ecadc(uVar4,iVar8,&local_100);
          local_3c = (undefined4 *)0x6b4c97;
          uVar4 = (**(code **)(*local_100 + 0x34))(local_100,u_sport_006b5ad8);
          *(undefined4 *)(*(int *)(local_8 + 0x164) + 0x28 + iVar8 * 0x58) = uVar4;
          local_3c = (undefined4 *)0x6b4cb1;
          uVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_spriteData_006b59dc);
          local_3c = (undefined4 *)0x6b4cbe;
          FUN_005ecadc(uVar4,iVar8,&local_104);
          local_3c = (undefined4 *)0x6b4cce;
          uVar4 = (**(code **)(*local_104 + 0x34))(local_104,u_playTime_006b5ae8);
          *(undefined4 *)(*(int *)(local_8 + 0x164) + 0x2c + iVar8 * 0x58) = uVar4;
          local_3c = (undefined4 *)0x6b4ce8;
          uVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_spriteData_006b59dc);
          local_3c = (undefined4 *)0x6b4cf5;
          FUN_005ecadc(uVar4,iVar8,&local_108);
          local_3c = (undefined4 *)0x6b4d05;
          uVar4 = (**(code **)(*local_108 + 0x34))(local_108,&DAT_006b5b00);
          *(undefined4 *)(*(int *)(local_8 + 0x164) + 0x30 + iVar8 * 0x58) = uVar4;
          local_3c = (undefined4 *)0x6b4d1f;
          uVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_spriteData_006b59dc);
          local_3c = (undefined4 *)0x6b4d2c;
          FUN_005ecadc(uVar4,iVar8,&local_10c);
          local_3c = (undefined4 *)0x6b4d3c;
          uVar4 = (**(code **)(*local_10c + 0x34))(local_10c,u_opt_id_006b5b0c);
          *(undefined4 *)(*(int *)(local_8 + 0x164) + 0x38 + iVar8 * 0x58) = uVar4;
          iVar6 = *(int *)(*(int *)(local_8 + 0x164) + 0x30 + iVar8 * 0x58);
          if (iVar6 == 1) {
            local_3c = (undefined4 *)0x6b4d75;
            FUN_00405330(*(int *)(local_8 + 0x164) + 0x34 + iVar8 * 0x58,&DAT_006b5b24);
          }
          else if (iVar6 == 2) {
            local_3c = (undefined4 *)0x6b4d8e;
            FUN_00405330(*(int *)(local_8 + 0x164) + 0x34 + iVar8 * 0x58,&DAT_006b5b30);
          }
          local_3c = (undefined4 *)0x6b4da6;
          FUN_00406b60(*(int *)(local_8 + 0x164) + 0x3c + iVar8 * 0x58,PTR_DAT_00699c00);
          local_3c = (undefined4 *)0x6b4dbe;
          FUN_00406b60(*(int *)(local_8 + 0x164) + 0x44 + iVar8 * 0x58,PTR_DAT_00699c00);
          local_3c = (undefined4 *)0x6b4dcb;
          uVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_spriteData_006b59dc);
          local_3c = (undefined4 *)0x6b4dd8;
          FUN_005ecadc(uVar4,iVar8,&local_110);
          local_3c = (undefined4 *)0x6b4de8;
          iVar6 = (**(code **)(*local_110 + 0x5c))(local_110,u_tcList_006b5b38);
          local_3c = *(undefined4 **)(iVar6 + 8);
          local_40 = (undefined *)0x6b4e09;
          FUN_00406a34(*(int *)(local_8 + 0x164) + 0x3c + iVar8 * 0x58,PTR_DAT_00699c00,1);
          local_3c = (undefined4 *)0x6b4e19;
          uVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_spriteData_006b59dc);
          local_3c = (undefined4 *)0x6b4e26;
          FUN_005ecadc(uVar4,iVar8,&local_114);
          local_3c = (undefined4 *)0x6b4e36;
          iVar6 = (**(code **)(*local_114 + 0x5c))(local_114,u_tcList_006b5b38);
          local_3c = *(undefined4 **)(iVar6 + 8);
          local_40 = (undefined *)0x6b4e57;
          FUN_00406a34(*(int *)(local_8 + 0x164) + 0x40 + iVar8 * 0x58,PTR_DAT_00699c00,1);
          local_3c = (undefined4 *)0x6b4e67;
          uVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_spriteData_006b59dc);
          local_3c = (undefined4 *)0x6b4e74;
          FUN_005ecadc(uVar4,iVar8,&local_118);
          local_3c = (undefined4 *)0x6b4e84;
          iVar6 = (**(code **)(*local_118 + 0x5c))(local_118,u_skillList_006b5b4c);
          local_3c = *(undefined4 **)(iVar6 + 8);
          local_40 = (undefined *)0x6b4ea5;
          FUN_00406a34(*(int *)(local_8 + 0x164) + 0x44 + iVar8 * 0x58,PTR_DAT_00699c00,1);
          local_3c = (undefined4 *)0x6b4eb5;
          uVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_spriteData_006b59dc);
          local_3c = (undefined4 *)0x6b4ec2;
          FUN_005ecadc(uVar4,iVar8,&local_11c);
          local_3c = (undefined4 *)0x6b4ed2;
          iVar6 = (**(code **)(*local_11c + 0x5c))(local_11c,u_skillList_006b5b4c);
          local_3c = *(undefined4 **)(iVar6 + 8);
          local_40 = (undefined *)0x6b4ef3;
          FUN_00406a34(*(int *)(local_8 + 0x164) + 0x48 + iVar8 * 0x58,PTR_DAT_00699c00,1);
          local_3c = (undefined4 *)0x6b4f08;
          FUN_004052dc(*(int *)(local_8 + 0x164) + 0x4c + iVar8 * 0x58);
          local_3c = (undefined4 *)0x6b4f15;
          uVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_spriteData_006b59dc);
          local_3c = (undefined4 *)0x6b4f22;
          FUN_005ecadc(uVar4,iVar8,&local_120);
          local_3c = (undefined4 *)0x6b4f32;
          iVar6 = (**(code **)(*local_120 + 0x5c))(local_120,u_tcList_006b5b38);
          iVar6 = *(int *)(iVar6 + 8);
          if (-1 < iVar6 + -1) {
            iVar9 = 0;
            do {
              local_3c = (undefined4 *)0x6b4f51;
              uVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_spriteData_006b59dc);
              local_3c = (undefined4 *)0x6b4f5e;
              FUN_005ecadc(uVar4,iVar8,&local_128);
              local_3c = (undefined4 *)0x6b4f6e;
              uVar4 = (**(code **)(*local_128 + 0x5c))(local_128,u_tcList_006b5b38);
              local_3c = (undefined4 *)0x6b4f7b;
              FUN_005ecadc(uVar4,iVar9,&local_124);
              local_3c = (undefined4 *)0x6b4f8b;
              uVar4 = (**(code **)(*local_124 + 0x34))(local_124,u_tcId_006b5b64);
              *(undefined4 *)(*(int *)(*(int *)(local_8 + 0x164) + 0x3c + iVar8 * 0x58) + iVar9 * 4)
                   = uVar4;
              local_3c = (undefined4 *)0x6b4fab;
              uVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_spriteData_006b59dc);
              local_3c = (undefined4 *)0x6b4fb8;
              FUN_005ecadc(uVar4,iVar8,&local_130);
              local_3c = (undefined4 *)0x6b4fc8;
              uVar4 = (**(code **)(*local_130 + 0x5c))(local_130,u_tcList_006b5b38);
              local_3c = (undefined4 *)0x6b4fd5;
              FUN_005ecadc(uVar4,iVar9,&local_12c);
              local_3c = (undefined4 *)0x6b4fe5;
              uVar4 = (**(code **)(*local_12c + 0x34))(local_12c,u_tcValue_006b5b74);
              *(undefined4 *)(*(int *)(*(int *)(local_8 + 0x164) + 0x40 + iVar8 * 0x58) + iVar9 * 4)
                   = uVar4;
              if (*(int *)(*(int *)(local_8 + 0x164) + 0x4c + iVar8 * 0x58) == 0) {
                local_3c = &local_134;
                local_40 = (undefined *)0x6b5034;
                FUN_0040d0a8(*(undefined4 *)
                              (*(int *)(*(int *)(local_8 + 0x164) + 0x3c + iVar8 * 0x58) + iVar9 * 4
                              ),&local_150);
                local_40 = (undefined *)0x6b5044;
                FUN_004055a4(&local_150,s__tcName_006b5b8c);
                local_40 = (undefined *)0x6b5055;
                FUN_00405b74(&local_14c,local_150);
                local_40 = (undefined *)0x6b506d;
                (**(code **)(**(int **)PTR_DAT_007869a8 + 0x4c))
                          (*(int **)PTR_DAT_007869a8,local_14c,&local_148);
                local_144 = local_148;
                local_140 = 0xf;
                local_13c = *(undefined4 *)
                             (*(int *)(*(int *)(local_8 + 0x164) + 0x40 + iVar8 * 0x58) + iVar9 * 4)
                ;
                local_138 = 0;
                puStack_30 = (undefined4 *)0x6b50b5;
                FUN_0040e878(s__s__d_006b5b9c,&local_144,1);
                local_2c = (undefined1 *)0x6b50d0;
                uVar4 = FUN_00405330(*(int *)(local_8 + 0x164) + 0x4c + iVar8 * 0x58,local_134);
                local_2c = (undefined1 *)CONCAT31((int3)((uint)uVar4 >> 8),DAT_006b5ba4);
                puStack_30 = &local_154;
                puStack_34 = (undefined4 *)0x6b50f9;
                FUN_00413aa4(*(undefined4 *)(*(int *)(local_8 + 0x164) + 0x4c + iVar8 * 0x58),
                             &DAT_006b5bb0,0);
                puStack_34 = (undefined4 *)0x6b5114;
                uVar4 = FUN_00405330(*(int *)(local_8 + 0x164) + 0x4c + iVar8 * 0x58,local_154);
                puStack_34 = (undefined4 *)CONCAT31((int3)((uint)uVar4 >> 8),DAT_006b5ba4);
                local_38 = &local_158;
                local_3c = (undefined4 *)0x6b513d;
                FUN_00413aa4(*(undefined4 *)(*(int *)(local_8 + 0x164) + 0x4c + iVar8 * 0x58),
                             &DAT_006b5bc0,0);
                local_3c = (undefined4 *)0x6b5158;
                FUN_00405330(*(int *)(local_8 + 0x164) + 0x4c + iVar8 * 0x58,local_158);
              }
              else {
                local_3c = *(undefined4 **)(*(int *)(local_8 + 0x164) + 0x4c + iVar8 * 0x58);
                local_40 = &DAT_006b5bd0;
                local_44 = &local_15c;
                local_48 = 0x6b5197;
                FUN_0040d0a8(*(undefined4 *)
                              (*(int *)(*(int *)(local_8 + 0x164) + 0x3c + iVar8 * 0x58) + iVar9 * 4
                              ),&local_168);
                local_48 = 0x6b51a7;
                FUN_004055a4(&local_168,s__tcName_006b5b8c);
                local_48 = 0x6b51b8;
                FUN_00405b74(&local_164,local_168);
                local_48 = 0x6b51d0;
                (**(code **)(**(int **)PTR_DAT_007869a8 + 0x4c))
                          (*(int **)PTR_DAT_007869a8,local_164,&local_160);
                local_144 = local_160;
                local_140 = 0xf;
                local_13c = *(undefined4 *)
                             (*(int *)(*(int *)(local_8 + 0x164) + 0x40 + iVar8 * 0x58) + iVar9 * 4)
                ;
                local_138 = 0;
                local_48 = 0x6b5218;
                FUN_0040e878(s__s__d_006b5b9c,&local_144,1);
                local_44 = (undefined4 **)local_15c;
                local_48 = 0x6b5238;
                uVar4 = FUN_0040565c(*(int *)(local_8 + 0x164) + 0x4c + iVar8 * 0x58,3);
                local_2c = (undefined1 *)CONCAT31((int3)((uint)uVar4 >> 8),DAT_006b5ba4);
                puStack_30 = &local_16c;
                puStack_34 = (undefined4 *)0x6b5261;
                FUN_00413aa4(*(undefined4 *)(*(int *)(local_8 + 0x164) + 0x4c + iVar8 * 0x58),
                             &DAT_006b5bb0,0);
                puStack_34 = (undefined4 *)0x6b527c;
                uVar4 = FUN_00405330(*(int *)(local_8 + 0x164) + 0x4c + iVar8 * 0x58,local_16c);
                puStack_34 = (undefined4 *)CONCAT31((int3)((uint)uVar4 >> 8),DAT_006b5ba4);
                local_38 = &local_170;
                local_3c = (undefined4 *)0x6b52a5;
                FUN_00413aa4(*(undefined4 *)(*(int *)(local_8 + 0x164) + 0x4c + iVar8 * 0x58),
                             &DAT_006b5bc0,0);
                local_3c = (undefined4 *)0x6b52c0;
                FUN_00405330(*(int *)(local_8 + 0x164) + 0x4c + iVar8 * 0x58,local_170);
              }
              iVar1 = *(int *)(*(int *)(*(int *)(local_8 + 0x164) + 0x3c + iVar8 * 0x58) + iVar9 * 4
                              );
              if ((1000 < iVar1) && (iVar1 < 0x3f5)) {
                local_3c = (undefined4 *)0x6b52f8;
                FUN_004055a4(*(int *)(local_8 + 0x164) + 0x4c + iVar8 * 0x58,&DAT_006b5bdc);
              }
              iVar9 = iVar9 + 1;
              iVar6 = iVar6 + -1;
            } while (iVar6 != 0);
          }
          local_3c = (undefined4 *)0x6b530f;
          uVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_spriteData_006b59dc);
          local_3c = (undefined4 *)0x6b531c;
          FUN_005ecadc(uVar4,iVar8,&local_174);
          local_3c = (undefined4 *)0x6b532c;
          iVar6 = (**(code **)(*local_174 + 0x5c))(local_174,u_skillList_006b5b4c);
          iVar6 = *(int *)(iVar6 + 8);
          if (-1 < iVar6 + -1) {
            iVar9 = 0;
            do {
              local_3c = (undefined4 *)0x6b534b;
              uVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_spriteData_006b59dc);
              local_3c = (undefined4 *)0x6b5358;
              FUN_005ecadc(uVar4,iVar8,&local_17c);
              local_3c = (undefined4 *)0x6b5368;
              uVar4 = (**(code **)(*local_17c + 0x5c))(local_17c,u_skillList_006b5b4c);
              local_3c = (undefined4 *)0x6b5375;
              FUN_005ecadc(uVar4,iVar9,&local_178);
              local_3c = (undefined4 *)0x6b5385;
              uVar4 = (**(code **)(*local_178 + 0x34))(local_178,u_skId_006b5be4);
              *(undefined4 *)(*(int *)(*(int *)(local_8 + 0x164) + 0x44 + iVar8 * 0x58) + iVar9 * 4)
                   = uVar4;
              local_3c = (undefined4 *)0x6b53a5;
              uVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_spriteData_006b59dc);
              local_3c = (undefined4 *)0x6b53b2;
              FUN_005ecadc(uVar4,iVar8,&local_184);
              local_3c = (undefined4 *)0x6b53c2;
              uVar4 = (**(code **)(*local_184 + 0x5c))(local_184,u_skillList_006b5b4c);
              local_3c = (undefined4 *)0x6b53cf;
              FUN_005ecadc(uVar4,iVar9,&local_180);
              local_3c = (undefined4 *)0x6b53df;
              uVar4 = (**(code **)(*local_180 + 0x34))(local_180,u_skValue_006b5bf4);
              *(undefined4 *)(*(int *)(*(int *)(local_8 + 0x164) + 0x48 + iVar8 * 0x58) + iVar9 * 4)
                   = uVar4;
              if (*(int *)(*(int *)(local_8 + 0x164) + 0x4c + iVar8 * 0x58) == 0) {
                local_3c = (undefined4 *)0x6b5423;
                FUN_0040d0a8(*(undefined4 *)
                              (*(int *)(*(int *)(local_8 + 0x164) + 0x44 + iVar8 * 0x58) + iVar9 * 4
                              ),&local_190);
                local_3c = (undefined4 *)0x6b5433;
                FUN_004055a4(&local_190,s__tcName_006b5b8c);
                local_3c = (undefined4 *)0x6b5444;
                FUN_00405b74(&local_18c,local_190);
                local_3c = (undefined4 *)0x6b545c;
                (**(code **)(**(int **)PTR_DAT_007869a8 + 0x4c))
                          (*(int **)PTR_DAT_007869a8,local_18c,&local_188);
                local_3c = (undefined4 *)0x6b5477;
                FUN_00405564(*(int *)(local_8 + 0x164) + 0x4c + iVar8 * 0x58,local_188);
              }
              else {
                local_3c = (undefined4 *)0x6b549c;
                FUN_004055e8(&local_198,
                             *(undefined4 *)(*(int *)(local_8 + 0x164) + 0x4c + iVar8 * 0x58),
                             &DAT_006b5bd0);
                local_3c = (undefined4 *)0x6b54ad;
                FUN_00405b74(&local_194,local_198);
                local_3c = &local_194;
                local_40 = (undefined *)0x6b54d2;
                FUN_0040d0a8(*(undefined4 *)
                              (*(int *)(*(int *)(local_8 + 0x164) + 0x44 + iVar8 * 0x58) + iVar9 * 4
                              ),&local_1a4);
                local_40 = (undefined *)0x6b54e2;
                FUN_004055a4(&local_1a4,s__tcName_006b5b8c);
                local_40 = (undefined *)0x6b54f3;
                FUN_00405b74(&local_1a0,local_1a4);
                local_40 = (undefined *)0x6b550b;
                (**(code **)(**(int **)PTR_DAT_007869a8 + 0x4c))
                          (*(int **)PTR_DAT_007869a8,local_1a0,&local_19c);
                puVar2 = local_3c;
                local_3c = (undefined4 *)0x6b5517;
                FUN_00405ba0(puVar2,local_19c);
                local_3c = (undefined4 *)0x6b5532;
                FUN_00405564(*(int *)(local_8 + 0x164) + 0x4c + iVar8 * 0x58,local_194);
              }
              iVar9 = iVar9 + 1;
              iVar6 = iVar6 + -1;
            } while (iVar6 != 0);
          }
          iVar8 = iVar8 + 1;
          iVar7 = iVar7 + -1;
        } while (iVar7 != 0);
      }
      puVar2 = puStack_30;
      *in_FS_OFFSET = (int)local_38;
      puStack_30 = (undefined4 *)0x6b5563;
      puStack_34 = (undefined4 *)0x6b555b;
      FUN_0069f1b8(local_8,local_38,puVar2);
      return;
    }
  } while( true );
}

