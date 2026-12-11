// rea decompile_all
// name: FUN_007297d8
// address: 0x7297d8
// body: available
// range: 0x7297d8-0x729886 inclusive
// range: 0x729891-0x72993d inclusive
// range: 0x729948-0x7299d0 inclusive
// range: 0x7299db-0x729b30 inclusive
// range: 0x729b3b-0x729bcf inclusive
// range: 0x729bda-0x729f16 inclusive
// range: 0x729f21-0x72a0c4 inclusive
// range: 0x72a0cf-0x72a22d inclusive
// range: 0x72a238-0x72accc inclusive
// range: 0x72acd7-0x72ace0 inclusive
// range: 0x72aceb-0x72acf4 inclusive
// range: 0x72acff-0x72af1f inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7297f9 (push 0x72af20 followed by fs-segment stack chaining); handler 0x72af20 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x729847 (push 0x72acf5 followed by fs-segment stack chaining); handler 0x72acf5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x729855 (push 0x729887 followed by fs-segment stack chaining); handler 0x729887 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72989c (push 0x72993e followed by fs-segment stack chaining); handler 0x72993e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x729953 (push 0x7299d1 followed by fs-segment stack chaining); handler 0x7299d1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7299e6 (push 0x729b31 followed by fs-segment stack chaining); handler 0x729b31 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x729b46 (push 0x729bd0 followed by fs-segment stack chaining); handler 0x729bd0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x729be5 (push 0x729f17 followed by fs-segment stack chaining); handler 0x729f17 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x729f2c (push 0x72ace1 followed by fs-segment stack chaining); handler 0x72ace1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x729f3a (push 0x72a0c5 followed by fs-segment stack chaining); handler 0x72a0c5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72a0da (push 0x72a22e followed by fs-segment stack chaining); handler 0x72a22e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72a243 (push 0x72accd followed by fs-segment stack chaining); handler 0x72accd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selec
// limitations_truncated: true; decompile-index.json keeps the complete list
// pseudocode: provider-specific; not original source


void FUN_007297d8(int param_1)

{
  char cVar1;
  int iVar2;
  undefined1 *puVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  uint uVar7;
  int iVar8;
  undefined1 *extraout_EDX;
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
  int extraout_EDX_16;
  int *in_FS_OFFSET;
  float10 in_ST0;
  float10 fVar9;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  float10 in_ST7;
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
  int *local_c0;
  int *local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  undefined4 local_ac;
  int *local_a8;
  int *local_a4;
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
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  int local_5c;
  int local_58;
  int local_54;
  undefined1 *local_50;
  int local_4c;
  undefined1 *local_48;
  undefined1 *local_44;
  int local_40;
  undefined1 *local_3c;
  undefined1 *local_38;
  int local_34;
  undefined1 *local_30;
  undefined1 *local_2c;
  int local_28;
  undefined1 *local_24;
  undefined1 *local_20;
  int local_c;
  undefined1 auStack_8 [4];
  
  local_20 = auStack_8 + 4;
  iVar8 = 0x20;
  do {
    iVar8 = iVar8 + -1;
  } while (iVar8 != 0);
  local_24 = &LAB_0072af20;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_28;
  puVar3 = auStack_8 + 4;
  if ((*(char *)(param_1 + 0x140) != '\0') ||
     (puVar3 = auStack_8 + 4, *(char *)(param_1 + 0x196) == '\0')) goto LAB_0072acff;
  local_2c = (undefined1 *)0x729834;
  cVar1 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoMagicPool_0072af38);
  puVar3 = local_20;
  if (cVar1 == '\0') goto LAB_0072acff;
  local_30 = &LAB_0072acf5;
  local_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_34;
  local_3c = &LAB_00729887;
  local_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_40;
  local_44 = (undefined1 *)0x729860;
  local_38 = auStack_8 + 4;
  local_2c = auStack_8 + 4;
  cVar1 = FUN_0072b844(param_1);
  if (cVar1 != '\0') {
    *in_FS_OFFSET = local_40;
    *in_FS_OFFSET = local_34;
    puVar3 = local_20;
    goto LAB_0072acff;
  }
  *in_FS_OFFSET = local_40;
  local_3c = &LAB_0072993e;
  local_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_40;
  local_44 = (undefined1 *)0x7298b3;
  local_38 = auStack_8 + 4;
  cVar1 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPOpenLand_0072af58);
  if (cVar1 != '\0') {
    local_44 = (undefined1 *)0x7298c5;
    iVar8 = FUN_00406858(*(undefined4 *)(param_1 + 0x334));
    if (*(int *)(param_1 + 0x31c) < 0xf) {
      local_44 = (undefined1 *)0x7298df;
      FUN_0040d0a8(*(int *)(param_1 + 0x31c),&local_38);
      local_44 = (undefined1 *)0x7298ec;
      FUN_004055a4(&local_38,s__landNum_0072af78);
      local_44 = (undefined1 *)0x7298f7;
      FUN_00405b74(&local_34,local_38);
      local_44 = (undefined1 *)0x729906;
      iVar2 = (**(code **)(**(int **)PTR_DAT_007867ac + 0x34))(*(int **)PTR_DAT_007867ac,local_34);
      puVar3 = (undefined1 *)(iVar2 - iVar8);
    }
    else {
      puVar3 = (undefined1 *)(0x24 - iVar8);
    }
    if (-1 < (int)(puVar3 + -1)) {
      iVar2 = 0;
      local_2c = puVar3;
      do {
        local_44 = (undefined1 *)0x729928;
        FUN_00726a34(param_1,iVar2 + 1 + iVar8);
        iVar2 = iVar2 + 1;
        local_2c = local_2c + -1;
      } while (local_2c != (undefined1 *)0x0);
    }
  }
  puVar3 = local_38;
  iVar8 = local_40;
  *in_FS_OFFSET = local_40;
  local_3c = &LAB_007299d1;
  local_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_40;
  local_44 = (undefined1 *)0x729964;
  local_38 = auStack_8 + 4;
  puVar3 = (undefined1 *)FUN_00406858(*(undefined4 *)(param_1 + 0x334),iVar8,puVar3);
  if (-1 < (int)(puVar3 + -1)) {
    iVar8 = 0;
    local_2c = puVar3;
    do {
      fVar9 = in_ST0;
      if (0 < *(int *)(*(int *)(param_1 + 0x334) + 4 + iVar8 * 0x18)) {
        local_44 = (undefined1 *)0x72998c;
        fVar9 = in_ST1;
        in_ST1 = in_ST2;
        in_ST2 = in_ST3;
        in_ST3 = in_ST4;
        in_ST4 = in_ST5;
        in_ST5 = in_ST6;
        in_ST6 = in_ST7;
        FUN_006cee98(PTR_DAT_006cc754);
        in_ST7 = in_ST6;
        if ((float10)*(double *)(*(int *)(param_1 + 0x334) + 0x10 + iVar8 * 0x18) < in_ST0) {
          local_44 = (undefined1 *)0x7299a6;
          FUN_00725ca8(param_1);
          *in_FS_OFFSET = local_40;
          *in_FS_OFFSET = local_34;
          puVar3 = local_20;
          goto LAB_0072acff;
        }
      }
      iVar8 = iVar8 + 1;
      local_2c = local_2c + -1;
      in_ST0 = fVar9;
    } while (local_2c != (undefined1 *)0x0);
  }
  *in_FS_OFFSET = local_40;
  local_3c = &LAB_00729b31;
  local_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_40;
  local_44 = (undefined1 *)0x7299fd;
  local_38 = auStack_8 + 4;
  cVar1 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPAddFood_0072af88);
  if (cVar1 != '\0') {
    local_44 = (undefined1 *)0x729a13;
    puVar3 = (undefined1 *)FUN_00406858(*(undefined4 *)(param_1 + 0x330));
    if (-1 < (int)(puVar3 + -1)) {
      iVar8 = 0;
      local_2c = puVar3;
LAB_00729afb:
      do {
        if (*(int *)(*(int *)(param_1 + 0x330) + 0x14 + iVar8 * 0x34) <
            *(int *)(*(int *)(param_1 + 0x330) + 0x18 + iVar8 * 0x34)) {
          iVar4 = *(int *)(*(int *)(param_1 + 0x330) + 0x18 + iVar8 * 0x34) -
                  *(int *)(*(int *)(param_1 + 0x330) + 0x14 + iVar8 * 0x34);
          local_48 = (undefined1 *)0x729a4f;
          local_44 = auStack_8 + 4;
          iVar2 = FUN_00729060(iVar4);
          puVar3 = local_44;
          if (0 < iVar2) {
            local_44 = (undefined1 *)0x729a64;
            FUN_0040d0a8(iVar2,&local_40,puVar3);
            local_44 = (undefined1 *)0x729a71;
            FUN_004055a4(&local_40,s__crop_num_0072afa4);
            local_44 = (undefined1 *)0x729a7c;
            FUN_00405b74(&local_3c,local_40);
            local_44 = (undefined1 *)0x729a8d;
            local_48 = (undefined1 *)
                       (**(code **)(**(int **)(param_1 + 0x310) + 0x34))
                                 (*(int **)(param_1 + 0x310),local_3c);
            local_4c = 0x729a99;
            local_44 = extraout_EDX;
            FUN_0040d0a8(iVar2,&local_48);
            local_4c = 0x729aa6;
            FUN_004055a4(&local_48,s__addNum_0072afb8);
            local_4c = 0x729ab1;
            FUN_00405b74(&local_44,local_48);
            local_4c = 0x729ac0;
            local_48 = (undefined1 *)
                       (**(code **)(**(int **)PTR_DAT_00786550 + 0x34))
                                 (*(int **)PTR_DAT_00786550,local_44);
            local_4c = 0x729aca;
            local_48 = (undefined1 *)FUN_00406420(iVar4,iVar4 >> 0x1f);
            local_4c = 0x729ad1;
            local_3c = (undefined1 *)FUN_0043da94();
            local_44 = (undefined1 *)0x729af3;
            local_40 = iVar8;
            local_20 = local_3c;
            cVar1 = FUN_00724d24(param_1,*(undefined4 *)
                                          (*(int *)(param_1 + 0x330) + 4 + iVar8 * 0x34),iVar2);
            if (cVar1 != '\0') goto LAB_00729afb;
          }
        }
        iVar8 = iVar8 + 1;
        local_2c = local_2c + -1;
      } while (local_2c != (undefined1 *)0x0);
    }
  }
  *in_FS_OFFSET = local_40;
  local_3c = &LAB_00729bd0;
  local_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_40;
  local_44 = (undefined1 *)0x729b5d;
  local_38 = auStack_8 + 4;
  cVar1 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPUseTool_0072afc4);
  if (cVar1 != '\0') {
    local_44 = (undefined1 *)0x729b75;
    cVar1 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoMPTower_0072afdc);
    if ((cVar1 == '\0') || (*(char *)(param_1 + 0x5b4) == '\0')) {
      do {
        local_48 = (undefined1 *)0x729b8b;
        local_44 = auStack_8 + 4;
        iVar8 = FUN_00729320();
        if (iVar8 == 0) break;
        local_48 = (undefined1 *)0x729b98;
        local_44 = auStack_8 + 4;
        puVar3 = (undefined1 *)FUN_00729598();
        if ((int)puVar3 < 0) break;
        local_44 = (undefined1 *)0x1;
        local_4c = 0x729bbc;
        local_48 = puVar3;
        cVar1 = FUN_00724d24(param_1,*(undefined4 *)
                                      (*(int *)(param_1 + 0x330) + 4 + (int)puVar3 * 0x34),iVar8);
      } while (cVar1 != '\0');
    }
  }
  *in_FS_OFFSET = local_40;
  local_3c = &LAB_00729f17;
  local_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_40;
  local_44 = (undefined1 *)0x729bfc;
  local_38 = auStack_8 + 4;
  iVar8 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPXuanYuanFirstEdt_0072aff8);
  if (extraout_EDX_00 == 0) {
    if (iVar8 != 0) goto LAB_00729c12;
  }
  else if (0 < extraout_EDX_00) {
LAB_00729c12:
    local_44 = (undefined1 *)0x729c26;
    local_28 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                         (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPXuanYuanFirstEdt_0072aff8);
    local_28 = local_28 - *(int *)(param_1 + 0x340);
    local_44 = (undefined1 *)0x729c3a;
    local_24 = (undefined1 *)FUN_00755618(param_1);
    local_44 = (undefined1 *)0x729c4b;
    puVar3 = (undefined1 *)FUN_00406858(*(undefined4 *)(param_1 + 0x334));
    if (-1 < (int)(puVar3 + -1)) {
      iVar8 = 0;
      local_2c = puVar3;
      do {
        if ((*(int *)(*(int *)(param_1 + 0x334) + 4 + iVar8 * 0x18) == 0) &&
           (*(undefined1 **)(*(int *)(param_1 + 0x334) + 0xc + iVar8 * 0x18) == local_24)) {
          if (local_28 < 1) break;
          local_44 = (undefined1 *)0x729ca3;
          FUN_0040d0a8(0xf,&local_50);
          local_44 = (undefined1 *)0x729cb0;
          FUN_004055a4(&local_50,s__seed_num_0072b028);
          local_44 = (undefined1 *)0x729cbb;
          FUN_00405b74(&local_4c,local_50);
          local_44 = (undefined1 *)0x729ccc;
          iVar2 = (**(code **)(**(int **)(param_1 + 0x310) + 0x34))
                            (*(int **)(param_1 + 0x310),local_4c);
          if (extraout_EDX_01 == 0) {
            if (iVar2 == 0) break;
          }
          else if (extraout_EDX_01 < 1) break;
          local_44 = (undefined1 *)0x729cec;
          FUN_0040d0a8(0xf,&local_58);
          local_44 = (undefined1 *)0x729cf9;
          FUN_004055a4(&local_58,s__seed_num_0072b028);
          local_44 = (undefined1 *)0x729d04;
          FUN_00405b74(&local_54,local_58);
          local_44 = (undefined1 *)0x729d15;
          iVar2 = (**(code **)(**(int **)(param_1 + 0x310) + 0x34))
                            (*(int **)(param_1 + 0x310),local_54);
          local_48 = (undefined1 *)(iVar2 + -1);
          local_44 = (undefined1 *)(extraout_EDX_02 - (uint)(iVar2 == 0));
          local_4c = 0x729d27;
          FUN_0040d0a8(0xf,&local_60);
          local_4c = 0x729d34;
          FUN_004055a4(&local_60,s__seed_num_0072b028);
          local_4c = 0x729d3f;
          FUN_00405b74(&local_5c,local_60);
          local_4c = 0x729d50;
          (**(code **)(**(int **)(param_1 + 0x310) + 0x38))(*(int **)(param_1 + 0x310),local_5c);
          local_44 = (undefined1 *)0x729d69;
          cVar1 = FUN_007271f8(param_1,0xf,*(undefined4 *)(*(int *)(param_1 + 0x334) + iVar8 * 0x18)
                              );
          if (cVar1 == '\0') {
            *in_FS_OFFSET = local_40;
            *in_FS_OFFSET = local_34;
            puVar3 = local_20;
            goto LAB_0072acff;
          }
          local_28 = local_28 + -1;
          *(undefined4 *)(*(int *)(param_1 + 0x334) + 4 + iVar8 * 0x18) = 0xf;
        }
        iVar8 = iVar8 + 1;
        local_2c = local_2c + -1;
      } while (local_2c != (undefined1 *)0x0);
    }
    local_44 = (undefined1 *)0x729db3;
    puVar3 = (undefined1 *)FUN_00406858(*(undefined4 *)(param_1 + 0x334));
    if (-1 < (int)(puVar3 + -1)) {
      iVar8 = 0;
      local_2c = puVar3;
      do {
        if ((*(int *)(*(int *)(param_1 + 0x334) + 4 + iVar8 * 0x18) == 0) &&
           (*(undefined1 **)(*(int *)(param_1 + 0x334) + 0xc + iVar8 * 0x18) == local_24)) {
          if (local_28 < 1) break;
          local_44 = (undefined1 *)0x729e0b;
          FUN_0040d0a8(0x10,&local_68);
          local_44 = (undefined1 *)0x729e18;
          FUN_004055a4(&local_68,s__seed_num_0072b028);
          local_44 = (undefined1 *)0x729e23;
          FUN_00405b74(&local_64,local_68);
          local_44 = (undefined1 *)0x729e34;
          iVar2 = (**(code **)(**(int **)(param_1 + 0x310) + 0x34))
                            (*(int **)(param_1 + 0x310),local_64);
          if (extraout_EDX_03 == 0) {
            if (iVar2 == 0) break;
          }
          else if (extraout_EDX_03 < 1) break;
          local_44 = (undefined1 *)0x729e54;
          FUN_0040d0a8(0x10,&local_70);
          local_44 = (undefined1 *)0x729e61;
          FUN_004055a4(&local_70,s__seed_num_0072b028);
          local_44 = (undefined1 *)0x729e6c;
          FUN_00405b74(&local_6c,local_70);
          local_44 = (undefined1 *)0x729e7d;
          iVar2 = (**(code **)(**(int **)(param_1 + 0x310) + 0x34))
                            (*(int **)(param_1 + 0x310),local_6c);
          local_48 = (undefined1 *)(iVar2 + -1);
          local_44 = (undefined1 *)(extraout_EDX_04 - (uint)(iVar2 == 0));
          local_4c = 0x729e8f;
          FUN_0040d0a8(0x10,&local_78);
          local_4c = 0x729e9c;
          FUN_004055a4(&local_78,s__seed_num_0072b028);
          local_4c = 0x729ea7;
          FUN_00405b74(&local_74,local_78);
          local_4c = 0x729eb8;
          (**(code **)(**(int **)(param_1 + 0x310) + 0x38))(*(int **)(param_1 + 0x310),local_74);
          local_44 = (undefined1 *)0x729ed1;
          cVar1 = FUN_007271f8(param_1,0x10,
                               *(undefined4 *)(*(int *)(param_1 + 0x334) + iVar8 * 0x18));
          if (cVar1 == '\0') {
            *in_FS_OFFSET = local_40;
            *in_FS_OFFSET = local_34;
            puVar3 = local_20;
            goto LAB_0072acff;
          }
          local_28 = local_28 + -1;
          *(undefined4 *)(*(int *)(param_1 + 0x334) + 4 + iVar8 * 0x18) = 0x10;
        }
        iVar8 = iVar8 + 1;
        local_2c = local_2c + -1;
      } while (local_2c != (undefined1 *)0x0);
    }
  }
  *in_FS_OFFSET = local_40;
  local_3c = &LAB_0072ace1;
  local_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_40;
  local_48 = &LAB_0072a0c5;
  local_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_4c;
  local_50 = (undefined1 *)0x729f51;
  local_44 = auStack_8 + 4;
  local_38 = auStack_8 + 4;
  cVar1 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPDestinyFirst_0072b038);
  if (cVar1 != '\0') {
    local_50 = (undefined1 *)0x729f67;
    puVar3 = (undefined1 *)FUN_00406858(*(undefined4 *)(param_1 + 0x334));
    if (-1 < (int)(puVar3 + -1)) {
      iVar8 = 0;
      local_2c = puVar3;
      do {
        if (*(int *)(*(int *)(param_1 + 0x334) + 4 + iVar8 * 0x18) == 0) {
          local_50 = (undefined1 *)0x729f9c;
          FUN_0040d0a8(0xe,&local_80);
          local_50 = (undefined1 *)0x729fa9;
          FUN_004055a4(&local_80,s__seed_num_0072b028);
          local_50 = (undefined1 *)0x729fb4;
          FUN_00405b74(&local_7c,local_80);
          local_50 = (undefined1 *)0x729fc5;
          iVar2 = (**(code **)(**(int **)(param_1 + 0x310) + 0x34))
                            (*(int **)(param_1 + 0x310),local_7c);
          if (extraout_EDX_05 == 0) {
            if (iVar2 == 0) break;
          }
          else if (extraout_EDX_05 < 1) break;
          local_50 = (undefined1 *)0x729fe8;
          FUN_0040d0a8(0xe,&local_88);
          local_50 = (undefined1 *)0x729ff8;
          FUN_004055a4(&local_88,s__seed_num_0072b028);
          local_50 = (undefined1 *)0x72a006;
          FUN_00405b74(&local_84,local_88);
          local_50 = (undefined1 *)0x72a017;
          iVar2 = (**(code **)(**(int **)(param_1 + 0x310) + 0x34))
                            (*(int **)(param_1 + 0x310),local_84);
          local_54 = iVar2 + -1;
          local_50 = (undefined1 *)(extraout_EDX_06 - (uint)(iVar2 == 0));
          local_58 = 0x72a02c;
          FUN_0040d0a8(0xe,&local_90);
          local_58 = 0x72a03c;
          FUN_004055a4(&local_90,s__seed_num_0072b028);
          local_58 = 0x72a04d;
          FUN_00405b74(&local_8c,local_90);
          local_58 = 0x72a061;
          (**(code **)(**(int **)(param_1 + 0x310) + 0x38))(*(int **)(param_1 + 0x310),local_8c);
          local_50 = (undefined1 *)0x72a07a;
          cVar1 = FUN_007271f8(param_1,0xe,*(undefined4 *)(*(int *)(param_1 + 0x334) + iVar8 * 0x18)
                              );
          if (cVar1 == '\0') {
            *in_FS_OFFSET = local_4c;
            *in_FS_OFFSET = local_40;
            *in_FS_OFFSET = local_34;
            puVar3 = local_20;
            goto LAB_0072acff;
          }
          *(undefined4 *)(*(int *)(param_1 + 0x334) + 4 + iVar8 * 0x18) = 0xe;
        }
        iVar8 = iVar8 + 1;
        local_2c = local_2c + -1;
      } while (local_2c != (undefined1 *)0x0);
    }
  }
  *in_FS_OFFSET = local_4c;
  local_48 = &LAB_0072a22e;
  local_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_4c;
  local_50 = (undefined1 *)0x72a0f1;
  local_44 = auStack_8 + 4;
  cVar1 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPSpeedFirst_0072b05c);
  if (cVar1 != '\0') {
    local_50 = (undefined1 *)0x72a107;
    puVar3 = (undefined1 *)FUN_00406858(*(undefined4 *)(param_1 + 0x334));
    if (-1 < (int)(puVar3 + -1)) {
      iVar8 = 0;
      local_2c = puVar3;
      do {
        if (*(int *)(*(int *)(param_1 + 0x334) + 4 + iVar8 * 0x18) == 0) {
          local_54 = 0x72a133;
          local_50 = auStack_8 + 4;
          iVar2 = FUN_007289ac();
          puVar3 = local_50;
          if (iVar2 < 1) break;
          local_50 = (undefined1 *)0x72a14b;
          FUN_0040d0a8(iVar2,&local_98,puVar3);
          local_50 = (undefined1 *)0x72a15b;
          FUN_004055a4(&local_98,s__seed_num_0072b028);
          local_50 = (undefined1 *)0x72a16c;
          FUN_00405b74(&local_94,local_98);
          local_50 = (undefined1 *)0x72a180;
          iVar4 = (**(code **)(**(int **)(param_1 + 0x310) + 0x34))
                            (*(int **)(param_1 + 0x310),local_94);
          local_54 = iVar4 + -1;
          local_50 = (undefined1 *)(extraout_EDX_07 - (uint)(iVar4 == 0));
          local_58 = 0x72a195;
          FUN_0040d0a8(iVar2,&local_a0);
          local_58 = 0x72a1a5;
          FUN_004055a4(&local_a0,s__seed_num_0072b028);
          local_58 = 0x72a1b6;
          FUN_00405b74(&local_9c,local_a0);
          local_58 = 0x72a1ca;
          (**(code **)(**(int **)(param_1 + 0x310) + 0x38))(*(int **)(param_1 + 0x310),local_9c);
          local_50 = (undefined1 *)0x72a1e3;
          cVar1 = FUN_007271f8(param_1,iVar2,
                               *(undefined4 *)(*(int *)(param_1 + 0x334) + iVar8 * 0x18));
          if (cVar1 == '\0') {
            *in_FS_OFFSET = local_4c;
            *in_FS_OFFSET = local_40;
            *in_FS_OFFSET = local_34;
            puVar3 = local_20;
            goto LAB_0072acff;
          }
          *(int *)(*(int *)(param_1 + 0x334) + 4 + iVar8 * 0x18) = iVar2;
        }
        iVar8 = iVar8 + 1;
        local_2c = local_2c + -1;
      } while (local_2c != (undefined1 *)0x0);
    }
  }
  *in_FS_OFFSET = local_4c;
  local_48 = &LAB_0072accd;
  local_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_4c;
  local_50 = (undefined1 *)0x72a25a;
  local_44 = auStack_8 + 4;
  cVar1 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPOnlyBag_0072b07c);
  if (cVar1 == '\0') {
    local_50 = (undefined1 *)0x72a4aa;
    cVar1 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPAutoPlant_0072b0c0);
    if (cVar1 != '\0') {
      local_54 = 0x72a4b8;
      local_50 = auStack_8 + 4;
      FUN_00728628();
      local_50 = (undefined1 *)0x72a4cd;
      iVar8 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPLowHP_0072b0dc);
      if (-1 < (int)((undefined1 *)(iVar8 - local_c) + -1)) {
        local_2c = (undefined1 *)(iVar8 - local_c);
        do {
          local_50 = (undefined1 *)0x72a4eb;
          puVar3 = (undefined1 *)FUN_00406858(*(undefined4 *)(param_1 + 0x334));
          if (-1 < (int)(puVar3 + -1)) {
            iVar8 = 0;
            local_30 = puVar3;
            do {
              if (*(int *)(*(int *)(param_1 + 0x334) + 4 + iVar8 * 0x18) == 0) {
                local_54 = 0x72a517;
                local_50 = auStack_8 + 4;
                iVar2 = FUN_00728748();
                puVar3 = local_50;
                if (iVar2 == 0) {
                  iVar2 = 4;
                  if (*(char *)(param_1 + 0x154) != '\0') {
                    *in_FS_OFFSET = local_4c;
                    *in_FS_OFFSET = local_40;
                    *in_FS_OFFSET = local_34;
                    puVar3 = local_20;
                    goto LAB_0072acff;
                  }
                  local_50 = (undefined1 *)0x72a55d;
                  FUN_0040d0a8(4,&local_c8,puVar3);
                  local_50 = (undefined1 *)0x72a56d;
                  FUN_004055a4(&local_c8,s__saleCouponPrice_0072b0f4);
                  local_50 = (undefined1 *)0x72a57e;
                  FUN_00405b74(&local_c4,local_c8);
                  local_50 = (undefined1 *)0x72a590;
                  uVar7 = (**(code **)(**(int **)PTR_DAT_00786550 + 0x34))
                                    (*(int **)PTR_DAT_00786550,local_c4);
                  if (extraout_EDX_11 == *(int *)(param_1 + 0x44)) {
                    if (uVar7 <= *(uint *)(param_1 + 0x40)) goto LAB_0072a5ed;
                  }
                  else if (extraout_EDX_11 <= *(int *)(param_1 + 0x44)) {
LAB_0072a5ed:
                    local_50 = (undefined1 *)0x72a5fc;
                    cVar1 = FUN_007258a0(param_1,4,1);
                    if (cVar1 != '\0') goto LAB_0072a6ad;
                    *in_FS_OFFSET = local_4c;
                    *in_FS_OFFSET = local_40;
                    *in_FS_OFFSET = local_34;
                    puVar3 = local_20;
                    goto LAB_0072acff;
                  }
                  local_50 = (undefined1 *)0x72a5b2;
                  FUN_006d28f8(PTR_DAT_006cc754,&DAT_0072b110,0);
                  local_50 = (undefined1 *)0x72a5c6;
                  FUN_006d28f8(PTR_DAT_006cc754,&DAT_0072b124,0xff);
                  local_50 = (undefined1 *)0x72a5d0;
                  FUN_0072bc60(param_1,1);
                  *in_FS_OFFSET = local_4c;
                  *in_FS_OFFSET = local_40;
                  *in_FS_OFFSET = local_34;
                  puVar3 = local_20;
                  goto LAB_0072acff;
                }
                local_50 = (undefined1 *)0x72a62e;
                FUN_0040d0a8(iVar2,&local_d0,puVar3);
                local_50 = (undefined1 *)0x72a63e;
                FUN_004055a4(&local_d0,s__seed_num_0072b028);
                local_50 = (undefined1 *)0x72a64f;
                FUN_00405b74(&local_cc,local_d0);
                local_50 = (undefined1 *)0x72a663;
                iVar4 = (**(code **)(**(int **)(param_1 + 0x310) + 0x34))
                                  (*(int **)(param_1 + 0x310),local_cc);
                local_54 = iVar4 + -1;
                local_50 = (undefined1 *)(extraout_EDX_12 - (uint)(iVar4 == 0));
                local_58 = 0x72a678;
                FUN_0040d0a8(iVar2,&local_d8);
                local_58 = 0x72a688;
                FUN_004055a4(&local_d8,s__seed_num_0072b028);
                local_58 = 0x72a699;
                FUN_00405b74(&local_d4,local_d8);
                local_58 = 0x72a6ad;
                (**(code **)(**(int **)(param_1 + 0x310) + 0x38))
                          (*(int **)(param_1 + 0x310),local_d4);
LAB_0072a6ad:
                local_50 = (undefined1 *)0x72a6c6;
                cVar1 = FUN_007271f8(param_1,iVar2,
                                     *(undefined4 *)(*(int *)(param_1 + 0x334) + iVar8 * 0x18));
                if (cVar1 == '\0') {
                  *in_FS_OFFSET = local_4c;
                  *in_FS_OFFSET = local_40;
                  *in_FS_OFFSET = local_34;
                  puVar3 = local_20;
                  goto LAB_0072acff;
                }
                *(int *)(*(int *)(param_1 + 0x334) + 4 + iVar8 * 0x18) = iVar2;
                break;
              }
              iVar8 = iVar8 + 1;
              local_30 = local_30 + -1;
            } while (local_30 != (undefined1 *)0x0);
          }
          local_2c = local_2c + -1;
        } while (local_2c != (undefined1 *)0x0);
      }
      local_50 = (undefined1 *)0x72a724;
      puVar3 = (undefined1 *)
               (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                         (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPLowXL_0072b174);
      if (-1 < (int)(puVar3 + -1)) {
        local_2c = puVar3;
        do {
          local_50 = (undefined1 *)0x72a742;
          puVar3 = (undefined1 *)FUN_00406858(*(undefined4 *)(param_1 + 0x334));
          if (-1 < (int)(puVar3 + -1)) {
            iVar8 = 0;
            local_30 = puVar3;
            do {
              if (*(int *)(*(int *)(param_1 + 0x334) + 4 + iVar8 * 0x18) == 0) {
                local_54 = 0x72a76e;
                local_50 = auStack_8 + 4;
                iVar2 = FUN_00728e84();
                puVar3 = local_50;
                if (iVar2 == 0) {
                  iVar2 = 9;
                  if (*(char *)(param_1 + 0x154) != '\0') {
                    *in_FS_OFFSET = local_4c;
                    *in_FS_OFFSET = local_40;
                    *in_FS_OFFSET = local_34;
                    puVar3 = local_20;
                    goto LAB_0072acff;
                  }
                  local_50 = (undefined1 *)0x72a7b4;
                  FUN_0040d0a8(9,&local_e0,puVar3);
                  local_50 = (undefined1 *)0x72a7c4;
                  FUN_004055a4(&local_e0,s__saleCouponPrice_0072b0f4);
                  local_50 = (undefined1 *)0x72a7d5;
                  FUN_00405b74(&local_dc,local_e0);
                  local_50 = (undefined1 *)0x72a7e7;
                  uVar7 = (**(code **)(**(int **)PTR_DAT_00786550 + 0x34))
                                    (*(int **)PTR_DAT_00786550,local_dc);
                  if (extraout_EDX_13 == *(int *)(param_1 + 0x44)) {
                    if (uVar7 <= *(uint *)(param_1 + 0x40)) goto LAB_0072a844;
                  }
                  else if (extraout_EDX_13 <= *(int *)(param_1 + 0x44)) {
LAB_0072a844:
                    local_50 = (undefined1 *)0x72a853;
                    cVar1 = FUN_007258a0(param_1,9,1);
                    if (cVar1 != '\0') goto LAB_0072a904;
                    *in_FS_OFFSET = local_4c;
                    *in_FS_OFFSET = local_40;
                    *in_FS_OFFSET = local_34;
                    puVar3 = local_20;
                    goto LAB_0072acff;
                  }
                  local_50 = (undefined1 *)0x72a809;
                  FUN_006d28f8(PTR_DAT_006cc754,&DAT_0072b110,0);
                  local_50 = (undefined1 *)0x72a81d;
                  FUN_006d28f8(PTR_DAT_006cc754,&DAT_0072b124,0xff);
                  local_50 = (undefined1 *)0x72a827;
                  FUN_0072bc60(param_1,1);
                  *in_FS_OFFSET = local_4c;
                  *in_FS_OFFSET = local_40;
                  *in_FS_OFFSET = local_34;
                  puVar3 = local_20;
                  goto LAB_0072acff;
                }
                local_50 = (undefined1 *)0x72a885;
                FUN_0040d0a8(iVar2,&local_e8,puVar3);
                local_50 = (undefined1 *)0x72a895;
                FUN_004055a4(&local_e8,s__seed_num_0072b028);
                local_50 = (undefined1 *)0x72a8a6;
                FUN_00405b74(&local_e4,local_e8);
                local_50 = (undefined1 *)0x72a8ba;
                iVar4 = (**(code **)(**(int **)(param_1 + 0x310) + 0x34))
                                  (*(int **)(param_1 + 0x310),local_e4);
                local_54 = iVar4 + -1;
                local_50 = (undefined1 *)(extraout_EDX_14 - (uint)(iVar4 == 0));
                local_58 = 0x72a8cf;
                FUN_0040d0a8(iVar2,&local_f0);
                local_58 = 0x72a8df;
                FUN_004055a4(&local_f0,s__seed_num_0072b028);
                local_58 = 0x72a8f0;
                FUN_00405b74(&local_ec,local_f0);
                local_58 = 0x72a904;
                (**(code **)(**(int **)(param_1 + 0x310) + 0x38))
                          (*(int **)(param_1 + 0x310),local_ec);
LAB_0072a904:
                local_50 = (undefined1 *)0x72a91d;
                cVar1 = FUN_007271f8(param_1,iVar2,
                                     *(undefined4 *)(*(int *)(param_1 + 0x334) + iVar8 * 0x18));
                if (cVar1 == '\0') {
                  *in_FS_OFFSET = local_4c;
                  *in_FS_OFFSET = local_40;
                  *in_FS_OFFSET = local_34;
                  puVar3 = local_20;
                  goto LAB_0072acff;
                }
                *(int *)(*(int *)(param_1 + 0x334) + 4 + iVar8 * 0x18) = iVar2;
                break;
              }
              iVar8 = iVar8 + 1;
              local_30 = local_30 + -1;
            } while (local_30 != (undefined1 *)0x0);
          }
          local_2c = local_2c + -1;
        } while (local_2c != (undefined1 *)0x0);
      }
      local_50 = (undefined1 *)0x72a975;
      puVar3 = (undefined1 *)FUN_00406858(*(undefined4 *)(param_1 + 0x334));
      if (-1 < (int)(puVar3 + -1)) {
        iVar8 = 0;
        local_2c = puVar3;
        do {
          if (*(int *)(*(int *)(param_1 + 0x334) + 4 + iVar8 * 0x18) == 0) {
            local_54 = 0x72a9a1;
            local_50 = auStack_8 + 4;
            iVar2 = FUN_00728c0c();
            puVar3 = local_50;
            if (iVar2 == 0) {
              iVar2 = 1;
              if (*(char *)(param_1 + 0x154) == '\0') {
                local_50 = (undefined1 *)0x72a9e7;
                FUN_0040d0a8(1,&local_f8,puVar3);
                local_50 = (undefined1 *)0x72a9f7;
                FUN_004055a4(&local_f8,s__saleCouponPrice_0072b0f4);
                local_50 = (undefined1 *)0x72aa08;
                FUN_00405b74(&local_f4,local_f8);
                local_50 = (undefined1 *)0x72aa1a;
                uVar7 = (**(code **)(**(int **)PTR_DAT_00786550 + 0x34))
                                  (*(int **)PTR_DAT_00786550,local_f4);
                if (extraout_EDX_15 == *(int *)(param_1 + 0x44)) {
                  if (uVar7 <= *(uint *)(param_1 + 0x40)) goto LAB_0072aa77;
                }
                else if (extraout_EDX_15 <= *(int *)(param_1 + 0x44)) {
LAB_0072aa77:
                  local_50 = (undefined1 *)0x72aa86;
                  cVar1 = FUN_007258a0(param_1,1,1);
                  if (cVar1 != '\0') goto LAB_0072ab37;
                  *in_FS_OFFSET = local_4c;
                  *in_FS_OFFSET = local_40;
                  *in_FS_OFFSET = local_34;
                  puVar3 = local_20;
                  goto LAB_0072acff;
                }
                local_50 = (undefined1 *)0x72aa3c;
                FUN_006d28f8(PTR_DAT_006cc754,&DAT_0072b110,0);
                local_50 = (undefined1 *)0x72aa50;
                FUN_006d28f8(PTR_DAT_006cc754,&DAT_0072b124,0xff);
                local_50 = (undefined1 *)0x72aa5a;
                FUN_0072bc60(param_1,1);
                *in_FS_OFFSET = local_4c;
                *in_FS_OFFSET = local_40;
                *in_FS_OFFSET = local_34;
                puVar3 = local_20;
              }
              else {
                *in_FS_OFFSET = local_4c;
                *in_FS_OFFSET = local_40;
                *in_FS_OFFSET = local_34;
                puVar3 = local_20;
              }
              goto LAB_0072acff;
            }
            local_50 = (undefined1 *)0x72aab8;
            FUN_0040d0a8(iVar2,&local_100,puVar3);
            local_50 = (undefined1 *)0x72aac8;
            FUN_004055a4(&local_100,s__seed_num_0072b028);
            local_50 = (undefined1 *)0x72aad9;
            FUN_00405b74(&local_fc,local_100);
            local_50 = (undefined1 *)0x72aaed;
            iVar4 = (**(code **)(**(int **)(param_1 + 0x310) + 0x34))
                              (*(int **)(param_1 + 0x310),local_fc);
            local_54 = iVar4 + -1;
            local_50 = (undefined1 *)(extraout_EDX_16 - (uint)(iVar4 == 0));
            local_58 = 0x72ab02;
            FUN_0040d0a8(iVar2,&local_108);
            local_58 = 0x72ab12;
            FUN_004055a4(&local_108,s__seed_num_0072b028);
            local_58 = 0x72ab23;
            FUN_00405b74(&local_104,local_108);
            local_58 = 0x72ab37;
            (**(code **)(**(int **)(param_1 + 0x310) + 0x38))(*(int **)(param_1 + 0x310),local_104);
LAB_0072ab37:
            local_50 = (undefined1 *)0x72ab50;
            cVar1 = FUN_007271f8(param_1,iVar2,
                                 *(undefined4 *)(*(int *)(param_1 + 0x334) + iVar8 * 0x18));
            if (cVar1 == '\0') {
              *in_FS_OFFSET = local_4c;
              *in_FS_OFFSET = local_40;
              *in_FS_OFFSET = local_34;
              puVar3 = local_20;
              goto LAB_0072acff;
            }
            *(int *)(*(int *)(param_1 + 0x334) + 4 + iVar8 * 0x18) = iVar2;
          }
          iVar8 = iVar8 + 1;
          local_2c = local_2c + -1;
        } while (local_2c != (undefined1 *)0x0);
      }
    }
  }
  else {
    local_50 = (undefined1 *)0x72a273;
    iVar8 = (**(code **)(**(int **)(param_1 + 0x314) + 0x90))();
    if (-1 < (int)(*(undefined1 **)(iVar8 + 8) + -1)) {
      iVar2 = 0;
      local_2c = *(undefined1 **)(iVar8 + 8);
      do {
        local_50 = (undefined1 *)0x72a293;
        puVar3 = (undefined1 *)FUN_00406858(*(undefined4 *)(param_1 + 0x334));
        if (-1 < (int)(puVar3 + -1)) {
          iVar8 = 0;
          local_30 = puVar3;
          do {
            if (*(int *)(*(int *)(param_1 + 0x334) + 4 + iVar8 * 0x18) == 0) {
              local_50 = (undefined1 *)0x72a2d2;
              uVar5 = (**(code **)(**(int **)(param_1 + 0x314) + 0x90))();
              local_50 = (undefined1 *)0x72a2df;
              FUN_005ecadc(uVar5,iVar2,&local_a4);
              local_50 = (undefined1 *)0x72a2ef;
              uVar5 = (**(code **)(*local_a4 + 0x34))(local_a4,u_crop_id_0072b094);
              local_50 = (undefined1 *)0x72a302;
              uVar6 = (**(code **)(**(int **)(param_1 + 0x314) + 0x90))();
              local_50 = (undefined1 *)0x72a30f;
              FUN_005ecadc(uVar6,iVar2,&local_a8);
              local_50 = (undefined1 *)0x72a31f;
              iVar4 = (**(code **)(*local_a8 + 0x34))(local_a8,u_seed_num_0072b0a8);
              if (extraout_EDX_08 == 0) {
                if (iVar4 != 0) goto LAB_0072a335;
              }
              else if (0 < extraout_EDX_08) {
LAB_0072a335:
                local_50 = (undefined1 *)0x72a342;
                FUN_0040d0a8(uVar5,&local_b0);
                local_50 = (undefined1 *)0x72a352;
                FUN_004055a4(&local_b0,s__seed_num_0072b028);
                local_50 = (undefined1 *)0x72a363;
                FUN_00405b74(&local_ac,local_b0);
                local_50 = (undefined1 *)0x72a377;
                iVar4 = (**(code **)(**(int **)(param_1 + 0x310) + 0x34))
                                  (*(int **)(param_1 + 0x310),local_ac);
                local_54 = iVar4 + -1;
                local_50 = (undefined1 *)(extraout_EDX_09 - (uint)(iVar4 == 0));
                local_58 = 0x72a38c;
                FUN_0040d0a8(uVar5,&local_b8);
                local_58 = 0x72a39c;
                FUN_004055a4(&local_b8,s__seed_num_0072b028);
                local_58 = 0x72a3ad;
                FUN_00405b74(&local_b4,local_b8);
                local_58 = 0x72a3c1;
                (**(code **)(**(int **)(param_1 + 0x310) + 0x38))
                          (*(int **)(param_1 + 0x310),local_b4);
                local_58 = 0x72a3d2;
                uVar6 = (**(code **)(**(int **)(param_1 + 0x314) + 0x90))();
                local_58 = 0x72a3df;
                FUN_005ecadc(uVar6,iVar2,&local_bc);
                local_58 = 0x72a3ef;
                iVar4 = (**(code **)(*local_bc + 0x34))(local_bc,u_seed_num_0072b0a8);
                local_5c = iVar4 + -1;
                local_58 = extraout_EDX_10 - (uint)(iVar4 == 0);
                local_60 = 0x72a408;
                uVar6 = (**(code **)(**(int **)(param_1 + 0x314) + 0x90))();
                local_60 = 0x72a415;
                FUN_005ecadc(uVar6,iVar2,&local_c0);
                local_60 = 0x72a425;
                (**(code **)(*local_c0 + 0x38))(local_c0,u_seed_num_0072b0a8);
                local_50 = (undefined1 *)0x72a441;
                cVar1 = FUN_007271f8(param_1,uVar5,
                                     *(undefined4 *)(*(int *)(param_1 + 0x334) + iVar8 * 0x18));
                if (cVar1 == '\0') {
                  *in_FS_OFFSET = local_4c;
                  *in_FS_OFFSET = local_40;
                  *in_FS_OFFSET = local_34;
                  puVar3 = local_20;
                  goto LAB_0072acff;
                }
                *(undefined4 *)(*(int *)(param_1 + 0x334) + 4 + iVar8 * 0x18) = uVar5;
                break;
              }
            }
            iVar8 = iVar8 + 1;
            local_30 = local_30 + -1;
          } while (local_30 != (undefined1 *)0x0);
        }
        iVar2 = iVar2 + 1;
        local_2c = local_2c + -1;
      } while (local_2c != (undefined1 *)0x0);
    }
  }
  local_50 = (undefined1 *)0x72ab9f;
  puVar3 = (undefined1 *)FUN_00406858(*(undefined4 *)(param_1 + 0x334));
  if (-1 < (int)(puVar3 + -1)) {
    iVar8 = 0;
    local_2c = puVar3;
    do {
      iVar2 = *(int *)(*(int *)(param_1 + 0x334) + 4 + iVar8 * 0x18);
      if (iVar2 == 7) {
        local_50 = (undefined1 *)0x72abf4;
        cVar1 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPSPGreen_EXP_0072b188);
        if (cVar1 != '\0') {
          local_50 = (undefined1 *)0x72ac10;
          FUN_007300f8(param_1,*(undefined4 *)(*(int *)(param_1 + 0x334) + iVar8 * 0x18));
        }
      }
      else if (iVar2 == 8) {
        local_50 = (undefined1 *)0x72ac2f;
        cVar1 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPSPGreen_HP_0072b1a8);
        if (cVar1 != '\0') {
          local_50 = (undefined1 *)0x72ac4b;
          FUN_007300f8(param_1,*(undefined4 *)(*(int *)(param_1 + 0x334) + iVar8 * 0x18));
        }
      }
      else if (iVar2 == 0xb) {
        local_50 = (undefined1 *)0x72ac67;
        cVar1 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPSPGreen_XL_0072b1c8);
        if (cVar1 != '\0') {
          local_50 = (undefined1 *)0x72ac7f;
          FUN_007300f8(param_1,*(undefined4 *)(*(int *)(param_1 + 0x334) + iVar8 * 0x18));
        }
      }
      else if (iVar2 - 0xfU < 2) {
        local_50 = (undefined1 *)0x72ac9b;
        cVar1 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPSPGreen_XuanYuan_0072b1e8);
        if (cVar1 != '\0') {
          local_50 = (undefined1 *)0x72acb3;
          FUN_007300f8(param_1,*(undefined4 *)(*(int *)(param_1 + 0x334) + iVar8 * 0x18));
        }
      }
      iVar8 = iVar8 + 1;
      local_2c = local_2c + -1;
    } while (local_2c != (undefined1 *)0x0);
  }
  *in_FS_OFFSET = local_4c;
  *in_FS_OFFSET = local_40;
  *in_FS_OFFSET = local_34;
  puVar3 = local_20;
LAB_0072acff:
  local_20 = puVar3;
  puVar3 = local_20;
  *in_FS_OFFSET = local_28;
  local_20 = &LAB_0072af2a;
  local_24 = (undefined1 *)0x72ad17;
  FUN_004052dc(&local_108,local_28,puVar3);
  local_24 = (undefined1 *)0x72ad22;
  FUN_004059e8(&local_104);
  local_24 = (undefined1 *)0x72ad2d;
  FUN_004052dc(&local_100);
  local_24 = (undefined1 *)0x72ad38;
  FUN_004059e8(&local_fc);
  local_24 = (undefined1 *)0x72ad43;
  FUN_004052dc(&local_f8);
  local_24 = (undefined1 *)0x72ad4e;
  FUN_004059e8(&local_f4);
  local_24 = (undefined1 *)0x72ad59;
  FUN_004052dc(&local_f0);
  local_24 = (undefined1 *)0x72ad64;
  FUN_004059e8(&local_ec);
  local_24 = (undefined1 *)0x72ad6f;
  FUN_004052dc(&local_e8);
  local_24 = (undefined1 *)0x72ad7a;
  FUN_004059e8(&local_e4);
  local_24 = (undefined1 *)0x72ad85;
  FUN_004052dc(&local_e0);
  local_24 = (undefined1 *)0x72ad90;
  FUN_004059e8(&local_dc);
  local_24 = (undefined1 *)0x72ad9b;
  FUN_004052dc(&local_d8);
  local_24 = (undefined1 *)0x72ada6;
  FUN_004059e8(&local_d4);
  local_24 = (undefined1 *)0x72adb1;
  FUN_004052dc(&local_d0);
  local_24 = (undefined1 *)0x72adbc;
  FUN_004059e8(&local_cc);
  local_24 = (undefined1 *)0x72adc7;
  FUN_004052dc(&local_c8);
  local_24 = (undefined1 *)0x72add2;
  FUN_004059e8(&local_c4);
  local_24 = (undefined1 *)0x72ade8;
  FUN_00405f54(&local_c0,PTR_DAT_005e53f8,2);
  local_24 = (undefined1 *)0x72adf3;
  FUN_004052dc(&local_b8);
  local_24 = (undefined1 *)0x72adfe;
  FUN_004059e8(&local_b4);
  local_24 = (undefined1 *)0x72ae09;
  FUN_004052dc(&local_b0);
  local_24 = (undefined1 *)0x72ae14;
  FUN_004059e8(&local_ac);
  local_24 = (undefined1 *)0x72ae2a;
  FUN_00405f54(&local_a8,PTR_DAT_005e53f8,2);
  local_24 = (undefined1 *)0x72ae35;
  FUN_004052dc(&local_a0);
  local_24 = (undefined1 *)0x72ae40;
  FUN_004059e8(&local_9c);
  local_24 = (undefined1 *)0x72ae4b;
  FUN_004052dc(&local_98);
  local_24 = (undefined1 *)0x72ae56;
  FUN_004059e8(&local_94);
  local_24 = (undefined1 *)0x72ae61;
  FUN_004052dc(&local_90);
  local_24 = (undefined1 *)0x72ae6c;
  FUN_004059e8(&local_8c);
  local_24 = (undefined1 *)0x72ae77;
  FUN_004052dc(&local_88);
  local_24 = (undefined1 *)0x72ae7f;
  FUN_004059e8(&local_84);
  local_24 = (undefined1 *)0x72ae87;
  FUN_004052dc(&local_80);
  local_24 = (undefined1 *)0x72ae8f;
  FUN_004059e8(&local_7c);
  local_24 = (undefined1 *)0x72ae97;
  FUN_004052dc(&local_78);
  local_24 = (undefined1 *)0x72ae9f;
  FUN_004059e8(&local_74);
  local_24 = (undefined1 *)0x72aea7;
  FUN_004052dc(&local_70);
  local_24 = (undefined1 *)0x72aeaf;
  FUN_004059e8(&local_6c);
  local_24 = (undefined1 *)0x72aeb7;
  FUN_004052dc(&local_68);
  local_24 = (undefined1 *)0x72aebf;
  FUN_004059e8(&local_64);
  local_24 = (undefined1 *)0x72aec7;
  FUN_004052dc(&local_60);
  local_24 = (undefined1 *)0x72aecf;
  FUN_004059e8(&local_5c);
  local_24 = (undefined1 *)0x72aed7;
  FUN_004052dc(&local_58);
  local_24 = (undefined1 *)0x72aedf;
  FUN_004059e8(&local_54);
  local_24 = (undefined1 *)0x72aee7;
  FUN_004052dc(&local_50);
  local_24 = (undefined1 *)0x72aeef;
  FUN_004059e8(&local_4c);
  local_24 = (undefined1 *)0x72aef7;
  FUN_004052dc(&local_48);
  local_24 = (undefined1 *)0x72aeff;
  FUN_004059e8(&local_44);
  local_24 = (undefined1 *)0x72af07;
  FUN_004052dc(&local_40);
  local_24 = (undefined1 *)0x72af0f;
  FUN_004059e8(&local_3c);
  local_24 = (undefined1 *)0x72af17;
  FUN_004052dc(&local_38);
  local_24 = (undefined1 *)0x72af1f;
  FUN_004059e8(&local_34);
  return;
}

