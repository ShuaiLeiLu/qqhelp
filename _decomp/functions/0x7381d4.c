// rea decompile_all
// name: FUN_007381d4
// address: 0x7381d4
// body: available
// range: 0x7381d4-0x73863c inclusive
// range: 0x738647-0x738710 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x738201 (push 0x738711 followed by fs-segment stack chaining); handler 0x738711 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x73820f (push 0x73863d followed by fs-segment stack chaining); handler 0x73863d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_007381d4(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  int iVar4;
  undefined2 extraout_var;
  int extraout_EDX;
  int extraout_EDX_00;
  int iVar5;
  int extraout_EDX_01;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar7;
  int *local_b4;
  undefined4 local_b0;
  undefined4 local_ac;
  int *local_a8;
  int *local_a4;
  int *local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  int *local_94;
  int *local_90;
  int *local_8c;
  undefined4 local_88;
  undefined4 local_84;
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
  undefined4 uStack_3c;
  undefined4 *puStack_38;
  int iStack_34;
  undefined4 uStack_30;
  undefined1 *local_2c;
  undefined1 *puStack_28;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  int *local_c;
  undefined4 local_8;
  
  iVar4 = 0x16;
  do {
    local_8 = 0;
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  puStack_1c = (undefined1 *)0x7381f6;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_20 = &LAB_00738711;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  local_2c = &LAB_0073863d;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  if ((*(char *)(param_1 + 0x140) != '\0') || (*(char *)(param_1 + 0x196) == '\0')) {
    *in_FS_OFFSET = uStack_30;
    puStack_28 = local_64 + 0x60;
    puStack_1c = local_64 + 0x60;
    goto LAB_0073864f;
  }
  iStack_34 = 0x738245;
  puStack_28 = local_64 + 0x60;
  puStack_1c = local_64 + 0x60;
  cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_JZExchange_00738728);
  uVar7 = cVar2 == '\0';
  if ((bool)uVar7) {
    *in_FS_OFFSET = uStack_30;
    goto LAB_0073864f;
  }
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  iStack_34 = 0x738288;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCJZShopList_00738798,
               s_http___nc_qzone_qq_com_cgi_bin_c_00738748);
  iStack_34 = 1;
  puStack_38 = &local_8;
  uStack_3c = 0x73829c;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0x9b),local_64);
  uStack_3c = 0x7382a7;
  FUN_00405b74(&local_68,local_8);
  uStack_3c = 0x7382b2;
  FUN_005e5b04(local_68,&local_c);
  uStack_3c = 0x7382c2;
  (**(code **)(*local_c + 0x4c))(local_c,u_ecode_007387ac,&local_6c);
  iStack_34 = 0x7382cf;
  FUN_00405cb0(local_6c,&DAT_007387bc);
  if ((bool)uVar7) {
    iStack_34 = 0x7382e2;
    puStack_38 = (undefined4 *)(**(code **)(*local_c + 0x34))(local_c,u_daily_shop_draw_007387c4);
    iVar4 = (int)*(undefined4 **)(param_1 + 0x5cc) >> 0x1f;
    iStack_34 = extraout_EDX;
    if (iVar4 == extraout_EDX) {
      if (puStack_38 < *(undefined4 **)(param_1 + 0x5cc)) {
LAB_00738306:
        iStack_34 = 0x738313;
        iVar4 = (**(code **)(*local_c + 0x5c))(local_c,u_conf_007387e8);
        iVar4 = *(int *)(iVar4 + 8);
        if (-1 < iVar4 + -1) {
          iVar6 = 0;
          do {
            iStack_34 = 0x738332;
            uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_conf_007387e8);
            iStack_34 = 0x73833c;
            FUN_005ecadc(uVar3,iVar6,&local_70);
            iStack_34 = 0x738347;
            puStack_38 = (undefined4 *)(**(code **)(*local_70 + 0x80))();
            iVar5 = (int)*(undefined4 **)(param_1 + 0x5bc) >> 0x1f;
            iStack_34 = extraout_EDX_00;
            if (iVar5 == extraout_EDX_00) {
              if (puStack_38 <= *(undefined4 **)(param_1 + 0x5bc)) {
LAB_0073836b:
                iStack_34 = 0x738378;
                uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_gifts_007387f8);
                iStack_34 = 0x738382;
                FUN_005ecadc(uVar3,iVar6,&local_74);
                iStack_34 = 0x73838f;
                iVar5 = (**(code **)(*local_74 + 0x34))(local_74,u_type_00738808);
                if ((extraout_EDX_01 == 0) && (iVar5 == 0x25)) {
                  iStack_34 = 0x7383ae;
                  uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_gifts_007387f8);
                  iStack_34 = 0x7383b8;
                  FUN_005ecadc(uVar3,iVar6,&local_78);
                  iStack_34 = 0x7383c5;
                  iVar5 = (**(code **)(*local_78 + 0x34))(local_78,&DAT_00738818);
                  if (iVar5 == 0x112) {
                    iStack_34 = 0x7383f3;
                    iVar5 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),
                                       u_JZExchangeCmb_00738824);
                    if ((iVar5 == 0) || (iVar5 == 3)) {
                      iStack_34 = 0x73840d;
                      uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_gifts_007387f8);
                      iStack_34 = 0x738417;
                      FUN_005ecadc(uVar3,iVar6,&local_7c);
                      iStack_34 = 0x738424;
                      iStack_34 = (**(code **)(*local_7c + 0x34))(local_7c,&DAT_00738844);
                      puStack_38 = (undefined4 *)0x738432;
                      uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_conf_007387e8);
                      puStack_38 = (undefined4 *)0x73843c;
                      FUN_005ecadc(uVar3,iVar6,&local_80);
                      puStack_38 = (undefined4 *)0x738447;
                      puStack_38 = (undefined4 *)(**(code **)(*local_80 + 0x80))();
                      uStack_3c = 0x738455;
                      uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_gifts_007387f8);
                      uStack_3c = 0x738462;
                      FUN_005ecadc(uVar3,iVar6,&local_8c);
                      uStack_3c = 0x738478;
                      (**(code **)(*local_8c + 0x4c))(local_8c,u_name_00738850,&local_88);
                      iStack_34 = 0x738486;
                      FUN_00405564(&local_84,local_88);
                      iStack_34 = 0x738493;
                      FUN_00737f78(param_1,iVar6 + 1,local_84);
                    }
                  }
                  else if (iVar5 == 0x113) {
                    iStack_34 = 0x7384ac;
                    iVar5 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),
                                       u_JZExchangeCmb_00738824);
                    if ((iVar5 == 1) || (iVar5 == 4)) {
                      iStack_34 = 0x7384c7;
                      uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_gifts_007387f8);
                      iStack_34 = 0x7384d4;
                      FUN_005ecadc(uVar3,iVar6,&local_90);
                      iStack_34 = 0x7384e4;
                      iStack_34 = (**(code **)(*local_90 + 0x34))(local_90,&DAT_00738844);
                      puStack_38 = (undefined4 *)0x7384f2;
                      uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_conf_007387e8);
                      puStack_38 = (undefined4 *)0x7384ff;
                      FUN_005ecadc(uVar3,iVar6,&local_94);
                      puStack_38 = (undefined4 *)0x73850d;
                      puStack_38 = (undefined4 *)(**(code **)(*local_94 + 0x80))();
                      uStack_3c = 0x73851b;
                      uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_gifts_007387f8);
                      uStack_3c = 0x738528;
                      FUN_005ecadc(uVar3,iVar6,&local_a0);
                      uStack_3c = 0x73853e;
                      (**(code **)(*local_a0 + 0x4c))(local_a0,u_name_00738850,&local_9c);
                      iStack_34 = 0x73854f;
                      FUN_00405564(&local_98,local_9c);
                      iStack_34 = 0x73855f;
                      FUN_00737f78(param_1,iVar6 + 1,local_98);
                    }
                  }
                  else if (iVar5 == 0x114) {
                    iStack_34 = 0x738578;
                    iVar5 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),
                                       u_JZExchangeCmb_00738824);
                    if (iVar5 - 2U < 3) {
                      iStack_34 = 0x738591;
                      uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_gifts_007387f8);
                      iStack_34 = 0x73859e;
                      FUN_005ecadc(uVar3,iVar6,&local_a4);
                      iStack_34 = 0x7385ae;
                      iStack_34 = (**(code **)(*local_a4 + 0x34))(local_a4,&DAT_00738844);
                      puStack_38 = (undefined4 *)0x7385bc;
                      uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_conf_007387e8);
                      puStack_38 = (undefined4 *)0x7385c9;
                      FUN_005ecadc(uVar3,iVar6,&local_a8);
                      puStack_38 = (undefined4 *)0x7385d7;
                      puStack_38 = (undefined4 *)(**(code **)(*local_a8 + 0x80))();
                      uStack_3c = 0x7385e5;
                      uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_gifts_007387f8);
                      uStack_3c = 0x7385f2;
                      FUN_005ecadc(uVar3,iVar6,&local_b4);
                      uStack_3c = 0x738608;
                      (**(code **)(*local_b4 + 0x4c))(local_b4,u_name_00738850,&local_b0);
                      iStack_34 = 0x738619;
                      FUN_00405564(&local_ac,local_b0);
                      iStack_34 = 0x738629;
                      FUN_00737f78(param_1,iVar6 + 1,local_ac);
                    }
                  }
                }
              }
            }
            else if (extraout_EDX_00 <= iVar5) goto LAB_0073836b;
            iVar6 = iVar6 + 1;
            iVar4 = iVar4 + -1;
          } while (iVar4 != 0);
        }
      }
    }
    else if (extraout_EDX < iVar4) goto LAB_00738306;
  }
  puVar1 = puStack_28;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = (undefined1 *)0x73864f;
  FUN_00407300(&local_c,uStack_30,puVar1);
LAB_0073864f:
  puVar1 = puStack_1c;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_0073871b;
  puStack_20 = (undefined1 *)0x738667;
  FUN_00407300(&local_b4,uStack_24,puVar1);
  puStack_20 = (undefined1 *)0x738672;
  FUN_004059e8(&local_b0);
  puStack_20 = (undefined1 *)0x73867d;
  FUN_004052dc(&local_ac);
  puStack_20 = (undefined1 *)0x738693;
  FUN_00405f54(&local_a8,PTR_DAT_005e53f8,3);
  puStack_20 = (undefined1 *)0x73869e;
  FUN_004059e8(&local_9c);
  puStack_20 = (undefined1 *)0x7386a9;
  FUN_004052dc(&local_98);
  puStack_20 = (undefined1 *)0x7386bf;
  FUN_00405f54(&local_94,PTR_DAT_005e53f8,3);
  puStack_20 = (undefined1 *)0x7386ca;
  FUN_004059e8(&local_88);
  puStack_20 = (undefined1 *)0x7386d2;
  FUN_004052dc(&local_84);
  puStack_20 = (undefined1 *)0x7386e5;
  FUN_00405f54(&local_80,PTR_DAT_005e53f8,5);
  puStack_20 = (undefined1 *)0x7386f2;
  FUN_00405a00(&local_6c,2);
  puStack_20 = (undefined1 *)0x738700;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_20 = (undefined1 *)0x738708;
  FUN_00407300(&local_c);
  puStack_20 = (undefined1 *)0x738710;
  FUN_004052dc(&local_8);
  return;
}

