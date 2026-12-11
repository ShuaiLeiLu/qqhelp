// rea decompile_all
// name: FUN_006bec70
// address: 0x6bec70
// body: available
// range: 0x6bec70-0x6bf06d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006bec70(int param_1)

{
  int iVar1;
  
  (**(code **)(**(int **)(param_1 + 4) + 0x30))
            (*(int **)(param_1 + 4),u_RefreshMyPasture_006bf074,1);
  iVar1 = **(int **)(param_1 + 4);
  (**(code **)(iVar1 + 0x38))(*(int **)(param_1 + 4),u_RefreshMyPastureNum_006bf09c,iVar1,0x1e,0);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_MyMCHelp_006bf0c8,1);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_MyPost_006bf0e0,1);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_UpWo_006bf0f4,0);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_UpPe_006bf104,0);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_AutoBuyFood_006bf114,1);
  iVar1 = **(int **)(param_1 + 4);
  (**(code **)(iVar1 + 0x38))(*(int **)(param_1 + 4),u_AutoBuyFoodLow_006bf130,iVar1,500,0);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_AutoBuyFeed_006bf154,1);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_MCMyBeatBeast_006bf170,1);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_AutoXunBao_006bf190,1);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_MCLowLevel_006bf1ac,0);
  iVar1 = **(int **)(param_1 + 4);
  (**(code **)(iVar1 + 0x38))(*(int **)(param_1 + 4),u_MCLowLevelNum_006bf1c8,iVar1,0,0);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_MCLongUser_006bf1e8,1);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_MCFriendHelp_006bf204,1);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_FriendPost_006bf224,1);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_MCScroungeDelay_006bf240,1)
  ;
  iVar1 = **(int **)(param_1 + 4);
  (**(code **)(iVar1 + 0x38))(*(int **)(param_1 + 4),u_MCScroungeDelayH_006bf264,iVar1,1000,0);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))
            (*(int **)(param_1 + 4),&PTR_s_pbuy_0073002c_0x3d_006bf28c,0);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_MCHelpScan_006bf2a4,1);
  iVar1 = **(int **)(param_1 + 4);
  (**(code **)(iVar1 + 0x38))(*(int **)(param_1 + 4),u_MCHelpScanNum_006bf2c0,iVar1,0xf,0);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))
            (*(int **)(param_1 + 4),&PTR_LAB_00750045_1_006bf2e0,1);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_AutoFeed_006bf2f8,0);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))
            (*(int **)(param_1 + 4),u_MCFriendBeatBeast_006bf310,1);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_MCNoScrounge_006bf338,0);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_WoAnimal_006bf358,1);
  iVar1 = **(int **)(param_1 + 4);
  (**(code **)(iVar1 + 0x38))(*(int **)(param_1 + 4),u_WoAnimalID_006bf370,iVar1,0,0);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_WoBagFirst_006bf38c,1);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_PeAnimal_006bf3a8,1);
  iVar1 = **(int **)(param_1 + 4);
  (**(code **)(iVar1 + 0x38))(*(int **)(param_1 + 4),u_PeAnimalID_006bf3c0,iVar1,0,0);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_PeBagFirst_006bf3dc,1);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_AutoFeedHigh_006bf3f8,1);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_CoinsBuyFeed_006bf418,1);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_AutoSaleFly_006bf438,1);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_BirdJZ_006bf454,1);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_BirdJB_006bf468,1);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_BirdJY_006bf47c,1);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_BirdJL_006bf490,1);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_BirdDQ_006bf4a4,1);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_BirdQYB_006bf4b8,1);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_LevelUpJZ_006bf4cc,1);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_LevelUpJB_006bf4e4,1);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_LevelUpJY_006bf4fc,1);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_LevelUpJL_006bf514,1);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_LevelUpDQ_006bf52c,1);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_LevelUpQYB_006bf544,1);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_SpritePlayGame_006bf560,1);
  iVar1 = **(int **)(param_1 + 4);
  (**(code **)(iVar1 + 0x38))(*(int **)(param_1 + 4),u_MCKeepLow_006bf584,iVar1,200,0);
  iVar1 = **(int **)(param_1 + 4);
  (**(code **)(iVar1 + 0x38))(*(int **)(param_1 + 4),u_MCCubKeepLow_006bf59c,iVar1,200,0);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_WoResearch_006bf5bc,0);
  iVar1 = **(int **)(param_1 + 4);
  (**(code **)(iVar1 + 0x38))(*(int **)(param_1 + 4),u_WoResearchID_006bf5d8,iVar1,0x44c,0);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_PeResearch_006bf5f8,0);
  iVar1 = **(int **)(param_1 + 4);
  (**(code **)(iVar1 + 0x38))(*(int **)(param_1 + 4),u_PeResearchID_006bf614,iVar1,0x645,0);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))
            (*(int **)(param_1 + 4),u_MCWhiteNoScrounge_006bf634,1);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_MCWhiteNoHelp_006bf65c,1);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_MCWorkRest_006bf67c,1);
  iVar1 = **(int **)(param_1 + 4);
  (**(code **)(iVar1 + 0x38))(*(int **)(param_1 + 4),u_MCWorkTime_006bf698,iVar1,0x78,0);
  iVar1 = **(int **)(param_1 + 4);
  (**(code **)(iVar1 + 0x38))(*(int **)(param_1 + 4),u_MCRestTime_006bf6b4,iVar1,0x1e,0);
  iVar1 = **(int **)(param_1 + 4);
  (**(code **)(iVar1 + 0x38))(*(int **)(param_1 + 4),u_MCScanFriendDelayH_006bf6d0,iVar1,1000,0);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))
            (*(int **)(param_1 + 4),u_MCScanFriendRest_006bf6fc,1);
  iVar1 = **(int **)(param_1 + 4);
  (**(code **)(iVar1 + 0x38))(*(int **)(param_1 + 4),u_MCScanFriendNum_006bf724,iVar1,0x1e,0);
  iVar1 = **(int **)(param_1 + 4);
  (**(code **)(iVar1 + 0x38))(*(int **)(param_1 + 4),u_MCScanFriendRestH_006bf748,iVar1,0x14,0);
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_MCCheckTime_006bf770,1);
  iVar1 = **(int **)(param_1 + 4);
  (**(code **)(iVar1 + 0x38))(*(int **)(param_1 + 4),u_MCCheckServerTimeNum_006bf78c,iVar1,0x78,0);
  return;
}

