// rea decompile_all
// name: FUN_0071965c
// address: 0x71965c
// body: available
// range: 0x71965c-0x719b74 inclusive
// range: 0x719b7f-0x719bd8 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x71968b (push 0x719bd9 followed by fs-segment stack chaining); handler 0x719bd9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x719699 (push 0x719b75 followed by fs-segment stack chaining); handler 0x719b75 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0071965c(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  undefined2 extraout_var;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int iVar6;
  int *in_FS_OFFSET;
  undefined1 uVar7;
  float10 in_ST0;
  float10 in_ST1;
  undefined4 local_a8;
  int *local_a4;
  int *local_a0;
  int *local_9c;
  int *local_98;
  int *local_94;
  int *local_90;
  int *local_8c;
  int *local_88;
  int *local_84;
  int *local_80;
  int *local_7c;
  int *local_78;
  int *local_74;
  int *local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 uStack_48;
  uint uStack_44;
  undefined1 *puStack_40;
  undefined4 *puStack_3c;
  undefined4 uStack_38;
  int iStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_10 = (int *)0x14;
  do {
    local_10 = (int *)((int)local_10 + -1);
  } while (local_10 != (int *)0x0);
  puStack_20 = (undefined1 *)0x719680;
  local_8 = param_1;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_24 = &LAB_00719bd9;
  puStack_28 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_28;
  uVar7 = 1;
  puStack_30 = &LAB_00719b75;
  iStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_34;
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  uStack_38 = 0x7196ce;
  puStack_2c = local_64 + 0x60;
  puStack_20 = local_64 + 0x60;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCFishPiece_00719c30,
               s_http___nc_qzone_qq_com_cgi_bin_c_00719bf0);
  uStack_38 = 1;
  puStack_3c = &local_c;
  puStack_40 = (undefined1 *)0x7196e3;
  FUN_006ebda4(local_8,CONCAT22(extraout_var,0xc5),local_64);
  puStack_40 = (undefined1 *)0x7196ee;
  FUN_00405b74(&local_68,local_c);
  puStack_40 = (undefined1 *)0x7196f9;
  FUN_005e5b04(local_68,&local_10);
  puStack_40 = (undefined1 *)0x719709;
  (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_00719c40,&local_6c);
  puStack_40 = (undefined1 *)0x719716;
  FUN_00405cb0(local_6c,&DAT_00719c50);
  if ((bool)uVar7) {
    puStack_40 = (undefined1 *)0x719729;
    uStack_44 = (**(code **)(*local_10 + 0x34))(local_10,u_free_stamp_00719c58);
    uStack_48 = 0x719735;
    FUN_006cdb5c(PTR_DAT_006cc700);
    *(double *)(local_8 + 0x5e0) = (double)in_ST0;
    puStack_40 = (undefined1 *)0x71974c;
    iVar3 = (**(code **)(*local_10 + 0x34))(local_10,u_free_times_00719c74);
    *(int *)(local_8 + 0x5e8) = 5 - iVar3;
    if (0 < *(int *)(local_8 + 0x5e8)) {
      puStack_40 = (undefined1 *)0x719772;
      FUN_006cee98(PTR_DAT_006cc754);
      if ((float10)*(double *)(local_8 + 0x5e0) < in_ST1) {
        puStack_40 = (undefined1 *)0x719788;
        FUN_00718504(local_8);
      }
    }
    puStack_40 = (undefined1 *)0x71979c;
    cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),&PTR_LAB_0075003f_2_00719c90);
    if (cVar2 != '\0') {
      puStack_40 = (undefined1 *)0x7197b1;
      iVar3 = (**(code **)(*local_10 + 0x5c))(local_10,u_list_00719cbc);
      iVar3 = *(int *)(iVar3 + 8);
      uVar7 = iVar3 == 1;
      if (-1 < iVar3 + -1) {
        iVar6 = 0;
        do {
          puStack_40 = (undefined1 *)0x7197cd;
          uVar4 = (**(code **)(*local_10 + 0x5c))(local_10,u_list_00719cbc);
          puStack_40 = (undefined1 *)0x7197d7;
          FUN_005ecadc(uVar4,iVar6,&local_70);
          puStack_40 = (undefined1 *)0x7197e4;
          iVar5 = (**(code **)(*local_70 + 0x34))(local_70,u_exnum_00719ccc);
          if ((extraout_EDX == 0) && (iVar5 == 0)) {
            puStack_40 = (undefined1 *)0x719803;
            uVar4 = (**(code **)(*local_10 + 0x5c))(local_10,u_list_00719cbc);
            puStack_40 = (undefined1 *)0x71980d;
            FUN_005ecadc(uVar4,iVar6,&local_74);
            puStack_40 = (undefined1 *)0x71981a;
            uStack_44 = (**(code **)(*local_74 + 0x34))(local_74,&DAT_00719cdc);
            iVar5 = (int)*(uint *)(local_8 + 0x9c) >> 0x1f;
            if (iVar5 == extraout_EDX_00) {
              if (uStack_44 <= *(uint *)(local_8 + 0x9c)) {
LAB_00719841:
                puStack_40 = (undefined1 *)0x71984e;
                uVar4 = (**(code **)(*local_10 + 0x5c))(local_10,u_list_00719cbc);
                puStack_40 = (undefined1 *)0x719858;
                FUN_005ecadc(uVar4,iVar6,&local_78);
                puStack_40 = (undefined1 *)0x719865;
                iVar5 = (**(code **)(*local_78 + 0x34))(local_78,u_type_00719ce8);
                if (iVar5 == 0x25) {
                  puStack_40 = (undefined1 *)0x7199f8;
                  uVar4 = (**(code **)(*local_10 + 0x5c))(local_10,u_list_00719cbc);
                  puStack_40 = (undefined1 *)0x719a05;
                  FUN_005ecadc(uVar4,iVar6,&local_94);
                  puStack_40 = (undefined1 *)0x719a15;
                  iVar5 = (**(code **)(*local_94 + 0x34))(local_94,&DAT_00719d28);
                  if (iVar5 == 0x113) {
                    puStack_40 = (undefined1 *)0x719a3c;
                    iVar5 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),
                                       &PTR_LAB_0075003f_2_00719cf8);
                    if ((iVar5 == 1) || (iVar5 - 3U < 2)) {
                      puStack_40 = (undefined1 *)0x0;
                      uStack_44 = 0x719a5c;
                      uVar4 = (**(code **)(*local_10 + 0x5c))(local_10,u_list_00719cbc);
                      uStack_44 = 0x719a69;
                      FUN_005ecadc(uVar4,iVar6,&local_98);
                      uStack_44 = 0x719a79;
                      uStack_44 = (**(code **)(*local_98 + 0x34))(local_98,&DAT_00719d28);
                      uStack_48 = 0x719a87;
                      uVar4 = (**(code **)(*local_10 + 0x5c))(local_10,u_list_00719cbc);
                      uStack_48 = 0x719a94;
                      FUN_005ecadc(uVar4,iVar6,&local_9c);
                      uStack_48 = 0x719aa4;
                      uVar4 = (**(code **)(*local_9c + 0x34))(local_9c,u_index_00719d34);
                      puVar1 = puStack_40;
                      puStack_40 = (undefined1 *)0x719aaf;
                      FUN_00723938(local_8,uVar4,puVar1);
                    }
                  }
                  else if (iVar5 == 0x114) {
                    puStack_40 = (undefined1 *)0x719ac8;
                    iVar5 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),
                                       &PTR_LAB_0075003f_2_00719cf8);
                    if ((iVar5 == 0) || (iVar5 - 3U < 2)) {
                      puStack_40 = (undefined1 *)0x0;
                      uStack_44 = 0x719ae3;
                      uVar4 = (**(code **)(*local_10 + 0x5c))(local_10,u_list_00719cbc);
                      uStack_44 = 0x719af0;
                      FUN_005ecadc(uVar4,iVar6,&local_a0);
                      uStack_44 = 0x719b00;
                      uStack_44 = (**(code **)(*local_a0 + 0x34))(local_a0,&DAT_00719d28);
                      uStack_48 = 0x719b0e;
                      uVar4 = (**(code **)(*local_10 + 0x5c))(local_10,u_list_00719cbc);
                      uStack_48 = 0x719b1b;
                      FUN_005ecadc(uVar4,iVar6,&local_a4);
                      uStack_48 = 0x719b2b;
                      uVar4 = (**(code **)(*local_a4 + 0x34))(local_a4,u_index_00719d34);
                      puVar1 = puStack_40;
                      puStack_40 = (undefined1 *)0x719b36;
                      FUN_00723938(local_8,uVar4,puVar1);
                    }
                  }
                }
                else if (iVar5 == 0x59) {
                  puStack_40 = (undefined1 *)0x71988b;
                  iVar5 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),
                                     &PTR_LAB_0075003f_2_00719cf8);
                  if ((iVar5 == 2) || (iVar5 == 4)) {
                    uStack_44 = 0x7198a7;
                    puStack_40 = local_64 + 0x60;
                    uVar4 = (**(code **)(*local_10 + 0x5c))(local_10,u_list_00719cbc);
                    uStack_44 = 0x7198b1;
                    FUN_005ecadc(uVar4,iVar6,&local_7c);
                    uStack_44 = 0x7198be;
                    (**(code **)(*local_7c + 0x34))(local_7c,&DAT_00719d28);
                    uStack_44 = 0x7198c3;
                    cVar2 = FUN_007194c0();
                    if (cVar2 != '\0') {
                      puStack_40 = (undefined1 *)0x1;
                      uStack_44 = 0x7198db;
                      uVar4 = (**(code **)(*local_10 + 0x5c))(local_10,u_list_00719cbc);
                      uStack_44 = 0x7198e5;
                      FUN_005ecadc(uVar4,iVar6,&local_80);
                      uStack_44 = 0x7198f2;
                      uStack_44 = (**(code **)(*local_80 + 0x34))(local_80,&DAT_00719d28);
                      uStack_48 = 0x719900;
                      uVar4 = (**(code **)(*local_10 + 0x5c))(local_10,u_list_00719cbc);
                      uStack_48 = 0x71990a;
                      FUN_005ecadc(uVar4,iVar6,&local_84);
                      uStack_48 = 0x719917;
                      uVar4 = (**(code **)(*local_84 + 0x34))(local_84,u_index_00719d34);
                      puVar1 = puStack_40;
                      puStack_40 = (undefined1 *)0x719922;
                      FUN_00723938(local_8,uVar4,puVar1);
                    }
                  }
                  else {
                    puStack_40 = (undefined1 *)0x71993b;
                    iVar5 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),
                                       &PTR_LAB_0075003f_2_00719cf8);
                    if ((extraout_EDX_01 == 0) && (iVar5 == 5)) {
                      puStack_40 = (undefined1 *)0x71995a;
                      uVar4 = (**(code **)(*local_10 + 0x5c))(local_10,u_list_00719cbc);
                      puStack_40 = (undefined1 *)0x719967;
                      FUN_005ecadc(uVar4,iVar6,&local_88);
                      puStack_40 = (undefined1 *)0x719977;
                      (**(code **)(*local_88 + 0x34))(local_88,&DAT_00719d28);
                      puStack_40 = (undefined1 *)0x71997c;
                      cVar2 = FUN_007195fc();
                      if (cVar2 != '\0') {
                        puStack_40 = (undefined1 *)0x1;
                        uStack_44 = 0x719993;
                        uVar4 = (**(code **)(*local_10 + 0x5c))(local_10,u_list_00719cbc);
                        uStack_44 = 0x7199a0;
                        FUN_005ecadc(uVar4,iVar6,&local_8c);
                        uStack_44 = 0x7199b0;
                        uStack_44 = (**(code **)(*local_8c + 0x34))(local_8c,&DAT_00719d28);
                        uStack_48 = 0x7199be;
                        uVar4 = (**(code **)(*local_10 + 0x5c))(local_10,u_list_00719cbc);
                        uStack_48 = 0x7199cb;
                        FUN_005ecadc(uVar4,iVar6,&local_90);
                        uStack_48 = 0x7199db;
                        uVar4 = (**(code **)(*local_90 + 0x34))(local_90,u_index_00719d34);
                        puVar1 = puStack_40;
                        puStack_40 = (undefined1 *)0x7199e6;
                        FUN_00723938(local_8,uVar4,puVar1);
                      }
                    }
                  }
                }
              }
            }
            else if (extraout_EDX_00 <= iVar5) goto LAB_00719841;
          }
          iVar6 = iVar6 + 1;
          iVar3 = iVar3 + -1;
          uVar7 = iVar3 == 0;
        } while (!(bool)uVar7);
      }
      puStack_40 = (undefined1 *)0x719b51;
      (**(code **)(*local_10 + 0x4c))(local_10,&LAB_00719d44,&local_a8);
      puStack_40 = (undefined1 *)0x719b61;
      FUN_00405cb0(local_a8,&DAT_00719c50);
      if ((bool)uVar7) {
        puStack_40 = (undefined1 *)0x719b6b;
        FUN_00723c04(local_8);
      }
    }
  }
  puVar1 = puStack_28;
  *in_FS_OFFSET = (int)puStack_3c;
  *in_FS_OFFSET = (int)puStack_30;
  puStack_28 = &LAB_00719be0;
  puStack_2c = (undefined1 *)0x719b97;
  FUN_004059e8(&local_a8,puStack_30,puVar1);
  puStack_2c = (undefined1 *)0x719bad;
  FUN_00405f54(&local_a4,PTR_DAT_005e53f8,0xe);
  puStack_2c = (undefined1 *)0x719bba;
  FUN_00405a00(&local_6c,2);
  puStack_2c = (undefined1 *)0x719bc8;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_2c = (undefined1 *)0x719bd0;
  FUN_00407300(&local_10);
  puStack_2c = (undefined1 *)0x719bd8;
  FUN_004052dc(&local_c);
  return;
}

