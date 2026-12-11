// rea decompile_all
// name: FUN_0075353c
// address: 0x75353c
// body: available
// range: 0x75353c-0x75379f inclusive
// range: 0x7537aa-0x7537e8 inclusive
// range: 0x7537f3-0x7538a7 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x753572 (push 0x7538a8 followed by fs-segment stack chaining); handler 0x7538a8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x753580 (push 0x7537e9 followed by fs-segment stack chaining); handler 0x7537e9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7536b2 (push 0x7537a0 followed by fs-segment stack chaining); handler 0x7537a0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0075353c(int param_1,undefined4 param_2)

{
  undefined *puVar1;
  undefined1 *puVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int *in_FS_OFFSET;
  undefined1 uVar6;
  undefined4 local_a4;
  int *local_a0;
  undefined4 local_9c;
  int *local_98;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  int *local_80;
  undefined4 local_7c;
  undefined4 local_78;
  int *local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined *local_68;
  undefined4 local_64;
  undefined *puStack_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined1 *local_54;
  undefined1 *local_50;
  undefined *puStack_4c;
  undefined4 uStack_48;
  undefined4 local_44;
  undefined4 *local_40;
  undefined4 local_3c;
  int local_38;
  undefined1 *puStack_34;
  int iStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  int iStack_24;
  int *local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_14 = (int *)&DAT_00000013;
  do {
    local_c = 0;
    local_14 = (int *)((int)local_14 + -1);
  } while (local_14 != (int *)0x0);
  LOCK();
  UNLOCK();
  iStack_24 = 0x753567;
  local_8 = local_14;
  FUN_00405e38(&local_64,PTR_DAT_006cc4e0);
  puStack_28 = &LAB_007538a8;
  puStack_2c = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_2c;
  uVar6 = 1;
  puStack_34 = &LAB_007537e9;
  local_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_38;
  local_3c = 0x753599;
  iStack_30 = (int)register0x00000010 + -4;
  iStack_24 = (int)register0x00000010 + -4;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCTimeNPCFavorGift_00753910,
               s_https___nc_qzone_qq_com_cgi_bin__007538c4);
  local_5c = 0;
  local_58 = 0;
  local_54 = (undefined1 *)0x0;
  local_50 = (undefined1 *)0x0;
  local_38 = 0;
  local_3c = 1;
  local_40 = &local_8;
  local_44 = 0x7535db;
  FUN_006ebda4(param_1,0x48,&local_64);
  local_44 = 0x7535e6;
  FUN_00405b74(&local_68,local_8);
  local_44 = 0x7535f1;
  FUN_005e5b04(local_68,&local_14);
  local_44 = 0x753601;
  (**(code **)(*local_14 + 0x4c))(local_14,u_ecode_00753928,&local_6c);
  local_44 = 0x75360e;
  FUN_00405cb0(local_6c,&DAT_00753938);
  if ((bool)uVar6) {
    local_44 = 0x75361e;
    FUN_0040d0a8(param_2,&local_7c);
    local_44 = 0x753629;
    FUN_00405b74(&local_78,local_7c);
    local_44 = 0x75363a;
    (**(code **)(**(int **)(param_1 + 0x69c) + 0x24))(*(int **)(param_1 + 0x69c),local_78,&local_74)
    ;
    local_44 = 0x75364a;
    (**(code **)(*local_74 + 0x4c))(local_74,u_name_00753940,&local_70);
    local_44 = 0x753655;
    FUN_00405564(&local_c,local_70);
    local_44 = 0x753662;
    uStack_48 = (**(code **)(*local_14 + 0x34))(local_14,u_favor_flag_00753950);
    puStack_4c = (undefined *)0x753671;
    FUN_0040d0a8(param_2,&local_88);
    puStack_4c = (undefined *)0x75367f;
    FUN_00405b74(&local_84,local_88);
    puStack_4c = (undefined *)0x753690;
    (**(code **)(**(int **)(param_1 + 0x69c) + 0x24))(*(int **)(param_1 + 0x69c),local_84,&local_80)
    ;
    puStack_4c = (undefined *)0x75369d;
    (**(code **)(*local_80 + 0x38))(local_80,u_favor_flag_00753950);
    puStack_4c = (undefined *)0x7536a7;
    FUN_0074d978(param_1,local_14);
    local_50 = &LAB_007537a0;
    local_54 = (undefined1 *)*in_FS_OFFSET;
    *in_FS_OFFSET = (int)&local_54;
    local_58 = 0x7536c2;
    puStack_4c = (undefined *)((int)register0x00000010 + -4);
    iVar3 = (**(code **)(*local_14 + 0x5c))(local_14,&PTR_DAT_0075396c);
    if (iVar3 != 0) {
      local_58 = 0x7536d7;
      iVar3 = (**(code **)(*local_14 + 0x5c))(local_14,&PTR_DAT_0075396c);
      iVar3 = *(int *)(iVar3 + 8);
      if (-1 < iVar3 + -1) {
        iVar5 = 0;
        do {
          local_58 = 0x7536f4;
          FUN_00405b74(&local_90,local_10);
          local_58 = local_90;
          local_5c = 0x753707;
          uVar4 = (**(code **)(*local_14 + 0x5c))(local_14,&PTR_DAT_0075396c);
          local_5c = 0x753714;
          FUN_005ecadc(uVar4,iVar5,&local_98);
          local_5c = 0x75372a;
          (**(code **)(*local_98 + 0x4c))(local_98,u_name_00753940,&local_94);
          local_5c = local_94;
          puStack_60 = &DAT_00753978;
          local_64 = 0x753742;
          uVar4 = (**(code **)(*local_14 + 0x5c))(local_14,&PTR_DAT_0075396c);
          local_64 = 0x75374f;
          FUN_005ecadc(uVar4,iVar5,&local_a0);
          local_64 = 0x753765;
          (**(code **)(*local_a0 + 0x4c))(local_a0,&DAT_00753980,&local_9c);
          local_64 = local_9c;
          local_68 = &DAT_0075398c;
          local_6c = 0x753780;
          FUN_00405c68(&local_8c,5);
          local_58 = 0x75378e;
          FUN_00405564(&local_10,local_8c);
          iVar5 = iVar5 + 1;
          iVar3 = iVar3 + -1;
        } while (iVar3 != 0);
      }
    }
    puVar1 = puStack_4c;
    *in_FS_OFFSET = (int)local_54;
    puStack_4c = &DAT_00753998;
    local_50 = (undefined1 *)local_c;
    local_54 = &LAB_007539b8;
    local_58 = local_10;
    local_5c = 0x7537ca;
    FUN_0040565c(&local_a4,4,puVar1);
    local_44 = 0x7537df;
    FUN_006d28f8(PTR_DAT_006cc754,local_a4,0xff);
  }
  iVar3 = local_38;
  *in_FS_OFFSET = (int)local_40;
  local_38 = 0x7537fb;
  FUN_00407300(&local_14,local_40,iVar3);
  puVar2 = puStack_2c;
  *in_FS_OFFSET = (int)puStack_34;
  puStack_2c = &LAB_007538b2;
  iStack_30 = 0x753813;
  FUN_004052dc(&local_a4,puStack_34,puVar2);
  iStack_30 = 0x75381e;
  FUN_00407300(&local_a0);
  iStack_30 = 0x753829;
  FUN_004059e8(&local_9c);
  iStack_30 = 0x753834;
  FUN_00407300(&local_98);
  iStack_30 = 0x753844;
  FUN_00405a00(&local_94,3);
  iStack_30 = 0x75384f;
  FUN_004052dc(&local_88);
  iStack_30 = 0x753857;
  FUN_004059e8(&local_84);
  iStack_30 = 0x75385f;
  FUN_00407300(&local_80);
  iStack_30 = 0x753867;
  FUN_004052dc(&local_7c);
  iStack_30 = 0x75386f;
  FUN_004059e8(&local_78);
  iStack_30 = 0x753877;
  FUN_00407300(&local_74);
  iStack_30 = 0x753884;
  FUN_00405a00(&local_70,3);
  iStack_30 = 0x753892;
  FUN_00405f08(&local_64,PTR_DAT_006cc4e0);
  iStack_30 = 0x75389a;
  FUN_00407300(&local_14);
  iStack_30 = 0x7538a7;
  FUN_00405300(&local_10,3);
  return;
}

