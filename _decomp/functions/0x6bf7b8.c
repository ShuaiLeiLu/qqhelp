// rea decompile_all
// name: FUN_006bf7b8
// address: 0x6bf7b8
// body: available
// range: 0x6bf7b8-0x6bfb8f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6bf7d6 (push 0x6c0012 followed by fs-segment stack chaining); handler 0x6c0012 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6bfb12 (push 0x6bfb90 followed by fs-segment stack chaining); handler 0x6bfb90 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006bf7b8(int param_1)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_a0;
  undefined1 *puStack_9c;
  undefined1 *puStack_98;
  undefined4 uStack_94;
  undefined4 uStack_90;
  undefined4 uStack_8c;
  undefined4 uStack_88;
  undefined4 uStack_84;
  undefined4 uStack_80;
  undefined4 uStack_7c;
  undefined4 uStack_78;
  undefined4 uStack_74;
  undefined4 uStack_70;
  undefined4 uStack_6c;
  undefined4 uStack_68;
  undefined4 uStack_64;
  undefined4 uStack_60;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  undefined4 uStack_54;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_38 = &LAB_006c0012;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  uStack_40 = 0x6bf7eb;
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_RefreshMyFarm_006c0024,1);
  uStack_40 = 0;
  uStack_44 = 0x1e;
  uStack_48 = 0x6bf7ff;
  (**(code **)(**(int **)(param_1 + 4) + 0x38))(*(int **)(param_1 + 4),u_RefreshMyFarmNum_006c0044);
  uStack_48 = 0;
  uStack_4c = 0x1e;
  uStack_50 = 0x6bf813;
  (**(code **)(**(int **)(param_1 + 4) + 0x38))(*(int **)(param_1 + 4),u_NOHarvestEdt_006c006c);
  uStack_50 = 0x6bf825;
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_NCMyBeatBeast_006c008c,1);
  uStack_50 = 0;
  uStack_54 = 0x19;
  uStack_58 = 0x6bf839;
  (**(code **)(**(int **)(param_1 + 4) + 0x38))
            (*(int **)(param_1 + 4),u_AutoHiveUpgradeEdt_006c00ac);
  uStack_58 = 0;
  uStack_5c = 1;
  uStack_60 = 0x6bf84d;
  (**(code **)(**(int **)(param_1 + 4) + 0x38))(*(int **)(param_1 + 4),u_FirstToolBox_006c00d8);
  uStack_60 = 0;
  uStack_64 = 1;
  uStack_68 = 0x6bf861;
  (**(code **)(**(int **)(param_1 + 4) + 0x38))(*(int **)(param_1 + 4),&PTR_LAB_006c00f8);
  uStack_68 = 0x6bf873;
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_AutoYearTool_006c0114,1);
  uStack_68 = 0x6bf885;
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_AutoUseFlyTool_006c0134,1);
  uStack_68 = 0x6bf897;
  (**(code **)(**(int **)(param_1 + 4) + 0x30))
            (*(int **)(param_1 + 4),u_BeikeExchangeYouji_006c0158,1);
  uStack_68 = 0x6bf8a9;
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_AutoCommit24_006c0184,1);
  uStack_68 = 0x6bf8bb;
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_AutoCommit1_006c01a4,1);
  uStack_68 = 0x6bf8cd;
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_AutoCommit3_006c01c0,1);
  uStack_68 = 0x6bf8df;
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_AutoCommit5_006c01dc,1);
  uStack_68 = 0x6bf8f1;
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_AutoCommit6_006c01f8,1);
  uStack_68 = 0x6bf903;
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_AutoCommit7_006c0214,1);
  uStack_68 = 0x6bf915;
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_AutoCommit8_006c0230,1);
  uStack_68 = 0x6bf927;
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_FriendHelp_006c024c,1);
  uStack_68 = 0x6bf939;
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_ScroungeDelay_006c0268,1);
  uStack_68 = 0;
  uStack_6c = 1000;
  uStack_70 = 0x6bf950;
  (**(code **)(**(int **)(param_1 + 4) + 0x38))(*(int **)(param_1 + 4),u_ScroungeDelayH_006c0288);
  uStack_70 = 0x6bf962;
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_HelpScan_006c02ac,1);
  uStack_70 = 0;
  uStack_74 = 0xf;
  uStack_78 = 0x6bf976;
  (**(code **)(**(int **)(param_1 + 4) + 0x38))(*(int **)(param_1 + 4),u_HelpScanNum_006c02c4);
  uStack_78 = 0x6bf988;
  (**(code **)(**(int **)(param_1 + 4) + 0x30))
            (*(int **)(param_1 + 4),u_NCFriendBeatBeast_006c02e0,1);
  uStack_78 = 0x6bf99a;
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_AutoBad_006c0308,0);
  uStack_78 = 0x6bf9ac;
  (**(code **)(**(int **)(param_1 + 4) + 0x30))
            (*(int **)(param_1 + 4),u_AutoAcceptFriends_006c031c,1);
  uStack_78 = 0x6bf9be;
  (**(code **)(**(int **)(param_1 + 4) + 0x30))
            (*(int **)(param_1 + 4),&PTR_LAB_0075003f_2_006c0344,1);
  uStack_78 = 0x6bf9d0;
  (**(code **)(**(int **)(param_1 + 4) + 0x30))
            (*(int **)(param_1 + 4),u_AutoFamilySignJS_006c0368,1);
  uStack_78 = 0x6bf9e2;
  (**(code **)(**(int **)(param_1 + 4) + 0x30))
            (*(int **)(param_1 + 4),&PTR_LAB_005a0049_1_006c0390,1);
  uStack_78 = 0;
  uStack_7c = 3;
  uStack_80 = 0x6bf9f6;
  (**(code **)(**(int **)(param_1 + 4) + 0x38))(*(int **)(param_1 + 4),&PTR_LAB_005a0049_1_006c03ac)
  ;
  uStack_80 = 0x6bfa08;
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_QTAuto_006c03cc,1);
  uStack_80 = 0x6bfa1a;
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_QTAutoOil_006c03e0,1);
  uStack_80 = 0x6bfa2c;
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_QTAutoGo_006c03f8,1);
  uStack_80 = 0x6bfa3e;
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_QTAutoOrder_006c0410,1);
  uStack_80 = 0;
  uStack_84 = 4;
  uStack_88 = 0x6bfa52;
  (**(code **)(**(int **)(param_1 + 4) + 0x38))(*(int **)(param_1 + 4),u_QTAutoOrderLow_006c042c);
  uStack_88 = 0;
  uStack_8c = 1;
  uStack_90 = 0x6bfa66;
  (**(code **)(**(int **)(param_1 + 4) + 0x38))(*(int **)(param_1 + 4),u_QTAutoLevelUpNumb_006c0450)
  ;
  uStack_90 = 0;
  uStack_94 = 5;
  puStack_98 = (undefined1 *)0x6bfa7a;
  (**(code **)(**(int **)(param_1 + 4) + 0x38))
            (*(int **)(param_1 + 4),u_QTAutoLevelUpToDeep_006c0478);
  puStack_98 = (undefined1 *)0x6bfa8c;
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_QTExchange_CJLJ_006c04a4,1)
  ;
  puStack_98 = (undefined1 *)0x6bfa9e;
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_QTExchange_ZJLJ_006c04c8,1)
  ;
  puStack_98 = (undefined1 *)0x6bfab0;
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_QTExchange_GJLJ_006c04ec,1)
  ;
  puStack_98 = (undefined1 *)0x6bfac2;
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_QTExchange_TJLJ_006c0510,1)
  ;
  puStack_98 = (undefined1 *)0x6bfad4;
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_FuseMax_006c0534,1);
  puStack_98 = (undefined1 *)0x6bfae6;
  (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_OpenTimeLand_006c0548,1);
  puStack_98 = (undefined1 *)0x6bfaf8;
  (**(code **)(**(int **)(param_1 + 4) + 0x30))
            (*(int **)(param_1 + 4),u_AutoTimeLimitedSeed_006c0568,1);
  puStack_98 = (undefined1 *)0x6bfb04;
  iVar2 = FUN_006549a0(PTR_DAT_006542d8,1);
  puStack_9c = &LAB_006bfb90;
  uStack_a0 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_a0;
  *(undefined1 *)(iVar2 + 5) = 1;
  *(undefined1 *)(iVar2 + 4) = 0;
  *(undefined4 *)(iVar2 + 0x10) = 0;
  *(undefined4 *)(iVar2 + 0xc) = 0;
  *(undefined4 *)(iVar2 + 0x14) = 0;
  iVar4 = *(int *)PTR_DAT_007869e0;
  puStack_98 = (undefined1 *)((int)register0x00000010 + -4);
  if (-1 < iVar4 + -1) {
    iVar3 = 0;
    puStack_98 = (undefined1 *)((int)register0x00000010 + -4);
    do {
      if (iVar3 < 0x14) {
        *(undefined4 *)(iVar2 + 8) = 10;
      }
      else {
        *(undefined4 *)(iVar2 + 8) = 2;
      }
      FUN_00654f14(iVar2,*(undefined4 *)(param_1 + 4),iVar3);
      iVar3 = iVar3 + 1;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
  }
  puVar1 = puStack_98;
  *in_FS_OFFSET = uStack_a0;
  puStack_98 = &LAB_006bfb97;
  puStack_9c = (undefined1 *)0x6bfb8f;
  FUN_004043ac(iVar2,uStack_a0,puVar1);
  return;
}

