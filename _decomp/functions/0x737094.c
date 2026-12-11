// rea decompile_all
// name: FUN_00737094
// address: 0x737094
// body: available
// range: 0x737094-0x737131 inclusive
// range: 0x73713c-0x737383 inclusive
// range: 0x7373a0-0x73752f inclusive
// range: 0x73753a-0x7375bb inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7370c2 (push 0x7375bc followed by fs-segment stack chaining); handler 0x7375bc lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7370d0 (push 0x737530 followed by fs-segment stack chaining); handler 0x737530 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x737110 (push 0x737132 followed by fs-segment stack chaining); handler 0x737132 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00737094(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  int iVar4;
  uint uVar5;
  code *pcVar6;
  undefined4 uVar7;
  int iVar8;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  undefined4 extraout_EDX_02;
  int *unaff_EBX;
  int iVar9;
  int *in_FS_OFFSET;
  undefined1 uVar10;
  float10 in_ST0;
  float10 in_ST1;
  int *local_8c;
  int *local_88;
  undefined4 local_84;
  undefined4 local_80;
  int *local_7c;
  int *local_78;
  int local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined1 local_68 [4];
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined8 local_50;
  undefined8 uStack_48;
  undefined4 *puStack_40;
  int iStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  int iStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  int iStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  iVar8 = 0x11;
  do {
    iVar8 = iVar8 + -1;
  } while (iVar8 != 0);
  puStack_1c = (undefined1 *)0x7370b7;
  local_8 = param_1;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_20 = &LAB_007375bc;
  iStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_24;
  puStack_2c = &LAB_00737530;
  iStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_30;
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = (double)((ulonglong)local_50._4_4_ << 0x20);
  puStack_34 = (undefined1 *)0x737105;
  puStack_28 = local_64 + 0x60;
  puStack_1c = local_64 + 0x60;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCJZHome_0073761c,
               s_http___nc_qzone_qq_com_cgi_bin_c_007375d4);
  puStack_38 = &LAB_00737132;
  iStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_3c;
  puStack_40 = (undefined4 *)0x1;
  uStack_48._4_4_ = local_68;
  uStack_48._0_4_ = (code *)0x737128;
  puStack_34 = local_64 + 0x60;
  FUN_006ebda4(local_8,CONCAT22(extraout_var,0x97),local_64);
  uVar10 = 1;
  *in_FS_OFFSET = (int)uStack_48._4_4_;
  iStack_3c = 0x737152;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCJZHome_0073761c,
               s_http___nc_qzone_qq_com_cgi_bin_c_00737630);
  iStack_3c = 1;
  puStack_40 = &local_c;
  uStack_48 = (double)CONCAT44(0x737167,(code *)uStack_48);
  FUN_006ebda4(local_8,CONCAT22(extraout_var_00,0x97),local_64);
  uStack_48 = (double)CONCAT44(0x737172,(code *)uStack_48);
  FUN_00405b74(&local_6c,local_c);
  uStack_48 = (double)CONCAT44(0x73717d,(code *)uStack_48);
  FUN_005e5b04(local_6c,local_64 + 0x54);
  uStack_48 = (double)CONCAT44(0x73718d,(code *)uStack_48);
  (**(code **)(*unaff_EBX + 0x4c))(unaff_EBX,u_ecode_00737670,&local_70);
  uStack_48._4_4_ = (undefined1 *)0x73719a;
  FUN_00405cb0(local_70,&DAT_00737680);
  if ((bool)uVar10) {
    uStack_48 = (double)CONCAT44(0x7371b0,(code *)uStack_48);
    (**(code **)(*unaff_EBX + 0x24))(unaff_EBX,u_recommend_00737688,&local_74);
    if (local_74 != 0) {
      uStack_48._4_4_ = (undefined1 *)0x7371ce;
      cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoJoinFamily_007376a0);
      if (cVar2 == '\0') {
        *in_FS_OFFSET = (int)puStack_40;
      }
      else {
        *(undefined4 *)(local_8 + 0x5c0) = 0;
        uStack_48._4_4_ = (undefined1 *)0x7371f2;
        FUN_00738d3c(local_8);
        if (*(int *)(local_8 + 0x5c0) < 5) {
          uStack_48._4_4_ = (undefined1 *)0x73720f;
          iVar8 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_recommend_00737688);
          iVar8 = *(int *)(iVar8 + 8);
          if (-1 < iVar8 + -1) {
            iVar9 = 0;
            do {
              uStack_48 = (double)CONCAT44(0x73722b,(code *)uStack_48);
              uVar3 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_recommend_00737688);
              uStack_48 = (double)CONCAT44(0x737235,(code *)uStack_48);
              FUN_005ecadc(uVar3,iVar9,&local_78);
              uStack_48 = (double)CONCAT44(0x737242,(code *)uStack_48);
              iVar4 = (**(code **)(*local_78 + 0x34))(local_78,&PTR_LAB_007376c4);
              uStack_48 = (double)CONCAT44(extraout_EDX - (uint)(iVar4 == 0),iVar4 + -1);
              local_50 = (double)CONCAT44(0x737256,(undefined4)local_50);
              uVar5 = FUN_004063fc(5,0);
              uStack_48._0_4_ = (code *)(uVar5 + 0x32);
              uStack_48._4_4_ = (undefined1 *)(extraout_EDX_00 + (uint)(0xffffffcd < uVar5));
              local_50 = (double)CONCAT44(0x73726b,(undefined4)local_50);
              uVar3 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_recommend_00737688);
              local_50 = (double)CONCAT44(0x737275,(undefined4)local_50);
              FUN_005ecadc(uVar3,iVar9,&local_7c);
              local_50 = (double)CONCAT44(0x737282,(undefined4)local_50);
              pcVar6 = (code *)(**(code **)(*local_7c + 0x34))(local_7c,u_memNum_007376d0);
              if ((undefined1 *)extraout_EDX_01 == uStack_48._4_4_) {
                if (pcVar6 < (code *)uStack_48) {
LAB_0073729d:
                  uStack_48 = (double)CONCAT44(0x7372aa,(code *)uStack_48);
                  uVar3 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_recommend_00737688);
                  uStack_48 = (double)CONCAT44(0x7372b7,(code *)uStack_48);
                  FUN_005ecadc(uVar3,iVar9,&local_88);
                  uStack_48 = (double)CONCAT44(0x7372ca,(code *)uStack_48);
                  (**(code **)(*local_88 + 0x4c))(local_88,u_name_007376e4,&local_84);
                  uStack_48 = (double)CONCAT44(0x7372d5,(code *)uStack_48);
                  FUN_00405564(&local_80,local_84);
                  uStack_48._0_4_ = (code *)0x7372e6;
                  uStack_48._4_4_ = (undefined1 *)local_80;
                  uVar3 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_recommend_00737688);
                  uStack_48._0_4_ = (code *)0x7372f3;
                  FUN_005ecadc(uVar3,iVar9,&local_8c);
                  uStack_48._0_4_ = (code *)0x737303;
                  uVar7 = (**(code **)(*local_8c + 0x34))(local_8c,u_family_id_007376f4);
                  uVar3 = uStack_48._4_4_;
                  uStack_48._4_4_ = (undefined1 *)0x73730e;
                  cVar2 = FUN_0073885c(local_8,uVar7,uVar3);
                  if (cVar2 != '\0') {
                    *in_FS_OFFSET = (int)puStack_40;
                    goto LAB_00737542;
                  }
                }
              }
              else if (extraout_EDX_01 < (int)uStack_48._4_4_) goto LAB_0073729d;
              iVar9 = iVar9 + 1;
              iVar8 = iVar8 + -1;
            } while (iVar8 != 0);
          }
        }
        if (*(int *)(local_8 + 0x5dc) < 0xb) {
          uStack_48._4_4_ = (undefined1 *)local_8;
          uStack_48._0_4_ = FUN_00737094;
          local_50 = (double)CONCAT44(local_8,&LAB_00739e2c);
          local_54 = 0x737353;
          FUN_00582f0c(*(undefined4 *)PTR_DAT_007874d8,0);
        }
        *in_FS_OFFSET = (int)puStack_40;
      }
      goto LAB_00737542;
    }
    uStack_48 = (double)CONCAT44(0x73736d,(code *)uStack_48);
    uVar3 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_family_shop_lv_0073770c);
    *(undefined4 *)(local_8 + 0x5c8) = uVar3;
    switch(uVar3) {
    default:
      *(undefined4 *)(local_8 + 0x5cc) = 3;
      break;
    case 1:
      *(undefined4 *)(local_8 + 0x5cc) = 3;
      break;
    case 2:
      *(undefined4 *)(local_8 + 0x5cc) = 5;
      break;
    case 3:
      *(undefined4 *)(local_8 + 0x5cc) = 8;
      break;
    case 4:
      *(undefined4 *)(local_8 + 0x5cc) = 0xc;
      break;
    case 5:
      *(undefined4 *)(local_8 + 0x5cc) = 0x10;
      break;
    case 6:
      *(undefined4 *)(local_8 + 0x5cc) = 0x14;
    }
    uStack_48 = (double)CONCAT44(0x737414,(code *)uStack_48);
    uVar3 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_family_lv_00737730);
    *(undefined4 *)(local_8 + 0x5c4) = uVar3;
    uStack_48 = (double)CONCAT44(0x73742a,(code *)uStack_48);
    uVar3 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,&PTR_DAT_00737748);
    *(undefined4 *)(local_8 + 0x5d0) = uVar3;
    uStack_48 = (double)CONCAT44(0x737440,(code *)uStack_48);
    uVar3 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_family_curr_num_00737760);
    *(undefined4 *)(local_8 + 0x5d4) = uVar3;
    *(int *)(local_8 + 0x5d8) = (*(int *)(local_8 + 0x5c4) + -1) * 5 + 0x32;
    if (*(int *)(local_8 + 0x5d0) < 4) {
      uStack_48 = (double)CONCAT44(0x737482,(code *)uStack_48);
      cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoOutFamily_00737784);
      if (cVar2 != '\0') {
        uStack_48 = (double)CONCAT44(0x73748e,(code *)uStack_48);
        FUN_00739894(local_8);
      }
      uStack_48 = (double)CONCAT44(0x7374a2,(code *)uStack_48);
      cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoAcceptFamily_007377a4);
      if (cVar2 != '\0') {
        uStack_48 = (double)CONCAT44(0x7374ae,(code *)uStack_48);
        FUN_007393b0(local_8);
      }
    }
    uStack_48 = (double)CONCAT44(0x7374bb,(code *)uStack_48);
    uVar3 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_my_contribution_007377cc);
    *(undefined4 *)(local_8 + 0x5bc) = uVar3;
    uStack_48 = (double)CONCAT44(0x7374ce,(code *)uStack_48);
    FUN_006cee98(PTR_DAT_006cc754);
    uStack_48 = (double)in_ST0;
    local_50 = (double)CONCAT44(0x7374e2,(undefined4)local_50);
    uVar3 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_my_sign_ts_007377f0);
    local_50 = (double)CONCAT44(extraout_EDX_02,uVar3);
    local_54 = 0x7374ee;
    FUN_006cdb5c(PTR_DAT_006cc700);
    local_50 = (double)in_ST1;
    local_54 = 0x7374fa;
    cVar2 = FUN_004ad3b4();
    if (cVar2 == '\0') {
      uStack_48 = (double)CONCAT44(0x737506,(code *)uStack_48);
      FUN_00737808(local_8);
    }
    uStack_48 = (double)CONCAT44(0x73750e,(code *)uStack_48);
    FUN_00737c9c(local_8);
    uStack_48 = (double)CONCAT44(0x737516,(code *)uStack_48);
    FUN_007381d4(local_8);
    uStack_48 = (double)CONCAT44(0x73751e,(code *)uStack_48);
    FUN_00739ffc(local_8);
    uStack_48._4_4_ = (undefined1 *)0x737526;
    FUN_0072eb28(local_8);
  }
  puVar1 = puStack_38;
  *in_FS_OFFSET = (int)puStack_40;
  puStack_38 = (undefined1 *)0x737542;
  FUN_00407300(local_64 + 0x54,puStack_40,puVar1);
LAB_00737542:
  *in_FS_OFFSET = (int)puStack_34;
  puStack_2c = &LAB_007375c3;
  iStack_30 = 0x737565;
  FUN_00405f54(&local_8c,PTR_DAT_005e53f8,2);
  iStack_30 = 0x73756d;
  FUN_004059e8(&local_84);
  iStack_30 = 0x737575;
  FUN_004052dc(&local_80);
  iStack_30 = 0x737588;
  FUN_00405f54(&local_7c,PTR_DAT_005e53f8,3);
  iStack_30 = 0x737595;
  FUN_00405a00(&local_70,2);
  iStack_30 = 0x73759d;
  FUN_004052dc(local_68);
  iStack_30 = 0x7375ab;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  iStack_30 = 0x7375b3;
  FUN_00407300(local_64 + 0x54);
  iStack_30 = 0x7375bb;
  FUN_004052dc(&local_c);
  return;
}

