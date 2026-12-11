// rea decompile_all
// name: FUN_006e0d04
// address: 0x6e0d04
// body: available
// range: 0x6e0d04-0x6e0eae inclusive
// range: 0x6e102b-0x6e1e41 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e0d48 (push 0x6e1e96 followed by fs-segment stack chaining); handler 0x6e1e96 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e0d56 (push 0x6e1e53 followed by fs-segment stack chaining); handler 0x6e1e53 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e0d84 (push 0x6e1e42 followed by fs-segment stack chaining); handler 0x6e1e42 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006e0d04(undefined4 param_1,undefined4 *param_2,undefined4 param_3,int *param_4)

{
  int iVar1;
  undefined1 *puVar2;
  char cVar3;
  undefined4 uVar4;
  uint uVar5;
  int iVar6;
  undefined4 unaff_EBX;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  int *piVar7;
  int iVar8;
  undefined4 *in_FS_OFFSET;
  bool bVar9;
  float10 in_ST0;
  undefined1 uStack00000000;
  undefined4 local_e0;
  undefined4 local_dc;
  undefined4 local_d8;
  undefined4 local_d4;
  undefined4 local_d0;
  undefined4 local_cc;
  undefined4 local_c8;
  undefined4 local_c4;
  undefined4 local_c0;
  undefined4 local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  int local_6c [4];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined8 local_48;
  undefined4 local_40;
  undefined1 *local_3c;
  undefined1 *local_38;
  int *local_34;
  undefined1 *local_30;
  undefined1 *local_2c;
  undefined4 local_28;
  undefined1 *local_24;
  undefined1 *local_20;
  undefined4 local_10;
  undefined8 local_c;
  
  iVar6 = 0x1b;
  do {
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  LOCK();
  local_c = 0.0;
  UNLOCK();
  local_20 = (undefined1 *)0x0;
  piVar7 = local_6c;
  for (iVar6 = 0xe; puVar2 = local_20, iVar6 != 0; iVar6 = iVar6 + -1) {
    *piVar7 = *param_4;
    param_4 = param_4 + 1;
    piVar7 = piVar7 + 1;
  }
  local_20 = (undefined1 *)0x6e0d3d;
  FUN_0040604c(local_6c,PTR_DAT_006cc510);
  local_24 = &LAB_006e1e96;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_30 = &LAB_006e1e53;
  local_34 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_34;
  local_38 = (undefined1 *)0x6e0d60;
  local_2c = (undefined1 *)(local_6c + 0x1a);
  local_20 = (undefined1 *)(local_6c + 0x1a);
  (**(code **)(*(int *)*param_2 + 0x44))();
  local_38 = (undefined1 *)0x6e0d6c;
  local_34 = (int *)FUN_0040437c(PTR_PTR_00426744,1);
  local_38 = (undefined1 *)0x6e0d79;
  FUN_0042b26c(local_34,0x7c);
  local_3c = &LAB_006e1e42;
  local_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_40;
  local_38 = (undefined1 *)(local_6c + 0x1a);
  if (&uStack00000000 != &DAT_00000004) {
    local_48._4_4_ = 0x6e0d9c;
    local_38 = (undefined1 *)(local_6c + 0x1a);
    FUN_0042afa4(*param_2,s_validatemsg_006e1eb0,local_6c + 0x1a);
  }
  local_48._4_4_ = 0x6e0da3;
  FUN_006dd1dc(param_1);
  local_c = (double)in_ST0;
  local_4c = 0x6e0db7;
  local_48 = local_c;
  uVar4 = FUN_006cc9f0(PTR_DAT_006cc700);
  local_4c = 0x6e0dc1;
  local_48._0_4_ = uVar4;
  FUN_0040d194(&local_10);
  local_48._4_4_ = local_6c[3];
  local_48._0_4_ = local_6c[2];
  local_4c = 0x6e0dcf;
  FUN_0040d194(local_6c + 0x14);
  local_48._4_4_ = local_58;
  local_48._0_4_ = local_5c;
  local_4c = 0x6e0ddd;
  FUN_0040d194(local_6c + 0x15);
  local_48._4_4_ = *(undefined4 *)(*(int *)PTR_DAT_00786c48 + 0x24);
  local_48._0_4_ = *(int *)(*(int *)PTR_DAT_00786c48 + 0x20);
  local_4c = 0x6e0df2;
  FUN_0040d194(local_6c + 0x16);
  local_48._4_4_ = 0x6e0dfd;
  FUN_0040d0a8(local_50,&local_20);
  local_48._4_4_ = 0x6e0e08;
  FUN_00405374(&local_24,local_54);
  local_48._4_4_ = 0x6e0e13;
  FUN_0040d0a8(local_3c,&local_28);
  local_48._4_4_ = 0x6e0e1e;
  FUN_0040d0a8(local_4c,&local_30);
  local_48._4_4_ = 0x6e0e2c;
  FUN_00405374(&local_2c,DAT_0078da70);
  local_48._4_4_ = 0x6e0e3b;
  FUN_0042afa4(*param_2,s_farmTime_006e1ec4,local_10);
  local_48._4_4_ = 0x6e0e4a;
  FUN_0042afa4(*param_2,&DAT_006e1ed8,unaff_EBX);
  local_48._4_4_ = 0x6e0e5b;
  FUN_0042afa4(*param_2,s_appid_006e1ef4,&DAT_006e1ee8);
  cVar3 = (char)puVar2;
  if ((((cVar3 == '\0') || (cVar3 == '\x15')) || (cVar3 == '\x1a')) ||
     (((byte)(cVar3 - 0x30U) < 3 || (cVar3 == '5')))) {
    local_48._4_4_ = 0x6e0e82;
    FUN_0042afa4(*param_2,&PTR_LAB_006e1f04,unaff_EDI);
  }
  if ((cVar3 == '0') || (cVar3 == '5')) {
    local_48._4_4_ = 0x6e0e9b;
    FUN_0042afa4(*param_2,&DAT_006e1f10,local_2c);
  }
  uVar5 = (uint)puVar2 & 0xff;
  bVar9 = uVar5 == 0x5e;
  switch(uVar5) {
  case 0:
    local_48._4_4_ = 0x6e1070;
    FUN_0042afa4(*param_2,&DAT_006e1f64,&DAT_006e1f58);
    local_48._4_4_ = 0x6e1081;
    FUN_0042afa4(*param_2,s_newitem_006e1f80,&DAT_006e1f74);
    break;
  case 1:
    local_48._4_4_ = 0x6e16c6;
    FUN_0042afa4(*param_2,&PTR_DAT_006e2164,local_20);
    local_48._4_4_ = 0x6e16d5;
    FUN_0042afa4(*param_2,s_number_006e2170,local_28);
    local_48._4_4_ = 0x6e16e3;
    FUN_0040d0a8((int)local_48,&local_bc);
    local_48._4_4_ = 0x6e16f5;
    FUN_0042afa4(*param_2,s_cType_006e2180,local_bc);
    break;
  case 2:
    local_48._4_4_ = 0x6e1407;
    FUN_0042afa4(*param_2,s_serial_006e20c4,&DAT_006e2078);
    local_48._4_4_ = 0x6e1418;
    FUN_0042afa4(*param_2,s_serialIndex_006e20d4,&DAT_006e1f58);
    local_48._4_4_ = 0x6e1429;
    FUN_0042afa4(*param_2,s_harvesttype_006e20b0,&DAT_006e1f74);
    local_48._4_4_ = 0x6e143a;
    FUN_0042afa4(*param_2,s_version_006e2084,&DAT_006e1f58);
    break;
  case 3:
    local_48._4_4_ = 0x6e13cf;
    FUN_0042afa4(*param_2,&DAT_006e2000,&DAT_006e2078);
    local_48._4_4_ = 0x6e13e0;
    FUN_0042afa4(*param_2,s_harvesttype_006e20b0,&DAT_006e1f58);
    local_48._4_4_ = 0x6e13f1;
    FUN_0042afa4(*param_2,s_version_006e2084,&DAT_006e1f58);
    break;
  case 4:
    local_48._4_4_ = 0x6e13b9;
    FUN_0042afa4(*param_2,&DAT_006e20a0,&DAT_006e2094);
    break;
  case 5:
    local_48._4_4_ = 0x6e1093;
    FUN_004056e8(local_20,&DAT_006e1f90);
    if (!bVar9) {
      local_48._4_4_ = 0x6e10a4;
      FUN_0042afa4(*param_2,&DAT_006e1f9c,local_20);
    }
    if (local_24 != (undefined1 *)0x0) {
      local_48._4_4_ = 0x6e10bd;
      FUN_0042afa4(*param_2,&DAT_006e1fac,local_24);
    }
    break;
  case 7:
    local_48._4_4_ = 0x6e10d3;
    FUN_0042afa4(*param_2,&DAT_006e1fac,&DAT_006e1f58);
    local_48._4_4_ = 0x6e10e2;
    FUN_0042afa4(*param_2,s_toolid_006e1fb8,local_24);
    local_48._4_4_ = 0x6e10f1;
    FUN_0042afa4(*param_2,&DAT_006e1fc8,local_20);
    break;
  case 8:
    local_48._4_4_ = 0x6e1107;
    FUN_0042afa4(*param_2,&DAT_006e1fac,&DAT_006e1f58);
    local_48._4_4_ = 0x6e1116;
    FUN_0042afa4(*param_2,&PTR_DAT_006e1fd8,local_20);
    local_48._4_4_ = 0x6e1121;
    FUN_0040d0a8((int)local_48,&local_70);
    local_48._4_4_ = 0x6e1130;
    FUN_0042afa4(*param_2,&DAT_006e1fe4,local_70);
    local_48._4_4_ = 0x6e113f;
    FUN_0042afa4(*param_2,&DAT_006e1fc8,local_24);
    break;
  case 9:
    if (local_24 != (undefined1 *)0x0) {
      local_48._4_4_ = 0x6e1182;
      FUN_0042afa4(*param_2,&DAT_006e2000,&DAT_006e1f58);
      local_48._4_4_ = 0x6e1191;
      FUN_0042afa4(*param_2,&DAT_006e2010,local_24);
      local_48._4_4_ = 0x6e11a0;
      FUN_0042afa4(*param_2,s_stage_006e2020,local_20);
    }
    break;
  case 10:
    local_48._4_4_ = 0x6e11ca;
    FUN_0042afa4(*param_2,s_appid_006e1ef4,&DAT_006e1ee8);
    break;
  case 0xb:
    local_48._4_4_ = 0x6e1153;
    FUN_0042afa4(*param_2,s_toolid_006e1fb8,local_20);
    local_48._4_4_ = 0x6e1162;
    FUN_0042afa4(*param_2,s_payid_006e1ff0,local_24);
    break;
  case 0xe:
    local_48._4_4_ = 0x6e11b4;
    FUN_0042afa4(*param_2,&DAT_006e2030,unaff_ESI);
    break;
  case 0xf:
    local_48._4_4_ = 0x6e1be1;
    FUN_0042afa4(*param_2,&DAT_006e1fac,local_20);
    break;
  case 0x10:
    local_48._4_4_ = 0x6e1bcd;
    FUN_0042afa4(*param_2,&DAT_006e2000,&DAT_006e1f58);
    break;
  case 0x13:
    local_48._4_4_ = 0x6e1bb7;
    FUN_0042afa4(*param_2,&PTR_LAB_0074706e_1_006e2330,&DAT_006e1f58);
    break;
  case 0x14:
    local_48._4_4_ = 0x6e103c;
    FUN_0042afa4(*param_2,&DAT_006e1f30,&DAT_006e1f20);
    local_48._4_4_ = 0x6e104d;
    FUN_0042afa4(*param_2,&PTR_LAB_00746360_1_006e1f4c,&DAT_006e1f40);
    local_48._4_4_ = 0x6e105a;
    (**(code **)(*(int *)*param_2 + 0x38))((int *)*param_2,DAT_0078db74);
    break;
  case 0x15:
    local_48._4_4_ = 0x6e11f4;
    FUN_0042afa4(*param_2,s_regist_006e2050,&DAT_006e1f58);
    local_48._4_4_ = 0x6e1203;
    FUN_0042afa4(*param_2,&PTR_LAB_006e2060,unaff_ESI);
    break;
  case 0x16:
    local_48._4_4_ = 0x6e1213;
    FUN_0040d0a8(local_50,&local_74);
    local_48._4_4_ = 0x6e1222;
    FUN_0042afa4(*param_2,&DAT_006e1fac,local_74);
    local_48._4_4_ = 0x6e122d;
    FUN_0040d0a8(local_3c,&local_78);
    local_48._4_4_ = 0x6e123c;
    FUN_0042afa4(*param_2,&DAT_006e1fe4,local_78);
    local_48._4_4_ = 0x6e1247;
    FUN_0040d0a8((int)local_48,&local_7c);
    local_48._4_4_ = 0x6e1256;
    FUN_0042afa4(*param_2,&DAT_006e2000,local_7c);
    break;
  case 0x17:
  case 0x18:
    local_48._4_4_ = 0x6e1266;
    FUN_0040d0a8(local_50,&local_80);
    local_48._4_4_ = 0x6e1275;
    FUN_0042afa4(*param_2,&PTR_DAT_006e206c,local_80);
    local_48._4_4_ = 0x6e1280;
    FUN_0040d0a8((int)local_48,&local_84);
    local_48._4_4_ = 0x6e128f;
    FUN_0042afa4(*param_2,s_index_006e2040,local_84);
    break;
  case 0x19:
    local_48._4_4_ = 0x6e134a;
    FUN_0040d0a8(local_50,&local_98);
    local_48._4_4_ = 0x6e135c;
    FUN_0042afa4(*param_2,&DAT_006e1fac,local_98);
    local_48._4_4_ = 0x6e136a;
    FUN_0040d0a8(local_3c,&local_9c);
    local_48._4_4_ = 0x6e137c;
    FUN_0042afa4(*param_2,&DAT_006e1fe4,local_9c);
    break;
  case 0x1a:
    local_48._4_4_ = 0x6e12a2;
    FUN_0040d0a8(local_50,&local_88);
    local_48._4_4_ = 0x6e12b4;
    FUN_0042afa4(*param_2,&PTR_DAT_006e206c,local_88);
    local_48._4_4_ = 0x6e12c2;
    FUN_0040d0a8((int)local_48,&local_8c);
    local_48._4_4_ = 0x6e12d4;
    FUN_0042afa4(*param_2,s_index_006e2040,local_8c);
    local_48._4_4_ = 0x6e12e3;
    FUN_0042afa4(*param_2,&PTR_LAB_006e2060,unaff_ESI);
    break;
  case 0x1b:
    local_48._4_4_ = 0x6e12f6;
    FUN_0040d0a8(local_50,&local_90);
    local_48._4_4_ = 0x6e1308;
    FUN_0042afa4(*param_2,&PTR_DAT_006e206c,local_90);
    local_48._4_4_ = 0x6e1316;
    FUN_0040d0a8((int)local_48,&local_94);
    local_48._4_4_ = 0x6e1328;
    FUN_0042afa4(*param_2,s_index_006e2040,local_94);
    local_48._4_4_ = 0x6e1337;
    FUN_0042afa4(*param_2,&DAT_006e1fe4,local_28);
    break;
  case 0x1d:
  case 0x1e:
    local_48._4_4_ = 0x6e11de;
    FUN_0042afa4(*param_2,s_index_006e2040,local_20);
    break;
  case 0x21:
    local_48._4_4_ = 0x6e193a;
    FUN_0042afa4(*param_2,&DAT_006e1fac,local_20);
    break;
  case 0x22:
    local_48._4_4_ = 0x6e19ad;
    FUN_0042afa4(*param_2,s_ownerId_006e2274,unaff_EBX);
    break;
  case 0x24:
  case 0x26:
  case 0x28:
    local_48._4_4_ = 0x6e194e;
    FUN_0042afa4(*param_2,&DAT_006e1fac,local_20);
    break;
  case 0x27:
    local_48._4_4_ = 0x6e1962;
    FUN_0042afa4(*param_2,&DAT_006e1fac,local_20);
    local_48._4_4_ = 0x6e1971;
    FUN_0042afa4(*param_2,&DAT_006e1fe4,local_28);
    break;
  case 0x2a:
    local_48._4_4_ = 0x6e1985;
    FUN_0042afa4(*param_2,&DAT_006e1fe4,local_28);
    break;
  case 0x2c:
    local_48._4_4_ = 0x6e1999;
    FUN_0042afa4(*param_2,&DAT_006e2030,unaff_ESI);
    break;
  case 0x2e:
    local_48._4_4_ = 0x6e156a;
    FUN_0042b26c(local_34,0x2c);
    local_48._4_4_ = 0x6e157c;
    iVar6 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_00786c48 + 0xf4));
    if (-1 < iVar6 + -1) {
      iVar8 = 0;
      do {
        iVar1 = *(int *)(*(int *)(*(int *)PTR_DAT_00786c48 + 0xf4) + iVar8 * 4);
        local_48._4_4_ = *(undefined4 *)(iVar1 + 0x24);
        local_48._0_4_ = *(int *)(iVar1 + 0x20);
        local_4c = 0x6e15a7;
        FUN_0040d194(&local_ac);
        local_48._4_4_ = 0x6e15b5;
        (**(code **)(*local_34 + 0x38))(local_34,local_ac);
        iVar8 = iVar8 + 1;
        iVar6 = iVar6 + -1;
      } while (iVar6 != 0);
    }
    local_48._4_4_ = 0x6e15c7;
    FUN_0042a4a4(local_34,&local_b0);
    local_48._4_4_ = 0x6e15d9;
    FUN_0042afa4(*param_2,s_friend_uids_006e2124,local_b0);
    local_48._4_4_ = 0x6e15e1;
    (**(code **)(*local_34 + 0x44))();
    local_48._4_4_ = 0x6e15f3;
    iVar6 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_00786c48 + 0xf4));
    if (-1 < iVar6 + -1) {
      iVar8 = 0;
      do {
        iVar1 = *(int *)(*(int *)(*(int *)PTR_DAT_00786c48 + 0xf4) + iVar8 * 4);
        local_48._4_4_ = *(undefined4 *)(iVar1 + 0x2c);
        local_48._0_4_ = *(int *)(iVar1 + 0x28);
        local_4c = 0x6e161e;
        FUN_0040d194(&local_b4);
        local_48._4_4_ = 0x6e162c;
        (**(code **)(*local_34 + 0x38))(local_34,local_b4);
        iVar8 = iVar8 + 1;
        iVar6 = iVar6 + -1;
      } while (iVar6 != 0);
    }
    local_48._4_4_ = 0x6e163e;
    FUN_0042a4a4(local_34,&local_b8);
    local_48._4_4_ = 0x6e1650;
    FUN_0042afa4(*param_2,s_friend_uins_006e2138,local_b8);
    local_48._4_4_ = 0x6e1661;
    FUN_0042afa4(*param_2,&DAT_006e2158,&DAT_006e214c);
    break;
  case 0x2f:
    local_48._4_4_ = 0x6e14cd;
    iVar6 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_00786c48 + 0xf4));
    if (-1 < iVar6 + -1) {
      iVar8 = 0;
      do {
        iVar1 = *(int *)(*(int *)(*(int *)PTR_DAT_00786c48 + 0xf4) + iVar8 * 4);
        local_48._4_4_ = *(undefined4 *)(iVar1 + 0x24);
        local_48._0_4_ = *(int *)(iVar1 + 0x20);
        local_4c = 0x6e14f8;
        FUN_0040d194(&local_a0);
        local_48._4_4_ = 0x6e1506;
        (**(code **)(*local_34 + 0x38))(local_34,local_a0);
        iVar8 = iVar8 + 1;
        iVar6 = iVar6 + -1;
      } while (iVar6 != 0);
    }
    local_48._4_4_ = 0x6e1518;
    FUN_0042a4a4(local_34,&local_a4);
    local_48._4_4_ = 0x6e152a;
    FUN_0042afa4(*param_2,s_uidlist_006e20f4,local_a4);
    local_48._4_4_ = 0x6e1538;
    FUN_0040d0a8((int)local_48,&local_a8);
    local_48._4_4_ = 0x6e154a;
    FUN_0042afa4(*param_2,s_optflag_006e2104,local_a8);
    local_48._4_4_ = 0x6e155b;
    FUN_0042afa4(*param_2,s_expflag_006e2114,&DAT_006e1f90);
    break;
  case 0x30:
    local_48._4_4_ = 0x6e1392;
    FUN_0042afa4(*param_2,&DAT_006e2000,&DAT_006e2078);
    local_48._4_4_ = 0x6e13a3;
    FUN_0042afa4(*param_2,s_version_006e2084,&DAT_006e1f58);
    break;
  case 0x31:
    local_48._4_4_ = 0x6e1484;
    FUN_0042afa4(*param_2,&DAT_006e2000,&DAT_006e1f74);
    local_48._4_4_ = 0x6e1493;
    FUN_0042afa4(*param_2,&PTR_DAT_006e20e8,local_30);
    local_48._4_4_ = 0x6e14a2;
    FUN_0042afa4(*param_2,&DAT_006e1fe4,local_28);
    break;
  case 0x32:
    local_48._4_4_ = 0x6e1450;
    FUN_0042afa4(*param_2,&DAT_006e2000,&DAT_006e1f58);
    local_48._4_4_ = 0x6e145f;
    FUN_0042afa4(*param_2,&PTR_DAT_006e20e8,local_30);
    local_48._4_4_ = 0x6e146e;
    FUN_0042afa4(*param_2,&DAT_006e1fe4,local_28);
    break;
  case 0x35:
    local_48._4_4_ = 0x6e1677;
    FUN_0042afa4(*param_2,s_serial_006e20c4,&DAT_006e2078);
    if ((*(int *)(*(int *)PTR_DAT_00786c48 + 0x24) == local_6c[3]) &&
       (*(int *)(*(int *)PTR_DAT_00786c48 + 0x20) == local_6c[2])) {
      local_48._4_4_ = 0x6e16a4;
      FUN_0042afa4(*param_2,&PTR_LAB_006e1f04,0);
      local_48._4_4_ = 0x6e16b2;
      FUN_0042afa4(*param_2,&DAT_006e1f10,0);
    }
    break;
  case 0x38:
    local_48._4_4_ = 0x6e1784;
    FUN_0042afa4(*param_2,&PTR_DAT_006e2164,local_20);
    local_48._4_4_ = 0x6e1793;
    FUN_0042afa4(*param_2,&DAT_006e1fe4,local_28);
    break;
  case 0x39:
    local_48._4_4_ = 0x6e17a9;
    FUN_0042afa4(*param_2,s_saleAll_006e21d4,&DAT_006e1f58);
    break;
  case 0x3b:
    local_48._4_4_ = 0x6e19d8;
    FUN_0042afa4(*param_2,&PTR_LAB_006e2060,DAT_0078da64);
    local_48._4_4_ = 0x6e19e9;
    FUN_0042afa4(*param_2,s_appid_006e1ef4,&DAT_006e1ee8);
    local_48._4_4_ = 0x6e19f8;
    FUN_0042afa4(*param_2,s_action_006e2284,local_20);
    local_48._4_4_ = 0x6e1a07;
    FUN_0042afa4(*param_2,s_id_list_006e2294,local_54);
    local_48._4_4_ = 0x6e1a18;
    FUN_0042afa4(*param_2,&DAT_006e22a4,&DAT_006e1f58);
    break;
  case 0x3c:
    local_48._4_4_ = 0x6e19c1;
    FUN_0042afa4(*param_2,&DAT_006e2000,local_20);
    break;
  case 0x3d:
    local_48._4_4_ = 0x6e1a42;
    FUN_0042afa4(*param_2,s_appid_006e1ef4,&DAT_006e1ee8);
    local_48._4_4_ = 0x6e1a51;
    FUN_0042afa4(*param_2,s_freegift_id_006e22b0,local_20);
    local_48._4_4_ = 0x6e1a60;
    FUN_0042afa4(*param_2,s_friends_006e22c4,unaff_ESI);
    local_48._4_4_ = 0x6e1a72;
    FUN_0042afa4(*param_2,&PTR_LAB_006e2060,DAT_0078da64);
    local_48._4_4_ = 0x6e1a83;
    FUN_0042afa4(*param_2,&DAT_006e22a4,&DAT_006e1f58);
    break;
  case 0x3e:
  case 0x3f:
    local_48._4_4_ = 0x6e1a2c;
    FUN_0042afa4(*param_2,&PTR_LAB_00746360_1_006e1f4c,local_20);
    break;
  case 0x40:
    local_48._4_4_ = 0x6e17bd;
    FUN_0042afa4(*param_2,s_foodnum_006e21e4,local_28);
    local_48._4_4_ = 0x6e17ce;
    FUN_0042afa4(*param_2,&DAT_006e2000,&DAT_006e1f90);
    break;
  case 0x42:
    local_48._4_4_ = 0x6e17e2;
    FUN_0042afa4(*param_2,s_target_006e21f4,local_24);
    local_48._4_4_ = 0x6e17f1;
    FUN_0042afa4(*param_2,&PTR_DAT_006e2164,local_20);
    if ((int)local_48 == 1) {
      local_48._4_4_ = 0x6e180c;
      FUN_0042afa4(*param_2,s_locktype_006e2204,&DAT_006e1f58);
    }
    break;
  case 0x43:
    local_48._4_4_ = 0x6e1820;
    FUN_0042afa4(*param_2,&PTR_DAT_006e2218,local_20);
    local_48._4_4_ = 0x6e1830;
    FUN_006e4e5c(PTR_DAT_006cc700,&local_c4);
    local_48._4_4_ = 0x6e1842;
    FUN_0042afa4(*param_2,&DAT_006e2224,local_c4);
    local_48._4_4_ = 0x6e1853;
    FUN_0042afa4(*param_2,s_platform_006e2234,&DAT_006e1f58);
    break;
  case 0x45:
    local_48._4_4_ = 0x6e1867;
    FUN_0042afa4(*param_2,s_number_006e2170,local_28);
    local_48._4_4_ = 0x6e1876;
    FUN_0042afa4(*param_2,&DAT_006e2000,local_20);
    break;
  case 0x46:
    local_48._4_4_ = 0x6e1daa;
    FUN_0042afa4(*param_2,&DAT_006e1fac,local_20);
    local_48._4_4_ = 0x6e1db9;
    FUN_0042afa4(*param_2,&DAT_006e1fe4,local_28);
    local_48._4_4_ = 0x6e1dca;
    FUN_0042afa4(*param_2,&DAT_006e2000,&DAT_006e1f58);
    break;
  case 0x47:
    local_48._4_4_ = 0x6e1ddd;
    FUN_0042afa4(*param_2,&DAT_006e2000,&DAT_006e1f90);
    break;
  case 0x48:
    local_48._4_4_ = 0x6e188a;
    FUN_0042afa4(*param_2,&DAT_006e2000,local_20);
    local_48._4_4_ = 0x6e189b;
    FUN_0042afa4(*param_2,&PTR_LAB_00746360_1_006e1f4c,s_query_006e2248);
    local_48._4_4_ = 0x6e18aa;
    FUN_0042afa4(*param_2,s_level_006e2258,local_28);
    break;
  case 0x49:
    local_48._4_4_ = 0x6e18be;
    FUN_0042afa4(*param_2,&DAT_006e2000,local_20);
    break;
  case 0x4a:
    local_48._4_4_ = 0x6e18d4;
    FUN_0042afa4(*param_2,&PTR_LAB_006e2268,&DAT_006e1f58);
    local_48._4_4_ = 0x6e18e3;
    FUN_0042afa4(*param_2,s_foodnum_006e21e4,local_28);
    break;
  case 0x4b:
    local_48._4_4_ = 0x6e18f7;
    FUN_0042afa4(*param_2,s_foodnum_006e21e4,local_28);
    local_48._4_4_ = 0x6e1908;
    FUN_0042afa4(*param_2,&DAT_006e2000,&DAT_006e1f90);
    local_48._4_4_ = 0x6e1917;
    FUN_0042afa4(*param_2,&DAT_006e1f10,local_2c);
    local_48._4_4_ = 0x6e1926;
    FUN_0042afa4(*param_2,&PTR_LAB_006e1f04,unaff_EDI);
    break;
  case 0x4e:
    local_48._4_4_ = 0x6e170b;
    FUN_0042afa4(*param_2,s_yellow_006e2190,&DAT_006e1f90);
    local_48._4_4_ = 0x6e171c;
    FUN_0042afa4(*param_2,s_skinBool_006e21a0,&DAT_006e1f90);
    local_48._4_4_ = 0x6e172b;
    FUN_0042afa4(*param_2,s_itemId_006e21b4,local_20);
    local_48._4_4_ = 0x6e173c;
    FUN_0042afa4(*param_2,s_msgBool_006e21c4,&DAT_006e1f90);
    break;
  case 0x4f:
    local_48._4_4_ = 0x6e174f;
    FUN_0040d0a8((int)local_48,&local_c0);
    local_48._4_4_ = 0x6e1761;
    FUN_0042afa4(*param_2,&PTR_LAB_00746360_1_006e1f4c,local_c0);
    local_48._4_4_ = 0x6e1770;
    FUN_0042afa4(*param_2,&DAT_006e1fac,local_20);
    break;
  case 0x50:
    local_48._4_4_ = 0x6e1a99;
    FUN_0042afa4(*param_2,&DAT_006e22d4,&DAT_006e1f58);
    break;
  case 0x51:
    if (local_3c == (undefined1 *)0x0) {
      local_48._4_4_ = 0x6e1ab5;
      FUN_0042afa4(*param_2,&DAT_006e1f64,&DAT_006e1f74);
      local_48._4_4_ = 0x6e1ac6;
      FUN_0042afa4(*param_2,&PTR_DAT_006e22e0,&DAT_006e1f90);
      local_48._4_4_ = 0x6e1ad7;
      FUN_0042afa4(*param_2,s_yellow_006e2190,&DAT_006e1f58);
      local_48._4_4_ = 0x6e1ae8;
      FUN_0042afa4(*param_2,&DAT_006e22d4,&DAT_006e1f58);
    }
    else {
      local_48._4_4_ = 0x6e1afe;
      FUN_0042afa4(*param_2,&DAT_006e1f64,&DAT_006e1f58);
      local_48._4_4_ = 0x6e1b0d;
      FUN_0042afa4(*param_2,&DAT_006e22ec,local_28);
      local_48._4_4_ = 0x6e1b1e;
      FUN_0042afa4(*param_2,&DAT_006e22d4,&DAT_006e1f58);
    }
    break;
  case 0x52:
    local_48._4_4_ = 0x6e1d2b;
    FUN_0042afa4(*param_2,&PTR_LAB_00746360_1_006e1f4c,s_index_006e2040);
    local_48._4_4_ = 0x6e1d3a;
    FUN_0042afa4(*param_2,&PTR_LAB_006e2060,unaff_ESI);
    break;
  case 0x53:
    local_48._4_4_ = 0x6e1b34;
    FUN_0042afa4(*param_2,&PTR_LAB_00746360_1_006e1f4c,&PTR_DAT_006e22fc);
    local_48._4_4_ = 0x6e1b43;
    FUN_0042afa4(*param_2,&DAT_006e2000,local_30);
    local_48._4_4_ = 0x6e1b51;
    FUN_0040d0a8((int)local_48,&local_c8);
    local_48._4_4_ = 0x6e1b63;
    FUN_0042afa4(*param_2,s_zj_index_006e2308,local_c8);
    uVar4 = local_48._4_4_;
    local_48._4_4_ = 0x6e1b71;
    FUN_0040d0a8(uVar4,&local_cc);
    local_48._4_4_ = 0x6e1b83;
    FUN_0042afa4(*param_2,s_tj_index_006e231c,local_cc);
    local_48._4_4_ = 0x6e1b92;
    FUN_0042afa4(*param_2,s_level_006e2258,local_28);
    local_48._4_4_ = 0x6e1ba1;
    FUN_0042afa4(*param_2,&DAT_006e1fac,local_20);
    break;
  case 0x54:
    local_48._4_4_ = 0x6e1d04;
    FUN_0042afa4(*param_2,&PTR_LAB_00746360_1_006e1f4c,s_pai_open_006e2388);
    local_48._4_4_ = 0x6e1d15;
    FUN_0042afa4(*param_2,&DAT_006e2000,&DAT_006e1f58);
    break;
  case 0x55:
    local_48._4_4_ = 0x6e1c5c;
    FUN_0042afa4(*param_2,&PTR_LAB_00746360_1_006e1f4c,s_get_tj_pack_006e234c);
    local_48._4_4_ = 0x6e1c6b;
    FUN_0042afa4(*param_2,&DAT_006e2000,local_30);
    local_48._4_4_ = 0x6e1c79;
    FUN_0040d0a8((int)local_48,&local_d8);
    local_48._4_4_ = 0x6e1c8b;
    FUN_0042afa4(*param_2,s_zj_index_006e2308,local_d8);
    uVar4 = local_48._4_4_;
    local_48._4_4_ = 0x6e1c99;
    FUN_0040d0a8(uVar4,&local_dc);
    local_48._4_4_ = 0x6e1cab;
    FUN_0042afa4(*param_2,s_tj_index_006e231c,local_dc);
    local_48._4_4_ = 0x6e1cba;
    FUN_0042afa4(*param_2,s_gift_type_006e2360,local_28);
    local_48._4_4_ = 0x6e1cc9;
    FUN_0042afa4(*param_2,&DAT_006e1fac,local_20);
    break;
  case 0x56:
    local_48._4_4_ = 0x6e1cdf;
    FUN_0042afa4(*param_2,&PTR_LAB_00746360_1_006e1f4c,s_gold_buy_006e2374);
    local_48._4_4_ = 0x6e1cee;
    FUN_0042afa4(*param_2,&DAT_006e1fe4,local_28);
    break;
  case 0x57:
    local_48._4_4_ = 0x6e1bf7;
    FUN_0042afa4(*param_2,&PTR_LAB_00746360_1_006e1f4c,&DAT_006e233c);
    local_48._4_4_ = 0x6e1c05;
    FUN_0040d0a8((int)local_48,&local_d0);
    local_48._4_4_ = 0x6e1c17;
    FUN_0042afa4(*param_2,s_zj_index_006e2308,local_d0);
    uVar4 = local_48._4_4_;
    local_48._4_4_ = 0x6e1c25;
    FUN_0040d0a8(uVar4,&local_d4);
    local_48._4_4_ = 0x6e1c37;
    FUN_0042afa4(*param_2,s_tj_index_006e231c,local_d4);
    local_48._4_4_ = 0x6e1c46;
    FUN_0042afa4(*param_2,&DAT_006e2000,local_28);
    break;
  case 0x59:
    local_48._4_4_ = 0x6e1d50;
    FUN_0042afa4(*param_2,&DAT_006e239c,&DAT_006e1ee8);
    local_48._4_4_ = 0x6e1d5f;
    FUN_0042afa4(*param_2,&DAT_006e2158,local_20);
    break;
  case 0x5a:
    local_48._4_4_ = 0x6e1d73;
    FUN_0042afa4(*param_2,&DAT_006e1fac,local_20);
    break;
  case 0x5b:
    local_48._4_4_ = 0x6e1dee;
    FUN_0042afa4(*param_2,&PTR_DAT_006e206c,local_20);
    local_48._4_4_ = 0x6e1dfd;
    FUN_0042afa4(*param_2,s_target_006e21f4,local_30);
    local_48._4_4_ = 0x6e1e0c;
    FUN_0042afa4(*param_2,s_action_006e2284,local_54);
    local_48._4_4_ = 0x6e1e1a;
    FUN_0040d0a8(local_40,&local_e0);
    local_48._4_4_ = 0x6e1e2c;
    FUN_0042afa4(*param_2,s_index_006e2040,local_e0);
    break;
  case 0x5c:
    local_48._4_4_ = 0x6e14b6;
    FUN_0042afa4(*param_2,s_serial_006e20c4,local_24);
    break;
  case 0x5e:
    local_48._4_4_ = 0x6e1d87;
    FUN_0042afa4(*param_2,&PTR_DAT_006e1fd8,local_20);
    local_48._4_4_ = 0x6e1d96;
    FUN_0042afa4(*param_2,s_serial_006e20c4,local_24);
  }
  puVar2 = local_38;
  *in_FS_OFFSET = local_40;
  local_38 = &LAB_006e1e49;
  local_3c = (undefined1 *)0x6e1e41;
  FUN_004043ac(local_34,local_40,puVar2);
  return;
}

