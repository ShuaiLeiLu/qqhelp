// rea decompile_all
// name: FUN_0071db40
// address: 0x71db40
// body: available
// range: 0x71db40-0x71e034 inclusive
// range: 0x71e03f-0x71e09b inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x71db71 (push 0x71e09c followed by fs-segment stack chaining); handler 0x71e09c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x71db83 (push 0x71e035 followed by fs-segment stack chaining); handler 0x71e035 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0071db40(int param_1,byte param_2,undefined4 param_3,undefined4 *param_4,int param_5)

{
  undefined1 *puVar1;
  char cVar2;
  byte bVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  undefined2 extraout_var;
  int extraout_EDX;
  int extraout_EDX_00;
  int iVar9;
  int *in_FS_OFFSET;
  undefined1 uVar10;
  float10 in_ST0;
  float10 fVar11;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  undefined4 local_a8;
  int *local_a4;
  int *local_a0;
  int *local_9c;
  int *local_98;
  int *local_94;
  int *local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined1 local_84 [8];
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 *local_74;
  int local_70;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  int iStack_44;
  int iStack_40;
  undefined4 *puStack_3c;
  int iStack_38;
  int local_34;
  undefined4 local_30;
  undefined8 local_2c;
  undefined1 *puStack_24;
  undefined1 *local_20;
  int *local_10;
  undefined4 local_c;
  undefined1 auStack_8 [3];
  char local_5;
  
  local_10 = (int *)0x14;
  do {
    local_10 = (int *)((int)local_10 + -1);
  } while (local_10 != (int *)0x0);
  _auStack_8 = (uint)param_2 << 0x18;
  local_20 = (undefined1 *)0x71db66;
  FUN_00405e38(local_84,PTR_DAT_006cc4e0);
  puStack_24 = &LAB_0071e09c;
  iVar4 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_2c + 4;
  auStack_8 = (undefined1  [3])CONCAT12(0,auStack_8._0_2_);
  local_2c = (double)CONCAT44(iVar4,auStack_8 + 4);
  local_30 = &LAB_0071e035;
  local_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_34;
  if (*(char *)(param_1 + 0x24d) == '\0') {
    local_7c = 0;
    local_78 = 0;
    iStack_38 = param_5;
    puStack_3c = param_4;
    iStack_40 = 0x71dbb7;
    local_20 = auStack_8 + 4;
    iVar4 = FUN_006fdd18(param_1);
    uVar10 = iVar4 == 0;
    local_30 = (undefined1 *)CONCAT13(uVar10,(undefined3)local_30);
    local_74 = param_4;
    local_70 = param_5;
    iStack_38 = 0x71dbdf;
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCXTHome_0071e0f8,
                 s_http___nc_qzone_qq_com_cgi_bin_c_0071e0b8);
    iStack_38 = 1;
    puStack_3c = &local_c;
    iStack_40 = 0x71dbf3;
    FUN_006ebda4(param_1,CONCAT22(extraout_var,0xb0),local_84);
    iStack_40 = 0x71dc01;
    FUN_00405b74(&local_88,local_c);
    iStack_40 = 0x71dc0f;
    FUN_005e5b04(local_88,&local_10);
    iStack_40 = 0x71dc22;
    (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_0071e108,&local_8c);
    iStack_40 = 0x71dc32;
    FUN_00405cb0(local_8c,&DAT_0071e118);
    if ((bool)uVar10) {
      iStack_40 = 0x71dc45;
      iVar4 = (**(code **)(*local_10 + 0x5c))(local_10,u_shelf_0071e120);
      if (-1 < *(int *)(iVar4 + 8) + -1) {
        iVar9 = 0;
        local_34 = *(int *)(iVar4 + 8);
        do {
          iStack_38 = 0x71dc64;
          uVar5 = (**(code **)(*local_10 + 0x5c))(local_10,u_shelf_0071e120);
          iStack_38 = 0x71dc71;
          FUN_005ecadc(uVar5,iVar9,&local_90);
          iStack_38 = 0x71dc81;
          iVar4 = (**(code **)(*local_90 + 0x34))(local_90,u_status_0071e130);
          fVar11 = in_ST0;
          if ((extraout_EDX == 0) && (iVar4 == 1)) {
            iStack_38 = 0x71dca0;
            uVar5 = (**(code **)(*local_10 + 0x5c))(local_10,u_shelf_0071e120);
            iStack_38 = 0x71dcad;
            FUN_005ecadc(uVar5,iVar9,&local_94);
            iStack_38 = 0x71dcbd;
            uVar5 = (**(code **)(*local_94 + 0x34))(local_94,u_saleInfo_saleItemid_0071e144);
            iStack_38 = 0x71dccd;
            uVar6 = (**(code **)(*local_10 + 0x5c))(local_10,u_shelf_0071e120);
            iStack_38 = 0x71dcda;
            FUN_005ecadc(uVar6,iVar9,&local_98);
            iStack_38 = 0x71dcea;
            iVar4 = (**(code **)(*local_98 + 0x34))(local_98,u_saleInfo_saleItemNum_0071e170);
            iStack_38 = 0x71dcfa;
            uVar6 = (**(code **)(*local_10 + 0x5c))(local_10,u_shelf_0071e120);
            iStack_38 = 0x71dd07;
            FUN_005ecadc(uVar6,iVar9,&local_9c);
            iStack_38 = 0x71dd17;
            iVar7 = (**(code **)(*local_9c + 0x34))(local_9c,u_saleInfo_saleMoneyType_0071e1a0);
            iStack_38 = 0x71dd27;
            uVar6 = (**(code **)(*local_10 + 0x5c))(local_10,u_shelf_0071e120);
            iStack_38 = 0x71dd34;
            FUN_005ecadc(uVar6,iVar9,&local_a0);
            iStack_38 = 0x71dd44;
            fVar11 = in_ST1;
            in_ST1 = in_ST2;
            in_ST2 = in_ST3;
            in_ST3 = in_ST4;
            in_ST4 = in_ST5;
            in_ST5 = in_ST6;
            (**(code **)(*local_a0 + 0x3c))(local_a0,u_saleInfo_salePerPrice_0071e1d4);
            local_2c = (double)((float10)iVar4 * in_ST0);
            local_20 = (undefined1 *)0x28;
            iStack_38 = 0x71dd61;
            in_ST6 = in_ST5;
            uVar6 = (**(code **)(*local_10 + 0x5c))(local_10,u_shelf_0071e120);
            iStack_38 = 0x71dd6e;
            FUN_005ecadc(uVar6,iVar9,&local_a4);
            iStack_38 = 0x71dd7e;
            iVar8 = (**(code **)(*local_a4 + 0x34))(local_a4,u_level_0071e204);
            if (0 < iVar8) {
              local_20 = local_20 + (((iVar8 + -1) / 3 + 1) * 200) / 100;
            }
            if (local_30._3_1_ == '\0') {
              if ((local_5 != '\0') || ((int)local_20 <= iVar4)) {
                iStack_38 = 0x71df47;
                iVar8 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                                  (*(int **)(*(int *)PTR_DAT_00786530 + 4),
                                   u_BuyFriMoneyType_0071e288);
                if (iVar8 == 1) {
                  if (iVar7 != 0) goto LAB_0071df61;
                }
                else if ((iVar8 != 2) || (iVar7 != 1)) {
LAB_0071df61:
                  iStack_38 = 0x71df75;
                  iVar8 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),
                                     u_BuyFriCropType_0071e2ac);
                  if ((extraout_EDX_00 == 0) && (iVar8 == 0)) {
                    iStack_38 = param_5;
                    puStack_3c = param_4;
                    uStack_48 = local_2c._4_4_;
                    uStack_4c = (undefined4)local_2c;
                    uStack_50 = 0x71df9f;
                    iStack_44 = iVar7;
                    iStack_40 = iVar4;
                    bVar3 = func_0x0071d6cc(param_1,iVar9,uVar5);
                    auStack_8 = (undefined1  [3])CONCAT12(bVar3 | auStack_8[2],auStack_8._0_2_);
                  }
                  else {
                    iStack_38 = 0x71dfb1;
                    cVar2 = FUN_0071e88c(param_1,uVar5);
                    if (cVar2 != '\0') {
                      iStack_38 = param_5;
                      puStack_3c = param_4;
                      uStack_48 = local_2c._4_4_;
                      uStack_4c = (undefined4)local_2c;
                      uStack_50 = 0x71dfd5;
                      iStack_44 = iVar7;
                      iStack_40 = iVar4;
                      bVar3 = func_0x0071d6cc(param_1,iVar9,uVar5);
                      auStack_8 = (undefined1  [3])CONCAT12(bVar3 | auStack_8[2],auStack_8._0_2_);
                    }
                  }
                }
              }
            }
            else if ((int)local_20 <= iVar4) {
              iStack_38 = 0x71ddcf;
              iVar8 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                                (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_BuyADMoneyType_0071e214);
              if (iVar8 == 1) {
                if (iVar7 != 0) goto LAB_0071dded;
              }
              else if ((iVar8 != 2) || (iVar7 != 1)) {
LAB_0071dded:
                iStack_38 = 0x71ddf7;
                cVar2 = FUN_0071e780(param_1,uVar5);
                if (cVar2 == '\0') {
                  iStack_38 = 0x71de3a;
                  cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_XTBuyOrder_0071e238);
                  if (cVar2 != '\0') {
                    iStack_38 = 0x71de48;
                    cVar2 = FUN_0071e9a8(param_1,uVar5);
                    if (cVar2 != '\0') {
                      iStack_38 = param_5;
                      puStack_3c = param_4;
                      uStack_48 = local_2c._4_4_;
                      uStack_4c = (undefined4)local_2c;
                      uStack_50 = 0x71de6c;
                      iStack_44 = iVar7;
                      iStack_40 = iVar4;
                      bVar3 = func_0x0071d6cc(param_1,iVar9,uVar5);
                      auStack_8 = (undefined1  [3])CONCAT12(bVar3 | auStack_8[2],auStack_8._0_2_);
                      goto LAB_0071dfdb;
                    }
                  }
                  iStack_38 = 0x71de8b;
                  cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_XTBuyWork_0071e254);
                  if (cVar2 != '\0') {
                    iStack_38 = 0x71de99;
                    cVar2 = FUN_0071ea14(param_1,uVar5);
                    if (cVar2 != '\0') {
                      iStack_38 = param_5;
                      puStack_3c = param_4;
                      uStack_48 = local_2c._4_4_;
                      uStack_4c = (undefined4)local_2c;
                      uStack_50 = 0x71debd;
                      iStack_44 = iVar7;
                      iStack_40 = iVar4;
                      bVar3 = func_0x0071d6cc(param_1,iVar9,uVar5);
                      auStack_8 = (undefined1  [3])CONCAT12(bVar3 | auStack_8[2],auStack_8._0_2_);
                      goto LAB_0071dfdb;
                    }
                  }
                  iStack_38 = 0x71dedc;
                  cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_XTBuyLeast_0071e26c);
                  if (cVar2 != '\0') {
                    iStack_38 = 0x71deee;
                    cVar2 = FUN_0071e99c(param_1,uVar5);
                    if (cVar2 != '\0') {
                      iStack_38 = param_5;
                      puStack_3c = param_4;
                      uStack_48 = local_2c._4_4_;
                      uStack_4c = (undefined4)local_2c;
                      uStack_50 = 0x71df16;
                      iStack_44 = iVar7;
                      iStack_40 = iVar4;
                      bVar3 = func_0x0071d6cc(param_1,iVar9,uVar5);
                      auStack_8 = (undefined1  [3])CONCAT12(bVar3 | auStack_8[2],auStack_8._0_2_);
                    }
                  }
                }
                else {
                  iStack_38 = param_5;
                  puStack_3c = param_4;
                  uStack_48 = local_2c._4_4_;
                  uStack_4c = (undefined4)local_2c;
                  uStack_50 = 0x71de1b;
                  iStack_44 = iVar7;
                  iStack_40 = iVar4;
                  bVar3 = func_0x0071d6cc(param_1,iVar9,uVar5);
                  auStack_8 = (undefined1  [3])CONCAT12(bVar3 | auStack_8[2],auStack_8._0_2_);
                }
              }
            }
          }
LAB_0071dfdb:
          iVar9 = iVar9 + 1;
          local_34 = local_34 + -1;
          in_ST0 = fVar11;
        } while (local_34 != 0);
        local_34 = 0;
      }
    }
    else {
      iStack_40 = 0x71dffa;
      (**(code **)(*local_10 + 0x4c))(local_10,&DAT_0071e2d0,&local_a8);
      iStack_38 = 0x71e00a;
      FUN_00405cb0(local_a8,&LAB_0071e2dc);
      if ((bool)uVar10) {
        *(undefined1 *)(param_1 + 0x24d) = 1;
        puStack_3c = (undefined4 *)&LAB_0072cb78;
        iStack_40 = 0;
        iStack_44 = 0;
        uStack_48 = 0x71e02b;
        iStack_38 = param_1;
        FUN_00582888(600000,0,0);
      }
    }
    *in_FS_OFFSET = local_34;
  }
  else {
    *in_FS_OFFSET = local_34;
    local_20 = auStack_8 + 4;
  }
  puVar1 = local_20;
  *in_FS_OFFSET = local_2c._4_4_;
  local_20 = &LAB_0071e0a3;
  puStack_24 = (undefined1 *)0x71e057;
  FUN_004059e8(&local_a8,local_2c._4_4_,puVar1);
  puStack_24 = (undefined1 *)0x71e06d;
  FUN_00405f54(&local_a4,PTR_DAT_005e53f8,6);
  puStack_24 = (undefined1 *)0x71e07d;
  FUN_00405a00(&local_8c,2);
  puStack_24 = (undefined1 *)0x71e08b;
  FUN_00405f08(local_84,PTR_DAT_006cc4e0);
  puStack_24 = (undefined1 *)0x71e093;
  FUN_00407300(&local_10);
  puStack_24 = (undefined1 *)0x71e09b;
  FUN_004052dc(&local_c);
  return;
}

