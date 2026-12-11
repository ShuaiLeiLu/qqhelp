// rea decompile_all
// name: FUN_00670830
// address: 0x670830
// body: available
// range: 0x670830-0x672eeb inclusive
// range: 0x672ef6-0x672ffd inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x670855 (push 0x672ffe followed by fs-segment stack chaining); handler 0x672ffe lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x670863 (push 0x672eec followed by fs-segment stack chaining); handler 0x672eec lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x006710e6) */

void FUN_00670830(int param_1)

{
  undefined *puVar1;
  undefined1 *puVar2;
  char cVar3;
  undefined4 uVar4;
  uint uVar5;
  int iVar6;
  int extraout_EDX;
  undefined4 unaff_EBX;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  bool bVar7;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined1 *local_2c;
  undefined1 *local_28;
  undefined4 local_24;
  undefined1 *local_20;
  undefined4 local_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  puVar1 = PTR_DAT_00786530;
  local_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_28 = (undefined1 *)((int)register0x00000010 + -4);
  iVar6 = 0x10;
  do {
    local_8 = 0;
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  local_20 = &LAB_00672ffe;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_2c = &LAB_00672eec;
  local_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_30;
  local_34 = 0x67086d;
  FUN_00668d10(param_1);
  local_34 = 0x67087c;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_RefreshMyFarm_00673014);
  local_34 = 0x67088c;
  (**(code **)(**(int **)(param_1 + 0x4e8) + 0xcc))(*(int **)(param_1 + 0x4e8),uVar4);
  local_34 = 0x67089b;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_RefreshMyFarmNum_00673034);
  local_34 = 0x6708a8;
  FUN_00663464(*(undefined4 *)(param_1 + 0x4ec),uVar4);
  local_34 = 0x6708b7;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_NOHarvestEdt_0067305c);
  local_34 = 0x6708c4;
  FUN_00663464(*(undefined4 *)(param_1 + 0x57c),uVar4);
  local_34 = 0x6708d3;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoNCFreshExp_0067307c);
  local_34 = 0x6708e3;
  (**(code **)(**(int **)(param_1 + 0x564) + 0xcc))(*(int **)(param_1 + 0x564),uVar4);
  local_34 = 0x6708f2;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoNCFreshExpOnly_006730a0);
  local_34 = 0x670902;
  (**(code **)(**(int **)(param_1 + 0x560) + 0xcc))(*(int **)(param_1 + 0x560),uVar4);
  local_34 = 0x670911;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_NOHarvest_006730cc);
  local_34 = 0x670921;
  (**(code **)(**(int **)(param_1 + 0x578) + 0xcc))(*(int **)(param_1 + 0x578),uVar4);
  local_34 = 0x670930;
  uVar5 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_NCLoginSign_006730e4);
  local_34 = 0x670943;
  (**(code **)(**(int **)(param_1 + 0x550) + 0xcc))(*(int **)(param_1 + 0x550),uVar5 ^ 1);
  local_34 = 0x670952;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_UseDQTool_00673100);
  local_34 = 0x670962;
  (**(code **)(**(int **)(param_1 + 0x708) + 0xcc))(*(int **)(param_1 + 0x708),uVar4);
  local_34 = 0x670971;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_UseDQFishTool_00673118);
  local_34 = 0x670981;
  (**(code **)(**(int **)(param_1 + 0x70c) + 0xcc))(*(int **)(param_1 + 0x70c),uVar4);
  local_34 = 0x670990;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoToolCmb_00673138);
  local_34 = 0x6709a0;
  (**(code **)(**(int **)(param_1 + 0x6fc) + 0xd0))(*(int **)(param_1 + 0x6fc),uVar4);
  local_34 = 0x6709af;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoFishToolCmb_00673154);
  local_34 = 0x6709bf;
  (**(code **)(**(int **)(param_1 + 0x704) + 0xd0))(*(int **)(param_1 + 0x704),uVar4);
  local_34 = 0x6709ce;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MyHelp_00673178);
  local_34 = 0x6709de;
  (**(code **)(**(int **)(param_1 + 0x4f0) + 0xcc))(*(int **)(param_1 + 0x4f0),uVar4);
  local_34 = 0x6709ed;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_OpenLand_0067318c);
  local_34 = 0x6709fd;
  (**(code **)(**(int **)(param_1 + 0x4f4) + 0xcc))(*(int **)(param_1 + 0x4f4),uVar4);
  local_34 = 0x670a0c;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_OpenRedLand_006731a4);
  local_34 = 0x670a1c;
  (**(code **)(**(int **)(param_1 + 0x4f8) + 0xcc))(*(int **)(param_1 + 0x4f8),uVar4);
  local_34 = 0x670a2b;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_OpenBlackLand_006731c0);
  local_34 = 0x670a3b;
  (**(code **)(**(int **)(param_1 + 0x4fc) + 0xcc))(*(int **)(param_1 + 0x4fc),uVar4);
  local_34 = 0x670a4a;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_OpenGlodLand_006731e0);
  local_34 = 0x670a5a;
  (**(code **)(**(int **)(param_1 + 0x500) + 0xcc))(*(int **)(param_1 + 0x500),uVar4);
  local_34 = 0x670a69;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_OpenPurpleLand_00673200);
  local_34 = 0x670a79;
  (**(code **)(**(int **)(param_1 + 0x504) + 0xcc))(*(int **)(param_1 + 0x504),uVar4);
  local_34 = 0x670a88;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_OpenBlueLand_00673224);
  local_34 = 0x670a98;
  (**(code **)(**(int **)(param_1 + 0x644) + 0xcc))(*(int **)(param_1 + 0x644),uVar4);
  local_34 = 0x670aa7;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_OpenBlackGoldLand_00673244);
  local_34 = 0x670ab7;
  (**(code **)(**(int **)(param_1 + 0x844) + 0xcc))(*(int **)(param_1 + 0x844),uVar4);
  local_34 = 0x670ac6;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_OpenVIPLand_0067326c);
  local_34 = 0x670ad6;
  (**(code **)(**(int **)(param_1 + 0xa08) + 0xcc))(*(int **)(param_1 + 0xa08),uVar4);
  local_34 = 0x670ae5;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_NOMakeWish_00673288);
  local_34 = 0x670af5;
  (**(code **)(**(int **)(param_1 + 0x514) + 0xcc))(*(int **)(param_1 + 0x514),uVar4);
  local_34 = 0x670b04;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_WishPoolEdt_006732a4);
  local_34 = 0x670b14;
  (**(code **)(**(int **)(param_1 + 0x660) + 0xd0))(*(int **)(param_1 + 0x660),uVar4);
  local_34 = 0x670b23;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_NOAllStars_006732c0);
  local_34 = 0x670b33;
  (**(code **)(**(int **)(param_1 + 0x580) + 0xcc))(*(int **)(param_1 + 0x580),uVar4);
  local_34 = 0x670b42;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoFeedHive_006732dc);
  local_34 = 0x670b52;
  (**(code **)(**(int **)(param_1 + 0x530) + 0xcc))(*(int **)(param_1 + 0x530),uVar4);
  local_34 = 0x670b61;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoSellHoneyBox_006732fc);
  local_34 = 0x670b71;
  (**(code **)(**(int **)(param_1 + 0x664) + 0xd0))(*(int **)(param_1 + 0x664),uVar4);
  local_34 = 0x670b80;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoHiveUpgrade_00673324);
  local_34 = 0x670b90;
  (**(code **)(**(int **)(param_1 + 0x528) + 0xcc))(*(int **)(param_1 + 0x528),uVar4);
  local_34 = 0x670b9f;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoHiveUpgradeEdt_00673348);
  local_34 = 0x670bac;
  FUN_00663464(*(undefined4 *)(param_1 + 0x52c),uVar4);
  local_34 = 0x670bbb;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_NOPayFeed_00673374);
  local_34 = 0x670bcb;
  (**(code **)(**(int **)(param_1 + 0x584) + 0xcc))(*(int **)(param_1 + 0x584),uVar4);
  local_34 = 0x670bda;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_NOPayFeedButFree_0067338c);
  local_34 = 0x670bea;
  (**(code **)(**(int **)(param_1 + 0x590) + 0xcc))(*(int **)(param_1 + 0x590),uVar4);
  local_34 = 0x670bf9;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),&PTR_LAB_006733b4);
  local_34 = 0x670c09;
  (**(code **)(**(int **)(param_1 + 0x51c) + 0xd0))(*(int **)(param_1 + 0x51c),uVar4);
  local_34 = 0x670c18;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoBuy25Tool_006733d0);
  local_34 = 0x670c28;
  (**(code **)(**(int **)(param_1 + 0x544) + 0xcc))(*(int **)(param_1 + 0x544),uVar4);
  local_34 = 0x670c3a;
  (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x4c))
            (*(int **)(*(int *)puVar1 + 4),u_AutoBuy25ToolEdt_006733f0,&local_c);
  local_34 = 0x670c45;
  FUN_00405564(&local_8,local_c);
  local_34 = 0x670c53;
  FUN_0045a1e0(*(undefined4 *)(param_1 + 0x548),local_8);
  local_34 = 0x670c62;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoBuy25FishTool_00673418);
  local_34 = 0x670c72;
  (**(code **)(**(int **)(param_1 + 0x6f0) + 0xcc))(*(int **)(param_1 + 0x6f0),uVar4);
  local_34 = 0x670c84;
  (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x4c))
            (*(int **)(*(int *)puVar1 + 4),u_AutoBuy25FishToolEdt_00673440,
             (int)register0x00000010 + -0x14);
  local_34 = 0x670c8f;
  FUN_00405564((int)register0x00000010 + -0x10,unaff_ESI);
  local_34 = 0x670c9d;
  FUN_0045a1e0(*(undefined4 *)(param_1 + 0x6f4),unaff_EBX);
  local_34 = 0x670cac;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoYearTool_00673470);
  local_34 = 0x670cbc;
  (**(code **)(**(int **)(param_1 + 0x54c) + 0xcc))(*(int **)(param_1 + 0x54c),uVar4);
  local_34 = 0x670ccb;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_BeikeExchangeYouji_00673490);
  local_34 = 0x670cdb;
  (**(code **)(**(int **)(param_1 + 0xa3c) + 0xcc))(*(int **)(param_1 + 0xa3c),uVar4);
  local_34 = 0x670cea;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_NOToSelfWish_006734bc);
  local_34 = 0x670cfa;
  (**(code **)(**(int **)(param_1 + 0x520) + 0xcc))(*(int **)(param_1 + 0x520),uVar4);
  local_34 = 0x670d09;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_NOFullBag_006734dc);
  local_34 = 0x670d19;
  (**(code **)(**(int **)(param_1 + 0x66c) + 0xcc))(*(int **)(param_1 + 0x66c),uVar4);
  local_34 = 0x670d28;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoUseFlyTool_006734f4);
  local_34 = 0x670d38;
  (**(code **)(**(int **)(param_1 + 0x53c) + 0xcc))(*(int **)(param_1 + 0x53c),uVar4);
  local_34 = 0x670d47;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoCommit24_00673518);
  local_34 = 0x670d57;
  (**(code **)(**(int **)(param_1 + 0x568) + 0xcc))(*(int **)(param_1 + 0x568),uVar4);
  local_34 = 0x670d66;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoCommit1_00673538);
  local_34 = 0x670d76;
  (**(code **)(**(int **)(param_1 + 0x6b8) + 0xcc))(*(int **)(param_1 + 0x6b8),uVar4);
  local_34 = 0x670d85;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoCommit3_00673554);
  local_34 = 0x670d95;
  (**(code **)(**(int **)(param_1 + 0x6bc) + 0xcc))(*(int **)(param_1 + 0x6bc),uVar4);
  local_34 = 0x670da4;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoCommit5_00673570);
  local_34 = 0x670db4;
  (**(code **)(**(int **)(param_1 + 0x6c0) + 0xcc))(*(int **)(param_1 + 0x6c0),uVar4);
  local_34 = 0x670dc3;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoCommit6_0067358c);
  local_34 = 0x670dd3;
  (**(code **)(**(int **)(param_1 + 0x6c4) + 0xcc))(*(int **)(param_1 + 0x6c4),uVar4);
  local_34 = 0x670de2;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoCommit7_006735a8);
  local_34 = 0x670df2;
  (**(code **)(**(int **)(param_1 + 0x6c8) + 0xcc))(*(int **)(param_1 + 0x6c8),uVar4);
  local_34 = 0x670e01;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoCommit8_006735c4);
  local_34 = 0x670e11;
  (**(code **)(**(int **)(param_1 + 0x6cc) + 0xcc))(*(int **)(param_1 + 0x6cc),uVar4);
  local_34 = 0x670e20;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_NOWorkOrder_006735e0);
  local_34 = 0x670e30;
  (**(code **)(**(int **)(param_1 + 0x56c) + 0xcc))(*(int **)(param_1 + 0x56c),uVar4);
  local_34 = 0x670e3f;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoCommitFlyID_006735fc);
  local_34 = 0x670e4f;
  (**(code **)(**(int **)(param_1 + 0x538) + 0xd0))(*(int **)(param_1 + 0x538),uVar4);
  local_34 = 0x670e5e;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoUseFlyToolEdt_00673620);
  local_34 = 0x670e6e;
  (**(code **)(**(int **)(param_1 + 0x6ac) + 0xd0))(*(int **)(param_1 + 0x6ac),uVar4);
  local_34 = 0x670e7d;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoFreshFlyEdt_00673648);
  local_34 = 0x670e8d;
  (**(code **)(**(int **)(param_1 + 0x6b0) + 0xd0))(*(int **)(param_1 + 0x6b0),uVar4);
  local_34 = 0x670e9c;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_LowLevel_0067366c);
  local_34 = 0x670eac;
  (**(code **)(**(int **)(param_1 + 0x470) + 0xcc))(*(int **)(param_1 + 0x470),uVar4);
  local_34 = 0x670ebe;
  (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x4c))
            (*(int **)(*(int *)puVar1 + 4),u_LowLevelNum_00673684,&local_1c);
  local_34 = 0x670ec9;
  FUN_00405564((int)register0x00000010 + -0x18,local_1c);
  local_34 = 0x670ed7;
  FUN_0045a1e0(*(undefined4 *)(param_1 + 0x474),unaff_EDI);
  local_34 = 0x670ee6;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_FriendHelp_006736a0);
  local_34 = 0x670ef6;
  (**(code **)(**(int **)(param_1 + 0x46c) + 0xcc))(*(int **)(param_1 + 0x46c),uVar4);
  local_34 = 0x670f05;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_ScroungeDelay_006736bc);
  local_34 = 0x670f15;
  (**(code **)(**(int **)(param_1 + 0x478) + 0xcc))(*(int **)(param_1 + 0x478),uVar4);
  local_34 = 0x670f24;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_ScroungeDelayH_006736dc);
  local_34 = 0x670f31;
  FUN_00663464(*(undefined4 *)(param_1 + 0x480),uVar4);
  local_34 = 0x670f40;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_isDog_00673700);
  local_34 = 0x670f50;
  (**(code **)(**(int **)(param_1 + 0x484) + 0xcc))(*(int **)(param_1 + 0x484),uVar4);
  local_34 = 0x670f5f;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_HelpScan_00673710);
  local_34 = 0x670f6f;
  (**(code **)(**(int **)(param_1 + 0x488) + 0xcc))(*(int **)(param_1 + 0x488),uVar4);
  local_34 = 0x670f7e;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_HelpScanNum_00673728);
  local_34 = 0x670f8b;
  FUN_00663464(*(undefined4 *)(param_1 + 0x48c),uVar4);
  local_34 = 0x670f9a;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_NCNoScrounge_00673744);
  local_34 = 0x670faa;
  (**(code **)(**(int **)(param_1 + 0x490) + 0xcc))(*(int **)(param_1 + 0x490),uVar4);
  local_34 = 0x670fb9;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_NoFish_00673764);
  local_34 = 0x670fc9;
  (**(code **)(**(int **)(param_1 + 0x494) + 0xcc))(*(int **)(param_1 + 0x494),uVar4);
  local_34 = 0x670fd8;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),&PTR_DAT_00673778);
  local_34 = 0x670fe8;
  (**(code **)(**(int **)(param_1 + 0x498) + 0xcc))(*(int **)(param_1 + 0x498),uVar4);
  local_34 = 0x670ff7;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_OnlyXianHuang_00673790);
  local_34 = 0x671007;
  (**(code **)(**(int **)(param_1 + 0x4a4) + 0xcc))(*(int **)(param_1 + 0x4a4),uVar4);
  local_34 = 0x671016;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_OnlyTuDiGong_006737b0);
  local_34 = 0x671026;
  (**(code **)(**(int **)(param_1 + 0x4d8) + 0xcc))(*(int **)(param_1 + 0x4d8),uVar4);
  local_34 = 0x671035;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_NoRedLand_006737d0);
  local_34 = 0x671045;
  (**(code **)(**(int **)(param_1 + 0x49c) + 0xcc))(*(int **)(param_1 + 0x49c),uVar4);
  local_34 = 0x671054;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoBad_006737e8);
  local_34 = 0x671064;
  (**(code **)(**(int **)(param_1 + 0x4a0) + 0xcc))(*(int **)(param_1 + 0x4a0),uVar4);
  local_34 = 0x671073;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_NOWish_006737fc);
  local_34 = 0x671083;
  (**(code **)(**(int **)(param_1 + 0x4a8) + 0xcc))(*(int **)(param_1 + 0x4a8),uVar4);
  local_34 = 0x671092;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoExchangeDQ_00673810);
  local_34 = 0x6710a2;
  (**(code **)(**(int **)(param_1 + 0x554) + 0xcc))(*(int **)(param_1 + 0x554),uVar4);
  local_34 = 0x6710b4;
  (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x4c))
            (*(int **)(*(int *)puVar1 + 4),u_AutoExchangeDQEdt_00673834,&local_24);
  local_34 = 0x6710bf;
  FUN_00405564(&local_20,local_24);
  local_34 = 0x6710cd;
  FUN_0045a1e0(*(undefined4 *)(param_1 + 0x558),local_20);
  local_34 = 0x6710dc;
  (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
            (*(int **)(*(int *)puVar1 + 4),u_AutoExchangeDQBox_0067385c);
  if ((extraout_EDX != 0) && (extraout_EDX < 0)) {
    local_34 = 0;
    local_38 = 0;
    local_3c = 0x6710fd;
    (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x38))
              (*(int **)(*(int *)puVar1 + 4),u_AutoExchangeDQBox_0067385c);
  }
  local_34 = 0x67110c;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoExchangeDQBox_0067385c);
  local_34 = 0x67111c;
  (**(code **)(**(int **)(param_1 + 0x55c) + 0xd0))(*(int **)(param_1 + 0x55c),uVar4);
  local_34 = 0x67112b;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_NOWish_006737fc);
  local_34 = 0x67113b;
  (**(code **)(**(int **)(param_1 + 0x4a8) + 0xcc))(*(int **)(param_1 + 0x4a8),uVar4);
  local_34 = 0x67114a;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_NOStealByValue_00673884);
  local_34 = 0x67115a;
  (**(code **)(**(int **)(param_1 + 0x4ac) + 0xcc))(*(int **)(param_1 + 0x4ac),uVar4);
  local_34 = 0x67116c;
  (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x4c))
            (*(int **)(*(int *)puVar1 + 4),u_NOStealByValueEdt_006738a8,&local_2c);
  local_34 = 0x671177;
  FUN_00405564(&local_28,local_2c);
  local_34 = 0x671185;
  FUN_0045a1e0(*(undefined4 *)(param_1 + 0x4b0),local_28);
  local_34 = 0x671194;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AlwaysGrass_006738d0);
  local_34 = 0x6711a4;
  (**(code **)(**(int **)(param_1 + 0x4b4) + 0xcc))(*(int **)(param_1 + 0x4b4),uVar4);
  local_34 = 0x6711b3;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AlwaysDQ_006738ec);
  local_34 = 0x6711c3;
  (**(code **)(**(int **)(param_1 + 0x6d8) + 0xcc))(*(int **)(param_1 + 0x6d8),uVar4);
  local_34 = 0x6711d2;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_Always20_00673904);
  local_34 = 0x6711e2;
  (**(code **)(**(int **)(param_1 + 0x58c) + 0xcc))(*(int **)(param_1 + 0x58c),uVar4);
  local_34 = 0x6711f1;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_OnlyDQFish_0067391c);
  local_34 = 0x671201;
  (**(code **)(**(int **)(param_1 + 0x5a8) + 0xcc))(*(int **)(param_1 + 0x5a8),uVar4);
  local_34 = 0x671210;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoAcceptFriends_00673938);
  local_34 = 0x671220;
  (**(code **)(**(int **)(param_1 + 0x82c) + 0xcc))(*(int **)(param_1 + 0x82c),uVar4);
  local_34 = 0x67122f;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoDelFriends_Active_00673960);
  local_34 = 0x67123f;
  (**(code **)(**(int **)(param_1 + 0x824) + 0xd0))(*(int **)(param_1 + 0x824),uVar4);
  local_34 = 0x67124e;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoAcceptFamily_00673990);
  local_34 = 0x67125e;
  (**(code **)(**(int **)(param_1 + 0x740) + 0xcc))(*(int **)(param_1 + 0x740),uVar4);
  local_34 = 0x67126d;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoFamilySignJS_006739b8);
  local_34 = 0x67127d;
  (**(code **)(**(int **)(param_1 + 0x74c) + 0xcc))(*(int **)(param_1 + 0x74c),uVar4);
  local_34 = 0x67128c;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoOutFamily_006739e0);
  local_34 = 0x67129c;
  (**(code **)(**(int **)(param_1 + 0x744) + 0xcc))(*(int **)(param_1 + 0x744),uVar4);
  if (*(int *)(*(int *)PTR_DAT_0078692c + 0x5d0) < 4) {
    local_34 = 0x6712b9;
    (**(code **)(**(int **)(param_1 + 0x740) + 100))(*(int **)(param_1 + 0x740),1);
    local_34 = 0x6712c6;
    (**(code **)(**(int **)(param_1 + 0x744) + 100))(*(int **)(param_1 + 0x744),1);
  }
  else {
    local_34 = 0x6712d5;
    (**(code **)(**(int **)(param_1 + 0x740) + 100))(*(int **)(param_1 + 0x740),0);
    local_34 = 0x6712e2;
    (**(code **)(**(int **)(param_1 + 0x744) + 100))(*(int **)(param_1 + 0x744),0);
  }
  local_34 = 0x6712f1;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoJoinFamily_00673a00);
  local_34 = 0x671301;
  (**(code **)(**(int **)(param_1 + 0x738) + 0xcc))(*(int **)(param_1 + 0x738),uVar4);
  local_34 = 0x671310;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_JZExchange_00673a24);
  local_34 = 0x671320;
  (**(code **)(**(int **)(param_1 + 0x730) + 0xcc))(*(int **)(param_1 + 0x730),uVar4);
  local_34 = 0x67132f;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_JZExchangeCmb_00673a40);
  local_34 = 0x67133f;
  (**(code **)(**(int **)(param_1 + 0x734) + 0xd0))(*(int **)(param_1 + 0x734),uVar4);
  local_34 = 0x67134e;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_HMJ_00673a60);
  local_34 = 0x67135e;
  (**(code **)(**(int **)(param_1 + 0x8c0) + 0xcc))(*(int **)(param_1 + 0x8c0),uVar4);
  local_34 = 0x67136d;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_KJD_00673a78);
  local_34 = 0x67137d;
  (**(code **)(**(int **)(param_1 + 0x8c4) + 0xcc))(*(int **)(param_1 + 0x8c4),uVar4);
  local_34 = 0x67138c;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_XXS_00673a90);
  local_34 = 0x67139c;
  (**(code **)(**(int **)(param_1 + 0x8c8) + 0xcc))(*(int **)(param_1 + 0x8c8),uVar4);
  local_34 = 0x6713ab;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_ZQ_00673aa8);
  local_34 = 0x6713bb;
  (**(code **)(**(int **)(param_1 + 0x8cc) + 0xcc))(*(int **)(param_1 + 0x8cc),uVar4);
  local_34 = 0x6713ca;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_QL_00673ac0);
  local_34 = 0x6713da;
  (**(code **)(**(int **)(param_1 + 0x8e0) + 0xcc))(*(int **)(param_1 + 0x8e0),uVar4);
  local_34 = 0x6713e9;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_BH_00673ad8);
  local_34 = 0x6713f9;
  (**(code **)(**(int **)(param_1 + 0x8e4) + 0xcc))(*(int **)(param_1 + 0x8e4),uVar4);
  local_34 = 0x671408;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_XW_00673af0);
  local_34 = 0x671418;
  (**(code **)(**(int **)(param_1 + 0x8e8) + 0xcc))(*(int **)(param_1 + 0x8e8),uVar4);
  local_34 = 0x671427;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_SDZZ_00673b08);
  local_34 = 0x671437;
  (**(code **)(**(int **)(param_1 + 0x8d0) + 0xcc))(*(int **)(param_1 + 0x8d0),uVar4);
  local_34 = 0x671446;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_SHLJS_00673b24);
  local_34 = 0x671456;
  (**(code **)(**(int **)(param_1 + 0x8d4) + 0xcc))(*(int **)(param_1 + 0x8d4),uVar4);
  local_34 = 0x671465;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_SHLBS_00673b40);
  local_34 = 0x671475;
  (**(code **)(**(int **)(param_1 + 0x8d8) + 0xcc))(*(int **)(param_1 + 0x8d8),uVar4);
  local_34 = 0x671484;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_SHHJS_00673b5c);
  local_34 = 0x671494;
  (**(code **)(**(int **)(param_1 + 0x8dc) + 0xcc))(*(int **)(param_1 + 0x8dc),uVar4);
  local_34 = 0x6714a3;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_JLZSCJ_00673b78);
  local_34 = 0x6714b3;
  (**(code **)(**(int **)(param_1 + 0x904) + 0xcc))(*(int **)(param_1 + 0x904),uVar4);
  local_34 = 0x6714c2;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_JLZSHJ_00673b98);
  local_34 = 0x6714d2;
  (**(code **)(**(int **)(param_1 + 0x900) + 0xcc))(*(int **)(param_1 + 0x900),uVar4);
  local_34 = 0x6714e1;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_JLZSJZ_00673bb8);
  local_34 = 0x6714f1;
  (**(code **)(**(int **)(param_1 + 0x8ec) + 0xcc))(*(int **)(param_1 + 0x8ec),uVar4);
  local_34 = 0x671500;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_JLZSSP_00673bd8);
  local_34 = 0x671510;
  (**(code **)(**(int **)(param_1 + 0x8f0) + 0xcc))(*(int **)(param_1 + 0x8f0),uVar4);
  local_34 = 0x67151f;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_JLKZF_00673bf8);
  local_34 = 0x67152f;
  (**(code **)(**(int **)(param_1 + 0x8f4) + 0xcc))(*(int **)(param_1 + 0x8f4),uVar4);
  local_34 = 0x67153e;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_JLKZRJ_00673c14);
  local_34 = 0x67154e;
  (**(code **)(**(int **)(param_1 + 0x8f8) + 0xcc))(*(int **)(param_1 + 0x8f8),uVar4);
  local_34 = 0x67155d;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_JLKZJZ_00673c34);
  local_34 = 0x67156d;
  (**(code **)(**(int **)(param_1 + 0x8fc) + 0xcc))(*(int **)(param_1 + 0x8fc),uVar4);
  local_34 = 0x67157c;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_SSZSHJ_00673c54);
  local_34 = 0x67158c;
  (**(code **)(**(int **)(param_1 + 0x938) + 0xcc))(*(int **)(param_1 + 0x938),uVar4);
  local_34 = 0x67159b;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_SSZSJZ_00673c74);
  local_34 = 0x6715ab;
  (**(code **)(**(int **)(param_1 + 0x908) + 0xcc))(*(int **)(param_1 + 0x908),uVar4);
  local_34 = 0x6715ba;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_SSZSSP_00673c94);
  local_34 = 0x6715ca;
  (**(code **)(**(int **)(param_1 + 0x918) + 0xcc))(*(int **)(param_1 + 0x918),uVar4);
  local_34 = 0x6715d9;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_SSKZF_00673cb4);
  local_34 = 0x6715e9;
  (**(code **)(**(int **)(param_1 + 0x91c) + 0xcc))(*(int **)(param_1 + 0x91c),uVar4);
  local_34 = 0x6715f8;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_SSKZRJ_00673cd0);
  local_34 = 0x671608;
  (**(code **)(**(int **)(param_1 + 0x90c) + 0xcc))(*(int **)(param_1 + 0x90c),uVar4);
  local_34 = 0x671617;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_SSKZJZ_00673cf0);
  local_34 = 0x671627;
  (**(code **)(**(int **)(param_1 + 0x920) + 0xcc))(*(int **)(param_1 + 0x920),uVar4);
  local_34 = 0x671636;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_SSKZSP_00673d10);
  local_34 = 0x671646;
  (**(code **)(**(int **)(param_1 + 0x924) + 0xcc))(*(int **)(param_1 + 0x924),uVar4);
  local_34 = 0x671655;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_GJBJSP_00673d30);
  local_34 = 0x671665;
  (**(code **)(**(int **)(param_1 + 0x910) + 0xcc))(*(int **)(param_1 + 0x910),uVar4);
  local_34 = 0x671674;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_GJSBSP_00673d50);
  local_34 = 0x671684;
  (**(code **)(**(int **)(param_1 + 0x928) + 0xcc))(*(int **)(param_1 + 0x928),uVar4);
  local_34 = 0x671693;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_GJXXSP_00673d70);
  local_34 = 0x6716a3;
  (**(code **)(**(int **)(param_1 + 0x92c) + 0xcc))(*(int **)(param_1 + 0x92c),uVar4);
  local_34 = 0x6716b2;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_GJFYSP_00673d90);
  local_34 = 0x6716c2;
  (**(code **)(**(int **)(param_1 + 0x914) + 0xcc))(*(int **)(param_1 + 0x914),uVar4);
  local_34 = 0x6716d1;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_TJBJSP_00673db0);
  local_34 = 0x6716e1;
  (**(code **)(**(int **)(param_1 + 0x930) + 0xcc))(*(int **)(param_1 + 0x930),uVar4);
  local_34 = 0x6716f0;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_TJSBSP_00673dd0);
  local_34 = 0x671700;
  (**(code **)(**(int **)(param_1 + 0x934) + 0xcc))(*(int **)(param_1 + 0x934),uVar4);
  local_34 = 0x67170f;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_TJXXSP_00673df0);
  local_34 = 0x67171f;
  (**(code **)(**(int **)(param_1 + 0x93c) + 0xcc))(*(int **)(param_1 + 0x93c),uVar4);
  local_34 = 0x67172e;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_TJFYSP_00673e10);
  local_34 = 0x67173e;
  (**(code **)(**(int **)(param_1 + 0x944) + 0xcc))(*(int **)(param_1 + 0x944),uVar4);
  local_34 = 0x67174d;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_GJQLSP_00673e30);
  local_34 = 0x67175d;
  (**(code **)(**(int **)(param_1 + 0x948) + 0xcc))(*(int **)(param_1 + 0x948),uVar4);
  local_34 = 0x67176c;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_TJQLSP_00673e50);
  local_34 = 0x67177c;
  (**(code **)(**(int **)(param_1 + 0x940) + 0xcc))(*(int **)(param_1 + 0x940),uVar4);
  local_34 = 0x67178b;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_XCMP_00673e70);
  local_34 = 0x67179b;
  (**(code **)(**(int **)(param_1 + 0x954) + 0xcc))(*(int **)(param_1 + 0x954),uVar4);
  local_34 = 0x6717aa;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_SSJH_00673e8c);
  local_34 = 0x6717ba;
  (**(code **)(**(int **)(param_1 + 0x958) + 0xcc))(*(int **)(param_1 + 0x958),uVar4);
  local_34 = 0x6717c9;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_TMZZ_00673ea8);
  local_34 = 0x6717d9;
  (**(code **)(**(int **)(param_1 + 0x964) + 0xcc))(*(int **)(param_1 + 0x964),uVar4);
  local_34 = 0x6717e8;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_TJTLZZ_00673ec4);
  local_34 = 0x6717f8;
  (**(code **)(**(int **)(param_1 + 0x95c) + 0xcc))(*(int **)(param_1 + 0x95c),uVar4);
  local_34 = 0x671807;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_TJJYZZ_00673ee4);
  local_34 = 0x671817;
  (**(code **)(**(int **)(param_1 + 0x960) + 0xcc))(*(int **)(param_1 + 0x960),uVar4);
  local_34 = 0x671826;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_JLKZSP_00673f04);
  local_34 = 0x671836;
  (**(code **)(**(int **)(param_1 + 0x94c) + 0xcc))(*(int **)(param_1 + 0x94c),uVar4);
  local_34 = 0x671845;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_SSZSCJ_00673f24);
  local_34 = 0x671855;
  (**(code **)(**(int **)(param_1 + 0x950) + 0xcc))(*(int **)(param_1 + 0x950),uVar4);
  local_34 = 0x671864;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_PTWCD_00673f44);
  local_34 = 0x671874;
  (**(code **)(**(int **)(param_1 + 0x978) + 0xcc))(*(int **)(param_1 + 0x978),uVar4);
  local_34 = 0x671883;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_GJWCD_00673f60);
  local_34 = 0x671893;
  (**(code **)(**(int **)(param_1 + 0x97c) + 0xcc))(*(int **)(param_1 + 0x97c),uVar4);
  local_34 = 0x6718a2;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MP_XB_TJWCD_00673f7c);
  local_34 = 0x6718b2;
  (**(code **)(**(int **)(param_1 + 0x980) + 0xcc))(*(int **)(param_1 + 0x980),uVar4);
  local_34 = 0x6718c1;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_QTAuto_00673f98);
  local_34 = 0x6718d1;
  (**(code **)(**(int **)(param_1 + 0x7a0) + 0xcc))(*(int **)(param_1 + 0x7a0),uVar4);
  local_34 = 0x6718e0;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_QTAutoOil_00673fac);
  local_34 = 0x6718f0;
  (**(code **)(**(int **)(param_1 + 0x7a4) + 0xcc))(*(int **)(param_1 + 0x7a4),uVar4);
  local_34 = 0x6718ff;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_QTAutoGo_00673fc4);
  local_34 = 0x67190f;
  (**(code **)(**(int **)(param_1 + 0x7a8) + 0xcc))(*(int **)(param_1 + 0x7a8),uVar4);
  local_34 = 0x67191e;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_QTAutoOrder_00673fdc);
  local_34 = 0x67192e;
  (**(code **)(**(int **)(param_1 + 0x7b0) + 0xcc))(*(int **)(param_1 + 0x7b0),uVar4);
  local_34 = 0x67193d;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_QTAutoOrder_Much_00673ff8);
  local_34 = 0x67194d;
  (**(code **)(**(int **)(param_1 + 0x84c) + 0xcc))(*(int **)(param_1 + 0x84c),uVar4);
  local_34 = 0x67195c;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_QTAutoUnlockQT_00674020);
  local_34 = 0x67196c;
  (**(code **)(**(int **)(param_1 + 0x7b4) + 0xcc))(*(int **)(param_1 + 0x7b4),uVar4);
  local_34 = 0x67197b;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_QTAutoUnlockOrder_00674044);
  local_34 = 0x67198b;
  (**(code **)(**(int **)(param_1 + 0x7b8) + 0xcc))(*(int **)(param_1 + 0x7b8),uVar4);
  local_34 = 0x67199a;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_QTAutoLevelUpDeep_0067406c);
  local_34 = 0x6719aa;
  (**(code **)(**(int **)(param_1 + 0x804) + 0xcc))(*(int **)(param_1 + 0x804),uVar4);
  local_34 = 0x6719b9;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_QTAutoOrderLow_00674094);
  local_34 = 0x6719c6;
  FUN_00663464(*(undefined4 *)(param_1 + 0x800),uVar4);
  local_34 = 0x6719d5;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_QTAutoLevelUpToDeep_006740b8);
  local_34 = 0x6719e2;
  FUN_00663464(*(undefined4 *)(param_1 + 0x80c),uVar4);
  local_34 = 0x6719f1;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_QTAutoLevelUpNumb_006740e4);
  local_34 = 0x6719fe;
  FUN_00663464(*(undefined4 *)(param_1 + 0x808),uVar4);
  local_34 = 0x671a0d;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_QTBanNumb_0067410c);
  local_34 = 0x671a1d;
  (**(code **)(**(int **)(param_1 + 0x814) + 0xcc))(*(int **)(param_1 + 0x814),uVar4);
  local_34 = 0x671a2f;
  (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x4c))
            (*(int **)(*(int *)puVar1 + 4),u_QTBanNumbEdt_00674124,&local_34);
  uVar4 = local_34;
  local_34 = 0x671a3a;
  FUN_00405564(&local_30,uVar4);
  local_34 = 0x671a48;
  FUN_0045a1e0(*(undefined4 *)(param_1 + 0x810),local_30);
  local_34 = 0x671a57;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_QTExchange_CJLJ_00674144);
  local_34 = 0x671a67;
  (**(code **)(**(int **)(param_1 + 0x7c0) + 0xcc))(*(int **)(param_1 + 0x7c0),uVar4);
  local_34 = 0x671a76;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_QTExchange_ZJLJ_00674168);
  local_34 = 0x671a86;
  (**(code **)(**(int **)(param_1 + 0x7c4) + 0xcc))(*(int **)(param_1 + 0x7c4),uVar4);
  local_34 = 0x671a95;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_QTExchange_GJLJ_0067418c);
  local_34 = 0x671aa5;
  (**(code **)(**(int **)(param_1 + 0x7c8) + 0xcc))(*(int **)(param_1 + 0x7c8),uVar4);
  local_34 = 0x671ab4;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_QTExchange_TJLJ_006741b0);
  local_34 = 0x671ac4;
  (**(code **)(**(int **)(param_1 + 0x7cc) + 0xcc))(*(int **)(param_1 + 0x7cc),uVar4);
  local_34 = 0x671ad3;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_QTExchange_White_006741d4);
  local_34 = 0x671ae3;
  (**(code **)(**(int **)(param_1 + 0x7e0) + 0xcc))(*(int **)(param_1 + 0x7e0),uVar4);
  local_34 = 0x671af2;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_QTExchange_Yellow_006741fc);
  local_34 = 0x671b02;
  (**(code **)(**(int **)(param_1 + 0x7e4) + 0xcc))(*(int **)(param_1 + 0x7e4),uVar4);
  local_34 = 0x671b11;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_QTExchange_Red_00674224);
  local_34 = 0x671b21;
  (**(code **)(**(int **)(param_1 + 0x7e8) + 0xcc))(*(int **)(param_1 + 0x7e8),uVar4);
  local_34 = 0x671b30;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_QTExchange_DYSP_00674248);
  local_34 = 0x671b40;
  (**(code **)(**(int **)(param_1 + 2000) + 0xcc))(*(int **)(param_1 + 2000),uVar4);
  local_34 = 0x671b4f;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_QTExchange_JSSP_0067426c);
  local_34 = 0x671b5f;
  (**(code **)(**(int **)(param_1 + 0x7d4) + 0xcc))(*(int **)(param_1 + 0x7d4),uVar4);
  local_34 = 0x671b6e;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_QTExchange_TSSP_00674290);
  local_34 = 0x671b7e;
  (**(code **)(**(int **)(param_1 + 0x7d8) + 0xcc))(*(int **)(param_1 + 0x7d8),uVar4);
  local_34 = 0x671b8d;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_QTExchange_JNSP_006742b4);
  local_34 = 0x671b9d;
  (**(code **)(**(int **)(param_1 + 0x7dc) + 0xcc))(*(int **)(param_1 + 0x7dc),uVar4);
  local_34 = 0x671bac;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_QTExchange_LDSP_006742d8);
  local_34 = 0x671bbc;
  (**(code **)(**(int **)(param_1 + 0x7fc) + 0xcc))(*(int **)(param_1 + 0x7fc),uVar4);
  local_34 = 0x671bcb;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_QTExchange_HJS_006742fc);
  local_34 = 0x671bdb;
  (**(code **)(**(int **)(param_1 + 0x7ec) + 0xcc))(*(int **)(param_1 + 0x7ec),uVar4);
  local_34 = 0x671bea;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_QTExchange_LJS_00674320);
  local_34 = 0x671bfa;
  (**(code **)(**(int **)(param_1 + 0x7f0) + 0xcc))(*(int **)(param_1 + 0x7f0),uVar4);
  local_34 = 0x671c09;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_QTExchange_LVJS_00674344);
  local_34 = 0x671c19;
  (**(code **)(**(int **)(param_1 + 0x7f4) + 0xcc))(*(int **)(param_1 + 0x7f4),uVar4);
  local_34 = 0x671c28;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_QTExchange_HUJS_00674368);
  local_34 = 0x671c38;
  (**(code **)(**(int **)(param_1 + 0x7f8) + 0xcc))(*(int **)(param_1 + 0x7f8),uVar4);
  local_34 = 0x671c47;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_QTExchange_3se_0067438c);
  local_34 = 0x671c57;
  (**(code **)(**(int **)(param_1 + 0x850) + 0xcc))(*(int **)(param_1 + 0x850),uVar4);
  local_34 = 0x671c66;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_QTExchange_7se_006743b0);
  local_34 = 0x671c76;
  (**(code **)(**(int **)(param_1 + 0x854) + 0xcc))(*(int **)(param_1 + 0x854),uVar4);
  local_34 = 0x671c85;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_QTExchange_GZJK_006743d4);
  local_34 = 0x671c95;
  (**(code **)(**(int **)(param_1 + 0x858) + 0xcc))(*(int **)(param_1 + 0x858),uVar4);
  local_34 = 0x671ca4;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoFuse_006743f8);
  local_34 = 0x671cb4;
  (**(code **)(**(int **)(param_1 + 0x4c0) + 0xcc))(*(int **)(param_1 + 0x4c0),uVar4);
  local_34 = 0x671cc3;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_FuseMax_00674410);
  local_34 = 0x671cd3;
  (**(code **)(**(int **)(param_1 + 0x4cc) + 0xcc))(*(int **)(param_1 + 0x4cc),uVar4);
  local_34 = 0x671ce2;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_FuseLevelLow_00674424);
  local_34 = 0x671cf2;
  (**(code **)(**(int **)(param_1 + 0x4c8) + 0xcc))(*(int **)(param_1 + 0x4c8),uVar4);
  local_34 = 0x671d01;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_FuseLongGrow_00674444);
  local_34 = 0x671d11;
  (**(code **)(**(int **)(param_1 + 0x4d0) + 0xcc))(*(int **)(param_1 + 0x4d0),uVar4);
  local_34 = 0x671d20;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_FuseSelected_00674464);
  local_34 = 0x671d30;
  (**(code **)(**(int **)(param_1 + 0x4c4) + 0xcc))(*(int **)(param_1 + 0x4c4),uVar4);
  local_34 = 0x671d3f;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_FuseOnlyAllStars_00674484);
  local_34 = 0x671d4f;
  (**(code **)(**(int **)(param_1 + 0x4e0) + 0xcc))(*(int **)(param_1 + 0x4e0),uVar4);
  local_34 = 0x671d5e;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoSaleFuse_006744ac);
  local_34 = 0x671d6e;
  (**(code **)(**(int **)(param_1 + 0x63c) + 0xcc))(*(int **)(param_1 + 0x63c),uVar4);
  local_34 = 0x671d7d;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoSaleFuseEdt_006744cc);
  local_34 = 0x671d8a;
  FUN_00663464(*(undefined4 *)(param_1 + 0x640),uVar4);
  local_34 = 0x671d99;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoSaleNPC_006744f0);
  local_34 = 0x671da9;
  (**(code **)(**(int **)(param_1 + 0x5b0) + 0xcc))(*(int **)(param_1 + 0x5b0),uVar4);
  local_34 = 0x671db8;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_XTNOFull_0067450c);
  local_34 = 0x671dc8;
  (**(code **)(**(int **)(param_1 + 0x5b8) + 0xcc))(*(int **)(param_1 + 0x5b8),uVar4);
  local_34 = 0x671dd7;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoSaleNPCEdt_00674524);
  local_34 = 0x671de7;
  (**(code **)(**(int **)(param_1 + 0x5b4) + 0xd0))(*(int **)(param_1 + 0x5b4),uVar4);
  local_34 = 0x671df6;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_FriendType_00674548);
  local_34 = 0x671e06;
  (**(code **)(**(int **)(param_1 + 0x5fc) + 0xd0))(*(int **)(param_1 + 0x5fc),uVar4);
  local_34 = 0x671e15;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_BuyFriMoneyType_00674564);
  local_34 = 0x671e25;
  (**(code **)(**(int **)(param_1 + 0x608) + 0xd0))(*(int **)(param_1 + 0x608),uVar4);
  local_34 = 0x671e34;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_BuyFriCropType_00674588);
  local_34 = 0x671e44;
  (**(code **)(**(int **)(param_1 + 0x614) + 0xd0))(*(int **)(param_1 + 0x614),uVar4);
  local_34 = 0x671e56;
  (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x4c))
            (*(int **)(*(int *)puVar1 + 4),u_XTQQNumEdt_006745ac,&local_3c);
  local_34 = 0x671e61;
  FUN_00405564(&local_38,local_3c);
  local_34 = 0x671e6f;
  FUN_0045a1e0(*(undefined4 *)(param_1 + 0x600),local_38);
  local_34 = 0x671e7e;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_BuyFromFri_006745c8);
  local_34 = 0x671e8e;
  (**(code **)(**(int **)(param_1 + 0x5f8) + 0xcc))(*(int **)(param_1 + 0x5f8),uVar4);
  local_34 = 0x671e9d;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_BuyADMoneyType_006745e4);
  local_34 = 0x671ead;
  (**(code **)(**(int **)(param_1 + 0x61c) + 0xd0))(*(int **)(param_1 + 0x61c),uVar4);
  local_34 = 0x671ebc;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_BuyFromAD_00674608);
  local_34 = 0x671ecc;
  (**(code **)(**(int **)(param_1 + 0x620) + 0xcc))(*(int **)(param_1 + 0x620),uVar4);
  local_34 = 0x671edb;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_XTBuyOrder_00674620);
  local_34 = 0x671eeb;
  (**(code **)(**(int **)(param_1 + 0x624) + 0xcc))(*(int **)(param_1 + 0x624),uVar4);
  local_34 = 0x671efa;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_XTBuyWork_0067463c);
  local_34 = 0x671f0a;
  (**(code **)(**(int **)(param_1 + 0x628) + 0xcc))(*(int **)(param_1 + 0x628),uVar4);
  local_34 = 0x671f19;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_XTBuyLeast_00674654);
  local_34 = 0x671f29;
  (**(code **)(**(int **)(param_1 + 0x634) + 0xcc))(*(int **)(param_1 + 0x634),uVar4);
  local_34 = 0x671f38;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoBuyFish_00674670);
  local_34 = 0x671f48;
  (**(code **)(**(int **)(param_1 + 0x380) + 0xcc))(*(int **)(param_1 + 0x380),uVar4);
  local_34 = 0x671f57;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_FishBag_0067468c);
  local_34 = 0x671f67;
  (**(code **)(**(int **)(param_1 + 0x388) + 0xcc))(*(int **)(param_1 + 0x388),uVar4);
  local_34 = 0x671f76;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_NOHarvestFish_006746a0);
  local_34 = 0x671f86;
  (**(code **)(**(int **)(param_1 + 0x5bc) + 0xcc))(*(int **)(param_1 + 0x5bc),uVar4);
  local_34 = 0x671f95;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoMussles_006746c0);
  local_34 = 0x671fa5;
  (**(code **)(**(int **)(param_1 + 0x654) + 0xcc))(*(int **)(param_1 + 0x654),uVar4);
  local_34 = 0x671fb4;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoExchangeMussle_006746dc);
  local_34 = 0x671fc4;
  (**(code **)(**(int **)(param_1 + 0x658) + 0xcc))(*(int **)(param_1 + 0x658),uVar4);
  local_34 = 0x671fd3;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoExchangeMussleEdt_00674708);
  local_34 = 0x671fe3;
  (**(code **)(**(int **)(param_1 + 0x65c) + 0xd0))(*(int **)(param_1 + 0x65c),uVar4);
  local_34 = 0x671ff2;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_TopMoneyFish_00674738);
  local_34 = 0x672002;
  (**(code **)(**(int **)(param_1 + 0x598) + 0xcc))(*(int **)(param_1 + 0x598),uVar4);
  local_34 = 0x672011;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_TopDQFish_00674758);
  local_34 = 0x672021;
  (**(code **)(**(int **)(param_1 + 0x594) + 0xcc))(*(int **)(param_1 + 0x594),uVar4);
  local_34 = 0x672030;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_SelectedFish_00674770);
  local_34 = 0x672040;
  (**(code **)(**(int **)(param_1 + 0x59c) + 0xcc))(*(int **)(param_1 + 0x59c),uVar4);
  local_34 = 0x67204f;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MustDouble_00674790);
  local_34 = 0x67205f;
  (**(code **)(**(int **)(param_1 + 0x5a0) + 0xcc))(*(int **)(param_1 + 0x5a0),uVar4);
  local_34 = 0x67206e;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_LevelUpPool_006747ac);
  local_34 = 0x67207e;
  (**(code **)(**(int **)(param_1 + 0x5a4) + 0xcc))(*(int **)(param_1 + 0x5a4),uVar4);
  local_34 = 0x67208d;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoWorkUpgrade_006747c8);
  local_34 = 0x67209d;
  (**(code **)(**(int **)(param_1 + 0x42c) + 0xcc))(*(int **)(param_1 + 0x42c),uVar4);
  local_34 = 0x6720af;
  (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x4c))
            (*(int **)(*(int *)puVar1 + 4),u_AutoWorkUpgradeEdt_006747ec,&local_44);
  local_34 = 0x6720ba;
  FUN_00405564(&local_40,local_44);
  local_34 = 0x6720c8;
  FUN_0045a1e0(*(undefined4 *)(param_1 + 0x430),local_40);
  local_34 = 0x6720d7;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoWorkRecipe_00674818);
  local_34 = 0x6720e7;
  (**(code **)(**(int **)(param_1 + 0x434) + 0xcc))(*(int **)(param_1 + 0x434),uVar4);
  local_34 = 0x6720f6;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoWorkRecipeEdt_0067483c);
  local_34 = 0x672103;
  FUN_00663464(*(undefined4 *)(param_1 + 0x4dc),uVar4);
  local_34 = 0x672112;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_RadioGroup_Work_00674864);
  local_34 = 0x67211f;
  FUN_006615d0(*(undefined4 *)(param_1 + 0x574),uVar4);
  local_34 = 0x67212e;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_RadioGroup_WorkEdt_00674888);
  local_34 = 0x67213b;
  FUN_00663464(*(undefined4 *)(param_1 + 0x570),uVar4);
  local_34 = 0x67214a;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoSaleRecipe_006748b4);
  local_34 = 0x67215a;
  (**(code **)(**(int **)(param_1 + 0x438) + 0xcc))(*(int **)(param_1 + 0x438),uVar4);
  local_34 = 0x672169;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_WorkUseCDTool_006748d8);
  local_34 = 0x672179;
  (**(code **)(**(int **)(param_1 + 0x43c) + 0xcc))(*(int **)(param_1 + 0x43c),uVar4);
  local_34 = 0x672188;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_NOPayWorkTool_006748f8);
  local_34 = 0x672198;
  (**(code **)(**(int **)(param_1 + 0x588) + 0xcc))(*(int **)(param_1 + 0x588),uVar4);
  local_34 = 0x6721a7;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_ForZJOrder_00674918);
  local_34 = 0x6721b7;
  (**(code **)(**(int **)(param_1 + 0x818) + 0xcc))(*(int **)(param_1 + 0x818),uVar4);
  local_34 = 0x6721c6;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_HBOrderKeepCmb_00674934);
  local_34 = 0x6721d6;
  (**(code **)(**(int **)(param_1 + 0x86c) + 0xd0))(*(int **)(param_1 + 0x86c),uVar4);
  local_34 = 0x6721e5;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoHBOrderCommit_00674958);
  local_34 = 0x6721f5;
  (**(code **)(**(int **)(param_1 + 0x870) + 0xcc))(*(int **)(param_1 + 0x870),uVar4);
  local_34 = 0x672204;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoHBCommitLastDay_00674980);
  local_34 = 0x672214;
  (**(code **)(**(int **)(param_1 + 0x878) + 0xcc))(*(int **)(param_1 + 0x878),uVar4);
  local_34 = 0x672223;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_HBOnlyWeekSeed_006749ac);
  local_34 = 0x672233;
  (**(code **)(**(int **)(param_1 + 0x87c) + 0xcc))(*(int **)(param_1 + 0x87c),uVar4);
  local_34 = 0x672242;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_HBFirstSeed_006749d0);
  local_34 = 0x672252;
  (**(code **)(**(int **)(param_1 + 0xa30) + 0xcc))(*(int **)(param_1 + 0xa30),uVar4);
  local_34 = 0x672261;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_HBFirstSeedEdt_006749ec);
  local_34 = 0x672271;
  (**(code **)(**(int **)(param_1 + 0xa34) + 0xd0))(*(int **)(param_1 + 0xa34),uVar4);
  local_34 = 0x672280;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_HBOnlyWedGift_00674a10);
  local_34 = 0x672290;
  (**(code **)(**(int **)(param_1 + 0x968) + 0xcc))(*(int **)(param_1 + 0x968),uVar4);
  local_34 = 0x67229f;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_HBOrderLastOne_00674a30);
  local_34 = 0x6722af;
  (**(code **)(**(int **)(param_1 + 0x880) + 0xcc))(*(int **)(param_1 + 0x880),uVar4);
  local_34 = 0x6722be;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_HBOrderLastOneEdt_00674a54);
  local_34 = 0x6722cb;
  FUN_00663464(*(undefined4 *)(param_1 + 0x884),uVar4);
  local_34 = 0x6722da;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_HBOrderSunRadio_00674a7c);
  local_34 = 0x6722ea;
  (**(code **)(**(int **)(param_1 + 0x88c) + 0xcc))(*(int **)(param_1 + 0x88c),uVar4);
  local_34 = 0x6722f9;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_HBOrderSunRadioEdt_00674aa0);
  local_34 = 0x672306;
  FUN_00663464(*(undefined4 *)(param_1 + 0x890),uVar4);
  local_34 = 0x672315;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_HBFirstWeekSocreLimit_00674acc);
  local_34 = 0x672325;
  (**(code **)(**(int **)(param_1 + 0xa48) + 0xcc))(*(int **)(param_1 + 0xa48),uVar4);
  local_34 = 0x672334;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_HBWeekSocreLimit_00674afc);
  local_34 = 0x672344;
  (**(code **)(**(int **)(param_1 + 0x894) + 0xcc))(*(int **)(param_1 + 0x894),uVar4);
  local_34 = 0x672353;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_HBWeekSocreLimitEdt_00674b24);
  local_34 = 0x672360;
  FUN_00663464(*(undefined4 *)(param_1 + 0x898),uVar4);
  local_34 = 0x67236f;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_HBSPOrderMust_00674b50);
  local_34 = 0x67237f;
  (**(code **)(**(int **)(param_1 + 0x9a0) + 0xcc))(*(int **)(param_1 + 0x9a0),uVar4);
  local_34 = 0x67238e;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_HBTodayOrderLimit_00674b70);
  local_34 = 0x67239e;
  (**(code **)(**(int **)(param_1 + 0x89c) + 0xcc))(*(int **)(param_1 + 0x89c),uVar4);
  local_34 = 0x6723ad;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_HBTodayOrderLimitEdt_00674b98);
  local_34 = 0x6723ba;
  FUN_00663464(*(undefined4 *)(param_1 + 0x8a0),uVar4);
  local_34 = 0x6723c9;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_HBOrderExcept_00674bc8);
  local_34 = 0x6723d9;
  (**(code **)(**(int **)(param_1 + 0x8a4) + 0xcc))(*(int **)(param_1 + 0x8a4),uVar4);
  local_34 = 0x6723e8;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_HBNoScrougeSeed_00674be8);
  local_34 = 0x6723f8;
  (**(code **)(**(int **)(param_1 + 0x8a8) + 0xcc))(*(int **)(param_1 + 0x8a8),uVar4);
  local_34 = 0x672407;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_HBAutoShopBuy_00674c0c);
  local_34 = 0x672417;
  (**(code **)(**(int **)(param_1 + 0x8ac) + 0xcc))(*(int **)(param_1 + 0x8ac),uVar4);
  local_34 = 0x672426;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_HBAutoShopBuyEdt_00674c2c);
  local_34 = 0x672436;
  (**(code **)(**(int **)(param_1 + 0x8b0) + 0xd0))(*(int **)(param_1 + 0x8b0),uVar4);
  local_34 = 0x672445;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_HBWishSkill_00674c54);
  local_34 = 0x672455;
  (**(code **)(**(int **)(param_1 + 0x8b4) + 0xcc))(*(int **)(param_1 + 0x8b4),uVar4);
  local_34 = 0x672464;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_HBWishSkillEdt_00674c70);
  local_34 = 0x672474;
  (**(code **)(**(int **)(param_1 + 0x8b8) + 0xd0))(*(int **)(param_1 + 0x8b8),uVar4);
  local_34 = 0x672483;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoMagicPool_00674c94);
  local_34 = 0x672493;
  (**(code **)(**(int **)(param_1 + 0x68c) + 0xcc))(*(int **)(param_1 + 0x68c),uVar4);
  local_34 = 0x6724a2;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoMPTowerCmb_00674cb4);
  local_34 = 0x6724b2;
  (**(code **)(**(int **)(param_1 + 0x748) + 0xd0))(*(int **)(param_1 + 0x748),uVar4);
  local_34 = 0x6724c1;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MPAddFood_00674cd8);
  local_34 = 0x6724d1;
  (**(code **)(**(int **)(param_1 + 0x6a4) + 0xcc))(*(int **)(param_1 + 0x6a4),uVar4);
  local_34 = 0x6724e0;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MPOpenLand_00674cf0);
  local_34 = 0x6724f0;
  (**(code **)(**(int **)(param_1 + 0x690) + 0xcc))(*(int **)(param_1 + 0x690),uVar4);
  local_34 = 0x6724ff;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MPUpgradeLand_00674d0c);
  local_34 = 0x67250f;
  (**(code **)(**(int **)(param_1 + 0x848) + 0xcc))(*(int **)(param_1 + 0x848),uVar4);
  local_34 = 0x67251e;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MPAutoPlant_00674d2c);
  local_34 = 0x67252e;
  (**(code **)(**(int **)(param_1 + 0x694) + 0xcc))(*(int **)(param_1 + 0x694),uVar4);
  local_34 = 0x67253d;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MPSpeedFirst_00674d48);
  local_34 = 0x67254d;
  (**(code **)(**(int **)(param_1 + 0x754) + 0xcc))(*(int **)(param_1 + 0x754),uVar4);
  local_34 = 0x67255c;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MPDestinyFirst_00674d68);
  local_34 = 0x67256c;
  (**(code **)(**(int **)(param_1 + 0x860) + 0xcc))(*(int **)(param_1 + 0x860),uVar4);
  local_34 = 0x67257b;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_MPXuanYuanFirstEdt_00674d8c);
  local_34 = 0x672588;
  FUN_00663464(*(undefined4 *)(param_1 + 0xa54),uVar4);
  local_34 = 0x672597;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MPOnlyBag_00674db8);
  local_34 = 0x6725a7;
  (**(code **)(**(int **)(param_1 + 0x6dc) + 0xcc))(*(int **)(param_1 + 0x6dc),uVar4);
  local_34 = 0x6725b6;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MPUseTool_00674dd0);
  local_34 = 0x6725c6;
  (**(code **)(**(int **)(param_1 + 0x69c) + 0xcc))(*(int **)(param_1 + 0x69c),uVar4);
  local_34 = 0x6725d5;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MPAutoPK_00674de8);
  local_34 = 0x6725e5;
  (**(code **)(**(int **)(param_1 + 0x6ec) + 0xcc))(*(int **)(param_1 + 0x6ec),uVar4);
  local_34 = 0x6725f4;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_MPLowHP_00674e00);
  local_34 = 0x672601;
  FUN_00663464(*(undefined4 *)(param_1 + 0x698),uVar4);
  local_34 = 0x672610;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_MPLowXL_00674e14);
  local_34 = 0x67261d;
  FUN_00663464(*(undefined4 *)(param_1 + 0x6d4),uVar4);
  local_34 = 0x67262c;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_MPToolBox_00674e28);
  local_34 = 0x67263c;
  (**(code **)(**(int **)(param_1 + 0x6a0) + 0xd0))(*(int **)(param_1 + 0x6a0),uVar4);
  local_34 = 0x67264b;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MPSPGreen_EXP_00674e40);
  local_34 = 0x67265b;
  (**(code **)(**(int **)(param_1 + 0x96c) + 0xcc))(*(int **)(param_1 + 0x96c),uVar4);
  local_34 = 0x67266a;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MPSPGreen_HP_00674e60);
  local_34 = 0x67267a;
  (**(code **)(**(int **)(param_1 + 0x970) + 0xcc))(*(int **)(param_1 + 0x970),uVar4);
  local_34 = 0x672689;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MPSPGreen_XL_00674e80);
  local_34 = 0x672699;
  (**(code **)(**(int **)(param_1 + 0x974) + 0xcc))(*(int **)(param_1 + 0x974),uVar4);
  local_34 = 0x6726a8;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MPSPGreen_XuanYuan_00674ea0);
  local_34 = 0x6726b8;
  (**(code **)(**(int **)(param_1 + 0xa50) + 0xcc))(*(int **)(param_1 + 0xa50),uVar4);
  local_34 = 0x6726c7;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MPExchange_BJ_00674ecc);
  local_34 = 0x6726d7;
  (**(code **)(**(int **)(param_1 + 0x75c) + 0xcc))(*(int **)(param_1 + 0x75c),uVar4);
  local_34 = 0x6726e6;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MPExchange_SB_00674eec);
  local_34 = 0x6726f6;
  (**(code **)(**(int **)(param_1 + 0x760) + 0xcc))(*(int **)(param_1 + 0x760),uVar4);
  local_34 = 0x672705;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MPExchange_XX_00674f0c);
  local_34 = 0x672715;
  (**(code **)(**(int **)(param_1 + 0x764) + 0xcc))(*(int **)(param_1 + 0x764),uVar4);
  local_34 = 0x672724;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MPExchange_FY_00674f2c);
  local_34 = 0x672734;
  (**(code **)(**(int **)(param_1 + 0x768) + 0xcc))(*(int **)(param_1 + 0x768),uVar4);
  local_34 = 0x672743;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MPExchange_White_00674f4c);
  local_34 = 0x672753;
  (**(code **)(**(int **)(param_1 + 0x77c) + 0xcc))(*(int **)(param_1 + 0x77c),uVar4);
  local_34 = 0x672762;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MPExchange_Yellow_00674f74);
  local_34 = 0x672772;
  (**(code **)(**(int **)(param_1 + 0x780) + 0xcc))(*(int **)(param_1 + 0x780),uVar4);
  local_34 = 0x672781;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MPExchange_Red_00674f9c);
  local_34 = 0x672791;
  (**(code **)(**(int **)(param_1 + 0x784) + 0xcc))(*(int **)(param_1 + 0x784),uVar4);
  local_34 = 0x6727a0;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MPExchange_GBJ_00674fc0);
  local_34 = 0x6727b0;
  (**(code **)(**(int **)(param_1 + 0x76c) + 0xcc))(*(int **)(param_1 + 0x76c),uVar4);
  local_34 = 0x6727bf;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MPExchange_GSB_00674fe4);
  local_34 = 0x6727cf;
  (**(code **)(**(int **)(param_1 + 0x770) + 0xcc))(*(int **)(param_1 + 0x770),uVar4);
  local_34 = 0x6727de;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MPExchange_GXX_00675008);
  local_34 = 0x6727ee;
  (**(code **)(**(int **)(param_1 + 0x774) + 0xcc))(*(int **)(param_1 + 0x774),uVar4);
  local_34 = 0x6727fd;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MPExchange_GFY_0067502c);
  local_34 = 0x67280d;
  (**(code **)(**(int **)(param_1 + 0x778) + 0xcc))(*(int **)(param_1 + 0x778),uVar4);
  local_34 = 0x67281c;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MPExchange_ZTL_00675050);
  local_34 = 0x67282c;
  (**(code **)(**(int **)(param_1 + 0x788) + 0xcc))(*(int **)(param_1 + 0x788),uVar4);
  local_34 = 0x67283b;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MPExchange_GTL_00675074);
  local_34 = 0x67284b;
  (**(code **)(**(int **)(param_1 + 0x78c) + 0xcc))(*(int **)(param_1 + 0x78c),uVar4);
  local_34 = 0x67285a;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MPExchange_ZJY_00675098);
  local_34 = 0x67286a;
  (**(code **)(**(int **)(param_1 + 0x790) + 0xcc))(*(int **)(param_1 + 0x790),uVar4);
  local_34 = 0x672879;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MPExchange_GJY_006750bc);
  local_34 = 0x672889;
  (**(code **)(**(int **)(param_1 + 0x794) + 0xcc))(*(int **)(param_1 + 0x794),uVar4);
  local_34 = 0x672898;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MPExchange_ZXL_006750e0);
  local_34 = 0x6728a8;
  (**(code **)(**(int **)(param_1 + 0x798) + 0xcc))(*(int **)(param_1 + 0x798),uVar4);
  local_34 = 0x6728b7;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MPExchange_3Colors_00675104);
  local_34 = 0x6728c7;
  (**(code **)(**(int **)(param_1 + 0x83c) + 0xcc))(*(int **)(param_1 + 0x83c),uVar4);
  local_34 = 0x6728d6;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MPExchange_7Colors_00675130);
  local_34 = 0x6728e6;
  (**(code **)(**(int **)(param_1 + 0x838) + 0xcc))(*(int **)(param_1 + 0x838),uVar4);
  local_34 = 0x6728f5;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MPExchange_XXS_0067515c);
  local_34 = 0x672905;
  (**(code **)(**(int **)(param_1 + 0x85c) + 0xcc))(*(int **)(param_1 + 0x85c),uVar4);
  local_34 = 0x672914;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MPExchange_PTWCD_00675180);
  local_34 = 0x672924;
  (**(code **)(**(int **)(param_1 + 0x984) + 0xcc))(*(int **)(param_1 + 0x984),uVar4);
  local_34 = 0x672933;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MPExchange_GJWCD_006751a8);
  local_34 = 0x672943;
  (**(code **)(**(int **)(param_1 + 0x988) + 0xcc))(*(int **)(param_1 + 0x988),uVar4);
  local_34 = 0x672952;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MPExchange_TJWCD_006751d0);
  local_34 = 0x672962;
  (**(code **)(**(int **)(param_1 + 0x98c) + 0xcc))(*(int **)(param_1 + 0x98c),uVar4);
  local_34 = 0x672971;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MPExchange_JLZSCJ_006751f8);
  local_34 = 0x672981;
  (**(code **)(**(int **)(param_1 + 0x994) + 0xcc))(*(int **)(param_1 + 0x994),uVar4);
  local_34 = 0x672990;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MPExchange_JLZSHJ_00675220);
  local_34 = 0x6729a0;
  (**(code **)(**(int **)(param_1 + 0x990) + 0xcc))(*(int **)(param_1 + 0x990),uVar4);
  local_34 = 0x6729af;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MPExchange_JLZSJZ_00675248);
  local_34 = 0x6729bf;
  (**(code **)(**(int **)(param_1 + 0x998) + 0xcc))(*(int **)(param_1 + 0x998),uVar4);
  local_34 = 0x6729ce;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MPExchange_JLZSSP_00675270);
  local_34 = 0x6729de;
  (**(code **)(**(int **)(param_1 + 0x99c) + 0xcc))(*(int **)(param_1 + 0x99c),uVar4);
  local_34 = 0x6729ed;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoMPTower_00675298);
  local_34 = 0x6729fd;
  (**(code **)(**(int **)(param_1 + 0x710) + 0xcc))(*(int **)(param_1 + 0x710),uVar4);
  local_34 = 0x672a0c;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MPNOUP_006752b4);
  local_34 = 0x672a1c;
  (**(code **)(**(int **)(param_1 + 0x728) + 0xcc))(*(int **)(param_1 + 0x728),uVar4);
  local_34 = 0x672a2b;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MPTowerNOFeed_006752c8);
  local_34 = 0x672a3b;
  (**(code **)(**(int **)(param_1 + 0x864) + 0xcc))(*(int **)(param_1 + 0x864),uVar4);
  local_34 = 0x672a4a;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoDown5_006752e8);
  local_34 = 0x672a5a;
  (**(code **)(**(int **)(param_1 + 0x714) + 0xcc))(*(int **)(param_1 + 0x714),uVar4);
  local_34 = 0x672a69;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoDown5Edt_00675300);
  local_34 = 0x672a76;
  FUN_00663464(*(undefined4 *)(param_1 + 0x718),uVar4);
  local_34 = 0x672a85;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoDown5Blood_00675320);
  local_34 = 0x672a95;
  (**(code **)(**(int **)(param_1 + 0x720) + 0xcc))(*(int **)(param_1 + 0x720),uVar4);
  local_34 = 0x672aa4;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoDown5BloodEdt_00675344);
  local_34 = 0x672ab1;
  FUN_00663464(*(undefined4 *)(param_1 + 0x724),uVar4);
  local_34 = 0x672ac0;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_OnlyBoss_0067536c);
  local_34 = 0x672ad0;
  (**(code **)(**(int **)(param_1 + 0x71c) + 0xcc))(*(int **)(param_1 + 0x71c),uVar4);
  local_34 = 0x672adf;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_NOZhuZao_00675384);
  local_34 = 0x672aef;
  (**(code **)(**(int **)(param_1 + 0xa44) + 0xcc))(*(int **)(param_1 + 0xa44),uVar4);
  local_34 = 0x672b01;
  (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x4c))
            (*(int **)(*(int *)puVar1 + 4),u_KeepLow_0067539c,&local_48);
  bVar7 = true;
  local_34 = 0x672b0b;
  FUN_00405cb0(local_48);
  if (bVar7) {
    local_34 = 0x672b4a;
    FUN_0045a1e0(*(undefined4 *)(param_1 + 0x3dc),&DAT_006753b4);
  }
  else {
    local_34 = 0x672b1f;
    (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x4c))
              (*(int **)(*(int *)puVar1 + 4),u_KeepLow_0067539c,&local_50);
    local_34 = 0x672b2a;
    FUN_00405564(&local_4c,local_50);
    local_34 = 0x672b38;
    FUN_0045a1e0(*(undefined4 *)(param_1 + 0x3dc),local_4c);
  }
  local_34 = 0x672b59;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoSale_006753bc);
  local_34 = 0x672b69;
  (**(code **)(**(int **)(param_1 + 0x3d8) + 0xcc))(*(int **)(param_1 + 0x3d8),uVar4);
  local_34 = 0x672b78;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_ExceptShop_006753d4);
  local_34 = 0x672b88;
  (**(code **)(**(int **)(param_1 + 0x440) + 0xcc))(*(int **)(param_1 + 0x440),uVar4);
  local_34 = 0x672b97;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_ExceptMill_006753f0);
  local_34 = 0x672ba7;
  (**(code **)(**(int **)(param_1 + 0x414) + 0xcc))(*(int **)(param_1 + 0x414),uVar4);
  local_34 = 0x672bb6;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_ExceptMillSeeds_0067540c);
  local_34 = 0x672bc6;
  (**(code **)(**(int **)(param_1 + 0x448) + 0xcc))(*(int **)(param_1 + 0x448),uVar4);
  local_34 = 0x672bd5;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoSaleFishes_00675430);
  local_34 = 0x672be5;
  (**(code **)(**(int **)(param_1 + 0x420) + 0xcc))(*(int **)(param_1 + 0x420),uVar4);
  local_34 = 0x672bf7;
  (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x4c))
            (*(int **)(*(int *)puVar1 + 4),u_SeedsKeepLow_00675454,&local_54);
  bVar7 = true;
  local_34 = 0x672c01;
  FUN_00405cb0(local_54);
  if (bVar7) {
    local_34 = 0x672c40;
    FUN_0045a1e0(*(undefined4 *)(param_1 + 0x40c),&DAT_006753b4);
  }
  else {
    local_34 = 0x672c15;
    (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x4c))
              (*(int **)(*(int *)puVar1 + 4),u_SeedsKeepLow_00675454,&local_5c);
    local_34 = 0x672c20;
    FUN_00405564(&local_58,local_5c);
    local_34 = 0x672c2e;
    FUN_0045a1e0(*(undefined4 *)(param_1 + 0x40c),local_58);
  }
  local_34 = 0x672c4f;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_SeedsAutoSale_00675474);
  local_34 = 0x672c5f;
  (**(code **)(**(int **)(param_1 + 0x408) + 0xcc))(*(int **)(param_1 + 0x408),uVar4);
  local_34 = 0x672c6e;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_NCWhiteNoScrounge_00675494);
  local_34 = 0x672c7e;
  (**(code **)(**(int **)(param_1 + 0x394) + 0xcc))(*(int **)(param_1 + 0x394),uVar4);
  local_34 = 0x672c8d;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_NCWhiteNoHelp_006754bc);
  local_34 = 0x672c9d;
  (**(code **)(**(int **)(param_1 + 0x398) + 0xcc))(*(int **)(param_1 + 0x398),uVar4);
  local_34 = 0x672cac;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_NCWhiteNOBad_006754dc);
  local_34 = 0x672cbc;
  (**(code **)(**(int **)(param_1 + 0x3a4) + 0xcc))(*(int **)(param_1 + 0x3a4),uVar4);
  local_34 = 0x672ccb;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_WorkRest_006754fc);
  local_34 = 0x672cdb;
  (**(code **)(**(int **)(param_1 + 0x34c) + 0xcc))(*(int **)(param_1 + 0x34c),uVar4);
  local_34 = 0x672ced;
  (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x4c))
            (*(int **)(*(int *)puVar1 + 4),u_WorkTime_00675514,&local_64);
  local_34 = 0x672cf8;
  FUN_00405564(&local_60,local_64);
  local_34 = 0x672d06;
  FUN_0045a1e0(*(undefined4 *)(param_1 + 0x350),local_60);
  local_34 = 0x672d18;
  (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x4c))
            (*(int **)(*(int *)puVar1 + 4),u_RestTime_0067552c,&local_6c);
  local_34 = 0x672d23;
  FUN_00405564(&local_68,local_6c);
  local_34 = 0x672d31;
  FUN_0045a1e0(*(undefined4 *)(param_1 + 0x358),local_68);
  local_34 = 0x672d40;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_ScanFriendDelayH_00675544);
  local_34 = 0x672d4d;
  FUN_00663464(*(undefined4 *)(param_1 + 0x334),uVar4);
  local_34 = 0x672d5c;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_ScanFriendRest_0067556c);
  local_34 = 0x672d6c;
  (**(code **)(**(int **)(param_1 + 0x30c) + 0xcc))(*(int **)(param_1 + 0x30c),uVar4);
  local_34 = 0x672d7e;
  (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x4c))
            (*(int **)(*(int *)puVar1 + 4),u_ScanFriendNum_00675590,&local_74);
  local_34 = 0x672d89;
  FUN_00405564(&local_70,local_74);
  local_34 = 0x672d97;
  FUN_0045a1e0(*(undefined4 *)(param_1 + 0x310),local_70);
  local_34 = 0x672da6;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_ScanFriendRestH_006755b0);
  local_34 = 0x672db3;
  FUN_00663464(*(undefined4 *)(param_1 + 0x31c),uVar4);
  local_34 = 0x672dc2;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_CheckTime_006755d4);
  local_34 = 0x672dd2;
  (**(code **)(**(int **)(param_1 + 0x33c) + 0xcc))(*(int **)(param_1 + 0x33c),uVar4);
  local_34 = 0x672de4;
  (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x4c))
            (*(int **)(*(int *)puVar1 + 4),u_CheckServerTimeNum_006755ec,&local_7c);
  local_34 = 0x672def;
  FUN_00405564(&local_78,local_7c);
  local_34 = 0x672dfd;
  FUN_0045a1e0(*(undefined4 *)(param_1 + 0x340),local_78);
  local_34 = 0x672e0c;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_NCOneKeySet_00675618);
  local_34 = 0x672e19;
  FUN_006615d0(*(undefined4 *)(param_1 + 0x308),uVar4);
  local_34 = 0x672e28;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_OnlyOneTime_00675634);
  local_34 = 0x672e38;
  (**(code **)(**(int **)(param_1 + 0x39c) + 0xcc))(*(int **)(param_1 + 0x39c),uVar4);
  local_34 = 0x672e47;
  cVar3 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_OnlyOneTime_00675634);
  if (cVar3 == '\0') {
    local_34 = 0x672e5a;
    uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                      (*(int **)(*(int *)puVar1 + 4),u_WorkUntil_00675650);
    local_34 = 0x672e6a;
    (**(code **)(**(int **)(param_1 + 0x36c) + 0xcc))(*(int **)(param_1 + 0x36c),uVar4);
  }
  else {
    local_34 = 0x672e7c;
    (**(code **)(**(int **)(param_1 + 0x36c) + 0xcc))(*(int **)(param_1 + 0x36c),0);
  }
  local_34 = 0x672e8e;
  (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x4c))
            (*(int **)(*(int *)puVar1 + 4),u_WaitTimeDoApp_00675668,&local_84);
  local_34 = 0x672e99;
  FUN_00405564(&local_80,local_84);
  local_34 = 0x672ea7;
  FUN_0045a1e0(*(undefined4 *)(param_1 + 0x370),local_80);
  local_34 = 0x672eb6;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_DoTypeApp_00675688);
  local_34 = 0x672ec3;
  FUN_006615d0(*(undefined4 *)(param_1 + 0x378),uVar4);
  local_34 = 0x672ed2;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_CloseIsMin_006756a0);
  local_34 = 0x672ee2;
  (**(code **)(**(int **)(param_1 + 0x3a0) + 0xcc))(*(int **)(param_1 + 0x3a0),uVar4);
  puVar2 = local_1c;
  *in_FS_OFFSET = local_30;
  *in_FS_OFFSET = local_24;
  local_1c = &LAB_00673008;
  local_20 = (undefined1 *)0x672f0b;
  FUN_004059e8(&local_84,local_24,puVar2);
  local_20 = (undefined1 *)0x672f13;
  FUN_004052dc(&local_80);
  local_20 = (undefined1 *)0x672f1b;
  FUN_004059e8(&local_7c);
  local_20 = (undefined1 *)0x672f23;
  FUN_004052dc(&local_78);
  local_20 = (undefined1 *)0x672f2b;
  FUN_004059e8(&local_74);
  local_20 = (undefined1 *)0x672f33;
  FUN_004052dc(&local_70);
  local_20 = (undefined1 *)0x672f3b;
  FUN_004059e8(&local_6c);
  local_20 = (undefined1 *)0x672f43;
  FUN_004052dc(&local_68);
  local_20 = (undefined1 *)0x672f4b;
  FUN_004059e8(&local_64);
  local_20 = (undefined1 *)0x672f53;
  FUN_004052dc(&local_60);
  local_20 = (undefined1 *)0x672f5b;
  FUN_004059e8(&local_5c);
  local_20 = (undefined1 *)0x672f63;
  FUN_004052dc(&local_58);
  local_20 = (undefined1 *)0x672f70;
  FUN_00405a00(&local_54,2);
  local_20 = (undefined1 *)0x672f78;
  FUN_004052dc(&local_4c);
  local_20 = (undefined1 *)0x672f85;
  FUN_00405a00(&local_48,2);
  local_20 = (undefined1 *)0x672f8d;
  FUN_004052dc(&local_40);
  local_20 = (undefined1 *)0x672f95;
  FUN_004059e8(&local_3c);
  local_20 = (undefined1 *)0x672f9d;
  FUN_004052dc(&local_38);
  local_20 = (undefined1 *)0x672fa5;
  FUN_004059e8(&local_34);
  local_20 = (undefined1 *)0x672fad;
  FUN_004052dc(&local_30);
  local_20 = (undefined1 *)0x672fb5;
  FUN_004059e8(&local_2c);
  local_20 = (undefined1 *)0x672fbd;
  FUN_004052dc(&local_28);
  local_20 = (undefined1 *)0x672fc5;
  FUN_004059e8(&local_24);
  local_20 = (undefined1 *)0x672fcd;
  FUN_004052dc(&local_20);
  local_20 = (undefined1 *)0x672fd5;
  FUN_004059e8(&local_1c);
  local_20 = (undefined1 *)0x672fdd;
  FUN_004052dc((int)register0x00000010 + -0x18);
  local_20 = (undefined1 *)0x672fe5;
  FUN_004059e8((int)register0x00000010 + -0x14);
  local_20 = (undefined1 *)0x672fed;
  FUN_004052dc((int)register0x00000010 + -0x10);
  local_20 = (undefined1 *)0x672ff5;
  FUN_004059e8(&local_c);
  local_20 = (undefined1 *)0x672ffd;
  FUN_004052dc(&local_8);
  return;
}

