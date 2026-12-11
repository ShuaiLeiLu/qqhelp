// rea decompile_all
// name: FUN_006f568c
// address: 0x6f568c
// body: available
// range: 0x6f568c-0x6f5a49 inclusive
// range: 0x6f5a8a-0x6f5d4f inclusive
// range: 0x6f5d68-0x6f5eda inclusive
// range: 0x6f5ef3-0x6f62db inclusive
// range: 0x6f62e6-0x6f6364 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f56bc (push 0x6f6386 followed by fs-segment stack chaining); handler 0x6f6386 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f56ca (push 0x6f62dc followed by fs-segment stack chaining); handler 0x6f62dc lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_006f568c(int param_1,int param_2)

{
  char cVar1;
  undefined4 uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  undefined1 *puVar6;
  undefined2 extraout_var;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  undefined4 extraout_EDX_03;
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
  int extraout_EDX_17;
  int extraout_EDX_18;
  int extraout_EDX_19;
  int extraout_EDX_20;
  undefined4 extraout_EDX_21;
  int extraout_EDX_22;
  undefined4 extraout_EDX_23;
  int extraout_EDX_24;
  int extraout_EDX_25;
  undefined4 extraout_EDX_26;
  int extraout_EDX_27;
  int extraout_EDX_28;
  int *in_FS_OFFSET;
  bool bVar7;
  undefined1 uVar8;
  float10 in_ST0;
  float10 fVar9;
  float10 in_ST1;
  undefined1 uStack00000000;
  undefined4 local_b8;
  int *local_b4;
  int *local_b0;
  undefined4 local_ac;
  int *local_a8;
  int *local_a4;
  int *local_a0;
  int *local_9c;
  int *local_98;
  int *local_94;
  int *local_90;
  int *local_8c;
  int *local_88;
  int *local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined1 local_78 [4];
  undefined4 local_74;
  undefined4 local_70;
  undefined1 local_6c [8];
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 uStack_50;
  int local_4c;
  int local_48;
  undefined1 *puStack_44;
  undefined4 uStack_40;
  undefined4 *puStack_3c;
  undefined4 uStack_38;
  int iStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  int iVar10;
  int iVar11;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_10 = (int *)0x16;
  do {
    local_8 = 0;
    local_10 = (int *)((int)local_10 + -1);
  } while (local_10 != (int *)0x0);
  puStack_20 = (undefined1 *)0x6f56b1;
  FUN_00405e38(local_6c,PTR_DAT_006cc4e0);
  puStack_24 = &LAB_006f6386;
  puStack_28 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_28;
  puStack_30 = &LAB_006f62dc;
  iStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_34;
  if (param_2 < 1) {
    *in_FS_OFFSET = iStack_34;
    puStack_20 = local_6c + 0x68;
    goto LAB_006f62ee;
  }
  if (*(char *)(DAT_0078dc08 + 0x16a) != '\0') {
    *in_FS_OFFSET = iStack_34;
    puStack_20 = local_6c + 0x68;
    goto LAB_006f62ee;
  }
  uStack_38 = 0x6f570f;
  puStack_2c = local_6c + 0x68;
  puStack_20 = local_6c + 0x68;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCGetWish_006f63d8,
               s_http___nc__s_qq_com_cgi_bin_cgi__006f63a0);
  local_64 = *(undefined4 *)(param_1 + 0x20);
  local_60 = *(undefined4 *)(param_1 + 0x24);
  local_5c = *(undefined4 *)(param_1 + 0x28);
  local_58 = *(undefined4 *)(param_1 + 0x2c);
  local_4c = 0;
  local_48 = 0;
  uStack_38 = 1;
  puStack_3c = &local_8;
  uStack_40._0_2_ = 0x5749;
  uStack_40._2_2_ = 0x6f;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0xda),local_6c);
  uVar8 = local_8 == 0;
  if ((bool)uVar8) {
    *in_FS_OFFSET = (int)puStack_3c;
    goto LAB_006f62ee;
  }
  uStack_40._0_2_ = 0x5767;
  uStack_40._2_2_ = 0x6f;
  FUN_00405b74(&local_70,local_8);
  uStack_40._0_2_ = 0x5772;
  uStack_40._2_2_ = 0x6f;
  FUN_005e5b04(local_70,&local_10);
  uStack_40._0_2_ = 0x5782;
  uStack_40._2_2_ = 0x6f;
  (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_006f63e8,&local_74);
  uStack_40._0_2_ = 0x578f;
  uStack_40._2_2_ = 0x6f;
  FUN_00405cb0(local_74,&DAT_006f63f8);
  if ((bool)uVar8) {
    uStack_40._0_2_ = 0x57a2;
    uStack_40._2_2_ = 0x6f;
    uVar2 = (**(code **)(*local_10 + 0x34))(local_10,&PTR_LAB_006f6400);
    *(undefined4 *)(param_1 + 0x104) = uVar2;
    uStack_40._0_2_ = 0x57b5;
    uStack_40._2_2_ = 0x6f;
    uVar2 = (**(code **)(*local_10 + 0x34))(local_10,u_grow_006f640c);
    *(undefined4 *)(param_1 + 0xf8) = uVar2;
    *(undefined4 *)(param_1 + 0xfc) = extraout_EDX;
    uStack_40._0_2_ = 0x57ce;
    uStack_40._2_2_ = 0x6f;
    uVar2 = (**(code **)(*local_10 + 0x34))(local_10,u_next_lv_006f641c);
    *(undefined4 *)(param_1 + 0xe8) = uVar2;
    *(undefined4 *)(param_1 + 0xec) = extraout_EDX_00;
    uStack_40._0_2_ = 0x57e7;
    uStack_40._2_2_ = 0x6f;
    uVar2 = (**(code **)(*local_10 + 0x34))(local_10,u_star_lv_006f6430);
    *(undefined4 *)(param_1 + 0x100) = uVar2;
    if ((*(int *)(param_1 + 0x24) == *(int *)(DAT_0078dc08 + 0x24)) &&
       (*(int *)(param_1 + 0x20) == *(int *)(DAT_0078dc08 + 0x20))) {
      uStack_40._0_2_ = 0x5810;
      uStack_40._2_2_ = 0x6f;
      uVar3 = (**(code **)(*local_10 + 0x34))(local_10,u_send_006f6444);
      if (extraout_EDX_01 == 0) {
        if (0xb < uVar3) {
LAB_006f581e:
          *(undefined1 *)(DAT_0078dc08 + 0x169) = 1;
        }
      }
      else if (-1 < extraout_EDX_01) goto LAB_006f581e;
      uStack_40._0_2_ = 0x5837;
      uStack_40._2_2_ = 0x6f;
      iVar4 = (**(code **)(*local_10 + 0x34))(local_10,&DAT_006f6454);
      if ((extraout_EDX_02 == 0) && (iVar4 == 0)) {
        local_4c = 1;
        uStack_40._0_2_ = 1;
        uStack_40._2_2_ = 0;
        puStack_44 = local_78;
        local_48 = 0x6f5863;
        FUN_006ebda4(param_1,0xda,local_6c);
      }
    }
    if ((*(char *)(DAT_0078dc08 + 0x140) == '\0') && (*(char *)(DAT_0078dc08 + 0x196) != '\0')) {
      if ((*(int *)(param_1 + 0x24) == *(int *)(DAT_0078dc08 + 0x24)) &&
         (*(int *)(param_1 + 0x20) == *(int *)(DAT_0078dc08 + 0x20))) {
        uStack_40._0_2_ = 0x58b2;
        uStack_40._2_2_ = 0x6f;
        uVar2 = (**(code **)(*local_10 + 0x34))(local_10,u_status_006f6460);
        *(undefined4 *)(DAT_0078dc08 + 0x174) = uVar2;
        uStack_40._0_2_ = 0x58cb;
        uStack_40._2_2_ = 0x6f;
        uVar2 = (**(code **)(*local_10 + 0x34))(local_10,u_tool_006f6474);
        *(undefined4 *)(DAT_0078dc08 + 0x16c) = uVar2;
        uStack_40._0_2_ = 0x58e7;
        uStack_40._2_2_ = 0x6f;
        (**(code **)(*local_10 + 0x24))(local_10,&PTR_DAT_006f6484,&local_7c);
        uStack_40._0_2_ = 0x58f9;
        uStack_40._2_2_ = 0x6f;
        FUN_00407318(DAT_0078dc08 + 400,local_7c);
        uStack_40._0_2_ = 0x5906;
        uStack_40._2_2_ = 0x6f;
        uVar2 = (**(code **)(*local_10 + 0x34))(local_10,u_cost_star_006f649c);
        *(undefined4 *)(DAT_0078dc08 + 0x108) = uVar2;
        fVar9 = (float10)*(int *)(DAT_0078dc08 + 0x100) / (float10)_DAT_006f64b0;
        uVar8 = &uStack00000000 == (undefined1 *)0x48;
        local_48 = SUB104(fVar9,0);
        puStack_44 = (undefined1 *)((unkuint10)fVar9 >> 0x20);
        uStack_40._0_2_ = (undefined2)((unkuint10)fVar9 >> 0x40);
        local_4c = 0x6f592f;
        uVar2 = FUN_0043d9a8();
        *(undefined4 *)(DAT_0078dc08 + 0x10c) = uVar2;
        uStack_40._0_2_ = 0x594b;
        uStack_40._2_2_ = 0x6f;
        (**(code **)(*local_10 + 0x4c))(local_10,u_allStarsTimes_006f64b8,&local_80);
        uStack_40._0_2_ = 0x5958;
        uStack_40._2_2_ = 0x6f;
        FUN_00405cb0(local_80,&DAT_006f63f8);
        *(undefined1 *)(DAT_0078dc08 + 0x170) = uVar8;
        uStack_40._0_2_ = 0x5974;
        uStack_40._2_2_ = 0x6f;
        puStack_44 = (undefined1 *)
                     (**(code **)(*local_10 + 0x34))(local_10,u_self_lasttime_006f64d8);
        uStack_40._0_2_ = (undefined2)extraout_EDX_03;
        uStack_40._2_2_ = (undefined2)((uint)extraout_EDX_03 >> 0x10);
        local_48 = 0x6f5980;
        FUN_006cdb5c(PTR_DAT_006cc700);
        *(double *)(DAT_0078dc08 + 0x180) = (double)in_ST0;
        uStack_40._0_2_ = 0x5996;
        uStack_40._2_2_ = 0x6f;
        cVar1 = FUN_00724158(DAT_0078dc08);
        if (cVar1 == '\0') {
          uStack_40._0_2_ = 0x59d6;
          uStack_40._2_2_ = 0x6f;
          uVar3 = (**(code **)(*local_10 + 0x34))(local_10,u_freeStarTime_006f64f8);
          puStack_44 = (undefined1 *)(uVar3 + 0x7080);
          uStack_40 = extraout_EDX_05 + (uint)(0xffff8f7f < uVar3);
          local_48 = 0x6f59ea;
          FUN_006cdb5c(PTR_DAT_006cc700);
          *(double *)(DAT_0078dc08 + 0x178) = (double)in_ST1;
        }
        else {
          uStack_40._0_2_ = 0x59a7;
          uStack_40._2_2_ = 0x6f;
          uVar3 = (**(code **)(*local_10 + 0x34))(local_10,u_freeStarTime_006f64f8);
          puStack_44 = (undefined1 *)(uVar3 + 0x5460);
          uStack_40 = extraout_EDX_04 + (uint)(0xffffab9f < uVar3);
          local_48 = 0x6f59bb;
          FUN_006cdb5c(PTR_DAT_006cc700);
          *(double *)(DAT_0078dc08 + 0x178) = (double)in_ST1;
        }
        uStack_40._0_2_ = 0x5a03;
        uStack_40._2_2_ = 0x6f;
        iVar4 = (**(code **)(*local_10 + 0x34))(local_10,u_self_006f6518);
        *(int *)(DAT_0078dc08 + 0x188) = 10 - iVar4;
        uStack_40._0_2_ = 0x5a22;
        uStack_40._2_2_ = 0x6f;
        uVar2 = (**(code **)(*local_10 + 0x34))(local_10,u_vstar_006f6528);
        *(undefined4 *)(DAT_0078dc08 + 0x18c) = uVar2;
        switch(*(undefined4 *)(DAT_0078dc08 + 0x100)) {
        case 0:
          uVar3 = 0x32;
          break;
        case 1:
          uVar3 = 0x96;
          break;
        case 2:
          uVar3 = 300;
          break;
        case 3:
          uVar3 = 500;
          break;
        case 4:
          uVar3 = 0x2ee;
          break;
        case 5:
          uVar3 = 1000;
          break;
        case 6:
          uVar3 = 0x4e2;
          break;
        case 7:
          uVar3 = 2000;
          break;
        case 8:
          uVar3 = 3000;
          break;
        case 9:
          uVar3 = 0x1068;
          break;
        case 10:
          uVar3 = 0x157c;
          break;
        case 0xb:
          uVar3 = 7000;
          break;
        case 0xc:
          uVar3 = 9000;
          break;
        case 0xd:
          uVar3 = 0x2cec;
          break;
        case 0xe:
          uVar3 = 15000;
          break;
        default:
          uVar3 = 15000;
        }
        if (0 < *(int *)(DAT_0078dc08 + 0x18c)) {
          uStack_40._0_2_ = 0;
          uStack_40._2_2_ = 0;
          puStack_44 = (undefined1 *)0x3;
          local_48 = 0x6f5b20;
          uVar5 = (**(code **)(*local_10 + 0x34))(local_10,u_star_limit_006f6538);
          bVar7 = puStack_44 < uVar5;
          puStack_44 = (undefined1 *)((int)puStack_44 - uVar5);
          uVar5 = CONCAT22(uStack_40._2_2_,(undefined2)uStack_40) - extraout_EDX_06;
          if (uVar5 == bVar7) {
            if (puStack_44 != (undefined1 *)0x0) {
LAB_006f5b3f:
              uStack_40._0_2_ = 0x5b53;
              uStack_40._2_2_ = 0x6f;
              iVar4 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                                (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_WishPoolEdt_006f6554);
              if (iVar4 == 0) {
                if (*(int *)(DAT_0078dc08 + 0x100) < 2) {
                  uStack_40._0_2_ = 0;
                  uStack_40._2_2_ = 0;
                  local_48 = 0x6f5b8a;
                  puStack_44 = (undefined1 *)uVar3;
                  uVar3 = (**(code **)(*local_10 + 0x34))(local_10,u_star_exp_006f6570);
                  bVar7 = puStack_44 < uVar3;
                  puStack_44 = (undefined1 *)((int)puStack_44 - uVar3);
                  uStack_40 = (CONCAT22(uStack_40._2_2_,(undefined2)uStack_40) - extraout_EDX_07) -
                              (uint)bVar7;
                  local_4c = *(int *)(DAT_0078dc08 + 0x18c);
                  local_48 = local_4c >> 0x1f;
                  uStack_50 = 0x6f5ba8;
                  uVar2 = FUN_0043da94();
                  uStack_40._0_2_ = 0x5bb4;
                  uStack_40._2_2_ = 0x6f;
                  FUN_006f78c8(DAT_0078dc08,uVar2);
                }
                else {
                  uStack_40._0_2_ = 0x5bc3;
                  uStack_40._2_2_ = 0x6f;
                  cVar1 = FUN_006f7670(DAT_0078dc08);
                  if (cVar1 != '\0') {
                    uStack_40._0_2_ = 0;
                    uStack_40._2_2_ = 0;
                    local_48 = 0x6f5bdd;
                    puStack_44 = (undefined1 *)uVar3;
                    uVar3 = (**(code **)(*local_10 + 0x34))(local_10,u_star_exp_006f6570);
                    bVar7 = puStack_44 < uVar3;
                    puStack_44 = (undefined1 *)((int)puStack_44 - uVar3);
                    uStack_40 = (CONCAT22(uStack_40._2_2_,(undefined2)uStack_40) - extraout_EDX_08)
                                - (uint)bVar7;
                    local_4c = *(int *)(DAT_0078dc08 + 0x18c);
                    local_48 = local_4c >> 0x1f;
                    uStack_50 = 0x6f5bfb;
                    uVar2 = FUN_0043da94();
                    uStack_40._0_2_ = 0x5c07;
                    uStack_40._2_2_ = 0x6f;
                    FUN_006f78c8(DAT_0078dc08,uVar2);
                  }
                }
              }
              else if (iVar4 == 1) {
                if (*(int *)(DAT_0078dc08 + 0x100) < 2) {
                  uStack_40._0_2_ = 0;
                  uStack_40._2_2_ = 0;
                  local_48 = 0x6f5c2c;
                  puStack_44 = (undefined1 *)uVar3;
                  uVar3 = (**(code **)(*local_10 + 0x34))(local_10,u_star_exp_006f6570);
                  bVar7 = puStack_44 < uVar3;
                  puStack_44 = (undefined1 *)((int)puStack_44 - uVar3);
                  uStack_40 = (CONCAT22(uStack_40._2_2_,(undefined2)uStack_40) - extraout_EDX_09) -
                              (uint)bVar7;
                  local_4c = *(int *)(DAT_0078dc08 + 0x18c);
                  local_48 = local_4c >> 0x1f;
                  uStack_50 = 0x6f5c4a;
                  uVar2 = FUN_0043da94();
                  uStack_40._0_2_ = 0x5c56;
                  uStack_40._2_2_ = 0x6f;
                  FUN_006f78c8(DAT_0078dc08,uVar2);
                }
                else {
                  uStack_40._0_2_ = 0x5c62;
                  uStack_40._2_2_ = 0x6f;
                  FUN_006f7670(DAT_0078dc08);
                }
              }
              else if (iVar4 == 2) {
                uStack_40._0_2_ = 0;
                uStack_40._2_2_ = 0;
                local_48 = 0x6f5c76;
                puStack_44 = (undefined1 *)uVar3;
                uVar3 = (**(code **)(*local_10 + 0x34))(local_10,u_star_exp_006f6570);
                bVar7 = puStack_44 < uVar3;
                puStack_44 = (undefined1 *)((int)puStack_44 - uVar3);
                uStack_40 = (CONCAT22(uStack_40._2_2_,(undefined2)uStack_40) - extraout_EDX_10) -
                            (uint)bVar7;
                local_4c = *(int *)(DAT_0078dc08 + 0x18c);
                local_48 = local_4c >> 0x1f;
                uStack_50 = 0x6f5c94;
                uVar2 = FUN_0043da94();
                uStack_40._0_2_ = 0x5ca0;
                uStack_40._2_2_ = 0x6f;
                FUN_006f78c8(DAT_0078dc08,uVar2);
              }
            }
          }
          else if (0 < (int)(uVar5 - bVar7)) goto LAB_006f5b3f;
        }
      }
      uStack_40._0_2_ = 0x5cad;
      uStack_40._2_2_ = 0x6f;
      iVar4 = (**(code **)(*local_10 + 0x34))(local_10,u_status_006f6460);
      if (iVar4 == 0) {
        if ((*(int *)(param_1 + 0x24) == *(int *)(DAT_0078dc08 + 0x24)) &&
           (*(int *)(param_1 + 0x20) == *(int *)(DAT_0078dc08 + 0x20))) {
          uStack_40._0_2_ = 0x5cf5;
          uStack_40._2_2_ = 0x6f;
          cVar1 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                            (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_NOMakeWish_006f6588);
          if (cVar1 == '\0') {
            iVar10 = 0;
            uStack_40._0_2_ = 0x5d0f;
            uStack_40._2_2_ = 0x6f;
            iVar4 = (**(code **)(*local_10 + 0x5c))(local_10,&PTR_DAT_006f65a4);
            iVar4 = *(int *)(iVar4 + 8);
            if (-1 < iVar4 + -1) {
              iVar11 = 0;
              do {
                iVar10 = iVar11;
                uStack_40._0_2_ = 0x5d40;
                uStack_40._2_2_ = 0x6f;
                uVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                                  (*(int **)(*(int *)PTR_DAT_00786530 + 4),&PTR_LAB_006f65bc);
                switch(uVar2) {
                case 0:
                  uStack_40._0_2_ = 0x5d6d;
                  uStack_40._2_2_ = 0x6f;
                  FUN_0040343c();
                  uStack_40._0_2_ = 0x5d7a;
                  uStack_40._2_2_ = 0x6f;
                  iVar4 = (**(code **)(*local_10 + 0x5c))(local_10,&PTR_DAT_006f65a4);
                  uStack_40._0_2_ = 0x5d82;
                  uStack_40._2_2_ = 0x6f;
                  iVar10 = FUN_00403acc(*(undefined4 *)(iVar4 + 8));
                  goto LAB_006f5eb7;
                case 1:
                  uStack_40._0_2_ = 0x5d97;
                  uStack_40._2_2_ = 0x6f;
                  uVar2 = (**(code **)(*local_10 + 0x5c))(local_10,&PTR_DAT_006f65a4);
                  uStack_40._0_2_ = 0x5da2;
                  uStack_40._2_2_ = 0x6f;
                  FUN_005ecadc(uVar2,iVar10,&local_84);
                  uStack_40._0_2_ = 0x5daf;
                  uStack_40._2_2_ = 0x6f;
                  iVar11 = (**(code **)(*local_84 + 0x34))(local_84,u_type_006f65d8);
                  if ((extraout_EDX_11 == 0) && (iVar11 == 3)) goto LAB_006f5eb7;
                  break;
                case 2:
                  uStack_40._0_2_ = 0x5dd3;
                  uStack_40._2_2_ = 0x6f;
                  uVar2 = (**(code **)(*local_10 + 0x5c))(local_10,&PTR_DAT_006f65a4);
                  uStack_40._0_2_ = 0x5de1;
                  uStack_40._2_2_ = 0x6f;
                  FUN_005ecadc(uVar2,iVar10,&local_88);
                  uStack_40._0_2_ = 0x5df1;
                  uStack_40._2_2_ = 0x6f;
                  iVar11 = (**(code **)(*local_88 + 0x34))(local_88,u_type_006f65d8);
                  if ((extraout_EDX_12 == 0) && (iVar11 == 0x17)) goto LAB_006f5eb7;
                  break;
                case 3:
                  uStack_40._0_2_ = 0x5e15;
                  uStack_40._2_2_ = 0x6f;
                  uVar2 = (**(code **)(*local_10 + 0x5c))(local_10,&PTR_DAT_006f65a4);
                  uStack_40._0_2_ = 0x5e23;
                  uStack_40._2_2_ = 0x6f;
                  FUN_005ecadc(uVar2,iVar10,&local_8c);
                  uStack_40._0_2_ = 0x5e33;
                  uStack_40._2_2_ = 0x6f;
                  iVar11 = (**(code **)(*local_8c + 0x34))(local_8c,u_type_006f65d8);
                  if ((extraout_EDX_13 == 0) && (iVar11 == 1)) goto LAB_006f5eb7;
                  break;
                case 4:
                  uStack_40._0_2_ = 0x5e4c;
                  uStack_40._2_2_ = 0x6f;
                  uVar2 = (**(code **)(*local_10 + 0x5c))(local_10,&PTR_DAT_006f65a4);
                  uStack_40._0_2_ = 0x5e5a;
                  uStack_40._2_2_ = 0x6f;
                  FUN_005ecadc(uVar2,iVar10,&local_90);
                  uStack_40._0_2_ = 0x5e6a;
                  uStack_40._2_2_ = 0x6f;
                  iVar11 = (**(code **)(*local_90 + 0x34))(local_90,u_type_006f65d8);
                  if ((extraout_EDX_14 == 0) && (iVar11 == 0x1e)) goto LAB_006f5eb7;
                  break;
                case 5:
                  uStack_40._0_2_ = 0x5e83;
                  uStack_40._2_2_ = 0x6f;
                  uVar2 = (**(code **)(*local_10 + 0x5c))(local_10,&PTR_DAT_006f65a4);
                  uStack_40._0_2_ = 0x5e91;
                  uStack_40._2_2_ = 0x6f;
                  FUN_005ecadc(uVar2,iVar10,&local_94);
                  uStack_40._0_2_ = 0x5ea1;
                  uStack_40._2_2_ = 0x6f;
                  iVar11 = (**(code **)(*local_94 + 0x34))(local_94,u_type_006f65d8);
                  if ((extraout_EDX_15 == 0) && (iVar11 == 0x25)) goto LAB_006f5eb7;
                }
                iVar4 = iVar4 + -1;
                iVar11 = iVar10 + 1;
              } while (iVar4 != 0);
            }
LAB_006f5eb7:
            uStack_40._0_2_ = 0x5ecb;
            uStack_40._2_2_ = 0x6f;
            uVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                              (*(int **)(*(int *)PTR_DAT_00786530 + 4),&PTR_LAB_006f65bc);
            switch(uVar2) {
            case 1:
              uStack_40._0_2_ = 0x5f00;
              uStack_40._2_2_ = 0x6f;
              uVar2 = (**(code **)(*local_10 + 0x5c))(local_10,&PTR_DAT_006f65a4);
              uStack_40._0_2_ = 0x5f0e;
              uStack_40._2_2_ = 0x6f;
              FUN_005ecadc(uVar2,iVar10,&local_98);
              uStack_40._0_2_ = 0x5f1e;
              uStack_40._2_2_ = 0x6f;
              iVar4 = (**(code **)(*local_98 + 0x34))(local_98,u_type_006f65d8);
              if (extraout_EDX_16 != 0 || iVar4 != 3) {
                uStack_40._0_2_ = 0x5f36;
                uStack_40._2_2_ = 0x6f;
                FUN_006f568c(param_1,param_2 + -1);
                if (param_2 < 10) {
                  *in_FS_OFFSET = (int)puStack_3c;
                  goto LAB_006f62ee;
                }
              }
              break;
            case 2:
              uStack_40._0_2_ = 0x5f59;
              uStack_40._2_2_ = 0x6f;
              uVar2 = (**(code **)(*local_10 + 0x5c))(local_10,&PTR_DAT_006f65a4);
              uStack_40._0_2_ = 0x5f67;
              uStack_40._2_2_ = 0x6f;
              FUN_005ecadc(uVar2,iVar10,&local_9c);
              uStack_40._0_2_ = 0x5f77;
              uStack_40._2_2_ = 0x6f;
              iVar4 = (**(code **)(*local_9c + 0x34))(local_9c,u_type_006f65d8);
              if (extraout_EDX_17 != 0 || iVar4 != 0x17) {
                uStack_40._0_2_ = 0x5f8f;
                uStack_40._2_2_ = 0x6f;
                FUN_006f568c(param_1,param_2 + -1);
                if (param_2 < 10) {
                  *in_FS_OFFSET = (int)puStack_3c;
                  goto LAB_006f62ee;
                }
              }
              break;
            case 3:
              uStack_40._0_2_ = 0x5fb2;
              uStack_40._2_2_ = 0x6f;
              uVar2 = (**(code **)(*local_10 + 0x5c))(local_10,&PTR_DAT_006f65a4);
              uStack_40._0_2_ = 0x5fc0;
              uStack_40._2_2_ = 0x6f;
              FUN_005ecadc(uVar2,iVar10,&local_a0);
              uStack_40._0_2_ = 0x5fd0;
              uStack_40._2_2_ = 0x6f;
              iVar4 = (**(code **)(*local_a0 + 0x34))(local_a0,u_type_006f65d8);
              if (extraout_EDX_18 != 0 || iVar4 != 1) {
                uStack_40._0_2_ = 0x5fe8;
                uStack_40._2_2_ = 0x6f;
                FUN_006f568c(param_1,param_2 + -1);
                if (param_2 < 10) {
                  *in_FS_OFFSET = (int)puStack_3c;
                  goto LAB_006f62ee;
                }
              }
              break;
            case 4:
              uStack_40._0_2_ = 0x600b;
              uStack_40._2_2_ = 0x6f;
              uVar2 = (**(code **)(*local_10 + 0x5c))(local_10,&PTR_DAT_006f65a4);
              uStack_40._0_2_ = 0x6019;
              uStack_40._2_2_ = 0x6f;
              FUN_005ecadc(uVar2,iVar10,&local_a4);
              uStack_40._0_2_ = 0x6029;
              uStack_40._2_2_ = 0x6f;
              iVar4 = (**(code **)(*local_a4 + 0x34))(local_a4,u_type_006f65d8);
              if (extraout_EDX_19 != 0 || iVar4 != 0x1e) {
                uStack_40._0_2_ = 0x603d;
                uStack_40._2_2_ = 0x6f;
                FUN_006f568c(param_1,param_2 + -1);
              }
              if (param_2 < 10) {
                *in_FS_OFFSET = (int)puStack_3c;
                goto LAB_006f62ee;
              }
              break;
            case 5:
              uStack_40._0_2_ = 0x605c;
              uStack_40._2_2_ = 0x6f;
              uVar2 = (**(code **)(*local_10 + 0x5c))(local_10,&PTR_DAT_006f65a4);
              uStack_40._0_2_ = 0x606a;
              uStack_40._2_2_ = 0x6f;
              FUN_005ecadc(uVar2,iVar10,&local_a8);
              uStack_40._0_2_ = 0x607a;
              uStack_40._2_2_ = 0x6f;
              iVar4 = (**(code **)(*local_a8 + 0x34))(local_a8,u_type_006f65d8);
              if (extraout_EDX_20 != 0 || iVar4 != 0x25) {
                uStack_40._0_2_ = 0x608e;
                uStack_40._2_2_ = 0x6f;
                FUN_006f568c(param_1,param_2 + -1);
              }
              if (param_2 < 10) {
                *in_FS_OFFSET = (int)puStack_3c;
                goto LAB_006f62ee;
              }
            }
            uStack_40._0_2_ = 0x60a8;
            uStack_40._2_2_ = 0x6f;
            FUN_004052dc(&local_c);
            iVar4 = *(int *)(param_1 + 0x10c);
            if (-1 < iVar4 + -1) {
              iVar11 = 0;
              do {
                if (0 < iVar11) {
                  uStack_40._0_2_ = 0x60d1;
                  uStack_40._2_2_ = 0x6f;
                  FUN_004055a4(&local_c,&DAT_006f65ec);
                }
                uStack_40._0_2_ = 0x60de;
                uStack_40._2_2_ = 0x6f;
                uVar2 = (**(code **)(*local_10 + 0x5c))(local_10,&PTR_DAT_006f65a4);
                uStack_40._0_2_ = 0x60ec;
                uStack_40._2_2_ = 0x6f;
                FUN_005ecadc(uVar2,iVar10,&local_b0);
                uStack_40._0_2_ = 0x60fc;
                uStack_40._2_2_ = 0x6f;
                puStack_44 = (undefined1 *)(**(code **)(*local_b0 + 0x34))(local_b0,&DAT_006f65f4);
                uStack_40._0_2_ = (undefined2)extraout_EDX_21;
                uStack_40._2_2_ = (undefined2)((uint)extraout_EDX_21 >> 0x10);
                local_48 = 0x6f6109;
                FUN_0040d194(&local_ac);
                uStack_40._0_2_ = 0x6117;
                uStack_40._2_2_ = 0x6f;
                FUN_004055a4(&local_c,local_ac);
                iVar11 = iVar11 + 1;
                iVar4 = iVar4 + -1;
              } while (iVar4 != 0);
            }
            if (*(int *)(DAT_0078dc08 + 0x174) == 0) {
              uStack_40._0_2_ = 0x613e;
              uStack_40._2_2_ = 0x6f;
              uVar2 = (**(code **)(*local_10 + 0x5c))(local_10,&PTR_DAT_006f65a4);
              uStack_40._0_2_ = 0x614c;
              uStack_40._2_2_ = 0x6f;
              FUN_005ecadc(uVar2,iVar10,&local_b4);
              uStack_40._0_2_ = 0x615c;
              uStack_40._2_2_ = 0x6f;
              uVar2 = (**(code **)(*local_b4 + 0x34))(local_b4,&DAT_006f65f4);
              uStack_40._0_2_ = 0x6168;
              uStack_40._2_2_ = 0x6f;
              FUN_006f6c24(param_1,uVar2,local_c);
            }
          }
        }
      }
      else if (iVar4 - 3U < 2) {
        if ((*(int *)(param_1 + 0x24) == *(int *)(DAT_0078dc08 + 0x24)) &&
           (*(int *)(param_1 + 0x20) == *(int *)(DAT_0078dc08 + 0x20))) {
          uStack_40._0_2_ = 0x6198;
          uStack_40._2_2_ = 0x6f;
          iVar4 = (**(code **)(*local_10 + 0x34))(local_10,u_w_num_006f6600);
          if (extraout_EDX_22 == 0) {
            if (iVar4 != 0) {
LAB_006f61ae:
              uStack_40._0_2_ = 0x61bb;
              uStack_40._2_2_ = 0x6f;
              puStack_44 = (undefined1 *)(**(code **)(*local_10 + 0x34))(local_10,u_w_num_006f6600);
              uStack_40._0_2_ = (undefined2)extraout_EDX_23;
              uStack_40._2_2_ = (undefined2)((uint)extraout_EDX_23 >> 0x10);
              local_48 = 0x6f61ca;
              puVar6 = (undefined1 *)(**(code **)(*local_10 + 0x34))(local_10,u_max_wish_006f6610);
              if (extraout_EDX_24 == CONCAT22(uStack_40._2_2_,(undefined2)uStack_40)) {
                if (puVar6 <= puStack_44) {
LAB_006f61e5:
                  uStack_40._0_2_ = 0x61ec;
                  uStack_40._2_2_ = 0x6f;
                  FUN_006f6e64(param_1,puStack_44);
                }
              }
              else if (extraout_EDX_24 <= CONCAT22(uStack_40._2_2_,(undefined2)uStack_40))
              goto LAB_006f61e5;
            }
          }
          else if (0 < extraout_EDX_22) goto LAB_006f61ae;
        }
      }
      else {
        uStack_40._0_2_ = 0x61fe;
        uStack_40._2_2_ = 0x6f;
        iVar4 = (**(code **)(*local_10 + 0x34))(local_10,u_status_006f6460);
        if ((extraout_EDX_25 == 0) && (iVar4 == 3)) {
          bVar7 = false;
          if (*(int *)(param_1 + 0x24) == *(int *)(DAT_0078dc08 + 0x24)) {
            bVar7 = *(int *)(param_1 + 0x20) == *(int *)(DAT_0078dc08 + 0x20);
          }
          if (bVar7) goto LAB_006f62c0;
        }
        uStack_40._0_2_ = 0x6235;
        uStack_40._2_2_ = 0x6f;
        (**(code **)(*local_10 + 0x4c))(local_10,u_gift_006f6628,&local_b8);
        bVar7 = true;
        uStack_40._0_2_ = 0x6242;
        uStack_40._2_2_ = 0x6f;
        FUN_00405cb0(local_b8);
        if (!bVar7) {
          uStack_40._0_2_ = 0x6251;
          uStack_40._2_2_ = 0x6f;
          puStack_44 = (undefined1 *)(**(code **)(*local_10 + 0x34))(local_10,u_w_num_006f6600);
          uStack_40._0_2_ = (undefined2)extraout_EDX_26;
          uStack_40._2_2_ = (undefined2)((uint)extraout_EDX_26 >> 0x10);
          local_48 = 0x6f6260;
          puVar6 = (undefined1 *)(**(code **)(*local_10 + 0x34))(local_10,u_max_wish_006f6610);
          if (extraout_EDX_27 == CONCAT22(uStack_40._2_2_,(undefined2)uStack_40)) {
            if (puStack_44 < puVar6) {
LAB_006f6273:
              if (*(char *)(DAT_0078dc08 + 0x169) == '\0') {
                uStack_40._0_2_ = 0x628a;
                uStack_40._2_2_ = 0x6f;
                FUN_006f6634(param_1,0);
              }
            }
          }
          else if (CONCAT22(uStack_40._2_2_,(undefined2)uStack_40) < extraout_EDX_27)
          goto LAB_006f6273;
        }
      }
    }
  }
  else {
    uStack_40._0_2_ = 0x6299;
    uStack_40._2_2_ = 0x6f;
    iVar4 = (**(code **)(*local_10 + 0x34))(local_10,u_ecode_006f63e8);
    if ((extraout_EDX_28 == -1) && (iVar4 == -100)) {
      *(undefined1 *)(DAT_0078dc08 + 0x16a) = 1;
    }
    else {
      *(undefined4 *)(DAT_0078dc08 + 0x174) = 100;
    }
  }
LAB_006f62c0:
  if (param_1 == DAT_0078dc08) {
    uStack_40._0_2_ = 0x62d2;
    uStack_40._2_2_ = 0x6f;
    FUN_0070dd54(DAT_0078dc08);
  }
  iVar4 = iStack_34;
  *in_FS_OFFSET = (int)puStack_3c;
  iStack_34 = 0x6f62ee;
  FUN_00407300(&local_10,puStack_3c,iVar4);
LAB_006f62ee:
  puVar6 = puStack_28;
  *in_FS_OFFSET = (int)puStack_30;
  puStack_28 = &LAB_006f6390;
  puStack_2c = (undefined1 *)0x6f6306;
  FUN_004059e8(&local_b8,puStack_30,puVar6);
  puStack_2c = (undefined1 *)0x6f631c;
  FUN_00405f54(&local_b4,PTR_DAT_005e53f8,2);
  puStack_2c = (undefined1 *)0x6f6327;
  FUN_004052dc(&local_ac);
  puStack_2c = (undefined1 *)0x6f633d;
  FUN_00405f54(&local_a8,PTR_DAT_005e53f8,10);
  puStack_2c = (undefined1 *)0x6f6345;
  FUN_004059e8(&local_80);
  puStack_2c = (undefined1 *)0x6f634d;
  FUN_00407300(&local_7c);
  puStack_2c = (undefined1 *)0x6f6355;
  FUN_004052dc(local_78);
  puStack_2c = (undefined1 *)0x6f6362;
  FUN_00405a00(&local_74,2);
  puStack_2c = (undefined1 *)0x6f6370;
  FUN_00405f08(local_6c,PTR_DAT_006cc4e0);
  puStack_2c = (undefined1 *)0x6f6378;
  FUN_00407300(&local_10);
  puStack_2c = (undefined1 *)0x6f6385;
  FUN_00405300(&local_c,2);
  return;
}

