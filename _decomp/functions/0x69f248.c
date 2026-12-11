// rea decompile_all
// name: FUN_0069f248
// address: 0x69f248
// body: available
// range: 0x69f248-0x69fa79 inclusive
// range: 0x69fa81-0x69fa8a inclusive
// range: 0x69fa95-0x69fb28 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x69f276 (push 0x69fb29 followed by fs-segment stack chaining); handler 0x69fb29 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x69f284 (push 0x69fa8b followed by fs-segment stack chaining); handler 0x69fa8b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x69f312 (push 0x69fa7a followed by fs-segment stack chaining); handler 0x69fa7a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0069f248(int param_1)

{
  double dVar1;
  undefined1 *puVar2;
  undefined1 uVar3;
  char cVar4;
  char cVar5;
  int iVar6;
  undefined4 uVar7;
  int iVar8;
  undefined4 uVar9;
  int iVar10;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  int extraout_EDX_03;
  undefined4 extraout_EDX_04;
  undefined4 extraout_EDX_05;
  int extraout_EDX_06;
  undefined4 extraout_EDX_07;
  int extraout_EDX_08;
  int *unaff_EBX;
  int iVar11;
  int *in_FS_OFFSET;
  float10 in_ST0;
  float10 in_ST1;
  float10 fVar12;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  float10 in_ST7;
  undefined4 local_ac;
  undefined4 local_a8;
  int *local_a4;
  int *local_a0;
  int *local_9c;
  undefined4 local_98;
  undefined4 local_94;
  undefined8 local_90;
  int *local_88;
  int *local_84;
  int *local_80;
  int *local_7c;
  int *local_78;
  int *local_74;
  int *local_70;
  int *local_6c;
  int *local_68;
  int *local_64;
  undefined4 local_60;
  undefined1 local_5c [4];
  undefined4 uStack_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined1 *local_4c;
  undefined4 local_48;
  int iStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 *puStack_38;
  undefined4 uStack_34;
  int iStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined1 *local_20;
  undefined1 *local_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  iVar10 = 0x15;
  do {
    iVar10 = iVar10 + -1;
  } while (iVar10 != 0);
  local_1c = (undefined1 *)0x69f26b;
  local_8 = param_1;
  FUN_00405e38(local_5c,PTR_DAT_006cc510);
  local_20 = &LAB_0069fb29;
  puStack_24 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_24;
  puStack_2c = &LAB_0069fa8b;
  iStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_30;
  cVar5 = '\0';
  uStack_34 = 0x69f2a1;
  puStack_28 = local_5c + 0x58;
  local_1c = local_5c + 0x58;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_GetMyHigh_0069fb88,
               s_http___mc__s_qq_com_cgi_bin_cgi__0069fb44);
  local_54 = *(undefined4 *)(local_8 + 0x20);
  local_50 = *(undefined4 *)(local_8 + 0x24);
  local_4c = *(undefined1 **)(local_8 + 0x28);
  uVar7 = *(undefined4 *)(local_8 + 0x2c);
  local_48._0_2_ = (undefined2)uVar7;
  local_48._2_2_ = (undefined2)((uint)uVar7 >> 0x10);
  uStack_34 = 1;
  puStack_38 = &local_c;
  puStack_3c = (undefined1 *)0x69f2d2;
  FUN_0069a0c4(local_8,CONCAT31((int3)((uint)uVar7 >> 8),0x15),local_5c);
  puStack_3c = (undefined1 *)0x69f2dd;
  FUN_00405b74(&local_60,local_c);
  puStack_3c = (undefined1 *)0x69f2e8;
  FUN_005e5b04(local_60,local_5c + 0x4c);
  puStack_3c = (undefined1 *)0x69f2f5;
  iVar6 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_code_0069fb98);
  iVar10 = iStack_30;
  if ((extraout_EDX != 0) || (iVar6 != 1)) {
    *in_FS_OFFSET = (int)puStack_38;
    iStack_30 = 0x69fa9d;
    FUN_00407300(local_5c + 0x4c,puStack_38,iVar10);
    puVar2 = puStack_24;
    *in_FS_OFFSET = (int)puStack_2c;
    puStack_24 = &LAB_0069fb33;
    puStack_28 = (undefined1 *)0x69fab5;
    FUN_004052dc(&local_ac,puStack_2c,puVar2);
    puStack_28 = (undefined1 *)0x69fac0;
    FUN_004059e8(&local_a8);
    puStack_28 = (undefined1 *)0x69fad6;
    FUN_00405f54(&local_a4,PTR_DAT_005e53f8,3);
    puStack_28 = (undefined1 *)0x69fae1;
    FUN_004052dc(&local_98);
    puStack_28 = (undefined1 *)0x69faec;
    FUN_004059e8(&local_94);
    puStack_28 = (undefined1 *)0x69fb02;
    FUN_00405f54(&local_88,PTR_DAT_005e53f8,10);
    puStack_28 = (undefined1 *)0x69fb0a;
    FUN_004059e8(&local_60);
    puStack_28 = (undefined1 *)0x69fb18;
    FUN_00405f08(local_5c,PTR_DAT_006cc510);
    puStack_28 = (undefined1 *)0x69fb20;
    FUN_00407300(local_5c + 0x4c);
    puStack_28 = (undefined1 *)0x69fb28;
    FUN_004052dc(&local_c);
    return;
  }
  puStack_40 = &LAB_0069fa7a;
  iStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_44;
  local_48._0_2_ = 0xf326;
  local_48._2_2_ = 0x69;
  puStack_3c = local_5c + 0x58;
  FUN_00406b60(local_8 + 0x10,PTR_DAT_00699b74);
  local_48._0_2_ = 0xf333;
  local_48._2_2_ = 0x69;
  iVar10 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_feedListJson_0069fba8);
  if (-1 < (int)(*(undefined1 **)(iVar10 + 8) + -1)) {
    iVar6 = 0;
    fVar12 = in_ST1;
    local_1c = *(undefined1 **)(iVar10 + 8);
    do {
      local_48._0_2_ = 0xf357;
      local_48._2_2_ = 0x69;
      uVar7 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_feedListJson_0069fba8);
      local_48._0_2_ = 0xf362;
      local_48._2_2_ = 0x69;
      FUN_005ecadc(uVar7,iVar6,&local_64);
      local_48._0_2_ = 0xf36f;
      local_48._2_2_ = 0x69;
      iVar10 = (**(code **)(*local_64 + 0x34))(local_64,&PTR_PTR_0069fbc8);
      if ((extraout_EDX_00 != 0) || (in_ST1 = fVar12, iVar10 != 0)) {
        local_48._0_2_ = 0xf388;
        local_48._2_2_ = 0x69;
        iVar10 = FUN_00406858(*(undefined4 *)(local_8 + 0x10));
        local_48 = iVar10 + 1;
        local_4c = (undefined1 *)0x69f3a4;
        FUN_00406a34(local_8 + 0x10,PTR_DAT_00699b74,1);
        *(char *)(*(int *)(local_8 + 0x10) + iVar10 * 0x28) = (char)iVar6;
        *(undefined4 *)(*(int *)(local_8 + 0x10) + 4 + iVar10 * 0x28) = 0;
        local_48._0_2_ = 0xf3cf;
        local_48._2_2_ = 0x69;
        uVar7 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_feedListJson_0069fba8);
        local_48._0_2_ = 0xf3da;
        local_48._2_2_ = 0x69;
        FUN_005ecadc(uVar7,iVar6,&local_68);
        local_48._0_2_ = 0xf3e7;
        local_48._2_2_ = 0x69;
        uVar7 = (**(code **)(*local_68 + 0x34))(local_68,&PTR_PTR_0069fbc8);
        local_48._0_2_ = 0xf3f5;
        local_48._2_2_ = 0x69;
        uVar7 = FUN_00699a88(*(undefined4 *)PTR_DAT_007872fc,uVar7);
        *(undefined4 *)(*(int *)(local_8 + 0x10) + 4 + iVar10 * 0x28) = uVar7;
        local_48._0_2_ = 0xf40c;
        local_48._2_2_ = 0x69;
        uVar7 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_feedListJson_0069fba8);
        local_48._0_2_ = 0xf417;
        local_48._2_2_ = 0x69;
        FUN_005ecadc(uVar7,iVar6,&local_6c);
        local_48._0_2_ = 0xf424;
        local_48._2_2_ = 0x69;
        uVar3 = (**(code **)(*local_6c + 0x34))(local_6c,u_status_0069fbd4);
        *(undefined1 *)(*(int *)(local_8 + 0x10) + 9 + iVar10 * 0x28) = uVar3;
        *(undefined4 *)(*(int *)(local_8 + 0x10) + 0x18 + iVar10 * 0x28) = 0;
        *(undefined4 *)(*(int *)(local_8 + 0x10) + 0x20 + iVar10 * 0x28) = 0;
        local_48._0_2_ = 0xf453;
        local_48._2_2_ = 0x69;
        iVar8 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_animalJson_0069fbe8);
        in_ST1 = in_ST3;
        in_ST3 = in_ST5;
        if (-1 < (int)(*(undefined1 **)(iVar8 + 8) + -1)) {
          iVar11 = 0;
          local_20 = *(undefined1 **)(iVar8 + 8);
          do {
            local_48._0_2_ = 0xf472;
            local_48._2_2_ = 0x69;
            uVar7 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_animalJson_0069fbe8);
            local_48._0_2_ = 0xf47c;
            local_48._2_2_ = 0x69;
            FUN_005ecadc(uVar7,iVar11,&local_70);
            local_48._0_2_ = 0xf489;
            local_48._2_2_ = 0x69;
            local_4c = (undefined1 *)(**(code **)(*local_70 + 0x34))(local_70,&PTR_PTR_0069fbc8);
            iVar8 = *(int *)(*(int *)(*(int *)(local_8 + 0x10) + 4 + iVar10 * 0x28) + 0x1c);
            if (iVar8 >> 0x1f == extraout_EDX_01 && (undefined1 *)iVar8 == local_4c) {
              local_48._0_2_ = 0xf4b6;
              local_48._2_2_ = 0x69;
              uVar7 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_animalJson_0069fbe8);
              local_48._0_2_ = 0xf4c0;
              local_48._2_2_ = 0x69;
              FUN_005ecadc(uVar7,iVar11,&local_74);
              local_48._0_2_ = 0xf4cd;
              local_48._2_2_ = 0x69;
              uVar3 = (**(code **)(*local_74 + 0x34))(local_74,u_stars_0069fc04);
              *(undefined1 *)(*(int *)(local_8 + 0x10) + 8 + iVar10 * 0x28) = uVar3;
              in_ST3 = in_ST5;
              break;
            }
            iVar11 = iVar11 + 1;
            local_20 = local_20 + -1;
            in_ST3 = in_ST5;
          } while (local_20 != (undefined1 *)0x0);
        }
        in_ST5 = in_ST7;
        local_48._0_2_ = 0xf4ef;
        local_48._2_2_ = 0x69;
        iVar8 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,&PTR_LAB_006f0071_3_0069fc14);
        if (-1 < (int)(*(undefined1 **)(iVar8 + 8) + -1)) {
          iVar11 = 0;
          local_20 = *(undefined1 **)(iVar8 + 8);
          do {
            local_48._0_2_ = 0xf50e;
            local_48._2_2_ = 0x69;
            uVar7 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,&PTR_LAB_006f0071_3_0069fc14);
            local_48._0_2_ = 0xf518;
            local_48._2_2_ = 0x69;
            FUN_005ecadc(uVar7,iVar11,&local_78);
            local_48._0_2_ = 0xf525;
            local_48._2_2_ = 0x69;
            local_4c = (undefined1 *)(**(code **)(*local_78 + 0x34))(local_78,&PTR_DAT_0069fc2c);
            iVar8 = *(int *)(*(int *)(*(int *)(local_8 + 0x10) + 4 + iVar10 * 0x28) + 0x1c);
            if (iVar8 >> 0x1f == extraout_EDX_02 && (undefined1 *)iVar8 == local_4c) {
              local_48._0_2_ = 0xf552;
              local_48._2_2_ = 0x69;
              uVar7 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,&PTR_LAB_006f0071_3_0069fc14);
              local_48._0_2_ = 0xf55c;
              local_48._2_2_ = 0x69;
              FUN_005ecadc(uVar7,iVar11,&local_7c);
              local_48._0_2_ = 0xf569;
              local_48._2_2_ = 0x69;
              uVar7 = (**(code **)(*local_7c + 0x34))(local_7c,&PTR_LAB_0069fc38);
              *(undefined4 *)(*(int *)(local_8 + 0x10) + 0x18 + iVar10 * 0x28) = uVar7;
              break;
            }
            iVar11 = iVar11 + 1;
            local_20 = local_20 + -1;
          } while (local_20 != (undefined1 *)0x0);
        }
        local_48._0_2_ = 0xf58b;
        local_48._2_2_ = 0x69;
        iVar8 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_cubJson_0069fc44);
        if (-1 < (int)(*(undefined1 **)(iVar8 + 8) + -1)) {
          iVar11 = 0;
          local_20 = *(undefined1 **)(iVar8 + 8);
          do {
            local_48._0_2_ = 0xf5aa;
            local_48._2_2_ = 0x69;
            uVar7 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_cubJson_0069fc44);
            local_48._0_2_ = 0xf5b4;
            local_48._2_2_ = 0x69;
            FUN_005ecadc(uVar7,iVar11,&local_80);
            local_48._0_2_ = 0xf5c1;
            local_48._2_2_ = 0x69;
            local_4c = (undefined1 *)(**(code **)(*local_80 + 0x34))(local_80,&PTR_PTR_0069fbc8);
            iVar8 = *(int *)(*(int *)(*(int *)(local_8 + 0x10) + 4 + iVar10 * 0x28) + 0x1c);
            if (iVar8 >> 0x1f == extraout_EDX_03 && (undefined1 *)iVar8 == local_4c) {
              local_48._0_2_ = 0xf5ee;
              local_48._2_2_ = 0x69;
              uVar7 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_cubJson_0069fc44);
              local_48._0_2_ = 0xf5f8;
              local_48._2_2_ = 0x69;
              FUN_005ecadc(uVar7,iVar11,&local_84);
              local_48._0_2_ = 0xf605;
              local_48._2_2_ = 0x69;
              uVar7 = (**(code **)(*local_84 + 0x34))(local_84,&PTR_LAB_0069fc38);
              *(undefined4 *)(*(int *)(local_8 + 0x10) + 0x20 + iVar10 * 0x28) = uVar7;
              break;
            }
            iVar11 = iVar11 + 1;
            local_20 = local_20 + -1;
          } while (local_20 != (undefined1 *)0x0);
        }
        local_48._0_2_ = 0xf627;
        local_48._2_2_ = 0x69;
        uVar7 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_feedListJson_0069fba8);
        local_48._0_2_ = 0xf635;
        local_48._2_2_ = 0x69;
        FUN_005ecadc(uVar7,iVar6,&local_88);
        local_48._0_2_ = 0xf645;
        local_48._2_2_ = 0x69;
        local_4c = (undefined1 *)(**(code **)(*local_88 + 0x34))(local_88,u_stamp_0069fc58);
        local_48._0_2_ = (undefined2)extraout_EDX_04;
        local_48._2_2_ = (undefined2)((uint)extraout_EDX_04 >> 0x10);
        local_50 = 0x69f651;
        FUN_006cdb5c(PTR_DAT_006cc700);
        *(double *)(*(int *)(local_8 + 0x10) + 0x10 + iVar10 * 0x28) = (double)in_ST0;
        local_48._0_2_ = 0xf669;
        local_48._2_2_ = 0x69;
        in_ST0 = in_ST2;
        in_ST2 = in_ST4;
        in_ST4 = in_ST6;
        FUN_006dd1dc(PTR_DAT_006cc7a8);
        dVar1 = (double)fVar12;
        local_4c = SUB84(dVar1,0);
        local_48._0_2_ = (undefined2)((ulonglong)dVar1 >> 0x20);
        local_48._2_2_ = (undefined2)((ulonglong)dVar1 >> 0x30);
        local_50 = *(undefined4 *)(*(int *)(local_8 + 0x10) + 0x14 + iVar10 * 0x28);
        local_54 = *(undefined4 *)(*(int *)(local_8 + 0x10) + 0x10 + iVar10 * 0x28);
        uStack_58 = 0x69f683;
        uVar7 = FUN_004ad568();
        local_90 = (double)CONCAT44(extraout_EDX_05,uVar7);
        fVar12 = (float10)(longlong)local_90 /
                 (float10)*(int *)(*(int *)(*(int *)(local_8 + 0x10) + 4 + iVar10 * 0x28) + 0x18);
        local_50 = SUB104(fVar12,0);
        local_4c = (undefined1 *)((unkuint10)fVar12 >> 0x20);
        local_48._0_2_ = (undefined2)((unkuint10)fVar12 >> 0x40);
        local_54 = 0x69f6b0;
        in_ST6 = in_ST5;
        in_ST7 = in_ST5;
        uVar7 = FUN_0043d9a8();
        *(undefined4 *)(*(int *)(local_8 + 0x10) + 0x1c + iVar10 * 0x28) = uVar7;
      }
      iVar6 = iVar6 + 1;
      local_1c = local_1c + -1;
      fVar12 = in_ST1;
    } while (local_1c != (undefined1 *)0x0);
  }
  if (local_8 != DAT_0078d9f8) {
    local_48._0_2_ = 0xf9b5;
    local_48._2_2_ = 0x69;
    cVar4 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MCWhiteNoHelp_0069fd4c);
    if (cVar4 != '\0') {
      local_48._0_2_ = 0xf9c1;
      local_48._2_2_ = 0x69;
      cVar4 = FUN_0069cd5c(local_8);
      if (cVar4 != '\0') goto LAB_0069fa4b;
    }
    if (0 < *(int *)(DAT_0078d9f8 + 0x10c)) {
      local_48._0_2_ = 0xf9e4;
      local_48._2_2_ = 0x69;
      iVar10 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_feedListJson_0069fba8);
      if (-1 < (int)(*(undefined1 **)(iVar10 + 8) + -1)) {
        iVar6 = 0;
        local_1c = *(undefined1 **)(iVar10 + 8);
        do {
          fVar12 = in_ST0;
          if (*(char *)(*(int *)(local_8 + 0x10) + 9 + iVar6 * 0x28) == '\x01') {
            local_48._0_2_ = 0xfa14;
            local_48._2_2_ = 0x69;
            fVar12 = in_ST1;
            in_ST1 = in_ST2;
            in_ST2 = in_ST3;
            in_ST3 = in_ST4;
            in_ST4 = in_ST5;
            in_ST5 = in_ST6;
            in_ST6 = in_ST7;
            FUN_006dd1dc(PTR_DAT_006cc7a8);
            in_ST7 = in_ST6;
            if (in_ST0 < (float10)*(double *)(*(int *)(local_8 + 0x10) + 0x10 + iVar6 * 0x28)) {
              local_48._0_2_ = 0xfa43;
              local_48._2_2_ = 0x69;
              FUN_006a08dc(local_8,*(undefined4 *)
                                    (*(int *)(*(int *)(local_8 + 0x10) + 4 + iVar6 * 0x28) + 0x1c),
                           *(undefined1 *)(*(int *)(local_8 + 0x10) + iVar6 * 0x28));
            }
          }
          iVar6 = iVar6 + 1;
          local_1c = local_1c + -1;
          in_ST0 = fVar12;
        } while (local_1c != (undefined1 *)0x0);
      }
    }
    goto LAB_0069fa4b;
  }
  local_48._0_2_ = 0xf6e2;
  local_48._2_2_ = 0x69;
  iVar10 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_helperWorkTime_0069fc68);
  if (extraout_EDX_06 == 0) {
    if (iVar10 == 0) goto LAB_0069f725;
LAB_0069f6f0:
    local_48._0_2_ = 0xf6fd;
    local_48._2_2_ = 0x69;
    local_4c = (undefined1 *)(**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_helperVailTime_0069fc8c);
    local_48._0_2_ = (undefined2)extraout_EDX_07;
    local_48._2_2_ = (undefined2)((uint)extraout_EDX_07 >> 0x10);
    local_50 = 0x69f709;
    FUN_006cdb5c(PTR_DAT_006cc700);
    local_90 = (double)in_ST0;
    local_48._0_2_ = 0xf71a;
    local_48._2_2_ = 0x69;
    FUN_006dd1dc(PTR_DAT_006cc7a8);
    if ((float10)local_90 <= in_ST1) goto LAB_0069f725;
    uVar3 = 1;
  }
  else {
    if (0 < extraout_EDX_06) goto LAB_0069f6f0;
LAB_0069f725:
    uVar3 = 0;
  }
  *(undefined1 *)(DAT_0078d9f8 + 0x1bc) = uVar3;
  local_48._0_2_ = 0xf741;
  local_48._2_2_ = 0x69;
  cVar4 = FUN_006b3fb0(DAT_0078d9f8);
  if (cVar4 != '\0') {
    local_48._0_2_ = 0xf75b;
    local_48._2_2_ = 0x69;
    FUN_0040d0a8(*(undefined4 *)(DAT_0078d9f8 + 0xe4),&local_98);
    local_48._0_2_ = 0xf76b;
    local_48._2_2_ = 0x69;
    FUN_004055a4(&local_98,s__speed_highAnimal_0069fcb4);
    local_48._0_2_ = 0xf77c;
    local_48._2_2_ = 0x69;
    FUN_00405b74(&local_94,local_98);
    local_48._0_2_ = 0xf78e;
    local_48._2_2_ = 0x69;
    iVar10 = (**(code **)(**(int **)PTR_DAT_00787608 + 0x34))(*(int **)PTR_DAT_00787608,local_94);
    local_48._0_2_ = 0xf79d;
    local_48._2_2_ = 0x69;
    iVar6 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_vipFree_0069fccc);
    *(int *)(DAT_0078d9f8 + 0x110) = iVar10 - iVar6;
  }
  local_48._0_2_ = 0xf7b7;
  local_48._2_2_ = 0x69;
  uVar7 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_cuihuaji_0069fce0);
  *(undefined4 *)(DAT_0078d9f8 + 0x114) = uVar7;
  if ((*(char *)(DAT_0078d9f8 + 0xf8) == '\0') && (*(char *)(DAT_0078d9f8 + 0x129) != '\0')) {
    local_48._0_2_ = 0xf7f1;
    local_48._2_2_ = 0x69;
    cVar5 = FUN_006af230(DAT_0078d9f8);
    local_48._0_2_ = 0xf808;
    local_48._2_2_ = 0x69;
    cVar4 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoSaleHigh_0069fcf8);
    if (cVar4 != '\0') {
      local_48._0_2_ = 0xf81d;
      local_48._2_2_ = 0x69;
      iVar10 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_cubJson_0069fc44);
      if (-1 < (int)(*(undefined1 **)(iVar10 + 8) + -1)) {
        iVar6 = 0;
        local_1c = *(undefined1 **)(iVar10 + 8);
        do {
          local_48._0_2_ = 0xf841;
          local_48._2_2_ = 0x69;
          uVar7 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_cubJson_0069fc44);
          local_48._0_2_ = 0xf84f;
          local_48._2_2_ = 0x69;
          FUN_005ecadc(uVar7,iVar6,&local_9c);
          local_48._0_2_ = 0xf85f;
          local_48._2_2_ = 0x69;
          iVar10 = (**(code **)(*local_9c + 0x34))(local_9c,&PTR_LAB_0069fc38);
          if (extraout_EDX_08 == 0) {
            if (iVar10 != 0) {
LAB_0069f86d:
              local_48._0_2_ = 0xf87a;
              local_48._2_2_ = 0x69;
              uVar7 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_cubJson_0069fc44);
              local_48._0_2_ = 0xf888;
              local_48._2_2_ = 0x69;
              FUN_005ecadc(uVar7,iVar6,&local_a0);
              local_48._0_2_ = 0xf898;
              local_48._2_2_ = 0x69;
              uVar7 = (**(code **)(*local_a0 + 0x34))(local_a0,&PTR_LAB_0069fc38);
              local_48._0_2_ = (undefined2)uVar7;
              local_48._2_2_ = (undefined2)((uint)uVar7 >> 0x10);
              local_4c = (undefined1 *)0x69f8a6;
              uVar7 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_cubJson_0069fc44);
              local_4c = (undefined1 *)0x69f8b4;
              FUN_005ecadc(uVar7,iVar6,&local_a4);
              local_4c = (undefined1 *)0x69f8c4;
              uVar9 = (**(code **)(*local_a4 + 0x34))(local_a4,&PTR_PTR_0069fbc8);
              uVar7 = CONCAT22(local_48._2_2_,(undefined2)local_48);
              local_48._0_2_ = 0xf8cf;
              local_48._2_2_ = 0x69;
              FUN_006a06a8(local_8,uVar9,uVar7);
            }
          }
          else if (0 < extraout_EDX_08) goto LAB_0069f86d;
          iVar6 = iVar6 + 1;
          local_1c = local_1c + -1;
        } while (local_1c != (undefined1 *)0x0);
      }
    }
    local_48._0_2_ = 0xf8e8;
    local_48._2_2_ = 0x69;
    iVar10 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_helptimes_0069fd18);
    *(int *)(DAT_0078d9f8 + 0x10c) = 5 - iVar10;
    local_48._0_2_ = 0xf904;
    local_48._2_2_ = 0x69;
    cVar4 = FUN_006b3fb0(DAT_0078d9f8);
    if (cVar4 != '\0') {
      local_48._0_2_ = 0xf91e;
      local_48._2_2_ = 0x69;
      FUN_0040d0a8(*(undefined4 *)(DAT_0078d9f8 + 0xe4),&local_ac);
      local_48._0_2_ = 0xf92e;
      local_48._2_2_ = 0x69;
      FUN_004055a4(&local_ac,s__help_highAnimal_0069fd34);
      local_48._0_2_ = 0xf93f;
      local_48._2_2_ = 0x69;
      FUN_00405b74(&local_a8,local_ac);
      local_48._0_2_ = 0xf951;
      local_48._2_2_ = 0x69;
      iVar10 = (**(code **)(**(int **)PTR_DAT_00787608 + 0x34))(*(int **)PTR_DAT_00787608,local_a8);
      local_48._0_2_ = 0xf960;
      local_48._2_2_ = 0x69;
      iVar6 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_helptimes_0069fd18);
      *(int *)(DAT_0078d9f8 + 0x10c) = iVar10 - iVar6;
    }
    if (0 < *(int *)(DAT_0078d9f8 + 0x10c)) {
      local_48._0_2_ = (undefined2)DAT_0078d9f8;
      local_48._2_2_ = (undefined2)((uint)DAT_0078d9f8 >> 0x10);
      local_4c = &LAB_006af6ac;
      local_50 = 0;
      local_54 = 0;
      uStack_58 = 0x69f99c;
      FUN_00582f0c(*(undefined4 *)PTR_DAT_007874d8,0);
    }
  }
LAB_0069fa4b:
  puVar2 = puStack_3c;
  *in_FS_OFFSET = iStack_44;
  puStack_3c = (undefined1 *)0x69fa81;
  if (cVar5 != '\0') {
    puStack_40 = (undefined1 *)0x69fa66;
    FUN_0069f248(local_8,iStack_44,puVar2);
  }
  if (local_8 == DAT_0078d9f8) {
    puStack_40 = (undefined1 *)0x69fa79;
    FUN_0069f1b8(local_8);
  }
  return;
}

