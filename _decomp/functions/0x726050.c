// rea decompile_all
// name: FUN_00726050
// address: 0x726050
// body: available
// range: 0x726050-0x72624c inclusive
// range: 0x72626e-0x72678b inclusive
// range: 0x7267bd-0x72682b inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72607f (push 0x72682c followed by fs-segment stack chaining); handler 0x72682c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x726093 (push 0x7267ab followed by fs-segment stack chaining); handler 0x7267ab lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7260d2 (push 0x72678c followed by fs-segment stack chaining); handler 0x72678c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x726195 (push 0x72624d followed by fs-segment stack chaining); handler 0x72624d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00726050(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  int extraout_EDX;
  int *in_FS_OFFSET;
  undefined1 uVar8;
  int *local_98;
  undefined4 local_94;
  int *local_90;
  undefined4 local_8c;
  int local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [4];
  undefined4 uStack_60;
  undefined4 *local_5c;
  undefined4 local_58;
  int local_54;
  undefined1 *local_50;
  undefined1 *puStack_4c;
  code *pcStack_48;
  int local_44;
  int local_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  int iStack_34;
  undefined1 *local_30;
  undefined1 *puStack_2c;
  int iStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_10 = (int *)0x12;
  do {
    local_10 = (int *)((int)local_10 + -1);
  } while (local_10 != (int *)0x0);
  puStack_20 = (undefined1 *)0x726074;
  local_8 = param_1;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_24 = &LAB_0072682c;
  iStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_28;
  local_30 = &LAB_007267ab;
  iStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_34;
  uVar8 = *(char *)(local_8 + 0x30c) == '\0';
  if (!(bool)uVar8) {
    *in_FS_OFFSET = iStack_34;
    puStack_2c = local_64 + 0x60;
LAB_007267bd:
    *in_FS_OFFSET = iStack_28;
    puStack_20 = &LAB_00726833;
    puStack_24 = (undefined1 *)0x7267e0;
    FUN_00405f54(&local_98,PTR_DAT_005e53f8,3);
    puStack_24 = (undefined1 *)0x7267eb;
    FUN_004059e8(&local_8c);
    puStack_24 = (undefined1 *)0x7267f8;
    FUN_00405a00(&local_84,2);
    puStack_24 = (undefined1 *)0x726800;
    FUN_004052dc(&local_7c);
    puStack_24 = (undefined1 *)0x72680d;
    FUN_00405a00(&local_78,5);
    puStack_24 = (undefined1 *)0x72681b;
    FUN_00405f08(local_64,PTR_DAT_006cc4e0);
    puStack_24 = (undefined1 *)0x726823;
    FUN_00407300(&local_10);
    puStack_24 = (undefined1 *)0x72682b;
    FUN_004052dc(&local_c);
    return;
  }
  *(undefined1 *)(local_8 + 0x30c) = 1;
  puStack_38 = (undefined1 *)0x7260c5;
  puStack_2c = local_64 + 0x60;
  puStack_20 = local_64 + 0x60;
  FUN_00755684(local_8);
  puStack_3c = &LAB_0072678c;
  *in_FS_OFFSET = (int)&local_40;
  local_5c = (undefined4 *)0x0;
  local_58 = 0;
  local_54 = 0;
  local_50 = (undefined1 *)0x0;
  local_40 = 0;
  local_44 = 0x726119;
  puStack_38 = local_64 + 0x60;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCMPHome_00726884,
               s_http___nc_qzone_qq_com_cgi_bin_m_00726844);
  local_44 = 1;
  pcStack_48 = (code *)&local_c;
  puStack_4c = (undefined1 *)0x72612e;
  FUN_006ebda4(local_8,CONCAT22(extraout_var,0x70),local_64);
  puStack_4c = (undefined1 *)0x726139;
  FUN_00405b74(&local_68,local_c);
  puStack_4c = (undefined1 *)0x726144;
  FUN_005e5b04(local_68,&local_10);
  puStack_4c = (undefined1 *)0x726154;
  (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_00726894,&local_6c);
  puStack_4c = (undefined1 *)0x726161;
  FUN_00405cb0(local_6c,&DAT_007268a4);
  if ((bool)uVar8) {
    puStack_4c = (undefined1 *)0x726177;
    (**(code **)(*local_10 + 0x4c))(local_10,u_newData_007268ac,&local_70);
    puStack_4c = (undefined1 *)0x726184;
    FUN_00405cb0(local_70,&DAT_007268a4);
    if ((bool)uVar8) {
      uVar8 = 1;
      local_50 = &LAB_0072624d;
      local_54 = *in_FS_OFFSET;
      *in_FS_OFFSET = (int)&local_54;
      local_58 = 0x7261ae;
      puStack_4c = local_64 + 0x60;
      FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCMPHome_00726884,
                   s_http___nc_qzone_qq_com_cgi_bin_m_007268c4);
      local_58 = 1;
      local_5c = &local_c;
      uStack_60 = 0x7261c3;
      FUN_006ebda4(local_8,CONCAT22(extraout_var_00,0x70),local_64);
      uStack_60 = 0x7261ce;
      FUN_00405b74(&local_74,local_c);
      uStack_60 = 0x7261d9;
      FUN_005e5b04(local_74,&local_10);
      uStack_60 = 0x7261e9;
      (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_00726894,&local_78);
      uStack_60 = 0x7261f6;
      FUN_00405cb0(local_78,&DAT_007268a4);
      if ((bool)uVar8) {
        uStack_60 = 0x726208;
        (**(code **)(*local_10 + 0x4c))(local_10,&DAT_00726904,&local_84);
        uStack_60 = 0x726218;
        FUN_00405c00(&local_80,&DAT_00726910,local_84);
        uStack_60 = 0x726223;
        FUN_00405564(&local_7c,local_80);
        uStack_60 = 0x726235;
        FUN_006d28f8(PTR_DAT_006cc754,local_7c,0xff);
      }
      *in_FS_OFFSET = (int)local_5c;
      *(undefined1 *)(local_8 + 0x30c) = 0;
      return;
    }
    puStack_4c = (undefined1 *)0x72627b;
    uVar3 = (**(code **)(*local_10 + 0x34))(local_10,u_level_00726928);
    *(undefined4 *)(local_8 + 0x31c) = uVar3;
    puStack_4c = (undefined1 *)0x726298;
    cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPUpgradeLand_00726938);
    if (cVar2 != '\0') {
      puStack_4c = (undefined1 *)0x7262ad;
      uVar3 = (**(code **)(*local_10 + 0x34))(local_10,u_landlevel2_00726958);
      *(undefined4 *)(local_8 + 800) = uVar3;
      puStack_4c = (undefined1 *)0x7262c3;
      iVar4 = (**(code **)(*local_10 + 0x34))(local_10,u_vt2464_00726974);
      puStack_4c = (undefined1 *)0x7262d2;
      iVar5 = (**(code **)(*local_10 + 0x34))(local_10,u_vt2173_00726988);
      puStack_4c = (undefined1 *)0x7262e1;
      iVar6 = (**(code **)(*local_10 + 0x34))(local_10,u_vt2174_0072699c);
      iVar7 = *(int *)(local_8 + 800);
      if ((iVar7 < 0x24) || (0x35 < iVar7)) {
        iVar7 = *(int *)(local_8 + 800);
        if ((iVar7 < 0x12) || (0x23 < iVar7)) {
          if ((iVar7 < 0x12) && (*(int *)(&DAT_00786330 + iVar7 * 4) <= iVar4)) {
            puStack_4c = (undefined1 *)0x7263db;
            FUN_007280c8(local_8,2);
          }
        }
        else {
          local_88 = iVar5;
          if ((float)*(int *)(&DAT_007862e8 + (iVar7 + -0x12) * 4) / _DAT_007269ac <= (float)iVar5
              && *(int *)(&DAT_00786378 + (iVar7 + -0x12) * 4) <= iVar4) {
            puStack_4c = (undefined1 *)0x7263b9;
            FUN_007280c8(local_8,2);
          }
        }
      }
      else {
        local_88 = iVar6;
        if ((*(int *)(&DAT_007862e8 + (*(int *)(local_8 + 800) + -0x24) * 4) <= iVar5 &&
             *(int *)(&DAT_007863c0 + (iVar7 + -0x24) * 4) <= iVar4) &&
           ((float)*(int *)(&DAT_007862e8 + (*(int *)(local_8 + 800) + -0x24) * 4) / _DAT_007269ac
            <= (float)iVar6)) {
          puStack_4c = (undefined1 *)0x726363;
          FUN_007280c8(local_8,2);
        }
      }
    }
    puStack_4c = (undefined1 *)0x7263ef;
    cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPUpgradeLand_00726938);
    if (cVar2 != '\0') {
      puStack_4c = (undefined1 *)0x726404;
      uVar3 = (**(code **)(*local_10 + 0x34))(local_10,u_landlevel_007269b4);
      *(undefined4 *)(local_8 + 800) = uVar3;
      puStack_4c = (undefined1 *)0x72641a;
      iVar4 = (**(code **)(*local_10 + 0x34))(local_10,u_vt2464_00726974);
      puStack_4c = (undefined1 *)0x726429;
      iVar5 = (**(code **)(*local_10 + 0x34))(local_10,u_vt2173_00726988);
      puStack_4c = (undefined1 *)0x726438;
      iVar6 = (**(code **)(*local_10 + 0x34))(local_10,u_vt2174_0072699c);
      iVar7 = *(int *)(local_8 + 800);
      if ((iVar7 < 0x24) || (0x35 < iVar7)) {
        iVar7 = *(int *)(local_8 + 800);
        if ((iVar7 < 0x12) || (0x23 < iVar7)) {
          if ((iVar7 < 0x12) && (*(int *)(&DAT_00786330 + iVar7 * 4) <= iVar4)) {
            puStack_4c = (undefined1 *)0x726532;
            FUN_007280c8(local_8,1);
          }
        }
        else {
          local_88 = iVar5;
          if ((float)*(int *)(&DAT_007862e8 + (iVar7 + -0x12) * 4) / _DAT_007269ac <= (float)iVar5
              && *(int *)(&DAT_00786378 + (iVar7 + -0x12) * 4) <= iVar4) {
            puStack_4c = (undefined1 *)0x726510;
            FUN_007280c8(local_8,1);
          }
        }
      }
      else {
        local_88 = iVar6;
        if ((*(int *)(&DAT_007862e8 + (*(int *)(local_8 + 800) + -0x24) * 4) <= iVar5 &&
             *(int *)(&DAT_007863c0 + (iVar7 + -0x24) * 4) <= iVar4) &&
           ((float)*(int *)(&DAT_007862e8 + (*(int *)(local_8 + 800) + -0x24) * 4) / _DAT_007269ac
            <= (float)iVar6)) {
          puStack_4c = (undefined1 *)0x7264ba;
          FUN_007280c8(local_8,1);
        }
      }
    }
    if (*(int *)(local_8 + 0x31c) == 0) {
      puStack_4c = (undefined1 *)0x726552;
      cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoMagicPool_007269cc);
      if (cVar2 == '\0') {
        local_44 = 0x72655b;
        FUN_00404cfc();
        *in_FS_OFFSET = iStack_34;
        goto LAB_007267bd;
      }
      local_40 = 0;
      local_44 = 1;
      pcStack_48 = (code *)&local_c;
      puStack_4c = (undefined1 *)0x72658b;
      FUN_006ebda4(local_8,CONCAT22(extraout_var_01,0x70),local_64);
      puStack_4c = (undefined1 *)0x726599;
      FUN_00405b74(&local_8c,local_c);
      puStack_4c = (undefined1 *)0x7265a7;
      FUN_005e5b04(local_8c,&local_10);
    }
    puStack_4c = (undefined1 *)0x7265b4;
    uVar3 = (**(code **)(*local_10 + 0x34))(local_10,u_vt853_007269ec);
    *(undefined4 *)(local_8 + 0x318) = uVar3;
    puStack_4c = (undefined1 *)0x7265ca;
    uVar3 = (**(code **)(*local_10 + 0x34))(local_10,u_vt2537_007269fc);
    *(undefined4 *)(local_8 + 0x338) = uVar3;
    puStack_4c = (undefined1 *)0x7265e6;
    FUN_00406b60(local_8 + 0x5ac,PTR_DAT_006ebb38);
    puStack_4c = (undefined1 *)0x7265f3;
    iVar7 = (**(code **)(*local_10 + 0x5c))(local_10,u_teamshow_00726a10);
    puStack_4c = *(undefined1 **)(iVar7 + 8);
    local_50 = (undefined1 *)0x72660f;
    FUN_00406a34(local_8 + 0x5ac,PTR_DAT_006ebb38,1);
    puStack_4c = (undefined1 *)0x72661f;
    iVar7 = (**(code **)(*local_10 + 0x5c))(local_10,u_teamshow_00726a10);
    iVar7 = *(int *)(iVar7 + 8);
    if (-1 < iVar7 + -1) {
      iVar4 = 0;
      do {
        puStack_4c = (undefined1 *)0x726637;
        uVar3 = (**(code **)(*local_10 + 0x5c))(local_10,u_teamshow_00726a10);
        puStack_4c = (undefined1 *)0x726644;
        FUN_005ecadc(uVar3,iVar4,&local_90);
        puStack_4c = (undefined1 *)0x726652;
        uVar3 = (**(code **)(*local_90 + 0x80))();
        *(undefined4 *)(*(int *)(local_8 + 0x5ac) + iVar4 * 4) = uVar3;
        iVar4 = iVar4 + 1;
        iVar7 = iVar7 + -1;
      } while (iVar7 != 0);
    }
    puStack_4c = (undefined1 *)0x726675;
    (**(code **)(*local_10 + 0x24))(local_10,u_show_00726a28,&local_98);
    puStack_4c = (undefined1 *)0x726689;
    (**(code **)(*local_98 + 0xb0))(local_98,&local_94);
    local_44 = 0x72669c;
    FUN_00407318(local_8 + 0x308,local_94);
    local_44 = 0x7266a4;
    FUN_00745644(local_8);
    local_44 = 0x7266ac;
    FUN_00727498(local_8);
    local_44 = 0x7266b4;
    FUN_0072b380(local_8);
    local_44 = 0x7266bc;
    FUN_0072d6d0(local_8);
    local_44 = 0x7266c7;
    FUN_00728298(local_8,local_10);
    local_44 = 0x7266cf;
    FUN_00756090(local_8);
    if (*(int *)(local_8 + 0x5b0) == 0) {
      *(undefined4 *)(local_8 + 0x5b0) = 0x14;
      local_44 = local_8;
      pcStack_48 = FUN_00732d28;
      puStack_4c = (undefined1 *)local_8;
      local_50 = &LAB_00736648;
      local_54 = 0x726708;
      FUN_00582f0c(*(undefined4 *)PTR_DAT_007874d8,0);
    }
    local_44 = 0x726713;
    FUN_007297d8(local_8,local_10);
  }
  else {
    puStack_4c = (undefined1 *)0x726725;
    iVar7 = (**(code **)(*local_10 + 0x34))(local_10,u_ecode_00726894);
    if ((extraout_EDX == -1) && (iVar7 == -1)) {
      local_44 = 0x726742;
      FUN_00406b60(local_8 + 0x334,PTR_DAT_006ebae8);
      local_44 = local_8;
      pcStack_48 = FUN_00726050;
      puStack_4c = (undefined1 *)0x0;
      local_50 = (undefined1 *)0x0;
      local_54 = 0x72675d;
      FUN_00582888(60000,0,0);
      local_44 = 0x726762;
      FUN_00404cfc();
      *in_FS_OFFSET = iStack_34;
      goto LAB_007267bd;
    }
  }
  puVar1 = puStack_38;
  *in_FS_OFFSET = local_40;
  puStack_38 = &DAT_00726793;
  *(undefined1 *)(local_8 + 0x30c) = 0;
  puStack_3c = (undefined1 *)0x72678b;
  FUN_006f4554(local_8,local_40,puVar1);
  return;
}

