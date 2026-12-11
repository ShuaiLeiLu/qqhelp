// rea decompile_all
// name: FUN_0068c840
// address: 0x68c840
// body: available
// range: 0x68c840-0x68d52b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x68c865 (push 0x68d52c followed by fs-segment stack chaining); handler 0x68d52c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0068c840(int param_1)

{
  undefined *puVar1;
  undefined1 *puVar2;
  char cVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 unaff_EBX;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  bool bVar6;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined1 *local_20;
  undefined4 local_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  puVar1 = PTR_DAT_00786530;
  local_1c = (undefined1 *)((int)register0x00000010 + -4);
  iVar5 = 9;
  do {
    local_8 = 0;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  local_20 = &LAB_0068d52c;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_28 = 0x68c877;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_RefreshMyPasture_0068d544);
  local_28 = 0x68c887;
  (**(code **)(**(int **)(param_1 + 0x308) + 0xcc))(*(int **)(param_1 + 0x308),uVar4);
  local_28 = 0x68c896;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_RefreshMyPastureNum_0068d56c);
  local_28 = 0x68c8a3;
  FUN_00663464(*(undefined4 *)(param_1 + 0x30c),uVar4);
  local_28 = 0x68c8b2;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MyMCHelp_0068d598);
  local_28 = 0x68c8c2;
  (**(code **)(**(int **)(param_1 + 0x310) + 0xcc))(*(int **)(param_1 + 0x310),uVar4);
  local_28 = 0x68c8d1;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MyPost_0068d5b0);
  local_28 = 0x68c8e1;
  (**(code **)(**(int **)(param_1 + 0x3bc) + 0xcc))(*(int **)(param_1 + 0x3bc),uVar4);
  local_28 = 0x68c8f0;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_UpWo_0068d5c4);
  local_28 = 0x68c900;
  (**(code **)(**(int **)(param_1 + 0x314) + 0xcc))(*(int **)(param_1 + 0x314),uVar4);
  local_28 = 0x68c90f;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_UpPe_0068d5d4);
  local_28 = 0x68c91f;
  (**(code **)(**(int **)(param_1 + 0x318) + 0xcc))(*(int **)(param_1 + 0x318),uVar4);
  local_28 = 0x68c92e;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoBuyFood_0068d5e4);
  local_28 = 0x68c93e;
  (**(code **)(**(int **)(param_1 + 0x3d8) + 0xcc))(*(int **)(param_1 + 0x3d8),uVar4);
  local_28 = 0x68c94d;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoBuyFoodLow_0068d600);
  local_28 = 0x68c95a;
  FUN_00663464(*(undefined4 *)(param_1 + 0x3dc),uVar4);
  local_28 = 0x68c969;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoBuyFeed_0068d624);
  local_28 = 0x68c979;
  (**(code **)(**(int **)(param_1 + 0x3f8) + 0xcc))(*(int **)(param_1 + 0x3f8),uVar4);
  local_28 = 0x68c988;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MCUseTool_0068d640);
  local_28 = 0x68c998;
  (**(code **)(**(int **)(param_1 + 0x410) + 0xcc))(*(int **)(param_1 + 0x410),uVar4);
  local_28 = 0x68c9a7;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_NOHarvest_0068d658);
  local_28 = 0x68c9b7;
  (**(code **)(**(int **)(param_1 + 0x504) + 0xcc))(*(int **)(param_1 + 0x504),uVar4);
  local_28 = 0x68c9c6;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_NOHarvestEdt_0068d670);
  local_28 = 0x68c9d3;
  FUN_00663464(*(undefined4 *)(param_1 + 0x508),uVar4);
  local_28 = 0x68c9e2;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoMCFreshExp_0068d690);
  local_28 = 0x68c9f2;
  (**(code **)(**(int **)(param_1 + 0x468) + 0xcc))(*(int **)(param_1 + 0x468),uVar4);
  local_28 = 0x68ca01;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoMCFreshExpOnly_0068d6b4);
  local_28 = 0x68ca11;
  (**(code **)(**(int **)(param_1 + 0x478) + 0xcc))(*(int **)(param_1 + 0x478),uVar4);
  local_28 = 0x68ca20;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MCLoginSign_0068d6e0);
  local_28 = 0x68ca30;
  (**(code **)(**(int **)(param_1 + 0x484) + 0xcc))(*(int **)(param_1 + 0x484),uVar4);
  local_28 = 0x68ca3f;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_NOMCFullBag_0068d6fc);
  local_28 = 0x68ca4f;
  (**(code **)(**(int **)(param_1 + 0x574) + 0xcc))(*(int **)(param_1 + 0x574),uVar4);
  local_28 = 0x68ca5e;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoXunBao_0068d718);
  local_28 = 0x68ca6e;
  (**(code **)(**(int **)(param_1 + 0x57c) + 0xcc))(*(int **)(param_1 + 0x57c),uVar4);
  local_28 = 0x68ca7d;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MCLowLevel_0068d734);
  local_28 = 0x68ca8d;
  (**(code **)(**(int **)(param_1 + 0x334) + 0xcc))(*(int **)(param_1 + 0x334),uVar4);
  local_28 = 0x68ca9f;
  (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x4c))
            (*(int **)(*(int *)puVar1 + 4),u_MCLowLevelNum_0068d750,&local_c);
  local_28 = 0x68caaa;
  FUN_00405564(&local_8,local_c);
  local_28 = 0x68cab8;
  FUN_0045a1e0(*(undefined4 *)(param_1 + 0x338),local_8);
  local_28 = 0x68cac7;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MCFriendHelp_0068d770);
  local_28 = 0x68cad7;
  (**(code **)(**(int **)(param_1 + 0x330) + 0xcc))(*(int **)(param_1 + 0x330),uVar4);
  local_28 = 0x68cae6;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_FriendPost_0068d790);
  local_28 = 0x68caf6;
  (**(code **)(**(int **)(param_1 + 0x3c0) + 0xcc))(*(int **)(param_1 + 0x3c0),uVar4);
  local_28 = 0x68cb05;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MCScroungeDelay_0068d7ac);
  local_28 = 0x68cb15;
  (**(code **)(**(int **)(param_1 + 0x33c) + 0xcc))(*(int **)(param_1 + 0x33c),uVar4);
  local_28 = 0x68cb24;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_MCScroungeDelayH_0068d7d0);
  local_28 = 0x68cb31;
  FUN_00663464(*(undefined4 *)(param_1 + 0x344),uVar4);
  local_28 = 0x68cb40;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),&PTR_s_pbuy_0073002c_0x3d_0068d7f8);
  local_28 = 0x68cb50;
  (**(code **)(**(int **)(param_1 + 0x348) + 0xcc))(*(int **)(param_1 + 0x348),uVar4);
  local_28 = 0x68cb5f;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MCHelpScan_0068d810);
  local_28 = 0x68cb6f;
  (**(code **)(**(int **)(param_1 + 0x34c) + 0xcc))(*(int **)(param_1 + 0x34c),uVar4);
  local_28 = 0x68cb7e;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_MCHelpScanNum_0068d82c);
  local_28 = 0x68cb8b;
  FUN_00663464(*(undefined4 *)(param_1 + 0x350),uVar4);
  local_28 = 0x68cb9a;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),&PTR_LAB_00750045_1_0068d84c);
  local_28 = 0x68cbaa;
  (**(code **)(**(int **)(param_1 + 0x3f0) + 0xcc))(*(int **)(param_1 + 0x3f0),uVar4);
  local_28 = 0x68cbb9;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoFeed_0068d864);
  local_28 = 0x68cbc9;
  (**(code **)(**(int **)(param_1 + 0x3f4) + 0xcc))(*(int **)(param_1 + 0x3f4),uVar4);
  local_28 = 0x68cbd8;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MCNoScrounge_0068d87c);
  local_28 = 0x68cbe8;
  (**(code **)(**(int **)(param_1 + 0x3fc) + 0xcc))(*(int **)(param_1 + 0x3fc),uVar4);
  local_28 = 0x68cbf7;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoFeedHigh_0068d89c);
  local_28 = 0x68cc07;
  (**(code **)(**(int **)(param_1 + 0x514) + 0xcc))(*(int **)(param_1 + 0x514),uVar4);
  local_28 = 0x68cc16;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_CoinsBuyFeed_0068d8bc);
  local_28 = 0x68cc26;
  (**(code **)(**(int **)(param_1 + 0x528) + 0xcc))(*(int **)(param_1 + 0x528),uVar4);
  local_28 = 0x68cc35;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_DQBuyFeed_0068d8dc);
  local_28 = 0x68cc45;
  (**(code **)(**(int **)(param_1 + 0x52c) + 0xcc))(*(int **)(param_1 + 0x52c),uVar4);
  local_28 = 0x68cc54;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoSaleHigh_0068d8f4);
  local_28 = 0x68cc64;
  (**(code **)(**(int **)(param_1 + 0x518) + 0xcc))(*(int **)(param_1 + 0x518),uVar4);
  local_28 = 0x68cc73;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),&PTR_LAB_0075003f_2_0068d914);
  local_28 = 0x68cc83;
  (**(code **)(**(int **)(param_1 + 0x530) + 0xcc))(*(int **)(param_1 + 0x530),uVar4);
  local_28 = 0x68cc92;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_JZBuyTools_0068d934);
  local_28 = 0x68cca2;
  (**(code **)(**(int **)(param_1 + 0x578) + 0xcc))(*(int **)(param_1 + 0x578),uVar4);
  local_28 = 0x68ccb1;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoCallFlyHelp_0068d950);
  local_28 = 0x68ccc1;
  (**(code **)(**(int **)(param_1 + 0x520) + 0xcc))(*(int **)(param_1 + 0x520),uVar4);
  local_28 = 0x68ccd0;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoSaleFly_0068d974);
  local_28 = 0x68cce0;
  (**(code **)(**(int **)(param_1 + 0x524) + 0xcc))(*(int **)(param_1 + 0x524),uVar4);
  local_28 = 0x68ccef;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_BirdJZ_0068d990);
  local_28 = 0x68ccff;
  (**(code **)(**(int **)(param_1 + 0x544) + 0xcc))(*(int **)(param_1 + 0x544),uVar4);
  local_28 = 0x68cd0e;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_BirdJB_0068d9a4);
  local_28 = 0x68cd1e;
  (**(code **)(**(int **)(param_1 + 0x548) + 0xcc))(*(int **)(param_1 + 0x548),uVar4);
  local_28 = 0x68cd2d;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_BirdJY_0068d9b8);
  local_28 = 0x68cd3d;
  (**(code **)(**(int **)(param_1 + 0x54c) + 0xcc))(*(int **)(param_1 + 0x54c),uVar4);
  local_28 = 0x68cd4c;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_BirdJL_0068d9cc);
  local_28 = 0x68cd5c;
  (**(code **)(**(int **)(param_1 + 0x550) + 0xcc))(*(int **)(param_1 + 0x550),uVar4);
  local_28 = 0x68cd6b;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_BirdDQ_0068d9e0);
  local_28 = 0x68cd7b;
  (**(code **)(**(int **)(param_1 + 0x584) + 0xcc))(*(int **)(param_1 + 0x584),uVar4);
  local_28 = 0x68cd8a;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_BirdQYB_0068d9f4);
  local_28 = 0x68cd9a;
  (**(code **)(**(int **)(param_1 + 0x588) + 0xcc))(*(int **)(param_1 + 0x588),uVar4);
  local_28 = 0x68cda9;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_LevelUpJZ_0068da08);
  local_28 = 0x68cdb9;
  (**(code **)(**(int **)(param_1 + 0x558) + 0xcc))(*(int **)(param_1 + 0x558),uVar4);
  local_28 = 0x68cdc8;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_LevelUpJB_0068da20);
  local_28 = 0x68cdd8;
  (**(code **)(**(int **)(param_1 + 0x55c) + 0xcc))(*(int **)(param_1 + 0x55c),uVar4);
  local_28 = 0x68cde7;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_LevelUpJY_0068da38);
  local_28 = 0x68cdf7;
  (**(code **)(**(int **)(param_1 + 0x560) + 0xcc))(*(int **)(param_1 + 0x560),uVar4);
  local_28 = 0x68ce06;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_LevelUpJL_0068da50);
  local_28 = 0x68ce16;
  (**(code **)(**(int **)(param_1 + 0x564) + 0xcc))(*(int **)(param_1 + 0x564),uVar4);
  local_28 = 0x68ce25;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_LevelUpDQ_0068da68);
  local_28 = 0x68ce35;
  (**(code **)(**(int **)(param_1 + 0x58c) + 0xcc))(*(int **)(param_1 + 0x58c),uVar4);
  local_28 = 0x68ce44;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_LevelUpQYB_0068da80);
  local_28 = 0x68ce54;
  (**(code **)(**(int **)(param_1 + 0x590) + 0xcc))(*(int **)(param_1 + 0x590),uVar4);
  local_28 = 0x68ce63;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_SpritePlayGame_0068da9c);
  local_28 = 0x68ce73;
  (**(code **)(**(int **)(param_1 + 0x53c) + 0xcc))(*(int **)(param_1 + 0x53c),uVar4);
  local_28 = 0x68ce82;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoBuyToyJZ_0068dac0);
  local_28 = 0x68ce92;
  (**(code **)(**(int **)(param_1 + 0x56c) + 0xcc))(*(int **)(param_1 + 0x56c),uVar4);
  local_28 = 0x68cea1;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoBuyToyJB_0068dae0);
  local_28 = 0x68ceb1;
  (**(code **)(**(int **)(param_1 + 0x570) + 0xcc))(*(int **)(param_1 + 0x570),uVar4);
  local_28 = 0x68cec0;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MCBookAnimal_0068db00);
  local_28 = 0x68ced0;
  (**(code **)(**(int **)(param_1 + 0x434) + 0xcc))(*(int **)(param_1 + 0x434),uVar4);
  local_28 = 0x68cedf;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MCHBookAnimal_0068db20);
  local_28 = 0x68ceef;
  (**(code **)(**(int **)(param_1 + 0x580) + 0xcc))(*(int **)(param_1 + 0x580),uVar4);
  local_28 = 0x68cefe;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_LightAllAnimals_0068db40);
  local_28 = 0x68cf0e;
  (**(code **)(**(int **)(param_1 + 0x4f4) + 0xcc))(*(int **)(param_1 + 0x4f4),uVar4);
  local_28 = 0x68cf1d;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_AutoGoldAnimal_0068db64);
  local_28 = 0x68cf2d;
  (**(code **)(**(int **)(param_1 + 0x534) + 0xcc))(*(int **)(param_1 + 0x534),uVar4);
  local_28 = 0x68cf3c;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_WoAnimal_0068db88);
  local_28 = 0x68cf4c;
  (**(code **)(**(int **)(param_1 + 0x35c) + 0xcc))(*(int **)(param_1 + 0x35c),uVar4);
  local_28 = 0x68cf5b;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_TopLevelWoAnimal_0068dba0);
  local_28 = 0x68cf6b;
  (**(code **)(**(int **)(param_1 + 0x444) + 0xcc))(*(int **)(param_1 + 0x444),uVar4);
  local_28 = 0x68cf7a;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_TopMoneyWoAnimal_0068dbc8);
  local_28 = 0x68cf8a;
  (**(code **)(**(int **)(param_1 + 0x454) + 0xcc))(*(int **)(param_1 + 0x454),uVar4);
  local_28 = 0x68cf99;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_TopExpWoAnimal_0068dbf0);
  local_28 = 0x68cfa9;
  (**(code **)(**(int **)(param_1 + 0x458) + 0xcc))(*(int **)(param_1 + 0x458),uVar4);
  local_28 = 0x68cfb8;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_WoBag_0068dc14);
  local_28 = 0x68cfc8;
  (**(code **)(**(int **)(param_1 + 0x43c) + 0xcc))(*(int **)(param_1 + 0x43c),uVar4);
  local_28 = 0x68cfd7;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_WoBagFirst_0068dc24);
  local_28 = 0x68cfe7;
  (**(code **)(**(int **)(param_1 + 0x47c) + 0xcc))(*(int **)(param_1 + 0x47c),uVar4);
  local_28 = 0x68cff6;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_PeAnimal_0068dc40);
  local_28 = 0x68d006;
  (**(code **)(**(int **)(param_1 + 0x368) + 0xcc))(*(int **)(param_1 + 0x368),uVar4);
  local_28 = 0x68d015;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_TopLevelPeAnimal_0068dc58);
  local_28 = 0x68d025;
  (**(code **)(**(int **)(param_1 + 0x448) + 0xcc))(*(int **)(param_1 + 0x448),uVar4);
  local_28 = 0x68d034;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_TopMoneyPeAnimal_0068dc80);
  local_28 = 0x68d044;
  (**(code **)(**(int **)(param_1 + 0x44c) + 0xcc))(*(int **)(param_1 + 0x44c),uVar4);
  local_28 = 0x68d053;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_TopExpPeAnimal_0068dca8);
  local_28 = 0x68d063;
  (**(code **)(**(int **)(param_1 + 0x450) + 0xcc))(*(int **)(param_1 + 0x450),uVar4);
  local_28 = 0x68d072;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_PeBag_0068dccc);
  local_28 = 0x68d082;
  (**(code **)(**(int **)(param_1 + 0x440) + 0xcc))(*(int **)(param_1 + 0x440),uVar4);
  local_28 = 0x68d091;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_PeBagFirst_0068dcdc);
  local_28 = 0x68d0a1;
  (**(code **)(**(int **)(param_1 + 0x480) + 0xcc))(*(int **)(param_1 + 0x480),uVar4);
  local_28 = 0x68d0b0;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_WoResearch_0068dcf8);
  local_28 = 0x68d0c0;
  (**(code **)(**(int **)(param_1 + 0x420) + 0xcc))(*(int **)(param_1 + 0x420),uVar4);
  local_28 = 0x68d0cf;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_PeResearch_0068dd14);
  local_28 = 0x68d0df;
  (**(code **)(**(int **)(param_1 + 0x42c) + 0xcc))(*(int **)(param_1 + 0x42c),uVar4);
  local_28 = 0x68d0ee;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_UpWoKY_0068dd30);
  local_28 = 0x68d0fe;
  (**(code **)(**(int **)(param_1 + 0x4fc) + 0xcc))(*(int **)(param_1 + 0x4fc),uVar4);
  local_28 = 0x68d10d;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_UpPeKY_0068dd44);
  local_28 = 0x68d11d;
  (**(code **)(**(int **)(param_1 + 0x500) + 0xcc))(*(int **)(param_1 + 0x500),uVar4);
  local_28 = 0x68d12f;
  (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x4c))
            (*(int **)(*(int *)puVar1 + 4),u_MCKeepLow_0068dd58,(int)register0x00000010 + -0x10);
  bVar6 = true;
  local_28 = 0x68d139;
  FUN_00405cb0(unaff_EBX);
  if (bVar6) {
    local_28 = 0x68d178;
    FUN_0045a1e0(*(undefined4 *)(param_1 + 0x4c0),&DAT_0068dd74);
  }
  else {
    local_28 = 0x68d14d;
    (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x4c))
              (*(int **)(*(int *)puVar1 + 4),u_MCKeepLow_0068dd58,(int)register0x00000010 + -0x18);
    local_28 = 0x68d158;
    FUN_00405564((int)register0x00000010 + -0x14,unaff_EDI);
    local_28 = 0x68d166;
    FUN_0045a1e0(*(undefined4 *)(param_1 + 0x4c0),unaff_ESI);
  }
  local_28 = 0x68d187;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MCAutoSale_0068dd7c);
  local_28 = 0x68d197;
  (**(code **)(**(int **)(param_1 + 0x4b8) + 0xcc))(*(int **)(param_1 + 0x4b8),uVar4);
  local_28 = 0x68d1a9;
  (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x4c))
            (*(int **)(*(int *)puVar1 + 4),u_MCCubKeepLow_0068dd98,&local_1c);
  bVar6 = true;
  local_28 = 0x68d1b3;
  FUN_00405cb0(local_1c);
  if (bVar6) {
    local_28 = 0x68d1f2;
    FUN_0045a1e0(*(undefined4 *)(param_1 + 0x4f0),&DAT_0068dd74);
  }
  else {
    local_28 = 0x68d1c7;
    (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x4c))
              (*(int **)(*(int *)puVar1 + 4),u_MCCubKeepLow_0068dd98,&local_24);
    local_28 = 0x68d1d2;
    FUN_00405564(&local_20,local_24);
    local_28 = 0x68d1e0;
    FUN_0045a1e0(*(undefined4 *)(param_1 + 0x4f0),local_20);
  }
  local_28 = 0x68d201;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MCCubAutoSale_0068ddb8);
  local_28 = 0x68d211;
  (**(code **)(**(int **)(param_1 + 0x4e8) + 0xcc))(*(int **)(param_1 + 0x4e8),uVar4);
  local_28 = 0x68d220;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MCWhiteNoScrounge_0068ddd8);
  local_28 = 0x68d230;
  (**(code **)(**(int **)(param_1 + 0x460) + 0xcc))(*(int **)(param_1 + 0x460),uVar4);
  local_28 = 0x68d23f;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MCWhiteNoHelp_0068de00);
  local_28 = 0x68d24f;
  (**(code **)(**(int **)(param_1 + 0x45c) + 0xcc))(*(int **)(param_1 + 0x45c),uVar4);
  local_28 = 0x68d25e;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MCWhiteGift_0068de20);
  local_28 = 0x68d26e;
  (**(code **)(**(int **)(param_1 + 0x470) + 0xcc))(*(int **)(param_1 + 0x470),uVar4);
  local_28 = 0x68d27d;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MCWorkRest_0068de3c);
  local_28 = 0x68d28d;
  (**(code **)(**(int **)(param_1 + 0x3c4) + 0xcc))(*(int **)(param_1 + 0x3c4),uVar4);
  local_28 = 0x68d29f;
  (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x4c))
            (*(int **)(*(int *)puVar1 + 4),u_MCWorkTime_0068de58,&local_2c);
  local_28 = 0x68d2aa;
  FUN_00405564(&local_28,local_2c);
  uVar4 = local_28;
  local_28 = 0x68d2b8;
  FUN_0045a1e0(*(undefined4 *)(param_1 + 0x3c8),uVar4);
  local_28 = 0x68d2ca;
  (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x4c))
            (*(int **)(*(int *)puVar1 + 4),u_MCRestTime_0068de74,&local_34);
  local_28 = 0x68d2d5;
  FUN_00405564(&local_30,local_34);
  local_28 = 0x68d2e3;
  FUN_0045a1e0(*(undefined4 *)(param_1 + 0x3d0),local_30);
  local_28 = 0x68d2f2;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_MCScanFriendDelayH_0068de90);
  local_28 = 0x68d2ff;
  FUN_00663464(*(undefined4 *)(param_1 + 0x3a4),uVar4);
  local_28 = 0x68d30e;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MCScanFriendRest_0068debc);
  local_28 = 0x68d31e;
  (**(code **)(**(int **)(param_1 + 0x390) + 0xcc))(*(int **)(param_1 + 0x390),uVar4);
  local_28 = 0x68d330;
  (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x4c))
            (*(int **)(*(int *)puVar1 + 4),u_MCScanFriendNum_0068dee4,&local_3c);
  local_28 = 0x68d33b;
  FUN_00405564(&local_38,local_3c);
  local_28 = 0x68d349;
  FUN_0045a1e0(*(undefined4 *)(param_1 + 0x394),local_38);
  local_28 = 0x68d358;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_MCScanFriendRestH_0068df08);
  local_28 = 0x68d365;
  FUN_00663464(*(undefined4 *)(param_1 + 0x39c),uVar4);
  local_28 = 0x68d374;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_MCCheckTime_0068df30);
  local_28 = 0x68d384;
  (**(code **)(**(int **)(param_1 + 0x3a8) + 0xcc))(*(int **)(param_1 + 0x3a8),uVar4);
  local_28 = 0x68d396;
  (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x4c))
            (*(int **)(*(int *)puVar1 + 4),u_MCCheckServerTimeNum_0068df4c,&local_44);
  local_28 = 0x68d3a1;
  FUN_00405564(&local_40,local_44);
  local_28 = 0x68d3af;
  FUN_0045a1e0(*(undefined4 *)(param_1 + 0x3ac),local_40);
  local_28 = 0x68d3be;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_MCOneKeySet_0068df7c);
  local_28 = 0x68d3cb;
  FUN_006615d0(*(undefined4 *)(param_1 + 0x3b0),uVar4);
  local_28 = 0x68d3da;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_OnlyOneTime_0068df98);
  local_28 = 0x68d3ea;
  (**(code **)(**(int **)(param_1 + 0x464) + 0xcc))(*(int **)(param_1 + 0x464),uVar4);
  local_28 = 0x68d3f9;
  cVar3 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_OnlyOneTime_0068df98);
  if (cVar3 == '\0') {
    local_28 = 0x68d40c;
    uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                      (*(int **)(*(int *)puVar1 + 4),&PTR_LAB_0068dfb4);
    local_28 = 0x68d41c;
    (**(code **)(**(int **)(param_1 + 0x400) + 0xcc))(*(int **)(param_1 + 0x400),uVar4);
  }
  else {
    local_28 = 0x68d42e;
    (**(code **)(**(int **)(param_1 + 0x400) + 0xcc))(*(int **)(param_1 + 0x400),0);
  }
  local_28 = 0x68d440;
  (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x4c))
            (*(int **)(*(int *)puVar1 + 4),u_WaitTimeDoApp_0068dfcc,&local_4c);
  local_28 = 0x68d44b;
  FUN_00405564(&local_48,local_4c);
  local_28 = 0x68d459;
  FUN_0045a1e0(*(undefined4 *)(param_1 + 0x404),local_48);
  local_28 = 0x68d468;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x34))
                    (*(int **)(*(int *)puVar1 + 4),u_DoTypeApp_0068dfec);
  local_28 = 0x68d475;
  FUN_006615d0(*(undefined4 *)(param_1 + 0x40c),uVar4);
  local_28 = 0x68d484;
  uVar4 = (**(code **)(**(int **)(*(int *)puVar1 + 4) + 0x2c))
                    (*(int **)(*(int *)puVar1 + 4),u_CloseIsMin_0068e004);
  local_28 = 0x68d494;
  (**(code **)(**(int **)(param_1 + 0x46c) + 0xcc))(*(int **)(param_1 + 0x46c),uVar4);
  puVar2 = local_1c;
  *in_FS_OFFSET = local_24;
  local_1c = &LAB_0068d536;
  local_20 = (undefined1 *)0x68d4a9;
  FUN_004059e8(&local_4c,local_24,puVar2);
  local_20 = (undefined1 *)0x68d4b1;
  FUN_004052dc(&local_48);
  local_20 = (undefined1 *)0x68d4b9;
  FUN_004059e8(&local_44);
  local_20 = (undefined1 *)0x68d4c1;
  FUN_004052dc(&local_40);
  local_20 = (undefined1 *)0x68d4c9;
  FUN_004059e8(&local_3c);
  local_20 = (undefined1 *)0x68d4d1;
  FUN_004052dc(&local_38);
  local_20 = (undefined1 *)0x68d4d9;
  FUN_004059e8(&local_34);
  local_20 = (undefined1 *)0x68d4e1;
  FUN_004052dc(&local_30);
  local_20 = (undefined1 *)0x68d4e9;
  FUN_004059e8(&local_2c);
  local_20 = (undefined1 *)0x68d4f1;
  FUN_004052dc(&local_28);
  local_20 = (undefined1 *)0x68d4f9;
  FUN_004059e8(&local_24);
  local_20 = (undefined1 *)0x68d501;
  FUN_004052dc(&local_20);
  local_20 = (undefined1 *)0x68d50e;
  FUN_00405a00(&local_1c,2);
  local_20 = (undefined1 *)0x68d516;
  FUN_004052dc((int)register0x00000010 + -0x14);
  local_20 = (undefined1 *)0x68d523;
  FUN_00405a00((int)register0x00000010 + -0x10,2);
  local_20 = (undefined1 *)0x68d52b;
  FUN_004052dc(&local_8);
  return;
}

