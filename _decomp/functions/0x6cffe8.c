// rea decompile_all
// name: FUN_006cffe8
// address: 0x6cffe8
// body: available
// range: 0x6cffe8-0x6d0242 inclusive
// range: 0x6d066f-0x6d08d6 inclusive
// range: 0x6d08de-0x6d20ea inclusive
// range: 0x6d20f5-0x6d2130 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6d0032 (push 0x6d2131 followed by fs-segment stack chaining); handler 0x6d2131 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6d0040 (push 0x6d20eb followed by fs-segment stack chaining); handler 0x6d20eb lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6d07a4 (push 0x6d08d7 followed by fs-segment stack chaining); handler 0x6d08d7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006cffe8(undefined4 param_1,undefined4 *param_2,undefined4 param_3,int *param_4)

{
  double dVar1;
  int iVar2;
  double dVar3;
  undefined1 *puVar4;
  uint uVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  undefined4 uVar8;
  int *piVar9;
  int iVar10;
  undefined4 unaff_EBX;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  int iVar11;
  int *in_FS_OFFSET;
  undefined1 uVar12;
  bool bVar13;
  float10 in_ST0;
  float10 fVar14;
  undefined4 local_148;
  undefined4 local_144;
  undefined4 local_140;
  undefined4 local_13c;
  undefined4 local_138;
  undefined4 local_134;
  undefined4 local_130;
  undefined4 local_12c;
  undefined4 local_128;
  undefined4 local_124;
  undefined4 local_120;
  undefined4 local_11c;
  undefined4 local_118;
  undefined4 local_114;
  undefined4 local_110;
  undefined4 local_10c;
  undefined4 local_108;
  undefined4 local_104;
  undefined4 local_100;
  undefined4 local_fc;
  undefined4 local_f8;
  undefined4 local_f4;
  undefined4 local_f0;
  undefined4 local_ec;
  undefined4 local_e8;
  undefined4 local_e4;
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
  int local_94 [4];
  uint local_84;
  int local_80;
  undefined4 local_7c;
  uint local_74;
  int local_70;
  uint local_6c;
  int local_68;
  undefined4 local_64;
  uint local_60;
  int local_5c;
  int local_58;
  undefined1 *local_54;
  undefined4 uStack_50;
  undefined8 local_4c;
  undefined8 uStack_44;
  undefined8 local_3c;
  int local_34;
  undefined1 *local_30;
  undefined1 *local_2c;
  int local_28;
  undefined1 *local_24;
  undefined4 local_20;
  undefined1 auStack_e [10];
  
  iVar10 = 0x28;
  do {
    iVar10 = iVar10 + -1;
  } while (iVar10 != 0);
  LOCK();
  UNLOCK();
  local_20 = (undefined1 *)0x0;
  piVar9 = local_94;
  for (iVar10 = 0x14; uVar5 = (uint)local_20, iVar10 != 0; iVar10 = iVar10 + -1) {
    *piVar9 = *param_4;
    param_4 = param_4 + 1;
    piVar9 = piVar9 + 1;
  }
  local_20 = (undefined1 *)0x6d0027;
  FUN_0040604c(local_94,PTR_DAT_006cc4e0);
  local_24 = &LAB_006d2131;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_28;
  local_30 = &LAB_006d20eb;
  local_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_34;
  local_3c._4_4_ = (undefined1 *)0x6d004a;
  local_2c = auStack_e + 10;
  local_20 = auStack_e + 10;
  (**(code **)(*(int *)*param_2 + 0x44))();
  uVar12 = local_54 == (undefined1 *)0x0;
  if (!(bool)uVar12) {
    local_3c._4_4_ = (undefined1 *)0x6d005f;
    FUN_0042afa4(*param_2,s_validatemsg_006d214c,local_54);
  }
  local_3c._4_4_ = (undefined1 *)0x6d0066;
  FUN_006cee98(param_1);
  dVar1 = (double)in_ST0;
  uStack_44._4_4_ = 0x6d007a;
  local_3c = dVar1;
  uVar8 = FUN_006cc9f0(PTR_DAT_006cc700);
  uStack_44._4_4_ = 0x6d0084;
  local_3c._0_4_ = uVar8;
  FUN_0040d194(auStack_e + -6);
  uStack_44._4_4_ = 0x6d0094;
  local_3c = dVar1;
  FUN_006cdcd0(param_1,auStack_e + -10);
  local_4c._4_4_ = 0x6d00a4;
  uStack_44 = dVar1;
  FUN_006d8f54(param_1,auStack_e + -0xe);
  local_4c._4_4_ = local_94[3];
  local_4c._0_4_ = local_94[2];
  uStack_50._0_2_ = 0xb8;
  uStack_50._2_2_ = 0x6d;
  FUN_0040d194(&local_2c);
  local_4c._4_4_ = local_80;
  local_4c._0_4_ = local_84;
  uStack_50._0_2_ = 0xc6;
  uStack_50._2_2_ = 0x6d;
  FUN_0040d194(&local_20);
  local_4c._4_4_ = *(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x24);
  local_4c._0_4_ = *(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x20);
  uStack_50._0_2_ = 0xdb;
  uStack_50._2_2_ = 0x6d;
  FUN_0040d194(&local_28);
  local_4c._4_4_ = 0x6d00e9;
  FUN_00405374(&local_24,DAT_0078da64);
  local_4c._4_4_ = 0x6d00f4;
  FUN_00405374(&local_30,local_7c);
  local_4c._4_4_ = local_70;
  local_4c._0_4_ = local_74;
  uStack_50._0_2_ = 0x102;
  uStack_50._2_2_ = 0x6d;
  FUN_0040d194(&local_34);
  local_4c._4_4_ = local_58;
  local_4c._0_4_ = local_5c;
  uStack_50._0_2_ = 0x110;
  uStack_50._2_2_ = 0x6d;
  FUN_0040d194((int)&local_3c + 4);
  local_4c._4_4_ = 0x6d011e;
  FUN_00405374(&local_3c,local_94[0]);
  local_4c._4_4_ = 0x6d012c;
  FUN_00405374((int)&uStack_44 + 4,DAT_0078da70);
  local_4c._4_4_ = 0x6d013b;
  FUN_0042afa4(*param_2,s_farmTime_006d2160,unaff_EBX);
  local_4c._4_4_ = 0x6d014a;
  FUN_0042afa4(*param_2,s_farmKey_006d2174,unaff_ESI);
  local_4c._4_4_ = 0x6d0159;
  FUN_0042afa4(*param_2,s_farmKey2_006d2184,unaff_EDI);
  local_4c._4_4_ = 0x6d016a;
  FUN_0042afa4(*param_2,s_appid_006d21a4,&DAT_006d2198);
  local_4c._4_4_ = 0x6d0179;
  FUN_0042afa4(*param_2,&DAT_006d21b4,local_28);
  local_4c._4_4_ = 0x6d0188;
  FUN_0042afa4(*param_2,&DAT_006d21c4,local_24);
  uStack_50._0_2_ = 0x19e;
  uStack_50._2_2_ = 0x6d;
  local_4c = dVar1;
  FUN_006eb084(PTR_DAT_006cc700,&local_98);
  uStack_50._0_2_ = 0x1b3;
  uStack_50._2_2_ = 0x6d;
  FUN_0061cf28(DAT_0078da7c,&DAT_006d21d4,local_98);
  uStack_50._0_2_ = 0x1c0;
  uStack_50._2_2_ = 0x6d;
  FUN_004056e8(local_2c,&DAT_006d21e4);
  if (!(bool)uVar12) {
    uStack_50._0_2_ = 0x1d1;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_ownerId_006d21f0,local_2c);
  }
  uStack_50._0_2_ = 0x1de;
  uStack_50._2_2_ = 0x6d;
  FUN_004056e8(local_20,&DAT_006d21e4);
  if (!(bool)uVar12) {
    uStack_50._0_2_ = 0x1ef;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2200,local_20);
  }
  dVar1 = uStack_44;
  if (local_30 != (undefined1 *)0x0) {
    uStack_50._0_2_ = 0x204;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_place_006d2210,local_30);
    dVar1 = uStack_44;
  }
  uStack_44._4_4_ = (int)((ulonglong)dVar1 >> 0x20);
  dVar3 = local_3c;
  if (((int)local_3c != 0) && (uStack_44._4_4_ != 0)) {
    uStack_50._0_2_ = 0x21f;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_fName_006d2220,uStack_44._4_4_);
    uStack_44 = dVar1;
    uStack_50._0_2_ = 0x22e;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_tName_006d2230,(int)local_3c);
    dVar3 = local_3c;
    dVar1 = uStack_44;
  }
  uVar7 = uStack_50._2_2_;
  uVar6 = (undefined2)uStack_50;
  local_3c._4_4_ = (undefined1 *)((ulonglong)dVar3 >> 0x20);
  bVar13 = (uVar5 & 0xffff) == 0x10a;
  uStack_50._0_2_ = (undefined2)local_68;
  uStack_50._2_2_ = (undefined2)((uint)local_68 >> 0x10);
  local_3c = dVar3;
  uStack_44 = dVar1;
  switch(uVar5 & 0xffff) {
  case 0:
    if ((*(int *)(*(int *)PTR_DAT_0078692c + 0x24) == local_94[3]) &&
       (bVar13 = *(int *)(*(int *)PTR_DAT_0078692c + 0x20) == local_94[2], bVar13)) {
      uStack_50._0_2_ = 0x6a1;
      uStack_50._2_2_ = 0x6d;
      FUN_004056e8(local_28,&DAT_006d21e4);
      if (bVar13) {
        uStack_50._0_2_ = 0x6b5;
        uStack_50._2_2_ = 0x6d;
        FUN_0042afa4(*param_2,&DAT_006d21e4,DAT_0078dae0);
        uStack_50._0_2_ = 0x6c3;
        uStack_50._2_2_ = 0x6d;
        FUN_0042afa4(*param_2,&DAT_006d21b4,0);
        uStack_50._0_2_ = 0x6d1;
        uStack_50._2_2_ = 0x6d;
        FUN_0042afa4(*param_2,&DAT_006d21c4,0);
        uStack_50._0_2_ = 0x6dd;
        uStack_50._2_2_ = 0x6d;
        (**(code **)(*(int *)*param_2 + 0x38))((int *)*param_2,s_uIdx__006d2240);
        uStack_50._0_2_ = 0x6e9;
        uStack_50._2_2_ = 0x6d;
        (**(code **)(*(int *)*param_2 + 0x38))((int *)*param_2,s_uinY__006d2250);
        uVar6 = (undefined2)uStack_50;
        uVar7 = uStack_50._2_2_;
        dVar1 = uStack_44;
      }
      else {
        uStack_50._0_2_ = 0x6ff;
        uStack_50._2_2_ = 0x6d;
        FUN_0042afa4(*param_2,&DAT_006d226c,&DAT_006d2260);
        uStack_50._0_2_ = 0x710;
        uStack_50._2_2_ = 0x6d;
        FUN_0042afa4(*param_2,s_ownerId_006d21f0,&DAT_006d21e4);
        uVar6 = (undefined2)uStack_50;
        uVar7 = uStack_50._2_2_;
        dVar1 = uStack_44;
      }
    }
    break;
  case 1:
    uStack_50._0_2_ = 0x8ed;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&PTR_DAT_006d2370,local_34);
    uStack_50._0_2_ = 0x8fc;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_number_006d237c,local_3c._4_4_);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 2:
    uStack_50._0_2_ = 0x992;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&PTR_DAT_006d2370,local_34);
    uVar8 = *(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x24);
    uStack_50._0_2_ = (undefined2)uVar8;
    uStack_50._2_2_ = (undefined2)((uint)uVar8 >> 0x10);
    local_54 = *(undefined1 **)(*(int *)PTR_DAT_0078692c + 0x20);
    local_58 = 0x6d09aa;
    FUN_0040d194(&local_b4);
    uStack_50._0_2_ = 0x9bc;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_ownerId_006d21f0,local_b4);
    uStack_50._0_2_ = 0x9d2;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_fName_006d2220,*(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x18));
    uStack_50._0_2_ = 0x9e8;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_tName_006d2230,*(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x18));
    uStack_50._0_2_ = 0x9f9;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s___gact_006d23ac,s_1007002_006d239c);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 3:
    uStack_50._0_2_ = 0xa3e;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_cropStatus_006d23dc,local_34);
    uVar8 = *(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x24);
    uStack_50._0_2_ = (undefined2)uVar8;
    uStack_50._2_2_ = (undefined2)((uint)uVar8 >> 0x10);
    local_54 = *(undefined1 **)(*(int *)PTR_DAT_0078692c + 0x20);
    local_58 = 0x6d0a56;
    FUN_0040d194(&local_b8);
    uStack_50._0_2_ = 0xa68;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_ownerId_006d21f0,local_b8);
    uStack_50._0_2_ = 0xa7e;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_fName_006d2220,*(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x18));
    uStack_50._0_2_ = 0xa94;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_tName_006d2230,*(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x18));
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 4:
    uVar8 = *(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x24);
    uStack_50._0_2_ = (undefined2)uVar8;
    uStack_50._2_2_ = (undefined2)((uint)uVar8 >> 0x10);
    local_54 = *(undefined1 **)(*(int *)PTR_DAT_0078692c + 0x20);
    local_58 = 0x6d0919;
    FUN_0040d194(&local_b0);
    uStack_50._0_2_ = 0x92b;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_ownerId_006d21f0,local_b0);
    uStack_50._0_2_ = 0x941;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_fName_006d2220,*(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x18));
    uStack_50._0_2_ = 0x957;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_tName_006d2230,*(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x18));
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 7:
    uStack_50._0_2_ = 0xa0d;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_crop_id_006d23bc,local_34);
    uStack_50._0_2_ = 0xa1b;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_place_006d2210,0);
    uStack_50._0_2_ = 0xa2a;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_landid_006d23cc,local_30);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 8:
    uStack_50._0_2_ = 0x1da6;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d23f0,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 10:
    uStack_50._0_2_ = 0xaa7;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_place_006d2210,0);
    uStack_50._0_2_ = 0xab6;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d23f0,local_30);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xc:
    uStack_50._0_2_ = 0x796;
    uStack_50._2_2_ = 0x6d;
    piVar9 = (int *)FUN_0040437c(PTR_PTR_00426744,1);
    local_54 = &LAB_006d08d7;
    local_58 = *in_FS_OFFSET;
    *in_FS_OFFSET = (int)&local_58;
    local_5c = 0x6d07b9;
    uStack_50 = auStack_e + 10;
    iVar10 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x134));
    if (-1 < iVar10 + -1) {
      iVar11 = 0;
      do {
        iVar2 = *(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x134) + iVar11 * 4);
        local_5c = *(undefined4 *)(iVar2 + 0x24);
        local_60 = *(undefined4 *)(iVar2 + 0x20);
        local_64 = 0x6d07e4;
        FUN_0040d194(&local_9c);
        local_5c = 0x6d07f2;
        (**(code **)(*piVar9 + 0x38))(piVar9,local_9c);
        iVar11 = iVar11 + 1;
        iVar10 = iVar10 + -1;
      } while (iVar10 != 0);
    }
    local_5c = 0x6d0804;
    FUN_0042a4a4(piVar9,&local_a0);
    local_5c = 0x6d0816;
    FUN_0042afa4(*param_2,s_friend_uids_006d2330,local_a0);
    local_5c = 0x6d081e;
    (**(code **)(*piVar9 + 0x44))();
    local_5c = 0x6d0830;
    iVar10 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x134));
    if (-1 < iVar10 + -1) {
      iVar11 = 0;
      do {
        iVar2 = *(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x134) + iVar11 * 4);
        local_5c = *(undefined4 *)(iVar2 + 0x2c);
        local_60 = *(undefined4 *)(iVar2 + 0x28);
        local_64 = 0x6d085b;
        FUN_0040d194(&local_a4);
        local_5c = 0x6d0869;
        (**(code **)(*piVar9 + 0x38))(piVar9,local_a4);
        iVar11 = iVar11 + 1;
        iVar10 = iVar10 + -1;
      } while (iVar10 != 0);
    }
    local_5c = 0x6d087b;
    FUN_0042a4a4(piVar9,&local_a8);
    local_5c = 0x6d088d;
    FUN_0042afa4(*param_2,s_friend_uins_006d2344,local_a8);
    local_5c = 0x6d089e;
    FUN_0042afa4(*param_2,&PTR_DAT_006d2358,&DAT_006d2260);
    local_5c = local_68;
    local_60 = local_6c;
    local_64 = 0x6d08af;
    FUN_0040d194(&local_ac);
    local_5c = 0x6d08c1;
    FUN_0042afa4(*param_2,&DAT_006d2364,local_ac);
    puVar4 = uStack_50;
    *in_FS_OFFSET = local_58;
    uStack_50._0_2_ = 0x20e1;
    uStack_50._2_2_ = 0x6d;
    local_54 = (undefined1 *)0x6d08d6;
    FUN_004043ac(piVar9,local_58,puVar4);
    return;
  case 0xd:
  case 0x101:
    uStack_50._0_2_ = 0x969;
    uStack_50._2_2_ = 0x6d;
    FUN_004056e8(local_34,&DAT_006d2260);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    if (bVar13) {
      uStack_50._0_2_ = 0x97e;
      uStack_50._2_2_ = 0x6d;
      FUN_0042afa4(*param_2,s_buyway_006d238c,local_34);
      uVar6 = (undefined2)uStack_50;
      uVar7 = uStack_50._2_2_;
      dVar1 = uStack_44;
    }
    break;
  case 0xe:
    local_54 = (undefined1 *)local_6c;
    local_58 = 0x6d1dbc;
    FUN_0040d194(&local_13c);
    uStack_50._0_2_ = 0x1dce;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_buytype_006d2844,local_13c);
    uStack_50._0_2_ = 0x1ddf;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_itemId_006d24bc,&DAT_006d2260);
    uStack_50._0_2_ = 0x1df0;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2854,&DAT_006d24d8);
    uStack_50._0_2_ = 0x1dff;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_itemNum_006d2864,local_3c._4_4_);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xf:
    uStack_50._0_2_ = 0x785;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2324,&DAT_006d2318);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x12:
    uStack_50._0_2_ = 0xbdf;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_place_006d2210,0);
    uStack_50._0_2_ = 0xbee;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d242c,local_30);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    if ((local_68 == 0) && (local_6c == 1)) {
      uStack_50._0_2_ = 0xc13;
      uStack_50._2_2_ = 0x6d;
      FUN_0042afa4(*param_2,s_locktype_006d243c,&DAT_006d2260);
      uVar6 = (undefined2)uStack_50;
      uVar7 = uStack_50._2_2_;
      dVar1 = uStack_44;
    }
    break;
  case 0x14:
    uStack_50._0_2_ = 0xbcc;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d23f0,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x1c:
    uStack_50._0_2_ = 0x1835;
    uStack_50._2_2_ = 0x6d;
    (**(code **)(*(int *)*param_2 + 0x38))((int *)*param_2,s_uinX__006d2744);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x1d:
    uStack_50._0_2_ = 0x1846;
    uStack_50._2_2_ = 0x6d;
    (**(code **)(*(int *)*param_2 + 0x38))((int *)*param_2,s_uinX__006d2744);
    uStack_50._0_2_ = 0x1855;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d23f0,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x1e:
    if (local_30 == (undefined1 *)0x0) {
      uStack_50._0_2_ = 0xad0;
      uStack_50._2_2_ = 0x6d;
      FUN_0042afa4(*param_2,s_number_006d237c,local_3c._4_4_);
      local_3c = dVar3;
      uStack_50._0_2_ = 0xadf;
      uStack_50._2_2_ = 0x6d;
      FUN_0042afa4(*param_2,&PTR_DAT_006d2370,local_34);
      uStack_50._0_2_ = 0xaf0;
      uStack_50._2_2_ = 0x6d;
      FUN_0042afa4(*param_2,s_onlineTime_006d23fc,&DAT_006d21e4);
      uVar6 = (undefined2)uStack_50;
      uVar7 = uStack_50._2_2_;
      dVar1 = uStack_44;
    }
    else {
      uStack_50._0_2_ = 0xb03;
      uStack_50._2_2_ = 0x6d;
      FUN_0042afa4(*param_2,s_place_006d2210,0);
      uStack_50._0_2_ = 0xb12;
      uStack_50._2_2_ = 0x6d;
      FUN_0042afa4(*param_2,&DAT_006d2410,local_30);
      uVar6 = (undefined2)uStack_50;
      uVar7 = uStack_50._2_2_;
      dVar1 = uStack_44;
    }
    break;
  case 0x1f:
    uStack_50._0_2_ = 0xb26;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_number_006d237c,local_3c._4_4_);
    local_3c = dVar3;
    uStack_50._0_2_ = 0xb35;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&PTR_DAT_006d2370,local_34);
    uStack_50._0_2_ = 0xb46;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_onlineTime_006d23fc,&DAT_006d21e4);
    uStack_50._0_2_ = 0xb55;
    uStack_50._2_2_ = 0x6d;
    iVar10 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,local_74);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    if (*(char *)(iVar10 + 0x154) != '\0') {
      uStack_50._0_2_ = 0xb73;
      uStack_50._2_2_ = 0x6d;
      FUN_0042afa4(*param_2,s_buyway_006d238c,&DAT_006d2260);
      uVar6 = (undefined2)uStack_50;
      uVar7 = uStack_50._2_2_;
      dVar1 = uStack_44;
    }
    break;
  case 0x21:
    uStack_50._0_2_ = 0xc86;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&PTR_LAB_00746360_1_006d2484,s_series_006d2474);
    uStack_50._0_2_ = (undefined2)local_68;
    uStack_50._2_2_ = (undefined2)((uint)local_68 >> 0x10);
    local_54 = (undefined1 *)local_6c;
    local_58 = 0x6d0c97;
    FUN_0040d194(&local_c0);
    uStack_50._0_2_ = 0xca9;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2490,local_c0);
    uStack_50._0_2_ = (undefined2)local_70;
    uStack_50._2_2_ = (undefined2)((uint)local_70 >> 0x10);
    local_54 = (undefined1 *)local_74;
    local_58 = 0x6d0cba;
    FUN_0040d194(&local_c4);
    uStack_50._0_2_ = 0xccc;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d23f0,local_c4);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x24:
    uStack_50._0_2_ = 0xc26;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_place_006d2210,0);
    uStack_50._0_2_ = 0xc35;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2410,local_30);
    uStack_50._0_2_ = 0xc46;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_onelineTime_006d2450,&DAT_006d21e4);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x28:
    uStack_50._0_2_ = 0xc5c;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_confirm_006d2464,&DAT_006d2260);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x2b:
    uStack_50._0_2_ = 0xd3d;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_itemId_006d24bc,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x2c:
    uStack_50._0_2_ = 0xb86;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_place_006d2210,0);
    uStack_50._0_2_ = 0xb95;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d226c,local_30);
    uStack_50._0_2_ = (undefined2)local_70;
    uStack_50._2_2_ = (undefined2)((uint)local_70 >> 0x10);
    local_54 = (undefined1 *)local_74;
    local_58 = 0x6d0ba6;
    FUN_0040d194(&local_bc);
    uStack_50._0_2_ = 3000;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&PTR_LAB_006d2420,local_bc);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x2d:
    uStack_50._0_2_ = 0x1d43;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_appid_006d21a4,&DAT_006d2198);
    uStack_50._0_2_ = 0x1d52;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_freegift_id_006d2820,local_34);
    uStack_50._0_2_ = 0x1d60;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2200,0);
    uStack_50._0_2_ = 0x1d6f;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_friends_006d2834,local_20);
    uStack_50._0_2_ = 0x1d81;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&PTR_LAB_006d2654,DAT_0078da64);
    uStack_50._0_2_ = 0x1d92;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2814,&DAT_006d2260);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x30:
    uStack_50._0_2_ = 0xce2;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_platform_006d22b8,&DAT_006d2260);
    uStack_50._0_2_ = 0xcf1;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d23f0,local_34);
    uStack_50._0_2_ = 0xd01;
    uStack_50._2_2_ = 0x6d;
    FUN_006e4e5c(PTR_DAT_006cc700,&local_c8);
    uStack_50._0_2_ = 0xd13;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d24a0,local_c8);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x33:
    uStack_50._0_2_ = 0x76f;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_params_006d2308,s_1_2_3_4_5_6_7_8_9_10_11_12_13_14_006d22cc);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x34:
  case 0x35:
    uStack_50._0_2_ = 0x726;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_market_006d227c,&DAT_006d2260);
    uStack_50._0_2_ = 0x737;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_appid_006d21a4,&DAT_006d2198);
    uStack_50._0_2_ = 0x748;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_version_006d229c,s_3_0_0_006d228c);
    uStack_50._0_2_ = 0x759;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_platform_006d22b8,&DAT_006d22ac);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x36:
    uStack_50._0_2_ = 0xd29;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d24b0,&DAT_006d2260);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x37:
    uStack_50._0_2_ = 0xdcd;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_platform_006d22b8,&DAT_006d2260);
    uStack_50._0_2_ = 0xdde;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d226c,&DAT_006d24e4);
    uStack_50._0_2_ = 0xdee;
    uStack_50._2_2_ = 0x6d;
    FUN_006e4e5c(PTR_DAT_006cc700,&local_cc);
    uStack_50._0_2_ = 0xe00;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d24a0,local_cc);
    uStack_50._0_2_ = 0xe0f;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&PTR_LAB_006d24f0,local_2c);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x39:
    uStack_50._0_2_ = 0x1869;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d23f0,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x3a:
    uStack_50._0_2_ = 0x1ced;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&PTR_LAB_006d2654,DAT_0078da64);
    uStack_50._0_2_ = 0x1cfe;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_appid_006d21a4,&DAT_006d2198);
    uStack_50._0_2_ = 0x1d0d;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_action_006d27f4,local_34);
    uStack_50._0_2_ = 0x1d1c;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_id_list_006d2804,local_30);
    uStack_50._0_2_ = 0x1d2d;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2814,&DAT_006d2260);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x3b:
  case 0x3d:
  case 0xc2:
    uStack_50._0_2_ = 0x180e;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d23f0,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x3e:
  case 0x3f:
  case 0x44:
    uStack_50._0_2_ = 0x1749;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_npcid_006d26f8,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    if (local_68 == 0) {
      if (local_6c == 0) break;
    }
    else if (local_68 < 1) break;
    uStack_50._0_2_ = (undefined2)local_68;
    uStack_50._2_2_ = (undefined2)((uint)local_68 >> 0x10);
    local_54 = (undefined1 *)local_6c;
    local_58 = 0x6d1772;
    FUN_0040d194(&local_128);
    uStack_50._0_2_ = 0x1784;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_roomid_006d2718,local_128);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x42:
    uStack_50._0_2_ = 0x17ac;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_roomid_006d2718,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x43:
    uStack_50._0_2_ = 0x1798;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_itemid_006d2660,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x45:
    uStack_50._0_2_ = 0x1629;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d26c4,local_34);
    uStack_50._0_2_ = (undefined2)local_68;
    uStack_50._2_2_ = (undefined2)((uint)local_68 >> 0x10);
    local_54 = (undefined1 *)local_6c;
    local_58 = 0x6d163a;
    FUN_0040d194(&local_118);
    uStack_50._0_2_ = 0x164c;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_itemid_006d2660,local_118);
    uStack_50._0_2_ = 0x165b;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_itemnum_006d26d4,local_3c._4_4_);
    uStack_50._0_2_ = 0x1669;
    uStack_50._2_2_ = 0x6d;
    FUN_0040d0a8(local_64,&local_11c);
    uStack_50._0_2_ = 0x167b;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_needtype_006d26e4,local_11c);
    uStack_50._0_2_ = 0x168c;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2490,&DAT_006d2260);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x46:
    uStack_50._0_2_ = 0x1724;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d26c4,local_34);
    uStack_50._0_2_ = 0x1735;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2490,&DAT_006d2318);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x47:
    uStack_50._0_2_ = 0x16ed;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_npcid_006d26f8,local_34);
    uStack_50._0_2_ = (undefined2)local_68;
    uStack_50._2_2_ = (undefined2)((uint)local_68 >> 0x10);
    local_54 = (undefined1 *)local_6c;
    local_58 = 0x6d16fe;
    FUN_0040d194(&local_124);
    uStack_50._0_2_ = 0x1710;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_itemid_006d2660,local_124);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x48:
    uStack_50._0_2_ = 0x16b6;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_npcid_006d26f8,local_34);
    uStack_50._0_2_ = (undefined2)local_68;
    uStack_50._2_2_ = (undefined2)((uint)local_68 >> 0x10);
    local_54 = (undefined1 *)local_6c;
    local_58 = 0x6d16c7;
    FUN_0040d194(&local_120);
    uStack_50._0_2_ = 0x16d9;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_giftid_006d2708,local_120);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x49:
    uStack_50._0_2_ = 0x16a2;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2490,&DAT_006d2318);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x4b:
    uStack_50._0_2_ = 0x17eb;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_place_006d2210,0);
    uStack_50._0_2_ = 0x17fa;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&PTR_DAT_006d2728,local_30);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x4c:
    if (local_70 == 0) {
      if (local_74 == 0) break;
    }
    else if (local_70 < 1) break;
    uStack_50._0_2_ = 0x17d8;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2528,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x4e:
    uStack_50._0_2_ = 0xf8b;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_shopid_006d2570,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x50:
    uStack_50._0_2_ = 3999;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_landid_006d23cc,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x52:
    uStack_50._0_2_ = 0xfb2;
    uStack_50._2_2_ = 0x6d;
    FUN_0040d0a8(local_60,&local_dc);
    uStack_50._0_2_ = 0xfc4;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_landid_006d23cc,local_dc);
    uStack_50._0_2_ = 0xfd3;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_cropid_006d2580,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x53:
  case 0x59:
    uStack_50._0_2_ = 0xffd;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_appid_006d21a4,&DAT_006d2198);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x54:
    uStack_50._0_2_ = 0x1038;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_appid_006d21a4,&DAT_006d2198);
    uStack_50._0_2_ = 0x1047;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_cropid_006d2580,local_34);
    uStack_50._0_2_ = (undefined2)local_68;
    uStack_50._2_2_ = (undefined2)((uint)local_68 >> 0x10);
    local_54 = (undefined1 *)local_6c;
    local_58 = 0x6d1058;
    FUN_0040d194(&local_e0);
    uStack_50._0_2_ = 0x106a;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2490,local_e0);
    uStack_50._0_2_ = 0x1079;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2528,local_3c._4_4_);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x55:
    uStack_50._0_2_ = 0x108f;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_appid_006d21a4,&DAT_006d2198);
    uStack_50._0_2_ = (undefined2)local_68;
    uStack_50._2_2_ = (undefined2)((uint)local_68 >> 0x10);
    local_54 = (undefined1 *)local_6c;
    local_58 = 0x6d10a0;
    FUN_0040d194(&local_e4);
    uStack_50._0_2_ = 0x10b2;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_shopid_006d2570,local_e4);
    uStack_50._0_2_ = 0x10c1;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_buyid_006d25ac,local_34);
    uStack_50._0_2_ = 0x10d0;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_buycount_006d25bc,local_3c._4_4_);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x56:
    uStack_50._0_2_ = 0x112e;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_appid_006d21a4,&DAT_006d2198);
    uStack_50._0_2_ = 0x113d;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_taskid_006d25e0,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x57:
    uStack_50._0_2_ = 0x10e6;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_appid_006d21a4,&DAT_006d2198);
    uStack_50._0_2_ = (undefined2)local_68;
    uStack_50._2_2_ = (undefined2)((uint)local_68 >> 0x10);
    local_54 = (undefined1 *)local_6c;
    local_58 = 0x6d10f7;
    FUN_0040d194(&local_e8);
    uStack_50._0_2_ = 0x1109;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_toolid_006d25d0,local_e8);
    uStack_50._0_2_ = 0x1118;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_landid_006d23cc,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x58:
    uStack_50._0_2_ = 0x1013;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_appid_006d21a4,&DAT_006d2198);
    uStack_50._0_2_ = 0x1022;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&PTR_LAB_0074706e_1_006d25a0,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x5b:
    uStack_50._0_2_ = 0xfe7;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_target_006d2590,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x5d:
    uStack_50._0_2_ = 0x1a57;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2774,local_34);
    uStack_50._0_2_ = 0x1a66;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2784,local_3c._4_4_);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x5e:
  case 0x5f:
    uStack_50._0_2_ = 0x1a43;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2774,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x60:
    if (local_70 == 0) {
      if (local_74 == 0) break;
    }
    else if (local_70 < 1) break;
    uStack_50._0_2_ = 0x1a92;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d23f0,local_34);
    uStack_50._0_2_ = 0x1aa1;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&PTR_LAB_006d2654,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x61:
    uStack_50._0_2_ = 0x1ab5;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d23f0,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x62:
    uStack_50._0_2_ = 0x1ac9;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_index_006d2608,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 99:
    uStack_50._0_2_ = 0x1add;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_index_006d2608,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 100:
    uStack_50._0_2_ = 0x1af1;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_index_006d2608,local_34);
    uStack_50._0_2_ = (undefined2)local_68;
    uStack_50._2_2_ = (undefined2)((uint)local_68 >> 0x10);
    local_54 = (undefined1 *)local_6c;
    local_58 = 0x6d1b02;
    FUN_0040d194(&local_134);
    uStack_50._0_2_ = 0x1b14;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_areaid_006d2790,local_134);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x67:
  case 0x68:
  case 0x6d:
    uStack_50._0_2_ = 0x1b95;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d23f0,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x6e:
    uStack_50._0_2_ = 0x1b2a;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2528,&DAT_006d2260);
    uStack_50._0_2_ = 0x1b39;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_index_006d2608,local_34);
    uStack_50._0_2_ = (undefined2)local_68;
    uStack_50._2_2_ = (undefined2)((uint)local_68 >> 0x10);
    local_54 = (undefined1 *)local_6c;
    local_58 = 0x6d1b4a;
    FUN_0040d194(&local_138);
    uStack_50._0_2_ = 0x1b5c;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d23f0,local_138);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x6f:
    uStack_50._0_2_ = 0x1b72;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2490,&DAT_006d27a0);
    uStack_50._0_2_ = 0x1b81;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_index_006d2608,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x70:
    if (local_70 == 0) {
      if (local_74 == 0) break;
    }
    else if (local_70 < 1) break;
    uStack_50._0_2_ = 0x1bc1;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d23f0,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x72:
    uStack_50._0_2_ = 0x18e6;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&PTR_DAT_006d2728,local_34);
    uStack_50._0_2_ = 0x18f5;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2754,local_3c._4_4_);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x73:
    if (local_68 == 0) {
      if (0x12 < local_6c) goto LAB_006d19d9;
LAB_006d19ec:
      uStack_50._0_2_ = 0x19fd;
      uStack_50._2_2_ = 0x6d;
      FUN_0042afa4(*param_2,&DAT_006d2490,&DAT_006d2260);
    }
    else {
      if (local_68 < 1) goto LAB_006d19ec;
LAB_006d19d9:
      uStack_50._0_2_ = 0x19ea;
      uStack_50._2_2_ = 0x6d;
      FUN_0042afa4(*param_2,&DAT_006d2490,&DAT_006d2318);
    }
    uStack_50._0_2_ = (undefined2)local_68;
    uStack_50._2_2_ = (undefined2)((uint)local_68 >> 0x10);
    local_54 = (undefined1 *)local_6c;
    local_58 = 0x6d1a0e;
    FUN_0040d194(&local_130);
    uStack_50._0_2_ = 0x1a20;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_landid_006d23cc,local_130);
    uStack_50._0_2_ = 0x1a2f;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_crop_id_006d23bc,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x74:
    uStack_50._0_2_ = 0x187d;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_index_006d2608,local_34);
    uStack_50._0_2_ = (undefined2)local_68;
    uStack_50._2_2_ = (undefined2)((uint)local_68 >> 0x10);
    local_54 = (undefined1 *)local_6c;
    local_58 = 0x6d188e;
    FUN_0040d194(&local_12c);
    uStack_50._0_2_ = 0x18a0;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d23f0,local_12c);
    uStack_50._0_2_ = 0x18af;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2528,local_3c._4_4_);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x75:
    uStack_50._0_2_ = 0x1909;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d23f0,local_34);
    if (local_70 == 0) {
      if (local_74 < 0x13) {
LAB_006d192f:
        uStack_50._0_2_ = 0x1940;
        uStack_50._2_2_ = 0x6d;
        FUN_0042afa4(*param_2,&DAT_006d2490,&DAT_006d2260);
        uVar6 = (undefined2)uStack_50;
        uVar7 = uStack_50._2_2_;
        dVar1 = uStack_44;
        break;
      }
    }
    else if (local_70 < 1) goto LAB_006d192f;
    uStack_50._0_2_ = 0x192a;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2490,&DAT_006d2318);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x76:
    uStack_50._0_2_ = 0x18c3;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d23f0,local_34);
    uStack_50._0_2_ = 0x18d2;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2528,local_3c._4_4_);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x7a:
    uStack_50._0_2_ = 0x1bd5;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_index_006d2608,local_34);
    uStack_50._0_2_ = 0x1be6;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&PTR_DAT_006d2358,&DAT_006d27ac);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x7b:
    uStack_50._0_2_ = 0x1bfa;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d23f0,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x7d:
  case 0xa8:
    uStack_50._0_2_ = 0x1c0e;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d23f0,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x82:
    uStack_50._0_2_ = 0x19c4;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2490,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x83:
    uStack_50._0_2_ = 0x1968;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_landid_006d23cc,local_34);
    uStack_50._0_2_ = 0x1979;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2490,&DAT_006d2318);
    if (local_70 == 0) {
      if (local_74 < 0x13) {
LAB_006d199f:
        uStack_50._0_2_ = 0x19b0;
        uStack_50._2_2_ = 0x6d;
        FUN_0042afa4(*param_2,s_landtype_006d2760,&DAT_006d2260);
        uVar6 = (undefined2)uStack_50;
        uVar7 = uStack_50._2_2_;
        dVar1 = uStack_44;
        break;
      }
    }
    else if (local_70 < 1) goto LAB_006d199f;
    uStack_50._0_2_ = 0x199a;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_landtype_006d2760,&DAT_006d2318);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x85:
  case 0x86:
  case 0x8a:
  case 0x8b:
    uStack_50._0_2_ = 0x1954;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d23f0,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x8f:
  case 0x92:
    uStack_50._0_2_ = 0xe57;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2490,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x90:
  case 0x91:
    uStack_50._0_2_ = 0xe6b;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d24fc,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x93:
    uStack_50._0_2_ = 0xe22;
    uStack_50._2_2_ = 0x6d;
    FUN_0040d0a8(local_64,&local_d0);
    uStack_50._0_2_ = 0xe34;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2490,local_d0);
    uStack_50._0_2_ = 0xe43;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d23f0,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x94:
    uStack_50._0_2_ = 0xe93;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d23f0,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x96:
    uStack_50._0_2_ = 0xe7f;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_skillid_006d250c,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x9a:
  case 0x9c:
    uStack_50._0_2_ = 0x1c78;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_draw_id_006d27b8,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x9d:
  case 0x9e:
  case 0x9f:
    uStack_50._0_2_ = 0x1c8c;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d23f0,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xa1:
    uStack_50._0_2_ = 0x1ca0;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d27c8,local_20);
    uStack_50._0_2_ = 0x1cb1;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d23f0,&DAT_006d2260);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xa4:
    uStack_50._0_2_ = 0x1cc5;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_member_006d27d8,local_20);
    uStack_50._0_2_ = 0x1cd6;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d23f0,&DAT_006d27e8);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xaa:
    uStack_50._0_2_ = 0x1c55;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d26b4,&DAT_006d2260);
    uStack_50._0_2_ = 0x1c64;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_index_006d2608,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xab:
  case 0xac:
    uStack_50._0_2_ = 0x1c22;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_index_006d2608,local_34);
    uStack_50._0_2_ = 0x1c30;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_place_006d2210,0);
    uStack_50._0_2_ = 0x1c3f;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&PTR_DAT_006d2358,local_7c);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xb0:
    if (*(int *)(*(int *)PTR_DAT_0078692c + 0x2c) == local_80 &&
        *(uint *)(*(int *)PTR_DAT_0078692c + 0x28) == local_84) {
LAB_006d14ea:
      uStack_50._0_2_ = 0x14fb;
      uStack_50._2_2_ = 0x6d;
      FUN_0042afa4(*param_2,&DAT_006d26b4,&DAT_006d21e4);
    }
    else {
      uStack_50._0_2_ = (undefined2)local_80;
      uStack_50._2_2_ = (undefined2)((uint)local_80 >> 0x10);
      local_54 = (undefined1 *)local_84;
      local_58 = 0x6d14e6;
      iVar10 = FUN_006fdd18(*(undefined4 *)PTR_DAT_0078692c);
      if (iVar10 != 0) goto LAB_006d14ea;
      uStack_50._0_2_ = 0x150e;
      uStack_50._2_2_ = 0x6d;
      FUN_0042afa4(*param_2,&DAT_006d26b4,&DAT_006d2260);
    }
    uStack_50._0_2_ = 0x151d;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&PTR_LAB_006d2654,local_20);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xb1:
    uStack_50._0_2_ = 0x1445;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_itemid_006d2660,local_34);
    uStack_50._0_2_ = 0x1454;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2528,local_3c._4_4_);
    uStack_50._0_2_ = 0x1468;
    uStack_50._2_2_ = 0x6d;
    iVar10 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                       (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoSaleNPCEdt_006d268c);
    if (iVar10 == 0) {
      uStack_50._0_2_ = 0x1482;
      uStack_50._2_2_ = 0x6d;
      FUN_0042afa4(*param_2,&DAT_006d2490,&DAT_006d2260);
    }
    else if (iVar10 == 1) {
      uStack_50._0_2_ = 0x1495;
      uStack_50._2_2_ = 0x6d;
      FUN_0042afa4(*param_2,&DAT_006d2490,&DAT_006d21e4);
    }
    uStack_50._0_2_ = (undefined2)local_68;
    uStack_50._2_2_ = (undefined2)((uint)local_68 >> 0x10);
    local_54 = (undefined1 *)local_6c;
    local_58 = 0x6d14a6;
    FUN_0040d194(&local_108);
    uStack_50._0_2_ = 0x14b8;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_index_006d2608,local_108);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xb3:
    uStack_50._0_2_ = 0x1348;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2528,local_3c._4_4_);
    local_3c = dVar3;
    uStack_50._0_2_ = 0x1357;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_itemid_006d2660,local_34);
    uStack_50._0_2_ = (undefined2)local_68;
    uStack_50._2_2_ = (undefined2)((uint)local_68 >> 0x10);
    local_54 = (undefined1 *)local_6c;
    local_58 = 0x6d1368;
    FUN_0040d194(&local_f0);
    uStack_50._0_2_ = 0x137a;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_shelf_006d2644,local_f0);
    fVar14 = (float10)local_4c;
    local_58 = SUB104(fVar14,0);
    local_54 = (undefined1 *)((unkuint10)fVar14 >> 0x20);
    uStack_50._0_2_ = (undefined2)((unkuint10)fVar14 >> 0x40);
    local_5c = 0x6d138f;
    FUN_0040f778(&local_f4);
    uStack_50._0_2_ = 0x13a1;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_price_006d2670,local_f4);
    uStack_50._0_2_ = 0x13af;
    uStack_50._2_2_ = 0x6d;
    FUN_0040d0a8(local_64,&local_f8);
    uStack_50._0_2_ = 0x13c1;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2490,local_f8);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xb4:
  case 0xb5:
  case 0xb6:
    local_54 = (undefined1 *)local_6c;
    local_58 = 0x6d141f;
    FUN_0040d194(&local_104);
    uStack_50._0_2_ = 0x1431;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_shelf_006d2644,local_104);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xb7:
    local_54 = (undefined1 *)local_6c;
    local_58 = 0x6d13d7;
    FUN_0040d194(&local_fc);
    uStack_50._0_2_ = 0x13e9;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_shelf_006d2644,local_fc);
    uStack_50._0_2_ = 0x13f7;
    uStack_50._2_2_ = 0x6d;
    FUN_0040d0a8(local_64,&local_100);
    uStack_50._0_2_ = 0x1409;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_uppin_006d2680,local_100);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xb9:
    local_54 = (undefined1 *)local_6c;
    local_58 = 0x6d1305;
    FUN_0040d194(&local_ec);
    uStack_50._0_2_ = 0x1317;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_shelf_006d2644,local_ec);
    uStack_50._0_2_ = 0x1325;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2200,0);
    uStack_50._0_2_ = 0x1334;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&PTR_LAB_006d2654,local_20);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xbc:
    local_54 = (undefined1 *)local_6c;
    local_58 = 0x6d1533;
    FUN_0040d194(&local_10c);
    uStack_50._0_2_ = 0x1545;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2490,local_10c);
    uStack_50._0_2_ = 0x1554;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d23f0,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xc0:
    uStack_50._0_2_ = 0x1568;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2490,local_34);
    uStack_50._0_2_ = 0x1577;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_index_006d2608,local_3c._4_4_);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    if ((local_70 == 0) && (local_74 == 2)) {
      uStack_50._0_2_ = (undefined2)local_68;
      uStack_50._2_2_ = (undefined2)((uint)local_68 >> 0x10);
      local_54 = (undefined1 *)local_6c;
      local_58 = 0x6d159c;
      FUN_0040d194(&local_110);
      uStack_50._0_2_ = 0x15ae;
      uStack_50._2_2_ = 0x6d;
      FUN_0042afa4(*param_2,&DAT_006d2554,local_110);
      uVar6 = (undefined2)uStack_50;
      uVar7 = uStack_50._2_2_;
      dVar1 = uStack_44;
    }
    break;
  case 0xc1:
    if (local_5c == 1) {
      uStack_50._0_2_ = 0x15cd;
      uStack_50._2_2_ = 0x6d;
      FUN_0042afa4(*param_2,&DAT_006d23f0,local_34);
      dVar3 = local_3c;
      dVar1 = uStack_44;
    }
    else {
      uStack_50._0_2_ = uVar6;
      uStack_50._2_2_ = uVar7;
      if (local_5c == 2) {
        uStack_50._0_2_ = 0x15de;
        uStack_50._2_2_ = 0x6d;
        FUN_0042afa4(*param_2,&DAT_006d2490,local_3c._4_4_);
        local_3c = dVar3;
        dVar3 = local_3c;
        dVar1 = uStack_44;
      }
    }
    local_3c._4_4_ = (undefined1 *)((ulonglong)dVar3 >> 0x20);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    if ((local_58 == 0) && (local_5c == 2)) {
      uStack_50._0_2_ = (undefined2)local_68;
      uStack_50._2_2_ = (undefined2)((uint)local_68 >> 0x10);
      local_54 = (undefined1 *)local_6c;
      local_58 = 0x6d1603;
      local_3c = dVar3;
      uStack_44 = dVar1;
      FUN_0040d194(&local_114);
      uStack_50._0_2_ = 0x1615;
      uStack_50._2_2_ = 0x6d;
      FUN_0042afa4(*param_2,&DAT_006d2554,local_114);
      uVar6 = (undefined2)uStack_50;
      uVar7 = uStack_50._2_2_;
      dVar1 = uStack_44;
    }
    break;
  case 0xc3:
    uStack_50._0_2_ = 0x1824;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2734,&DAT_006d2260);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 200:
    uStack_50._0_2_ = 0xea9;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d23f0,&DAT_006d251c);
    uStack_50._0_2_ = 0xeba;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2528,&DAT_006d2260);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xc9:
  case 0xca:
    uStack_50._0_2_ = 0xece;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d23f0,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xcc:
    uStack_50._0_2_ = 0xf45;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&PTR_LAB_00746360_1_006d2484,s_plant_006d2560);
    uStack_50._0_2_ = (undefined2)local_68;
    uStack_50._2_2_ = (undefined2)((uint)local_68 >> 0x10);
    local_54 = (undefined1 *)local_6c;
    local_58 = 0x6d0f56;
    FUN_0040d194(&local_d8);
    uStack_50._0_2_ = 0xf68;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2554,local_d8);
    uStack_50._0_2_ = 0xf77;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&PTR_DAT_006d2548,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xcd:
    local_54 = (undefined1 *)local_6c;
    local_58 = 0x6d0f1d;
    FUN_0040d194(&local_d4);
    uStack_50._0_2_ = 0xf2f;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2554,local_d4);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xce:
    uStack_50._0_2_ = 0xef8;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&PTR_LAB_00746360_1_006d2484,s_exchange_006d2534);
    uStack_50._0_2_ = 0xf07;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&PTR_DAT_006d2548,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xd0:
    uStack_50._0_2_ = 0xee2;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2528,local_3c._4_4_);
    local_3c = dVar3;
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xd1:
    uStack_50._0_2_ = 0x11ad;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&PTR_DAT_006d25fc,local_34);
    uStack_50._0_2_ = 0x11bb;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_place_006d2210,0);
    uStack_50._0_2_ = 0x11ca;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_index_006d2608,local_30);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xd3:
    uStack_50._0_2_ = 0x1151;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d23f0,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xd5:
    uStack_50._0_2_ = 0x1165;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_cropid_006d2580,local_34);
    uStack_50._0_2_ = 0x1174;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2528,local_3c._4_4_);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xd6:
    uStack_50._0_2_ = 0x1e13;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_number_006d237c,local_3c._4_4_);
    local_3c = dVar3;
    uStack_50._0_2_ = 0x1e22;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&PTR_LAB_006d25f0,local_34);
    uStack_50._0_2_ = (undefined2)local_68;
    uStack_50._2_2_ = (undefined2)((uint)local_68 >> 0x10);
    local_54 = (undefined1 *)local_6c;
    local_58 = 0x6d1e33;
    FUN_0040d194(&local_140);
    uStack_50._0_2_ = 0x1e45;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2490,local_140);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xd7:
    uStack_50._0_2_ = 0x1e59;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d23f0,local_34);
    uStack_50._0_2_ = 0x1e68;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_idlist_006d2874,local_30);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xd9:
    local_54 = (undefined1 *)local_6c;
    local_58 = 0x6d1ea6;
    FUN_0040d194(&local_144);
    uStack_50._0_2_ = 0x1eb8;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2490,local_144);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    if ((local_68 == 0) && (local_6c == 0)) {
      uStack_50._0_2_ = 0x1edb;
      uStack_50._2_2_ = 0x6d;
      FUN_0042afa4(*param_2,&DAT_006d23f0,local_34);
      uVar6 = (undefined2)uStack_50;
      uVar7 = uStack_50._2_2_;
      dVar1 = uStack_44;
    }
    break;
  case 0xda:
    uStack_50._0_2_ = 0x1eed;
    uStack_50._2_2_ = 0x6d;
    FUN_004056e8(local_34,&DAT_006d2260);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    if (bVar13) {
      uStack_50._0_2_ = 0x1f02;
      uStack_50._2_2_ = 0x6d;
      FUN_0042afa4(*param_2,&DAT_006d2884,local_34);
      uVar6 = (undefined2)uStack_50;
      uVar7 = uStack_50._2_2_;
      dVar1 = uStack_44;
    }
    break;
  case 0xdc:
    uStack_50._0_2_ = 0x1e7c;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d23f0,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xdd:
    uStack_50._0_2_ = 0x1e90;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2528,local_3c._4_4_);
    local_3c = dVar3;
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xde:
    uStack_50._0_2_ = 0x1f16;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_chgid_006d2890,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xdf:
  case 0xe1:
    if (local_70 != -1 || local_74 != 0xffffffff) {
      uStack_50._0_2_ = 0x1f3c;
      uStack_50._2_2_ = 0x6d;
      FUN_0042afa4(*param_2,&DAT_006d28a0,&DAT_006d2260);
      uVar6 = (undefined2)uStack_50;
      uVar7 = uStack_50._2_2_;
      dVar1 = uStack_44;
    }
    break;
  case 0xe2:
    uStack_50._0_2_ = 0x1f50;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d23f0,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xe3:
    if ((local_70 == 0) && (local_74 == 1)) {
      uStack_50._0_2_ = 0x1fad;
      uStack_50._2_2_ = 0x6d;
      FUN_0042afa4(*param_2,&DAT_006d2734,local_34);
      uVar6 = (undefined2)uStack_50;
      uVar7 = uStack_50._2_2_;
      dVar1 = uStack_44;
    }
    break;
  case 0xe4:
    uStack_50._0_2_ = 0x1f64;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2528,local_3c._4_4_);
    local_3c = dVar3;
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    if (local_70 != -1 || local_74 != 0xffffffff) {
      uStack_50._0_2_ = 0x1f85;
      uStack_50._2_2_ = 0x6d;
      FUN_0042afa4(*param_2,&DAT_006d28a0,&DAT_006d2260);
      uVar6 = (undefined2)uStack_50;
      uVar7 = uStack_50._2_2_;
      dVar1 = uStack_44;
    }
    break;
  case 0xe6:
    uStack_50._0_2_ = 0x2029;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&PTR_DAT_006d28c4,local_28);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xe7:
    uStack_50._0_2_ = 0x203d;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_recipe_006d28d0,local_34);
    uStack_50._0_2_ = 0x204c;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2528,local_3c._4_4_);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xea:
    uStack_50._0_2_ = 0x1fc1;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_recipeid_006d28b0,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xeb:
    uStack_50._0_2_ = 0x2062;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_appid_006d21a4,&DAT_006d2198);
    uStack_50._0_2_ = 0x2070;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_place_006d2210,0);
    uStack_50._0_2_ = 0x207f;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d28e0,local_30);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xec:
    uStack_50._0_2_ = 0x1fd5;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_index_006d2608,local_34);
    uStack_50._0_2_ = (undefined2)local_68;
    uStack_50._2_2_ = (undefined2)((uint)local_68 >> 0x10);
    local_54 = (undefined1 *)local_6c;
    local_58 = 0x6d1fe6;
    FUN_0040d194(&local_148);
    uStack_50._0_2_ = 0x1ff8;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&PTR_DAT_006d2358,local_148);
    uStack_50._0_2_ = 0x2006;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2200,0);
    uStack_50._0_2_ = 0x2015;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&PTR_LAB_006d2654,local_20);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xee:
    uStack_50._0_2_ = 0x20c1;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d23f0,local_34);
    uStack_50._0_2_ = 0x20d0;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2528,local_3c._4_4_);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xef:
    uStack_50._0_2_ = 0x20e1;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2528,local_3c._4_4_);
    local_3c = dVar3;
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xf1:
  case 0xf2:
    uStack_50._0_2_ = 0x2090;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_level_006d28f0,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xf3:
    uStack_50._0_2_ = 0x20a1;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_level_006d28f0,local_34);
    uStack_50._0_2_ = 0x20b0;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2528,local_3c._4_4_);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xf4:
    uStack_50._0_2_ = 0x1188;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&PTR_LAB_006d25f0,local_34);
    uStack_50._0_2_ = 0x1199;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s___gact_006d23ac,s_1007002_006d239c);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xf5:
    uStack_50._0_2_ = 0x125b;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_place_006d2210,0);
    uStack_50._0_2_ = 0x126a;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_index_006d2608,local_30);
    uStack_50._0_2_ = 0x1279;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d226c,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xf7:
    uStack_50._0_2_ = 0x11f2;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&PTR_DAT_006d2618,local_34);
    uStack_50._0_2_ = 0x1201;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2528,local_3c._4_4_);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xf8:
    uStack_50._0_2_ = 0x11de;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&PTR_DAT_006d2618,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xfa:
    uStack_50._0_2_ = 0x1214;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_place_006d2210,0);
    uStack_50._0_2_ = 0x1223;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_index_006d2608,local_30);
    uStack_50._0_2_ = 0x1234;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d226c,&DAT_006d2318);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xfe:
    uStack_50._0_2_ = 0xdb7;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d23f0,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0xff:
    uStack_50._0_2_ = 0x1248;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&PTR_DAT_006d2618,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x102:
  case 0x103:
  case 0x104:
  case 0x105:
  case 0x106:
    uStack_50._0_2_ = 0xc70;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2364,local_34);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x108:
    uStack_50._0_2_ = 0xd50;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_place_006d2210,0);
    uStack_50._0_2_ = 0xd5f;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&PTR_LAB_006d24cc,local_30);
    uStack_50._0_2_ = 0xd70;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2364,&DAT_006d2260);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x109:
    uStack_50._0_2_ = 0xd83;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_place_006d2210,0);
    uStack_50._0_2_ = 0xd92;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&PTR_LAB_006d24cc,local_30);
    uStack_50._0_2_ = 0xda3;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2364,&DAT_006d24d8);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    break;
  case 0x10a:
    uStack_50._0_2_ = 0x128c;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,s_place_006d2210,0);
    uStack_50._0_2_ = 0x129b;
    uStack_50._2_2_ = 0x6d;
    FUN_0042afa4(*param_2,&DAT_006d2624,local_30);
    uVar6 = (undefined2)uStack_50;
    uVar7 = uStack_50._2_2_;
    dVar1 = uStack_44;
    if ((local_68 == 0) && (local_6c == 1)) {
      uStack_50._0_2_ = 0x12be;
      uStack_50._2_2_ = 0x6d;
      FUN_0042afa4(*param_2,&DAT_006d2528,local_3c._4_4_);
      uStack_50._0_2_ = 0x12cf;
      uStack_50._2_2_ = 0x6d;
      FUN_0042afa4(*param_2,&DAT_006d226c,s_single_006d2634);
      uStack_50._0_2_ = 0x12de;
      uStack_50._2_2_ = 0x6d;
      FUN_0042afa4(*param_2,&DAT_006d2624,local_34);
      uStack_50._0_2_ = 0x12ef;
      uStack_50._2_2_ = 0x6d;
      FUN_0042afa4(*param_2,s_buyway_006d238c,&DAT_006d2260);
      uVar6 = (undefined2)uStack_50;
      uVar7 = uStack_50._2_2_;
      dVar1 = uStack_44;
    }
  }
  uStack_50._2_2_ = uVar7;
  uStack_50._0_2_ = uVar6;
  uVar8 = local_3c._4_4_;
  uStack_44._4_4_ = (int)((ulonglong)dVar1 >> 0x20);
  *in_FS_OFFSET = (uint)local_4c;
  *in_FS_OFFSET = uStack_44._4_4_;
  local_3c._4_4_ = &LAB_006d2138;
  local_3c._0_4_ = 0x6d2112;
  uStack_44 = dVar1;
  FUN_00405300(&local_148,0x2d,uVar8);
  local_3c._0_4_ = 0x6d2123;
  FUN_00405f08(local_94,PTR_DAT_006cc4e0);
  local_3c._0_4_ = 0x6d2130;
  FUN_00405300((int)&uStack_44 + 4,0xc);
  return;
}

