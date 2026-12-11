// rea decompile_all
// name: FUN_00724d24
// address: 0x724d24
// body: available
// range: 0x724d24-0x725569 inclusive
// range: 0x725574-0x725671 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x724d5a (push 0x725672 followed by fs-segment stack chaining); handler 0x725672 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x724d6c (push 0x72556a followed by fs-segment stack chaining); handler 0x72556a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00724d24(int param_1,int param_2,undefined4 param_3,int param_4,uint param_5)

{
  int *piVar1;
  undefined1 *puVar2;
  uint uVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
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
  int *in_FS_OFFSET;
  undefined1 uVar7;
  undefined4 local_18c;
  undefined1 local_188;
  undefined4 local_184;
  undefined1 local_180;
  uint local_17c;
  undefined1 local_178;
  undefined1 local_170;
  undefined4 local_16c;
  undefined1 local_168;
  undefined1 local_160;
  undefined4 local_15c;
  undefined1 local_158;
  undefined1 *local_154;
  undefined1 local_150;
  undefined4 local_14c;
  undefined1 local_148;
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
  undefined1 local_110;
  undefined4 local_10c;
  undefined1 local_108;
  uint local_104;
  undefined1 local_100;
  undefined4 *local_fc;
  undefined1 local_f8;
  undefined4 local_f4;
  undefined1 local_f0;
  undefined4 local_ec;
  undefined1 local_e8;
  undefined4 local_e4;
  undefined4 local_e0 [2];
  undefined4 local_d8;
  undefined4 local_d4;
  undefined4 local_d0;
  undefined1 local_cc;
  undefined4 local_c8;
  undefined1 local_c4;
  uint local_c0;
  undefined1 local_bc;
  undefined4 *local_b8;
  undefined1 local_b4;
  undefined4 local_b0;
  undefined1 local_ac;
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
  undefined1 local_74 [8];
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  int local_54;
  undefined4 *local_50;
  undefined4 local_4c;
  int local_48;
  undefined4 *puStack_44;
  undefined4 *puStack_40;
  undefined4 local_3c;
  int local_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_24;
  int *local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_14 = (int *)0x30;
  do {
    local_c = 0;
    local_14 = (int *)((int)local_14 + -1);
  } while (local_14 != (int *)0x0);
  LOCK();
  UNLOCK();
  local_24 = (undefined1 *)0x724d4f;
  local_8 = local_14;
  FUN_00405e38(local_74,PTR_DAT_006cc4e0);
  puStack_28 = &LAB_00725672;
  puStack_2c = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_2c;
  local_8 = (int *)((uint)local_8 & 0xffffff);
  uVar7 = 1;
  puStack_34 = &LAB_0072556a;
  local_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_38;
  local_3c = 0x724d7e;
  puStack_30 = local_74 + 0x70;
  local_24 = local_74 + 0x70;
  FUN_006ccbd0(PTR_DAT_006cc700,1000);
  local_6c = 0;
  local_68 = 0;
  local_64 = 0;
  local_60 = 0;
  local_3c = 0x724db0;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCMPAddFood_007256d4,
               s_http___nc_qzone_qq_com_cgi_bin_m_00725690);
  local_50 = (undefined4 *)(param_2 >> 0x1f);
  local_4c = 0;
  local_48 = 0;
  local_3c = 1;
  puStack_40 = &local_c;
  puStack_44 = (undefined4 *)0x724de0;
  local_54 = param_2;
  local_38 = (int)param_5 >> 0x1f;
  FUN_006ebda4(param_1,CONCAT22((short)((int)param_5 >> 0x1f),0x74),local_74);
  puStack_44 = (undefined4 *)0x724deb;
  FUN_00405b74(&local_78,local_c);
  puStack_44 = (undefined4 *)0x724df6;
  FUN_005e5b04(local_78,&local_14);
  puStack_44 = (undefined4 *)0x724e06;
  (**(code **)(*local_14 + 0x4c))(local_14,u_ecode_007256e4,&local_7c);
  puStack_44 = (undefined4 *)0x724e13;
  FUN_00405cb0(local_7c,&DAT_007256f4);
  if ((bool)uVar7) {
    local_8 = (int *)CONCAT13(1,(undefined3)local_8);
    puStack_44 = (undefined4 *)0x724e27;
    FUN_0040d0a8(0,&local_84);
    puStack_44 = (undefined4 *)0x724e34;
    FUN_004055a4(&local_84,s__crop_num_00725700);
    puStack_44 = (undefined4 *)0x724e3f;
    FUN_00405b74(&local_80,local_84);
    puStack_44 = (undefined4 *)0x724e4d;
    uVar3 = (**(code **)(**(int **)(param_1 + 0x310) + 0x34))(*(int **)(param_1 + 0x310),local_80);
    local_48 = uVar3 - param_5;
    puStack_44 = (undefined4 *)((extraout_EDX - ((int)param_5 >> 0x1f)) - (uint)(uVar3 < param_5));
    local_4c = 0x724e6b;
    FUN_0040d0a8(0,&local_8c);
    local_4c = 0x724e7b;
    FUN_004055a4(&local_8c,s__crop_num_00725700);
    local_4c = 0x724e8c;
    FUN_00405b74(&local_88,local_8c);
    local_4c = 0x724e9d;
    uVar4 = (**(code **)(**(int **)(param_1 + 0x310) + 0x38))(*(int **)(param_1 + 0x310),local_88);
    local_4c = CONCAT31((int3)((uint)uVar4 >> 8),DAT_0072570c);
    local_50 = &local_10;
    local_54 = 0x724eb4;
    FUN_0040d0a8(0,&local_9c);
    local_54 = 0x724ec4;
    FUN_004055a4(&local_9c,s__name_00725718);
    local_54 = 0x724ed5;
    FUN_00405b74(&local_98,local_9c);
    local_54 = 0x724eed;
    (**(code **)(**(int **)PTR_DAT_00786550 + 0x4c))(*(int **)PTR_DAT_00786550,local_98,&local_94);
    local_54 = 0x724efe;
    FUN_00405564(&local_90,local_94);
    local_54 = 0x724f13;
    FUN_00413aa4(local_90,&DAT_00725738,&DAT_00725728);
    local_54 = 0x724f20;
    FUN_0040d0a8(0,&local_a4);
    local_54 = 0x724f30;
    FUN_004055a4(&local_a4,s__croptype_00725748);
    local_54 = 0x724f41;
    FUN_00405b74(&local_a0,local_a4);
    local_54 = 0x724f53;
    iVar5 = (**(code **)(**(int **)PTR_DAT_00786550 + 0x34))(*(int **)PTR_DAT_00786550,local_a0);
    if (iVar5 == 1) {
      puStack_44 = (undefined4 *)0x724f76;
      uVar4 = (**(code **)(*local_14 + 0x34))(local_14,u_heroExp_00725758);
      *(undefined4 *)(*(int *)(param_1 + 0x330) + 0x30 + param_4 * 0x34) = uVar4;
      puStack_44 = (undefined4 *)0x724f91;
      uVar4 = (**(code **)(*local_14 + 0x34))(local_14,u_level_0072576c);
      *(undefined4 *)(*(int *)(param_1 + 0x330) + 8 + param_4 * 0x34) = uVar4;
      puStack_44 = &local_a8;
      local_d0 = *(undefined4 *)(*(int *)(param_1 + 0x330) + 0x10 + param_4 * 0x34);
      local_cc = 0xb;
      local_c8 = local_10;
      local_c4 = 0xb;
      local_c0 = param_5;
      local_bc = 0;
      local_48 = 0x724fe6;
      FUN_0040d0a8(0,&local_d8);
      local_48 = 0x724ff6;
      FUN_004055a4(&local_d8,s__addNum_00725780);
      local_48 = 0x725007;
      FUN_00405b74(&local_d4,local_d8);
      local_48 = 0x725019;
      local_e0[0] = (**(code **)(**(int **)PTR_DAT_00786550 + 0x34))
                              (*(int **)PTR_DAT_00786550,local_d4);
      local_b8 = local_e0;
      local_b4 = 0x10;
      local_b0 = *(undefined4 *)(*(int *)(param_1 + 0x330) + 8 + param_4 * 0x34);
      local_ac = 0;
      local_48 = 0x725064;
      FUN_0040e878(&LAB_00725790,&local_d0,4);
      puStack_44 = (undefined4 *)0x725079;
      FUN_006d28f8(PTR_DAT_006cc754,local_a8,0xff);
    }
    else if (iVar5 == 2) {
      puStack_44 = (undefined4 *)0x72508b;
      uVar4 = (**(code **)(*local_14 + 0x34))(local_14,u_leftPhysical_007257bc);
      *(undefined4 *)(*(int *)(param_1 + 0x330) + 0x14 + param_4 * 0x34) = uVar4;
      puStack_44 = &local_e4;
      local_114 = *(undefined4 *)(*(int *)(param_1 + 0x330) + 0x10 + param_4 * 0x34);
      local_110 = 0xb;
      local_10c = local_10;
      local_108 = 0xb;
      local_104 = param_5;
      local_100 = 0;
      local_48 = 0x7250e4;
      FUN_0040d0a8(0,&local_11c);
      local_48 = 0x7250f4;
      FUN_004055a4(&local_11c,s__addNum_00725780);
      local_48 = 0x725105;
      FUN_00405b74(&local_118,local_11c);
      local_48 = 0x725117;
      local_e0[0] = (**(code **)(**(int **)PTR_DAT_00786550 + 0x34))
                              (*(int **)PTR_DAT_00786550,local_118);
      local_fc = local_e0;
      local_f8 = 0x10;
      local_f4 = *(undefined4 *)(*(int *)(param_1 + 0x330) + 0x14 + param_4 * 0x34);
      local_f0 = 0;
      local_ec = *(undefined4 *)(*(int *)(param_1 + 0x330) + 0x18 + param_4 * 0x34);
      local_e8 = 0;
      local_48 = 0x725179;
      FUN_0040e878(&LAB_007257e0,&local_114,5);
      puStack_44 = (undefined4 *)0x72518e;
      FUN_006d28f8(PTR_DAT_006cc754,local_e4,0xff);
    }
    else if (iVar5 == 3) {
      puStack_44 = (undefined4 *)0x7251b0;
      uVar4 = FUN_0043da8c(*(undefined4 *)(*(int *)(param_1 + 0x330) + 0x1c + param_4 * 0x34),
                           *(undefined4 *)(*(int *)(param_1 + 0x330) + 0x24 + param_4 * 0x34));
      puStack_44 = (undefined4 *)0x7251c5;
      iVar5 = FUN_0043da8c(uVar4,*(undefined4 *)(*(int *)(param_1 + 0x330) + 0x2c + param_4 * 0x34))
      ;
      puStack_44 = (undefined4 *)0x7251d5;
      iVar6 = (**(code **)(*local_14 + 0x34))(local_14,u_addPhysical_0072580c);
      piVar1 = (int *)(*(int *)(param_1 + 0x330) + 0x18 + param_4 * 0x34);
      *piVar1 = *piVar1 + iVar6;
      puStack_44 = (undefined4 *)0x7251ec;
      iVar6 = (**(code **)(*local_14 + 0x34))(local_14,u_addAttack_00725828);
      piVar1 = (int *)(*(int *)(param_1 + 0x330) + 0x20 + param_4 * 0x34);
      *piVar1 = *piVar1 + iVar6;
      puStack_44 = (undefined4 *)0x725203;
      iVar6 = (**(code **)(*local_14 + 0x34))(local_14,u_addDefend_00725840);
      piVar1 = (int *)(*(int *)(param_1 + 0x330) + 0x28 + param_4 * 0x34);
      *piVar1 = *piVar1 + iVar6;
      puStack_44 = (undefined4 *)0x72521a;
      iVar6 = (**(code **)(*local_14 + 0x34))(local_14,u_addPhysical_0072580c);
      piVar1 = (int *)(*(int *)(param_1 + 0x330) + 0x1c + param_4 * 0x34);
      *piVar1 = *piVar1 - iVar6;
      puStack_44 = (undefined4 *)0x725231;
      iVar6 = (**(code **)(*local_14 + 0x34))(local_14,u_addAttack_00725828);
      piVar1 = (int *)(*(int *)(param_1 + 0x330) + 0x24 + param_4 * 0x34);
      *piVar1 = *piVar1 - iVar6;
      puStack_44 = (undefined4 *)0x725248;
      iVar6 = (**(code **)(*local_14 + 0x34))(local_14,u_addDefend_00725840);
      piVar1 = (int *)(*(int *)(param_1 + 0x330) + 0x2c + param_4 * 0x34);
      *piVar1 = *piVar1 - iVar6;
      puStack_44 = (undefined4 *)0x72525f;
      (**(code **)(*local_14 + 0x34))(local_14,u_addAttack_00725828);
      if ((extraout_EDX_00 == 0) || (-1 < extraout_EDX_00)) {
        puStack_44 = (undefined4 *)0x725280;
        (**(code **)(*local_14 + 0x4c))(local_14,u_addAttack_00725828,&local_124);
        puStack_44 = (undefined4 *)0x725296;
        FUN_00405c00(&local_120,&DAT_00725858,local_124);
        puStack_44 = (undefined4 *)0x7252a4;
        FUN_00405564(local_74 + 0x58,local_120);
      }
      else {
        puStack_44 = (undefined4 *)0x7252b9;
        (**(code **)(*local_14 + 0x4c))(local_14,u_addAttack_00725828,&local_128);
        puStack_44 = (undefined4 *)0x7252c7;
        FUN_00405564(local_74 + 0x58,local_128);
      }
      puStack_44 = (undefined4 *)0x7252d4;
      (**(code **)(*local_14 + 0x34))(local_14,u_addDefend_00725840);
      if ((extraout_EDX_01 == 0) || (-1 < extraout_EDX_01)) {
        puStack_44 = (undefined4 *)0x7252f5;
        (**(code **)(*local_14 + 0x4c))(local_14,u_addDefend_00725840,&local_130);
        puStack_44 = (undefined4 *)0x72530b;
        FUN_00405c00(&local_12c,&DAT_00725858,local_130);
        puStack_44 = (undefined4 *)0x725319;
        FUN_00405564(local_74 + 0x54,local_12c);
      }
      else {
        puStack_44 = (undefined4 *)0x72532e;
        (**(code **)(*local_14 + 0x4c))(local_14,u_addDefend_00725840,&local_134);
        puStack_44 = (undefined4 *)0x72533c;
        FUN_00405564(local_74 + 0x54,local_134);
      }
      puStack_44 = (undefined4 *)0x725349;
      (**(code **)(*local_14 + 0x34))(local_14,u_addPhysical_0072580c);
      if ((extraout_EDX_02 == 0) || (-1 < extraout_EDX_02)) {
        puStack_44 = (undefined4 *)0x72536a;
        (**(code **)(*local_14 + 0x4c))(local_14,u_addPhysical_0072580c,&local_13c);
        puStack_44 = (undefined4 *)0x725380;
        FUN_00405c00(&local_138,&DAT_00725858,local_13c);
        puStack_44 = (undefined4 *)0x72538e;
        FUN_00405564(&local_24,local_138);
      }
      else {
        puStack_44 = (undefined4 *)0x7253a3;
        (**(code **)(*local_14 + 0x4c))(local_14,u_addPhysical_0072580c,&local_140);
        puStack_44 = (undefined4 *)0x7253b1;
        FUN_00405564(&local_24,local_140);
      }
      puStack_44 = &local_144;
      local_18c = *(undefined4 *)(*(int *)(param_1 + 0x330) + 0x10 + param_4 * 0x34);
      local_188 = 0xb;
      local_184 = local_10;
      local_180 = 0xb;
      local_17c = param_5;
      local_178 = 0;
      local_170 = 0xb;
      local_16c = *(undefined4 *)(*(int *)(param_1 + 0x330) + 0x24 + param_4 * 0x34);
      local_168 = 0;
      local_160 = 0xb;
      local_15c = *(undefined4 *)(*(int *)(param_1 + 0x330) + 0x2c + param_4 * 0x34);
      local_158 = 0;
      local_154 = local_24;
      local_150 = 0xb;
      local_14c = *(undefined4 *)(*(int *)(param_1 + 0x330) + 0x1c + param_4 * 0x34);
      local_148 = 0;
      local_48 = 0x725479;
      FUN_0040e878(&LAB_00725864,&local_18c,8);
      puStack_44 = (undefined4 *)0x72548e;
      FUN_006d28f8(PTR_DAT_006cc754,local_144,0xff);
      puStack_44 = (undefined4 *)0x72549b;
      iVar6 = (**(code **)(*local_14 + 0x34))(local_14,u_addPhysical_0072580c);
      if (((extraout_EDX_03 != 0) || (iVar6 != 0)) ||
         (*(int *)(*(int *)(param_1 + 0x330) + 0x1c + param_4 * 0x34) != iVar5)) {
        puStack_44 = (undefined4 *)0x7254c9;
        iVar6 = (**(code **)(*local_14 + 0x34))(local_14,u_addAttack_00725828);
        if (((extraout_EDX_04 != 0) || (iVar6 != 0)) ||
           (*(int *)(*(int *)(param_1 + 0x330) + 0x24 + param_4 * 0x34) != iVar5)) {
          puStack_44 = (undefined4 *)0x7254f3;
          iVar6 = (**(code **)(*local_14 + 0x34))(local_14,u_addDefend_00725840);
          if (((extraout_EDX_05 != 0) || (iVar6 != 0)) ||
             (*(int *)(*(int *)(param_1 + 0x330) + 0x2c + param_4 * 0x34) != iVar5)) {
            puStack_44 = (undefined4 *)0x72551d;
            iVar5 = (**(code **)(*local_14 + 0x34))(local_14,u_addPhysical_0072580c);
            if ((extraout_EDX_06 != 0) || (iVar5 != 0)) goto LAB_00725560;
            puStack_44 = (undefined4 *)0x725534;
            iVar5 = (**(code **)(*local_14 + 0x34))(local_14,u_addAttack_00725828);
            if ((extraout_EDX_07 != 0) || (iVar5 != 0)) goto LAB_00725560;
            puStack_44 = (undefined4 *)0x72554b;
            iVar5 = (**(code **)(*local_14 + 0x34))(local_14,u_addDefend_00725840);
            if ((extraout_EDX_08 != 0) || (iVar5 != 0)) goto LAB_00725560;
          }
        }
      }
      *(undefined1 *)(param_1 + 0x305) = 1;
      local_8 = (int *)((uint)local_8 & 0xffffff);
    }
  }
LAB_00725560:
  iVar5 = local_38;
  *in_FS_OFFSET = (int)puStack_40;
  local_38 = 0x72557c;
  FUN_00407300(&local_14,puStack_40,iVar5);
  puVar2 = puStack_2c;
  *in_FS_OFFSET = (int)puStack_34;
  puStack_2c = &LAB_0072567c;
  puStack_30 = (undefined1 *)0x725594;
  FUN_004052dc(&local_144,puStack_34,puVar2);
  puStack_30 = (undefined1 *)0x7255a4;
  FUN_00405a00(&local_140,9);
  puStack_30 = (undefined1 *)0x7255af;
  FUN_004052dc(&local_11c);
  puStack_30 = (undefined1 *)0x7255ba;
  FUN_004059e8(&local_118);
  puStack_30 = (undefined1 *)0x7255c5;
  FUN_004052dc(&local_e4);
  puStack_30 = (undefined1 *)0x7255d0;
  FUN_004052dc(&local_d8);
  puStack_30 = (undefined1 *)0x7255db;
  FUN_004059e8(&local_d4);
  puStack_30 = (undefined1 *)0x7255eb;
  FUN_00405300(&local_a8,2);
  puStack_30 = (undefined1 *)0x7255f6;
  FUN_004059e8(&local_a0);
  puStack_30 = (undefined1 *)0x725601;
  FUN_004052dc(&local_9c);
  puStack_30 = (undefined1 *)0x725611;
  FUN_00405a00(&local_98,2);
  puStack_30 = (undefined1 *)0x725621;
  FUN_00405300(&local_90,2);
  puStack_30 = (undefined1 *)0x72562c;
  FUN_004059e8(&local_88);
  puStack_30 = (undefined1 *)0x725634;
  FUN_004052dc(&local_84);
  puStack_30 = (undefined1 *)0x725641;
  FUN_00405a00(&local_80,3);
  puStack_30 = (undefined1 *)0x72564f;
  FUN_00405f08(local_74,PTR_DAT_006cc4e0);
  puStack_30 = (undefined1 *)0x72565c;
  FUN_00405300(&local_24,3);
  puStack_30 = (undefined1 *)0x725664;
  FUN_00407300(&local_14);
  puStack_30 = (undefined1 *)0x725671;
  FUN_00405300(&local_10,2);
  return;
}

