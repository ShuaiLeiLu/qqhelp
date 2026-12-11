// rea decompile_all
// name: FUN_0073ea30
// address: 0x73ea30
// body: available
// range: 0x73ea30-0x73ea88 inclusive
// range: 0x73eb14-0x73ee37 inclusive
// range: 0x73ef4d-0x73f109 inclusive
// range: 0x73f114-0x73f17f inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x73ea60 (push 0x73f180 followed by fs-segment stack chaining); handler 0x73f180 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x73ea6e (push 0x73f10a followed by fs-segment stack chaining); handler 0x73f10a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0073ea30(int param_1,uint param_2)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  undefined2 extraout_var;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar6;
  int local_98;
  undefined1 local_94;
  undefined4 local_90;
  undefined1 local_8c;
  undefined4 local_88;
  int *local_84;
  uint local_80;
  int *local_7c;
  undefined4 *local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 uStack_4c;
  undefined *puStack_48;
  uint local_44;
  undefined *local_40;
  undefined4 *puStack_3c;
  undefined4 *puStack_38;
  undefined4 uStack_34;
  undefined1 *local_30;
  undefined1 *puStack_2c;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  int local_10;
  int *local_c;
  undefined4 local_8;
  
  local_10 = 0x12;
  do {
    local_8 = 0;
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  puStack_20 = (undefined1 *)0x73ea55;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_24 = &LAB_0073f180;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  local_30 = &LAB_0073f10a;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  switch(param_2) {
  default:
    *in_FS_OFFSET = uStack_34;
    puStack_2c = local_64 + 0x60;
    puStack_20 = local_64 + 0x60;
    goto LAB_0073f11c;
  case 1:
  case 2:
  case 3:
    puStack_38 = (undefined4 *)0x73eb28;
    puStack_2c = local_64 + 0x60;
    puStack_20 = local_64 + 0x60;
    cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_QTExchange_CJLJ_0073f194);
    if (cVar2 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_0073f11c;
    }
    break;
  case 4:
  case 5:
  case 6:
    puStack_38 = (undefined4 *)0x73eb51;
    puStack_2c = local_64 + 0x60;
    puStack_20 = local_64 + 0x60;
    cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_QTExchange_ZJLJ_0073f1b8);
    if (cVar2 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_0073f11c;
    }
    break;
  case 7:
  case 8:
  case 9:
    puStack_38 = (undefined4 *)0x73eb7a;
    puStack_2c = local_64 + 0x60;
    puStack_20 = local_64 + 0x60;
    cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_QTExchange_GJLJ_0073f1dc);
    if (cVar2 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_0073f11c;
    }
    break;
  case 10:
  case 0xb:
  case 0xc:
    puStack_38 = (undefined4 *)0x73eba3;
    puStack_2c = local_64 + 0x60;
    puStack_20 = local_64 + 0x60;
    cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_QTExchange_TJLJ_0073f200);
    if (cVar2 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_0073f11c;
    }
    break;
  case 0xd:
  case 0x12:
    puStack_38 = (undefined4 *)0x73ebcc;
    puStack_2c = local_64 + 0x60;
    puStack_20 = local_64 + 0x60;
    cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_QTExchange_DYSP_0073f224);
    if (cVar2 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_0073f11c;
    }
    break;
  case 0xe:
  case 0x13:
    puStack_38 = (undefined4 *)0x73ebf5;
    puStack_2c = local_64 + 0x60;
    puStack_20 = local_64 + 0x60;
    cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_QTExchange_JSSP_0073f248);
    if (cVar2 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_0073f11c;
    }
    break;
  case 0xf:
  case 0x14:
    puStack_38 = (undefined4 *)0x73ec1e;
    puStack_2c = local_64 + 0x60;
    puStack_20 = local_64 + 0x60;
    cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_QTExchange_TSSP_0073f26c);
    if (cVar2 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_0073f11c;
    }
    break;
  case 0x10:
  case 0x15:
    puStack_38 = (undefined4 *)0x73ec47;
    puStack_2c = local_64 + 0x60;
    puStack_20 = local_64 + 0x60;
    cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_QTExchange_JNSP_0073f290);
    if (cVar2 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_0073f11c;
    }
    break;
  case 0x11:
  case 0x16:
    puStack_38 = (undefined4 *)0x73ec70;
    puStack_2c = local_64 + 0x60;
    puStack_20 = local_64 + 0x60;
    cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_QTExchange_LDSP_0073f2b4);
    if (cVar2 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_0073f11c;
    }
    break;
  case 0x17:
  case 0x2c:
  case 0x30:
    puStack_38 = (undefined4 *)0x73ec99;
    puStack_2c = local_64 + 0x60;
    puStack_20 = local_64 + 0x60;
    cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_QTExchange_HJS_0073f2d8);
    if (cVar2 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_0073f11c;
    }
    break;
  case 0x18:
  case 0x2d:
  case 0x31:
    puStack_38 = (undefined4 *)0x73ecc2;
    puStack_2c = local_64 + 0x60;
    puStack_20 = local_64 + 0x60;
    cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_QTExchange_LJS_0073f2fc);
    if (cVar2 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_0073f11c;
    }
    break;
  case 0x19:
  case 0x2e:
  case 0x32:
    puStack_38 = (undefined4 *)0x73eceb;
    puStack_2c = local_64 + 0x60;
    puStack_20 = local_64 + 0x60;
    cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_QTExchange_LVJS_0073f320);
    if (cVar2 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_0073f11c;
    }
    break;
  case 0x1a:
  case 0x2f:
  case 0x33:
    puStack_38 = (undefined4 *)0x73ed14;
    puStack_2c = local_64 + 0x60;
    puStack_20 = local_64 + 0x60;
    cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_QTExchange_HUJS_0073f344);
    if (cVar2 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_0073f11c;
    }
    break;
  case 0x1b:
  case 0x1e:
  case 0x21:
    puStack_38 = (undefined4 *)0x73edb8;
    puStack_2c = local_64 + 0x60;
    puStack_20 = local_64 + 0x60;
    cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_QTExchange_White_0073f3d4);
    if (cVar2 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_0073f11c;
    }
    break;
  case 0x1c:
  case 0x1f:
  case 0x22:
    puStack_38 = (undefined4 *)0x73eddd;
    puStack_2c = local_64 + 0x60;
    puStack_20 = local_64 + 0x60;
    cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_QTExchange_Red_0073f3fc);
    if (cVar2 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_0073f11c;
    }
    break;
  case 0x1d:
  case 0x20:
  case 0x23:
    puStack_38 = (undefined4 *)0x73ee02;
    puStack_2c = local_64 + 0x60;
    puStack_20 = local_64 + 0x60;
    cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_QTExchange_Yellow_0073f420);
    if (cVar2 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_0073f11c;
    }
    break;
  case 0x34:
  case 0x35:
  case 0x36:
    puStack_38 = (undefined4 *)0x73ed3d;
    puStack_2c = local_64 + 0x60;
    puStack_20 = local_64 + 0x60;
    cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_QTExchange_3se_0073f368);
    if (cVar2 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_0073f11c;
    }
    break;
  case 0x37:
  case 0x38:
  case 0x39:
    puStack_38 = (undefined4 *)0x73ed66;
    puStack_2c = local_64 + 0x60;
    puStack_20 = local_64 + 0x60;
    cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_QTExchange_7se_0073f38c);
    if (cVar2 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_0073f11c;
    }
    break;
  case 0x3a:
    puStack_38 = (undefined4 *)0x73ed8f;
    puStack_2c = local_64 + 0x60;
    puStack_20 = local_64 + 0x60;
    cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_QTExchange_GZJK_0073f3b0);
    if (cVar2 == '\0') {
      *in_FS_OFFSET = uStack_34;
      goto LAB_0073f11c;
    }
  }
  if (param_2 < 0x3b) {
                    /* WARNING: Could not emulate address calculation at 0x0073ee2b */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(&DAT_0073ee73 + CONCAT31((int3)(param_2 >> 8),(&DAT_0073ee38)[param_2]) * 4))();
    return;
  }
  uVar6 = *(int *)(param_1 + 700) == 0x7fffffff;
  if (*(int *)(param_1 + 700) < 0x7fffffff) {
    *in_FS_OFFSET = uStack_34;
  }
  else {
    local_5c = 0;
    local_58 = 0;
    local_54 = 0;
    local_50 = 0;
    local_40 = (undefined *)((int)param_2 >> 0x1f);
    puStack_38 = (undefined4 *)0x73efa7;
    local_44 = param_2;
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCQTShopBuy_0073f488,
                 s_http___nc_qzone_qq_com_cgi_bin_e_0073f44c);
    puStack_38 = (undefined4 *)0x1;
    puStack_3c = &local_8;
    local_40 = (undefined *)0x73efbb;
    FUN_006ebda4(param_1,CONCAT22(extraout_var,0x6d),local_64);
    local_40 = (undefined *)0x73efc6;
    FUN_00405b74(&local_68,local_8);
    local_40 = (undefined *)0x73efd1;
    FUN_005e5b04(local_68,&local_c);
    local_40 = (undefined *)0x73efe1;
    (**(code **)(*local_c + 0x4c))(local_c,u_ecode_0073f498,&local_6c);
    puStack_38 = (undefined4 *)0x73efee;
    FUN_00405cb0(local_6c,&DAT_0073f4a8);
    if ((bool)uVar6) {
      puStack_38 = (undefined4 *)0x73effe;
      FUN_0073e0bc(param_1,local_c);
      *(int *)(param_1 + 700) = *(int *)(param_1 + 700) + -0x7fffffff;
      puStack_38 = (undefined4 *)0x73f014;
      iVar3 = (**(code **)(*local_c + 0x5c))(local_c,&PTR_DAT_0073f4b0);
      iVar3 = *(int *)(iVar3 + 8);
      if (-1 < iVar3 + -1) {
        iVar5 = 0;
        do {
          puStack_38 = (undefined4 *)0x73f02e;
          FUN_00405b74(&local_74,local_10);
          puStack_38 = (undefined4 *)local_74;
          puStack_3c = (undefined4 *)0x73f03e;
          uVar4 = (**(code **)(*local_c + 0x5c))(local_c,&PTR_DAT_0073f4b0);
          puStack_3c = (undefined4 *)0x73f048;
          FUN_005ecadc(uVar4,iVar5,&local_7c);
          puStack_3c = (undefined4 *)0x73f058;
          (**(code **)(*local_7c + 0x4c))(local_7c,u_name_0073f4bc,&local_78);
          puStack_3c = local_78;
          local_40 = &DAT_0073f4cc;
          local_44 = 0x73f06d;
          uVar4 = (**(code **)(*local_c + 0x5c))(local_c,&PTR_DAT_0073f4b0);
          local_44 = 0x73f077;
          FUN_005ecadc(uVar4,iVar5,&local_84);
          local_44 = 0x73f087;
          (**(code **)(*local_84 + 0x4c))(local_84,&DAT_0073f4d4,&local_80);
          local_44 = local_80;
          puStack_48 = &DAT_0073f4e0;
          uStack_4c = 0x73f09c;
          FUN_00405c68(&local_70,5);
          puStack_38 = (undefined4 *)0x73f0a7;
          FUN_00405564(&local_10,local_70);
          iVar5 = iVar5 + 1;
          iVar3 = iVar3 + -1;
        } while (iVar3 != 0);
      }
      puStack_38 = &local_88;
      local_98 = local_10;
      local_94 = 0xb;
      local_8c = 0;
      puStack_3c = (undefined4 *)0x73f0eb;
      local_90 = 0x7fffffff;
      FUN_0040e878(&LAB_0073f4ec,&local_98,1);
      puStack_38 = (undefined4 *)0x73f100;
      FUN_006d28f8(PTR_DAT_006cc754,local_88,0xff0000);
    }
    puVar1 = puStack_2c;
    *in_FS_OFFSET = uStack_34;
    puStack_2c = (undefined1 *)0x73f11c;
    FUN_00407300(&local_c,uStack_34,puVar1);
  }
LAB_0073f11c:
  puVar1 = puStack_20;
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_0073f187;
  puStack_24 = (undefined1 *)0x73f134;
  FUN_004052dc(&local_88,uStack_28,puVar1);
  puStack_24 = (undefined1 *)0x73f13c;
  FUN_00407300(&local_84);
  puStack_24 = (undefined1 *)0x73f144;
  FUN_004059e8(&local_80);
  puStack_24 = (undefined1 *)0x73f14c;
  FUN_00407300(&local_7c);
  puStack_24 = (undefined1 *)0x73f159;
  FUN_00405a00(&local_78,5);
  puStack_24 = (undefined1 *)0x73f167;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_24 = (undefined1 *)0x73f16f;
  FUN_004052dc(&local_10);
  puStack_24 = (undefined1 *)0x73f177;
  FUN_00407300(&local_c);
  puStack_24 = (undefined1 *)0x73f17f;
  FUN_004052dc(&local_8);
  return;
}

