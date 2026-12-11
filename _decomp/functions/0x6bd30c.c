// rea decompile_all
// name: FUN_006bd30c
// address: 0x6bd30c
// body: available
// range: 0x6bd30c-0x6bd6c0 inclusive
// range: 0x6bd6c8-0x6bdb63 inclusive
// range: 0x6bdb7f-0x6bdb8b inclusive
// range: 0x6bdb9b-0x6bdc13 inclusive
// range: 0x6bdc73-0x6bdd69 inclusive
// range: 0x6bdd8a-0x6bdda7 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6bd32d (push 0x6bde3f followed by fs-segment stack chaining); handler 0x6bde3f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6bd3bb (push 0x6bdda8 followed by fs-segment stack chaining); handler 0x6bdda8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6bd3c9 (push 0x6bdd6a followed by fs-segment stack chaining); handler 0x6bdd6a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6bd489 (push 0x6bdb8c followed by fs-segment stack chaining); handler 0x6bdb8c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6bd643 (push 0x6bd6c1 followed by fs-segment stack chaining); handler 0x6bd6c1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6bdafe (push 0x6bdb75 followed by fs-segment stack chaining); handler 0x6bdb75 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6bdb2b (push 0x6bdb64 followed by fs-segment stack chaining); handler 0x6bdb64 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6bdbea (push 0x6bdc14 followed by fs-segment stack chaining); handler 0x6bdc14 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006bd30c(int param_1)

{
  char *pcVar1;
  undefined1 *puVar2;
  char cVar3;
  char cVar4;
  undefined1 *puVar5;
  uint uVar6;
  undefined4 extraout_ECX;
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
  int iVar7;
  int iVar8;
  int *in_FS_OFFSET;
  int iStack_84;
  undefined **ppuStack_80;
  char *pcStack_7c;
  int iStack_78;
  undefined1 *puStack_74;
  undefined1 *local_70;
  undefined1 *local_6c;
  undefined1 *local_68;
  undefined1 *local_64;
  undefined1 *local_60;
  undefined1 *local_5c;
  int local_58;
  undefined1 *puStack_54;
  undefined1 *local_50;
  undefined1 *local_4c;
  undefined1 *local_48;
  undefined1 *local_44;
  char *local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined *local_34;
  undefined4 local_30;
  undefined4 local_2c;
  int local_28;
  undefined1 *local_24;
  undefined1 *local_20;
  int local_10;
  undefined1 *local_c;
  undefined4 local_8;
  
  local_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 0xd;
  do {
    local_8 = (undefined1 *)0x0;
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_24 = &LAB_006bde3f;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_28;
  local_2c = *(undefined4 *)PTR_DAT_00786f54;
  local_30 = *(undefined4 *)PTR_DAT_00786928;
  local_34 = &DAT_006bde58;
  local_38 = 0x6bd350;
  FUN_0040565c(&local_28,3);
  local_38 = 0x6bd35d;
  FUN_006e9c00(PTR_DAT_006cc700,local_28);
  local_38 = *(undefined4 *)PTR_DAT_00786f54;
  local_3c = *(undefined4 *)PTR_DAT_00786928;
  local_40 = s__setting_dat_006bde64;
  local_44 = (undefined1 *)0x6bd37d;
  FUN_0040565c(&local_8,3);
  local_44 = (undefined1 *)0x6bd388;
  FUN_0040dafc(local_8,&local_2c);
  local_44 = (undefined1 *)0x6bd390;
  FUN_0040d820(local_2c);
  local_44 = (undefined1 *)0x6bd39c;
  puVar5 = (undefined1 *)FUN_0040437c(PTR_PTR_00426a34,1);
  local_44 = (undefined1 *)0x6bd3ad;
  local_c = (undefined1 *)FUN_0042c48c(PTR_PTR_00426ab0,1,0);
  local_48 = &LAB_006bdda8;
  local_4c = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_4c;
  puStack_54 = &LAB_006bdd6a;
  local_58 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_58;
  local_5c = (undefined1 *)0x6bd3d4;
  local_50 = (undefined1 *)((int)register0x00000010 + -4);
  local_44 = (undefined1 *)((int)register0x00000010 + -4);
  cVar3 = FUN_0040d7ec(local_8);
  if (cVar3 == '\0') {
    local_5c = (undefined1 *)0x6bdbab;
    FUN_004055e8(&local_4c,local_8,&DAT_006be390);
    local_5c = (undefined1 *)0x6bdbb3;
    cVar3 = FUN_0040d7ec(local_4c);
    if (cVar3 == '\0') {
      local_5c = (undefined1 *)0x6bdcff;
      FUN_005e5b04(&DAT_006be3ec,&local_68);
      local_5c = (undefined1 *)0x6bdd0d;
      FUN_00407318(param_1 + 4,local_68);
      local_5c = (undefined1 *)0x6bdd15;
      FUN_006be7e8(param_1);
      local_5c = (undefined1 *)0x0;
      local_60 = (undefined1 *)0x0;
      local_64 = (undefined1 *)0x6bdd21;
      FUN_0042bb4c(local_c);
      local_5c = (undefined1 *)0x6bdd32;
      (**(code **)(**(int **)(param_1 + 4) + 0x8c))(*(int **)(param_1 + 4),&local_70);
      local_64 = (undefined1 *)0x6bdd3d;
      FUN_00405564(&local_6c,local_70);
      local_64 = (undefined1 *)0x6bdd48;
      FUN_0042c5a0(local_c,local_6c);
      local_68 = local_c;
      local_6c = (undefined1 *)0x6bdd55;
      local_64 = puVar5;
      FUN_004a5a54();
      local_64 = (undefined1 *)0x6bdd60;
      FUN_0042c228(puVar5,local_8);
    }
    else {
      local_5c = (undefined1 *)0x1;
      local_60 = (undefined1 *)0x6bdbd3;
      FUN_0075f5fc(*(undefined4 *)PTR_DAT_00786710,&DAT_006be3a0,0xff);
      local_60 = (undefined1 *)0x0;
      local_64 = (undefined1 *)0x0;
      local_68 = (undefined1 *)0x6bdbdf;
      FUN_0042bb4c(local_c);
      local_64 = &LAB_006bdc14;
      local_68 = (undefined1 *)*in_FS_OFFSET;
      *in_FS_OFFSET = (int)&local_68;
      local_6c = local_c;
      local_70 = (undefined1 *)0x6bdc01;
      local_60 = (undefined1 *)((int)register0x00000010 + -4);
      FUN_004055e8(&local_50,local_8,&DAT_006be390);
      local_70 = local_50;
      puStack_74 = (undefined1 *)0x6bdc0a;
      FUN_004a5940();
      puVar2 = local_68;
      *in_FS_OFFSET = (int)local_70;
      local_68 = (undefined1 *)0x6bdc81;
      FUN_00405374(&local_10,*(undefined4 *)(local_c + 4),puVar2);
      local_68 = (undefined1 *)0x6bdc8c;
      FUN_00405b74(&local_5c,local_10);
      local_68 = (undefined1 *)0x6bdc97;
      FUN_005e5b04(local_5c,&local_58);
      local_68 = (undefined1 *)0x6bdca5;
      FUN_00407318(param_1 + 4,local_58);
      local_68 = (undefined1 *)0x0;
      local_6c = (undefined1 *)0x0;
      local_70 = (undefined1 *)0x6bdcb1;
      FUN_0042bb4c(local_c);
      local_68 = (undefined1 *)0x6bdcc2;
      (**(code **)(**(int **)(param_1 + 4) + 0x8c))(*(int **)(param_1 + 4),&local_64);
      puVar2 = local_64;
      local_64 = (undefined1 *)0x6bdccd;
      FUN_00405564(&local_60,puVar2);
      local_64 = (undefined1 *)0x6bdcd8;
      FUN_0042c5a0(local_c,local_60);
      local_68 = local_c;
      local_6c = (undefined1 *)0x6bdce5;
      local_64 = puVar5;
      FUN_004a5a54();
      local_64 = (undefined1 *)0x6bdcf0;
      FUN_0042c228(puVar5,local_8);
    }
    goto LAB_006bdd60;
  }
  local_5c = (undefined1 *)0x0;
  local_60 = (undefined1 *)0x0;
  local_64 = (undefined1 *)0x6bd3e8;
  FUN_0042bb4c(local_c);
  local_5c = local_c;
  local_60 = local_8;
  local_64 = (undefined1 *)0x6bd3f5;
  FUN_004a5940();
  local_64 = (undefined1 *)0x6bd403;
  FUN_00405374(&local_10,*(undefined4 *)(local_c + 4));
  local_64 = (undefined1 *)0x6bd40e;
  FUN_00405b74(&local_34,local_10);
  local_64 = (undefined1 *)0x6bd419;
  FUN_005e5b04(local_34,&local_30);
  local_64 = (undefined1 *)0x6bd427;
  FUN_00407318(param_1 + 4,local_30);
  if (*(int *)(param_1 + 4) == 0) {
    local_68 = (undefined1 *)0x6bd47d;
    local_64 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_006bcf98();
  }
  else {
    local_64 = (undefined1 *)0x6bd440;
    cVar3 = (**(code **)(**(int **)(param_1 + 4) + 0x2c))(*(int **)(param_1 + 4),u_test_006bde78);
    local_64 = (undefined1 *)0x6bd459;
    (**(code **)(**(int **)(param_1 + 4) + 0x30))
              (*(int **)(param_1 + 4),u_test_006bde78,
               CONCAT31((int3)((uint)extraout_ECX >> 8),cVar3) ^ 1);
    local_64 = (undefined1 *)0x6bd469;
    cVar4 = (**(code **)(**(int **)(param_1 + 4) + 0x2c))(*(int **)(param_1 + 4),u_test_006bde78);
    if (cVar4 == cVar3) {
      local_68 = (undefined1 *)0x6bd474;
      local_64 = (undefined1 *)((int)register0x00000010 + -4);
      FUN_006bcf98();
    }
  }
  local_68 = &LAB_006bdb8c;
  local_6c = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_6c;
  local_70 = (undefined1 *)0x6bd49c;
  local_64 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_74 = (undefined1 *)
               (**(code **)(**(int **)(param_1 + 4) + 0x34))
                         (*(int **)(param_1 + 4),u_version_006bde88);
  if ((int)DAT_00785dbc >> 0x1f != extraout_EDX || DAT_00785dbc != puStack_74) {
    local_70 = (undefined1 *)0x6bd4c5;
    uVar6 = (**(code **)(**(int **)(param_1 + 4) + 0x34))(*(int **)(param_1 + 4),u_version_006bde88)
    ;
    if (extraout_EDX_00 == 0) {
      if (uVar6 < 0x606) {
LAB_006bd4d5:
        local_70 = (undefined1 *)0x0;
        puStack_74 = (undefined1 *)0x1;
        iStack_78 = 0x6bd4e9;
        (**(code **)(**(int **)(param_1 + 4) + 0x38))(*(int **)(param_1 + 4),&PTR_LAB_006bde9c);
      }
    }
    else if (extraout_EDX_00 < 0) goto LAB_006bd4d5;
    local_70 = (undefined1 *)0x6bd4f9;
    uVar6 = (**(code **)(**(int **)(param_1 + 4) + 0x34))(*(int **)(param_1 + 4),u_version_006bde88)
    ;
    if (extraout_EDX_01 == 0) {
      if (uVar6 < 0x605) {
LAB_006bd509:
        local_70 = (undefined1 *)0x0;
        puStack_74 = (undefined1 *)0x3;
        iStack_78 = 0x6bd51d;
        (**(code **)(**(int **)(param_1 + 4) + 0x38))
                  (*(int **)(param_1 + 4),&PTR_LAB_005a0049_1_006bdeb8);
        iStack_78 = 0x6bd52f;
        (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_AutoBad_006bded8,0);
        iStack_78 = 0x6bd541;
        (**(code **)(**(int **)(param_1 + 4) + 0x30))
                  (*(int **)(param_1 + 4),u_FriendHelp_006bdeec,1);
        iStack_78 = 0x6bd553;
        (**(code **)(**(int **)(param_1 + 4) + 0x30))
                  (*(int **)(param_1 + 4),u_BeikeExchangeYouji_006bdf08,1);
        iStack_78 = 0;
        pcStack_7c = (char *)0x1;
        ppuStack_80 = (undefined **)0x6bd567;
        (**(code **)(**(int **)(param_1 + 4) + 0x38))
                  (*(int **)(param_1 + 4),&PTR_LAB_0075003f_2_006bdf34);
      }
    }
    else if (extraout_EDX_01 < 0) goto LAB_006bd509;
    local_70 = (undefined1 *)0x6bd577;
    uVar6 = (**(code **)(**(int **)(param_1 + 4) + 0x34))(*(int **)(param_1 + 4),u_version_006bde88)
    ;
    if (extraout_EDX_02 == 0) {
      if (uVar6 < 0x603) {
LAB_006bd587:
        local_70 = (undefined1 *)0x6bd599;
        (**(code **)(**(int **)(param_1 + 4) + 0x30))
                  (*(int **)(param_1 + 4),u_TimeStopGift_006bdf5c,0);
      }
    }
    else if (extraout_EDX_02 < 0) goto LAB_006bd587;
    local_70 = (undefined1 *)0x6bd5a9;
    uVar6 = (**(code **)(**(int **)(param_1 + 4) + 0x34))(*(int **)(param_1 + 4),u_version_006bde88)
    ;
    if (extraout_EDX_03 == 0) {
      if (uVar6 < 0x602) {
LAB_006bd5b9:
        local_70 = (undefined1 *)0x6bd5cb;
        (**(code **)(**(int **)(param_1 + 4) + 0x30))
                  (*(int **)(param_1 + 4),u_AutoTimeFriend_006bdf7c,1);
        local_70 = (undefined1 *)0x6bd5dd;
        (**(code **)(**(int **)(param_1 + 4) + 0x30))
                  (*(int **)(param_1 + 4),u_TimeStopGift_006bdf5c,1);
      }
    }
    else if (extraout_EDX_03 < 0) goto LAB_006bd5b9;
    local_70 = (undefined1 *)0x6bd5ed;
    uVar6 = (**(code **)(**(int **)(param_1 + 4) + 0x34))(*(int **)(param_1 + 4),u_version_006bde88)
    ;
    if (extraout_EDX_04 == 0) {
      if (uVar6 < 0x600) {
LAB_006bd605:
        local_70 = (undefined1 *)0x6bd617;
        (**(code **)(**(int **)(param_1 + 4) + 0x30))
                  (*(int **)(param_1 + 4),u_OpenTimeLand_006bdfa0,1);
        local_70 = (undefined1 *)0x6bd629;
        (**(code **)(**(int **)(param_1 + 4) + 0x30))
                  (*(int **)(param_1 + 4),u_AutoTimeLimitedSeed_006bdfc0,1);
        local_70 = (undefined1 *)0x6bd635;
        local_24 = (undefined1 *)FUN_006549a0(PTR_DAT_006542d8,1);
        puStack_74 = &LAB_006bd6c1;
        iStack_78 = *in_FS_OFFSET;
        *in_FS_OFFSET = (int)&iStack_78;
        *(undefined1 *)((int)local_24 + 5) = 1;
        *(undefined1 *)((int)local_24 + 4) = 0;
        *(undefined4 *)((int)local_24 + 0x10) = 0;
        *(undefined4 *)((int)local_24 + 0xc) = 0;
        *(undefined4 *)((int)local_24 + 0x14) = 0;
        iVar8 = *(int *)PTR_DAT_007869e0;
        local_70 = (undefined1 *)((int)register0x00000010 + -4);
        if (-1 < iVar8 + -1) {
          iVar7 = 0;
          local_70 = (undefined1 *)((int)register0x00000010 + -4);
          do {
            if (iVar7 < 0x14) {
              *(undefined4 *)((int)local_24 + 8) = 10;
            }
            else {
              *(undefined4 *)((int)local_24 + 8) = 2;
            }
            pcStack_7c = (char *)0x6bd6a7;
            FUN_00654f14(local_24,*(undefined4 *)(param_1 + 4),iVar7);
            iVar7 = iVar7 + 1;
            iVar8 = iVar8 + -1;
          } while (iVar8 != 0);
        }
        puVar5 = local_70;
        *in_FS_OFFSET = iStack_78;
        local_70 = (undefined1 *)0x6bd6c8;
        puStack_74 = (undefined1 *)0x6bd6c0;
        FUN_004043ac(local_24,iStack_78,puVar5);
        return;
      }
    }
    else if (extraout_EDX_04 < 0) goto LAB_006bd605;
    local_70 = (undefined1 *)0x6bd6d8;
    uVar6 = (**(code **)(**(int **)(param_1 + 4) + 0x34))(*(int **)(param_1 + 4),u_version_006bde88)
    ;
    if (extraout_EDX_05 == 0) {
      if (uVar6 < 0x5ff) {
LAB_006bd6e8:
        local_70 = (undefined1 *)0x6bd6fa;
        (**(code **)(**(int **)(param_1 + 4) + 0x30))
                  (*(int **)(param_1 + 4),&PTR_LAB_00420044_4_006bdfec,1);
        local_70 = (undefined1 *)0x6bd70c;
        (**(code **)(**(int **)(param_1 + 4) + 0x30))
                  (*(int **)(param_1 + 4),&PTR_LAB_00420044_4_006be00c,1);
        local_70 = (undefined1 *)0x0;
        puStack_74 = (undefined1 *)0x0;
        iStack_78 = 0x6bd720;
        (**(code **)(**(int **)(param_1 + 4) + 0x38))
                  (*(int **)(param_1 + 4),&PTR_LAB_00420044_4_006be028);
        iStack_78 = 0;
        pcStack_7c = (char *)0x0;
        ppuStack_80 = (undefined **)0x6bd734;
        (**(code **)(**(int **)(param_1 + 4) + 0x38))
                  (*(int **)(param_1 + 4),&PTR_LAB_00420044_4_006be050);
      }
    }
    else if (extraout_EDX_05 < 0) goto LAB_006bd6e8;
    local_70 = (undefined1 *)0x6bd744;
    uVar6 = (**(code **)(**(int **)(param_1 + 4) + 0x34))(*(int **)(param_1 + 4),u_version_006bde88)
    ;
    if (extraout_EDX_06 == 0) {
      if (uVar6 < 0x5fe) {
LAB_006bd754:
        local_70 = (undefined1 *)0x6bd766;
        (**(code **)(**(int **)(param_1 + 4) + 0x30))
                  (*(int **)(param_1 + 4),u_HBOnlyWeekSeed_006be074,1);
      }
    }
    else if (extraout_EDX_06 < 0) goto LAB_006bd754;
    local_70 = (undefined1 *)0x6bd776;
    uVar6 = (**(code **)(**(int **)(param_1 + 4) + 0x34))(*(int **)(param_1 + 4),u_version_006bde88)
    ;
    if (extraout_EDX_07 == 0) {
      if (uVar6 < 0x5fd) {
LAB_006bd786:
        local_70 = (undefined1 *)0x0;
        puStack_74 = (undefined1 *)0x0;
        iStack_78 = 0x6bd79a;
        (**(code **)(**(int **)(param_1 + 4) + 0x38))
                  (*(int **)(param_1 + 4),u_HBOrderKeepCmb_006be098);
        iStack_78 = 0x6bd7ac;
        (**(code **)(**(int **)(param_1 + 4) + 0x30))
                  (*(int **)(param_1 + 4),&PTR_LAB_0075003f_2_006be0bc,1);
        iStack_78 = 0x6bd7be;
        (**(code **)(**(int **)(param_1 + 4) + 0x30))
                  (*(int **)(param_1 + 4),&PTR_LAB_0075003f_2_006be0e4,1);
      }
    }
    else if (extraout_EDX_07 < 0) goto LAB_006bd786;
    local_70 = (undefined1 *)0x6bd7ce;
    uVar6 = (**(code **)(**(int **)(param_1 + 4) + 0x34))(*(int **)(param_1 + 4),u_version_006bde88)
    ;
    if (extraout_EDX_08 == 0) {
      if (uVar6 < 0x5c6) {
LAB_006bd7de:
        local_70 = (undefined1 *)0x6bd7f0;
        (**(code **)(**(int **)(param_1 + 4) + 0x30))
                  (*(int **)(param_1 + 4),u_AutoAcceptFriends_006be110,1);
      }
    }
    else if (extraout_EDX_08 < 0) goto LAB_006bd7de;
    local_70 = (undefined1 *)0x6bd800;
    (**(code **)(**(int **)(param_1 + 4) + 0x34))(*(int **)(param_1 + 4),u_version_006bde88);
    local_70 = (undefined1 *)0x6bd81e;
    uVar6 = (**(code **)(**(int **)(param_1 + 4) + 0x34))(*(int **)(param_1 + 4),u_version_006bde88)
    ;
    if (extraout_EDX_09 == 0) {
      if (uVar6 < 0x5c4) {
LAB_006bd82e:
        local_70 = (undefined1 *)0x6bd840;
        (**(code **)(**(int **)(param_1 + 4) + 0x30))
                  (*(int **)(param_1 + 4),u_QTAutoUnlockOrder_006be138,1);
        local_70 = (undefined1 *)0x0;
        puStack_74 = (undefined1 *)0x1;
        iStack_78 = 0x6bd854;
        (**(code **)(**(int **)(param_1 + 4) + 0x38))
                  (*(int **)(param_1 + 4),u_QTAutoLevelUpNumb_006be160);
        iStack_78 = 0;
        pcStack_7c = (char *)0x5;
        ppuStack_80 = (undefined **)0x6bd868;
        (**(code **)(**(int **)(param_1 + 4) + 0x38))
                  (*(int **)(param_1 + 4),u_QTAutoLevelUpToDeep_006be188);
      }
    }
    else if (extraout_EDX_09 < 0) goto LAB_006bd82e;
    local_70 = (undefined1 *)0x6bd878;
    uVar6 = (**(code **)(**(int **)(param_1 + 4) + 0x34))(*(int **)(param_1 + 4),u_version_006bde88)
    ;
    if (extraout_EDX_10 == 0) {
      if (uVar6 < 0x5c3) {
LAB_006bd888:
        local_70 = (undefined1 *)0x6bd89a;
        (**(code **)(**(int **)(param_1 + 4) + 0x30))
                  (*(int **)(param_1 + 4),u_QTAutoLevelUpDeep_006be1b4,1);
      }
    }
    else if (extraout_EDX_10 < 0) goto LAB_006bd888;
    local_70 = (undefined1 *)0x6bd8aa;
    uVar6 = (**(code **)(**(int **)(param_1 + 4) + 0x34))(*(int **)(param_1 + 4),u_version_006bde88)
    ;
    if (extraout_EDX_11 == 0) {
      if (uVar6 < 0x5c2) {
LAB_006bd8ba:
        local_70 = (undefined1 *)0x0;
        puStack_74 = (undefined1 *)0x2;
        iStack_78 = 0x6bd8ce;
        (**(code **)(**(int **)(param_1 + 4) + 0x38))
                  (*(int **)(param_1 + 4),u_QTAutoOrderLow_006be1dc);
        iStack_78 = 0x6bd8e0;
        (**(code **)(**(int **)(param_1 + 4) + 0x30))
                  (*(int **)(param_1 + 4),u_QTExchange_CJLJ_006be200,1);
        iStack_78 = 0x6bd8f2;
        (**(code **)(**(int **)(param_1 + 4) + 0x30))
                  (*(int **)(param_1 + 4),u_QTExchange_ZJLJ_006be224,1);
        iStack_78 = 0x6bd904;
        (**(code **)(**(int **)(param_1 + 4) + 0x30))
                  (*(int **)(param_1 + 4),u_QTExchange_GJLJ_006be248,1);
        iStack_78 = 0x6bd916;
        (**(code **)(**(int **)(param_1 + 4) + 0x30))
                  (*(int **)(param_1 + 4),u_QTExchange_TJLJ_006be26c,1);
      }
    }
    else if (extraout_EDX_11 < 0) goto LAB_006bd8ba;
    local_70 = (undefined1 *)0x6bd926;
    uVar6 = (**(code **)(**(int **)(param_1 + 4) + 0x34))(*(int **)(param_1 + 4),u_version_006bde88)
    ;
    if (extraout_EDX_12 == 0) {
      if (uVar6 < 0x5c1) {
LAB_006bd936:
        local_70 = (undefined1 *)0x6bd948;
        (**(code **)(**(int **)(param_1 + 4) + 0x30))
                  (*(int **)(param_1 + 4),u_QTAutoOrder_006be290,1);
      }
    }
    else if (extraout_EDX_12 < 0) goto LAB_006bd936;
    local_70 = (undefined1 *)0x6bd958;
    uVar6 = (**(code **)(**(int **)(param_1 + 4) + 0x34))(*(int **)(param_1 + 4),u_version_006bde88)
    ;
    if (extraout_EDX_13 == 0) {
      if (uVar6 < 0x5c0) {
LAB_006bd968:
        local_70 = (undefined1 *)0x6bd97a;
        (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_QTAuto_006be2ac,1);
        local_70 = (undefined1 *)0x6bd98c;
        (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_QTAutoOil_006be2c0,1)
        ;
        local_70 = (undefined1 *)0x6bd99e;
        (**(code **)(**(int **)(param_1 + 4) + 0x30))(*(int **)(param_1 + 4),u_QTAutoGo_006be2d8,1);
      }
    }
    else if (extraout_EDX_13 < 0) goto LAB_006bd968;
    local_70 = (undefined1 *)0x6bd9ae;
    uVar6 = (**(code **)(**(int **)(param_1 + 4) + 0x34))(*(int **)(param_1 + 4),u_version_006bde88)
    ;
    if (extraout_EDX_14 == 0) {
      if (uVar6 < 0x5bf) {
LAB_006bd9be:
        local_70 = (undefined1 *)0x6bd9ce;
        iVar8 = (**(code **)(**(int **)(param_1 + 4) + 0x34))
                          (*(int **)(param_1 + 4),u_MPExchangeCmb_006be2f0);
        if (iVar8 == 0) {
          local_70 = (undefined1 *)0x6bd9ec;
          (**(code **)(**(int **)(param_1 + 4) + 0x30))
                    (*(int **)(param_1 + 4),u_MPExchange_White_006be310,1);
        }
        else if (iVar8 == 1) {
          local_70 = (undefined1 *)0x6bda00;
          (**(code **)(**(int **)(param_1 + 4) + 0x30))
                    (*(int **)(param_1 + 4),u_MPExchange_Yellow_006be338,1);
        }
        else if (iVar8 == 2) {
          local_70 = (undefined1 *)0x6bda14;
          (**(code **)(**(int **)(param_1 + 4) + 0x30))
                    (*(int **)(param_1 + 4),u_MPExchange_White_006be310,1);
          local_70 = (undefined1 *)0x6bda26;
          (**(code **)(**(int **)(param_1 + 4) + 0x30))
                    (*(int **)(param_1 + 4),u_MPExchange_Yellow_006be338,1);
        }
      }
    }
    else if (extraout_EDX_14 < 0) goto LAB_006bd9be;
    local_70 = (undefined1 *)((int)DAT_00785dbc >> 0x1f);
    puStack_74 = DAT_00785dbc;
    iStack_78 = 0x6bda3e;
    (**(code **)(**(int **)(param_1 + 4) + 0x38))(*(int **)(param_1 + 4),u_version_006bde88);
    iStack_78 = 0;
    pcStack_7c = (char *)0x0;
    ppuStack_80 = (undefined **)0x6bda4a;
    FUN_0042bb4c(local_c);
    iStack_78 = 0x6bda5b;
    (**(code **)(**(int **)(param_1 + 4) + 0x8c))(*(int **)(param_1 + 4),&local_3c);
    local_70 = (undefined1 *)0x6bda66;
    FUN_00405564(&local_38,local_3c);
    local_70 = (undefined1 *)0x6bda71;
    FUN_0042c5a0(local_c,local_38);
    puStack_74 = local_c;
    iStack_78 = 0x6bda7e;
    local_70 = puVar5;
    FUN_004a5a54();
    local_70 = (undefined1 *)0x6bda89;
    FUN_0042c228(puVar5,local_8);
  }
  local_70 = (undefined1 *)0x6bda99;
  uVar6 = (**(code **)(**(int **)(param_1 + 4) + 0x34))(*(int **)(param_1 + 4),u_version_006bde88);
  if (extraout_EDX_15 == 0) {
    if (uVar6 < 0x522) {
LAB_006bdab1:
      local_70 = (undefined1 *)0x6bdac6;
      FUN_004055e8(&local_40,*(undefined4 *)PTR_DAT_00786f54,s_Data_mdb_006be364);
      local_70 = (undefined1 *)0x6bdace;
      cVar3 = FUN_0040d7ec(local_40);
      if (cVar3 != '\0') {
        local_70 = (undefined1 *)0x6bdaeb;
        FUN_004055e8(&local_44,*(undefined4 *)PTR_DAT_00786f54,s_Data_mdb_006be364);
        local_70 = (undefined1 *)0x6bdaf3;
        FUN_0040da04(local_44);
        puStack_74 = &LAB_006bdb75;
        iStack_78 = *in_FS_OFFSET;
        *in_FS_OFFSET = (int)&iStack_78;
        pcStack_7c = s_DataBase_006be378;
        ppuStack_80 = &PTR_LAB_006e695f_3_006be384;
        iStack_84 = 0x6bdb1d;
        local_70 = (undefined1 *)((int)register0x00000010 + -4);
        local_20 = (undefined1 *)FUN_0042c5e0(PTR_PTR_00426b38,1,DAT_00788668);
        ppuStack_80 = (undefined **)&LAB_006bdb64;
        iStack_84 = *in_FS_OFFSET;
        *in_FS_OFFSET = (int)&iStack_84;
        pcStack_7c = (undefined1 *)((int)register0x00000010 + -4);
        FUN_004055e8(&local_48,*(undefined4 *)PTR_DAT_00786f54,s_Data_mdb_006be364);
        FUN_0042c228(local_20,local_48);
        pcVar1 = pcStack_7c;
        *in_FS_OFFSET = iStack_84;
        pcStack_7c = &DAT_006bdb6b;
        ppuStack_80 = (undefined **)0x6bdb63;
        FUN_004043ac(local_20,iStack_84,pcVar1);
        return;
      }
    }
  }
  else if (extraout_EDX_15 < 0) goto LAB_006bdab1;
  *in_FS_OFFSET = (int)local_6c;
LAB_006bdd60:
  puVar2 = local_4c;
  *in_FS_OFFSET = (int)local_60;
  *in_FS_OFFSET = (int)puStack_54;
  local_4c = &LAB_006bddaf;
  local_50 = (undefined1 *)0x6bdd9f;
  FUN_004043ac(local_c,puStack_54,puVar2);
  local_50 = (undefined1 *)0x6bdda7;
  FUN_004043ac(puVar5);
  return;
}

