// rea decompile_all
// name: FUN_0069d728
// address: 0x69d728
// body: available
// range: 0x69d728-0x69d8bf inclusive
// range: 0x69d94a-0x69daf8 inclusive
// range: 0x69db15-0x69db8f inclusive
// range: 0x69dbac-0x69de79 inclusive
// range: 0x69df28-0x69df7f inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x69d754 (push 0x69e088 followed by fs-segment stack chaining); handler 0x69e088 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x69d762 (push 0x69df91 followed by fs-segment stack chaining); handler 0x69df91 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x69d7a8 (push 0x69df80 followed by fs-segment stack chaining); handler 0x69df80 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x69d809 (push 0x69de7a followed by fs-segment stack chaining); handler 0x69de7a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x69d875 (push 0x69d8c0 followed by fs-segment stack chaining); handler 0x69d8c0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0069d728(int param_1,int *param_2)

{
  double dVar1;
  undefined1 *puVar2;
  float10 fVar3;
  float10 fVar4;
  undefined1 uVar5;
  undefined4 uVar6;
  int iVar7;
  uint uVar8;
  int *piVar9;
  uint uVar10;
  int iVar11;
  int extraout_EDX;
  undefined4 extraout_EDX_00;
  wchar_t *extraout_EDX_01;
  int *extraout_EDX_02;
  int extraout_EDX_03;
  int iVar12;
  wchar_t *extraout_EDX_04;
  int extraout_EDX_05;
  int extraout_EDX_06;
  wchar_t *extraout_EDX_07;
  int *unaff_EDI;
  int *in_FS_OFFSET;
  bool bVar13;
  float10 in_ST0;
  float10 fVar14;
  float10 fVar15;
  float10 in_ST1;
  float10 fVar16;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 fVar17;
  float10 in_ST6;
  float10 in_ST7;
  int *local_88;
  int local_84;
  int iStack_80;
  int *local_7c;
  int *local_78;
  int *local_74;
  int *local_70;
  int *local_6c;
  int *local_68;
  int *local_64;
  int *local_60;
  int *local_5c;
  wchar_t *local_58;
  int *local_54;
  undefined4 local_50;
  int *local_4c;
  undefined1 *local_48;
  undefined1 *local_44;
  int *local_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  int iStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  int iStack_28;
  int *local_24;
  int *local_20;
  int local_10;
  int local_c [2];
  
  iVar11 = 0x13;
  do {
    iVar11 = iVar11 + -1;
  } while (iVar11 != 0);
  local_20 = (int *)0x69d749;
  FUN_00407374(param_2);
  local_24 = (int *)&LAB_0069e088;
  iStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_28;
  puStack_30 = &LAB_0069df91;
  iStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_34;
  puStack_38 = (undefined1 *)0x69d770;
  puStack_2c = (undefined1 *)(local_c + 2);
  local_20 = local_c + 2;
  (**(code **)(*param_2 + 0x90))();
  *(undefined4 *)(param_1 + 0xbc) = 0;
  *(undefined4 *)(param_1 + 0xc0) = 0;
  puStack_38 = (undefined1 *)0x69d79d;
  FUN_00406b60(param_1 + 0x68,PTR_DAT_00699b48);
  puStack_3c = &LAB_0069df80;
  local_40 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_40;
  local_44 = (undefined1 *)0x69d7b6;
  puStack_38 = (undefined1 *)(local_c + 2);
  iVar11 = (**(code **)(*param_2 + 0x90))();
  iVar11 = *(int *)(iVar11 + 8);
  if (-1 < iVar11 + -1) {
    local_10 = 0;
    do {
      local_44 = (undefined1 *)0x69d7d8;
      uVar6 = (**(code **)(*param_2 + 0x90))();
      local_44 = (undefined1 *)0x69d7e3;
      FUN_005ecadc(uVar6,local_10,local_c + -4);
      local_44 = (undefined1 *)0x69d7f0;
      iVar7 = (**(code **)(*unaff_EDI + 0x34))(unaff_EDI,u_buyTime_0069e0a0);
      fVar16 = in_ST4;
      if (extraout_EDX != 0 || iVar7 != 0) {
        local_48 = &LAB_0069de7a;
        local_4c = (int *)*in_FS_OFFSET;
        *in_FS_OFFSET = (int)&local_4c;
        local_50._0_2_ = 0xd817;
        local_50._2_2_ = 0x69;
        local_44 = (undefined1 *)(local_c + 2);
        iVar7 = FUN_00406858(*(undefined4 *)(param_1 + 0x68));
        local_50 = (int *)(iVar7 + 1);
        local_54 = (int *)0x69d835;
        FUN_00406a34(param_1 + 0x68,PTR_DAT_00699b48,1);
        local_50._0_2_ = 0xd843;
        local_50._2_2_ = 0x69;
        uVar6 = (**(code **)(*param_2 + 0x90))();
        local_50._0_2_ = 0xd84e;
        local_50._2_2_ = 0x69;
        FUN_005ecadc(uVar6,local_10,&local_20);
        local_50._0_2_ = 0xd85b;
        local_50._2_2_ = 0x69;
        uVar5 = (**(code **)(*local_20 + 0x34))(local_20,u_serial_0069e0b4);
        *(undefined1 *)(*(int *)(param_1 + 0x68) + iVar7 * 0x48) = uVar5;
        local_54 = (int *)&LAB_0069d8c0;
        local_58 = (wchar_t *)*in_FS_OFFSET;
        *in_FS_OFFSET = (int)&local_58;
        local_5c = (int *)0x69d883;
        local_50 = local_c + 2;
        uVar6 = (**(code **)(*param_2 + 0x90))();
        local_5c = (int *)0x69d88e;
        FUN_005ecadc(uVar6,local_10,&local_24);
        local_5c = (int *)0x69d89b;
        uVar6 = (**(code **)(*local_24 + 0x34))(local_24,&DAT_0069e0c8);
        local_5c = (int *)0x69d8a9;
        uVar6 = FUN_00698d4c(*(undefined4 *)PTR_DAT_007871f4,uVar6);
        puVar2 = (undefined1 *)local_50;
        *(undefined4 *)(*(int *)(param_1 + 0x68) + 4 + iVar7 * 0x48) = uVar6;
        *in_FS_OFFSET = (int)local_58;
        local_50._0_2_ = 0xd955;
        local_50._2_2_ = 0x69;
        uVar6 = (**(code **)(*param_2 + 0x90))(param_2,*param_2,puVar2);
        local_50._0_2_ = 0xd960;
        local_50._2_2_ = 0x69;
        FUN_005ecadc(uVar6,local_10,&local_40);
        local_50._0_2_ = 0xd96d;
        local_50._2_2_ = 0x69;
        local_54 = (int *)(**(code **)(*local_40 + 0x34))(local_40,u_buyTime_0069e0a0);
        local_50._0_2_ = (undefined2)extraout_EDX_00;
        local_50._2_2_ = (undefined2)((uint)extraout_EDX_00 >> 0x10);
        local_58 = (wchar_t *)0x69d979;
        FUN_006cdb5c(PTR_DAT_006cc700);
        *(double *)(*(int *)(param_1 + 0x68) + 0x18 + iVar7 * 0x48) = (double)in_ST0;
        bVar13 = *(int *)(*(int *)(param_1 + 0x68) + 4 + iVar7 * 0x48) == 0;
        fVar14 = in_ST7;
        if (bVar13) {
          local_50._0_2_ = 0xe134;
          local_50._2_2_ = 0x69;
          local_54 = (int *)0x69da60;
          uVar6 = (**(code **)(*param_2 + 0x90))();
          local_54 = (int *)0x69da6b;
          FUN_005ecadc(uVar6,local_10,&local_50);
          local_54 = (int *)0x69da7b;
          (**(code **)(*(int *)CONCAT22(local_50._2_2_,(undefined2)local_50) + 0x4c))
                    ((int *)CONCAT22(local_50._2_2_,(undefined2)local_50),&DAT_0069e0c8,&local_4c);
          local_54 = local_4c;
          local_58 = u__sId__0069e0ec;
          local_5c = (int *)0x69da95;
          FUN_0040d0a8(*(undefined1 *)(*(int *)(param_1 + 0x68) + iVar7 * 0x48),&local_58);
          local_5c = (int *)0x69daa0;
          FUN_00405b74(&local_54,local_58);
          local_5c = local_54;
          local_60 = (int *)0x69dab0;
          FUN_00405c68(&local_48,4);
          local_50._0_2_ = 0xdabb;
          local_50._2_2_ = 0x69;
          FUN_00405564(&local_44,local_48);
          local_50._0_2_ = 0xdaca;
          local_50._2_2_ = 0x69;
          FUN_006e23a0(PTR_DAT_006cc7a8,local_44,0);
          in_ST0 = in_ST5;
        }
        else {
          local_50._0_2_ = 0xd9b8;
          local_50._2_2_ = 0x69;
          FUN_004056e8(*(undefined4 *)(*(int *)(*(int *)(param_1 + 0x68) + 4 + iVar7 * 0x48) + 0x2c)
                       ,&DAT_0069e100);
          if (bVar13) {
            *(int *)(param_1 + 0xbc) = *(int *)(param_1 + 0xbc) + 1;
            in_ST0 = in_ST5;
          }
          else {
            local_50._0_2_ = 0xd9e5;
            local_50._2_2_ = 0x69;
            FUN_004056e8(*(undefined4 *)
                          (*(int *)(*(int *)(param_1 + 0x68) + 4 + iVar7 * 0x48) + 0x2c),
                         &DAT_0069e10c);
            if (bVar13) {
              *(int *)(param_1 + 0xc0) = *(int *)(param_1 + 0xc0) + 1;
              in_ST0 = in_ST5;
            }
            else {
              local_50._0_2_ = 0xda12;
              local_50._2_2_ = 0x69;
              FUN_004056e8(*(undefined4 *)
                            (*(int *)(*(int *)(param_1 + 0x68) + 4 + iVar7 * 0x48) + 0x2c),
                           &DAT_0069e118);
              if (bVar13) {
                *(int *)(param_1 + 0xc4) = *(int *)(param_1 + 0xc4) + -1;
                in_ST0 = in_ST5;
              }
              else {
                local_50._0_2_ = 0xda3f;
                local_50._2_2_ = 0x69;
                FUN_004056e8(*(undefined4 *)
                              (*(int *)(*(int *)(param_1 + 0x68) + 4 + iVar7 * 0x48) + 0x2c),
                             &DAT_0069e128);
                in_ST0 = in_ST5;
                if (bVar13) {
                  *(int *)(param_1 + 200) = *(int *)(param_1 + 200) + -1;
                }
              }
            }
          }
        }
        local_50._0_2_ = 0xdad5;
        local_50._2_2_ = 0x69;
        uVar6 = (**(code **)(*param_2 + 0x90))();
        local_50._0_2_ = 0xdae0;
        local_50._2_2_ = 0x69;
        FUN_005ecadc(uVar6,local_10,&local_5c);
        local_50._0_2_ = 0xdaed;
        local_50._2_2_ = 0x69;
        uVar6 = (**(code **)(*local_5c + 0x34))(local_5c,u_status_0069e14c);
        switch(uVar6) {
        case 1:
          *(undefined1 *)(*(int *)(param_1 + 0x68) + 8 + iVar7 * 0x48) = 0;
          break;
        case 2:
          *(undefined1 *)(*(int *)(param_1 + 0x68) + 8 + iVar7 * 0x48) = 1;
          break;
        case 3:
          *(undefined1 *)(*(int *)(param_1 + 0x68) + 8 + iVar7 * 0x48) = 3;
          break;
        case 4:
          *(undefined1 *)(*(int *)(param_1 + 0x68) + 8 + iVar7 * 0x48) = 4;
          break;
        case 5:
          *(undefined1 *)(*(int *)(param_1 + 0x68) + 8 + iVar7 * 0x48) = 2;
          break;
        case 6:
          *(undefined1 *)(*(int *)(param_1 + 0x68) + 8 + iVar7 * 0x48) = 5;
        }
        local_50._0_2_ = 0xdb6c;
        local_50._2_2_ = 0x69;
        uVar6 = (**(code **)(*param_2 + 0x90))();
        local_50._0_2_ = 0xdb77;
        local_50._2_2_ = 0x69;
        FUN_005ecadc(uVar6,local_10,&local_60);
        local_50._0_2_ = 0xdb84;
        local_50._2_2_ = 0x69;
        uVar6 = (**(code **)(*local_60 + 0x34))(local_60,u_statusNext_0069e160);
        switch(uVar6) {
        case 1:
          *(undefined1 *)(*(int *)(param_1 + 0x68) + 9 + iVar7 * 0x48) = 0;
          break;
        case 2:
          *(undefined1 *)(*(int *)(param_1 + 0x68) + 9 + iVar7 * 0x48) = 1;
          break;
        case 3:
          *(undefined1 *)(*(int *)(param_1 + 0x68) + 9 + iVar7 * 0x48) = 3;
          break;
        case 4:
          *(undefined1 *)(*(int *)(param_1 + 0x68) + 9 + iVar7 * 0x48) = 4;
          break;
        case 5:
          *(undefined1 *)(*(int *)(param_1 + 0x68) + 9 + iVar7 * 0x48) = 2;
          break;
        case 6:
          *(undefined1 *)(*(int *)(param_1 + 0x68) + 9 + iVar7 * 0x48) = 5;
        }
        local_50._0_2_ = 0xdc03;
        local_50._2_2_ = 0x69;
        uVar6 = (**(code **)(*param_2 + 0x90))();
        local_50._0_2_ = 0xdc0e;
        local_50._2_2_ = 0x69;
        FUN_005ecadc(uVar6,local_10,&local_64);
        local_50._0_2_ = 0xdc1b;
        local_50._2_2_ = 0x69;
        uVar6 = (**(code **)(*local_64 + 0x34))(local_64,u_totalCome_0069e17c);
        *(undefined4 *)(*(int *)(param_1 + 0x68) + 0xc + iVar7 * 0x48) = uVar6;
        local_50._0_2_ = 0xdc30;
        local_50._2_2_ = 0x69;
        uVar6 = (**(code **)(*param_2 + 0x90))();
        local_50._0_2_ = 0xdc3b;
        local_50._2_2_ = 0x69;
        FUN_005ecadc(uVar6,local_10,&local_68);
        local_50._0_2_ = 0xdc48;
        local_50._2_2_ = 0x69;
        uVar5 = (**(code **)(*local_68 + 0x2c))(local_68,u_hungry_0069e194);
        *(undefined1 *)(*(int *)(param_1 + 0x68) + 0x10 + iVar7 * 0x48) = uVar5;
        local_50._0_2_ = 0xdc5c;
        local_50._2_2_ = 0x69;
        FUN_006dd1dc(PTR_DAT_006cc7a8);
        dVar1 = (double)in_ST1;
        local_54 = SUB84(dVar1,0);
        local_50._0_2_ = (undefined2)((ulonglong)dVar1 >> 0x20);
        local_50._2_2_ = (undefined2)((ulonglong)dVar1 >> 0x30);
        local_58 = (wchar_t *)0x69dc6e;
        fVar16 = fVar14;
        uVar6 = (**(code **)(*param_2 + 0x90))();
        local_58 = (wchar_t *)0x69dc79;
        FUN_005ecadc(uVar6,local_10,&local_6c);
        local_58 = (wchar_t *)0x69dc86;
        local_5c = (int *)(**(code **)(*local_6c + 0x34))(local_6c,u_growTimeNext_0069e1a8);
        local_60 = (int *)0x69dc8d;
        in_ST1 = in_ST6;
        local_58 = extraout_EDX_01;
        FUN_004ad774();
        *(double *)(*(int *)(param_1 + 0x68) + 0x30 + iVar7 * 0x48) = (double)in_ST2;
        *(undefined4 *)(*(int *)(param_1 + 0x68) + 0x28 + iVar7 * 0x48) = 1;
        in_ST2 = fVar14;
        if (*(char *)(*(int *)(param_1 + 0x68) + 8 + iVar7 * 0x48) == '\0') {
          local_50._0_2_ = 0xdcc1;
          local_50._2_2_ = 0x69;
          fVar14 = in_ST4;
          in_ST4 = in_ST0;
          in_ST0 = in_ST1;
          in_ST1 = in_ST7;
          fVar15 = fVar16;
          FUN_006dd1dc(PTR_DAT_006cc7a8);
          dVar1 = (double)in_ST3;
          local_54 = SUB84(dVar1,0);
          local_50._0_2_ = (undefined2)((ulonglong)dVar1 >> 0x20);
          local_50._2_2_ = (undefined2)((ulonglong)dVar1 >> 0x30);
          local_58 = (wchar_t *)0x0;
          local_5c = (int *)0x2;
          local_60 = (int *)0x69dcd7;
          in_ST5 = fVar16;
          uVar6 = (**(code **)(*param_2 + 0x90))();
          local_60 = (int *)0x69dce2;
          FUN_005ecadc(uVar6,local_10,&local_70);
          local_60 = (int *)0x69dcef;
          local_64 = (int *)(**(code **)(*local_70 + 0x34))(local_70,u_growTime_0069e1c8);
          local_68 = (int *)0x69dcfc;
          local_60 = extraout_EDX_02;
          uVar6 = (**(code **)(*param_2 + 0x90))();
          local_68 = (int *)0x69dd07;
          FUN_005ecadc(uVar6,local_10,&local_74);
          local_68 = (int *)0x69dd14;
          uVar8 = (**(code **)(*local_74 + 0x34))(local_74,u_growTimeNext_0069e1a8);
          iVar12 = (int)local_60 + (uint)CARRY4(uVar8,(uint)local_64) + extraout_EDX_03;
          local_60 = (int *)0x69dd23;
          local_5c = (int *)FUN_004063fc(uVar8 + (int)local_64,iVar12);
          local_60 = (int *)0x69dd30;
          local_58 = extraout_EDX_04;
          uVar6 = (**(code **)(*param_2 + 0x90))();
          local_60 = (int *)0x69dd3b;
          FUN_005ecadc(uVar6,local_10,&local_78);
          local_60 = (int *)0x69dd48;
          piVar9 = (int *)(**(code **)(*local_78 + 0x34))(local_78,u_growTime_0069e1c8);
          bVar13 = local_5c < piVar9;
          local_5c = (int *)((int)local_5c - (int)piVar9);
          local_58 = (wchar_t *)((int)local_58 + (-(uint)bVar13 - extraout_EDX_05));
          local_60 = (int *)0x69dd58;
          FUN_004ad774();
          *(double *)(*(int *)(param_1 + 0x68) + 0x20 + iVar7 * 0x48) = (double)fVar14;
          in_ST3 = fVar15;
        }
        else if (*(char *)(*(int *)(param_1 + 0x68) + 8 + iVar7 * 0x48) == '\x03') {
          local_50._0_2_ = 0xdd85;
          local_50._2_2_ = 0x69;
          in_ST2 = in_ST7;
          in_ST5 = fVar16;
          FUN_006dd1dc(PTR_DAT_006cc7a8);
          *(double *)(*(int *)(param_1 + 0x68) + 0x20 + iVar7 * 0x48) = (double)in_ST3;
          in_ST3 = fVar14;
        }
        else {
          fVar15 = in_ST4;
          fVar3 = in_ST0;
          fVar4 = in_ST1;
          fVar17 = fVar16;
          if (0 < *(int *)(*(int *)(*(int *)(param_1 + 0x68) + 4 + iVar7 * 0x48) + 0x38)) {
            local_50._0_2_ = 0xddb0;
            local_50._2_2_ = 0x69;
            uVar6 = (**(code **)(*param_2 + 0x90))();
            local_50._0_2_ = 0xddbb;
            local_50._2_2_ = 0x69;
            FUN_005ecadc(uVar6,local_10,&local_7c);
            local_50._0_2_ = 0xddc8;
            local_50._2_2_ = 0x69;
            uVar10 = (**(code **)(*local_7c + 0x34))(local_7c,u_growTime_0069e1c8);
            uVar8 = *(uint *)(*(int *)(*(int *)(param_1 + 0x68) + 4 + iVar7 * 0x48) + 0x3c);
            local_84 = uVar10 - uVar8;
            iStack_80 = (extraout_EDX_06 - ((int)uVar8 >> 0x1f)) - (uint)(uVar10 < uVar8);
            local_50._2_2_ = (undefined2)((uint)iStack_80 >> 0x10);
            fVar16 = (float10)CONCAT44(iStack_80,local_84) /
                     (float10)*(int *)(*(int *)(*(int *)(param_1 + 0x68) + 4 + iVar7 * 0x48) + 0x38)
            ;
            local_58 = SUB104(fVar16,0);
            local_54 = (int *)((unkuint10)fVar16 >> 0x20);
            local_50._0_2_ = (undefined2)((unkuint10)fVar16 >> 0x40);
            local_5c = (int *)0x69de0b;
            fVar17 = fVar14;
            fVar16 = fVar14;
            uVar6 = FUN_0043d9a8();
            local_50._0_2_ = 0xde17;
            local_50._2_2_ = 0x69;
            uVar6 = FUN_0043db50(1,uVar6);
            *(undefined4 *)(*(int *)(param_1 + 0x68) + 0x28 + iVar7 * 0x48) = uVar6;
            fVar15 = in_ST4;
            fVar3 = in_ST0;
            fVar4 = in_ST1;
            in_ST2 = fVar14;
          }
          in_ST1 = in_ST7;
          in_ST0 = fVar4;
          in_ST4 = fVar3;
          local_50._0_2_ = 0xde2b;
          local_50._2_2_ = 0x69;
          FUN_006dd1dc(PTR_DAT_006cc7a8);
          dVar1 = (double)in_ST3;
          local_54 = SUB84(dVar1,0);
          local_50._0_2_ = (undefined2)((ulonglong)dVar1 >> 0x20);
          local_50._2_2_ = (undefined2)((ulonglong)dVar1 >> 0x30);
          local_58 = (wchar_t *)0x69de3d;
          in_ST5 = fVar16;
          uVar6 = (**(code **)(*param_2 + 0x90))();
          local_58 = (wchar_t *)0x69de4b;
          FUN_005ecadc(uVar6,local_10,&local_88);
          local_58 = (wchar_t *)0x69de5b;
          local_5c = (int *)(**(code **)(*local_88 + 0x34))(local_88,u_growTimeNext_0069e1a8);
          local_60 = (int *)0x69de62;
          in_ST3 = fVar17;
          local_58 = extraout_EDX_07;
          FUN_004ad774();
          *(double *)(*(int *)(param_1 + 0x68) + 0x20 + iVar7 * 0x48) = (double)fVar15;
        }
        puVar2 = local_44;
        *in_FS_OFFSET = (int)local_4c;
        local_44 = (undefined1 *)0x69df32;
        in_ST6 = in_ST5;
        FUN_006dd1dc(PTR_DAT_006cc7a8,local_4c,puVar2);
        *(double *)(*(int *)(param_1 + 0x68) + 0x40 + iVar7 * 0x48) = (double)in_ST4;
        in_ST7 = in_ST6;
      }
      local_10 = local_10 + 1;
      iVar11 = iVar11 + -1;
      in_ST4 = fVar16;
    } while (iVar11 != 0);
  }
  puVar2 = puStack_38;
  *in_FS_OFFSET = (int)local_40;
  puStack_38 = &LAB_0069df87;
  puStack_3c = (undefined1 *)0x69df64;
  FUN_0069be68(param_1,local_40,puVar2);
  local_40 = (int *)&LAB_0069d418;
  local_44 = (undefined1 *)0x0;
  local_48 = (undefined1 *)0x0;
  local_4c = (int *)0x69df7f;
  puStack_3c = (undefined1 *)param_1;
  FUN_00582f0c(*(undefined4 *)PTR_DAT_007874d8,1);
  return;
}

