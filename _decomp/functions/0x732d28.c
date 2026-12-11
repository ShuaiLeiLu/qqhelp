// rea decompile_all
// name: FUN_00732d28
// address: 0x732d28
// body: available
// range: 0x732d28-0x733203 inclusive
// range: 0x73320e-0x733261 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x732d60 (push 0x733262 followed by fs-segment stack chaining); handler 0x733262 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x732d6e (push 0x733204 followed by fs-segment stack chaining); handler 0x733204 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00732d28(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  short sVar3;
  ushort uVar4;
  undefined4 uVar5;
  int iVar6;
  uint uVar7;
  undefined2 extraout_var;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  int extraout_EDX_03;
  int iVar8;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar9;
  float10 in_ST0;
  undefined4 uStack_a0;
  undefined1 *puStack_9c;
  undefined1 *puStack_98;
  undefined4 local_94;
  undefined1 *puStack_90;
  undefined1 *puStack_8c;
  int *local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined1 local_6c [8];
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  int local_18;
  double local_14;
  int *local_c;
  undefined4 local_8;
  
  local_7c = (int *)0x0;
  local_78 = 0;
  local_74 = 0;
  local_70 = 0;
  local_8 = 0;
  local_c = (int *)0x0;
  puStack_8c = (undefined1 *)0x732d55;
  FUN_00405e38(local_6c,PTR_DAT_006cc4e0);
  puStack_90 = &LAB_00733262;
  local_94 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_94;
  puStack_9c = &LAB_00733204;
  uStack_a0 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_a0;
  if ((*(char *)(param_1 + 0x140) != '\0') || (*(char *)(param_1 + 0x196) == '\0')) {
    *in_FS_OFFSET = uStack_a0;
    puStack_98 = local_6c + 0x68;
    goto LAB_00733216;
  }
  puStack_98 = local_6c + 0x68;
  puStack_8c = local_6c + 0x68;
  cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoMagicPool_00733274);
  if (cVar2 == '\0') {
    *in_FS_OFFSET = uStack_a0;
    goto LAB_00733216;
  }
  cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoMPTower_00733294);
  uVar9 = cVar2 == '\0';
  if ((bool)uVar9) {
    *in_FS_OFFSET = uStack_a0;
    goto LAB_00733216;
  }
  local_64 = 0;
  local_60 = 0;
  local_5c = 0;
  local_58 = 0;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCMPTowerHome_007332f4,
               s_http___nc_qzone_qq_com_cgi_bin_m_007332b4);
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0xa9),local_6c,&local_8,1);
  FUN_00405b74(&local_70,local_8);
  FUN_005e5b04(local_70,&local_c);
  (**(code **)(*local_c + 0x4c))(local_c,u_ecode_00733308,&local_74);
  FUN_00405cb0(local_74,&DAT_00733318);
  if ((bool)uVar9) {
    uVar5 = (**(code **)(*local_c + 0x34))(local_c,u_layer_00733320);
    *(undefined4 *)(param_1 + 0x358) = uVar5;
    uVar5 = (**(code **)(*local_c + 0x34))(local_c,u_vt1133_00733330);
    *(undefined4 *)(param_1 + 0x35c) = uVar5;
    iVar6 = (**(code **)(*local_c + 0x5c))(local_c,u_show_00733344);
    iVar6 = *(int *)(iVar6 + 8);
    if (iVar6 == 1) {
      uVar7 = (**(code **)(*local_c + 0x34))(local_c,u_maxTowerLayer_00733354);
      if (extraout_EDX == 0) {
        if (9 < uVar7) {
LAB_00732ecb:
          FUN_00739e34(param_1);
          FUN_00732d28(param_1);
          *in_FS_OFFSET = uStack_a0;
          goto LAB_00733216;
        }
      }
      else if (-1 < extraout_EDX) goto LAB_00732ecb;
    }
    else if (iVar6 == 2) {
      uVar7 = (**(code **)(*local_c + 0x34))(local_c,u_maxTowerLayer_00733354);
      if (extraout_EDX_00 == 0) {
        if (0x18 < uVar7) {
LAB_00732f09:
          FUN_00739e34(param_1);
          FUN_00732d28(param_1);
          *in_FS_OFFSET = uStack_a0;
          goto LAB_00733216;
        }
      }
      else if (-1 < extraout_EDX_00) goto LAB_00732f09;
    }
    else if (iVar6 == 3) {
      uVar7 = (**(code **)(*local_c + 0x34))(local_c,u_maxTowerLayer_00733354);
      if (extraout_EDX_01 == 0) {
        if (0x27 < uVar7) {
LAB_00732f3f:
          FUN_00739e34(param_1);
          FUN_00732d28(param_1);
          *in_FS_OFFSET = uStack_a0;
          goto LAB_00733216;
        }
      }
      else if (-1 < extraout_EDX_01) goto LAB_00732f3f;
    }
    else if (iVar6 == 4) {
      uVar7 = (**(code **)(*local_c + 0x34))(local_c,u_maxTowerLayer_00733354);
      if (extraout_EDX_02 == 0) {
        if (0x3b < uVar7) {
LAB_00732f75:
          FUN_00739e34(param_1);
          FUN_00732d28(param_1);
          *in_FS_OFFSET = uStack_a0;
          goto LAB_00733216;
        }
      }
      else if (-1 < extraout_EDX_02) goto LAB_00732f75;
    }
    (**(code **)(*local_c + 0x24))(local_c,u_data_00733374,&local_78);
    FUN_00732970(param_1,local_78);
    FUN_00406b60(param_1 + 0x5a4,PTR_DAT_006ebb38);
    iVar6 = (**(code **)(*local_c + 0x5c))(local_c,u_show_00733344);
    FUN_00406a34(param_1 + 0x5a4,PTR_DAT_006ebb38,1,*(undefined4 *)(iVar6 + 8));
    iVar6 = (**(code **)(*local_c + 0x5c))(local_c,u_show_00733344);
    if (-1 < *(int *)(iVar6 + 8) + -1) {
      iVar8 = 0;
      local_18 = *(int *)(iVar6 + 8);
      do {
        uVar5 = (**(code **)(*local_c + 0x5c))(local_c,u_show_00733344);
        FUN_005ecadc(uVar5,iVar8,&local_7c);
        uVar5 = (**(code **)(*local_7c + 0x80))();
        *(undefined4 *)(*(int *)(param_1 + 0x5a4) + iVar8 * 4) = uVar5;
        iVar8 = iVar8 + 1;
        local_18 = local_18 + -1;
      } while (local_18 != 0);
    }
    *(int *)(param_1 + 0x5b0) = *(int *)(param_1 + 0x5b0) + -1;
    if ((5 < *(int *)(param_1 + 0x358)) &&
       (cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoDown5_00733384),
       cVar2 != '\0')) {
      uVar7 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoDown5Edt_0073339c);
      iVar6 = (int)*(uint *)(param_1 + 0x358) >> 0x1f;
      if (iVar6 == extraout_EDX_03) {
        if (uVar7 <= *(uint *)(param_1 + 0x358)) {
LAB_00733088:
          FUN_007362dc(param_1,uVar7);
          cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                            (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPTowerNOFeed_007333bc);
          if (cVar2 == '\0') {
            FUN_00736914(param_1);
          }
          FUN_00732d28(param_1);
          goto LAB_007331fa;
        }
      }
      else if (extraout_EDX_03 <= iVar6) goto LAB_00733088;
    }
    if (((*(int *)(param_1 + 0x5b0) < 0x13) && (**(int **)(param_1 + 0x5a4) != 0)) ||
       (0x31 < *(int *)(param_1 + 0x35c))) {
      FUN_006cee98(PTR_DAT_006cc754);
      local_14 = (double)in_ST0;
      sVar3 = FUN_004ad46c();
      if ((((sVar3 == 7) || (sVar3 == 0xd)) || (sVar3 == 0x13)) &&
         (uVar4 = FUN_004ad494(), 0x31 < uVar4)) {
        FUN_006d28f8(PTR_DAT_006cc754,s_MPTowerParse_BadTime_007333e0,0);
        FUN_007359cc(param_1,&PTR_DAT_00733400);
        *in_FS_OFFSET = uStack_a0;
        goto LAB_00733216;
      }
      if ((*(int *)(param_1 + 0x5b0) == 0x13) || (**(int **)(param_1 + 0x5a4) == 0)) {
        *(undefined1 *)(param_1 + 0x5b4) = 1;
        FUN_007359cc(param_1,&DAT_0073340c);
      }
      cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MPTowerNOFeed_007333bc);
      if (cVar2 == '\0') {
        FUN_00736914(param_1);
      }
      cVar2 = FUN_00735ce8(param_1);
      if (cVar2 != '\0') {
        FUN_00732d28(param_1);
        *in_FS_OFFSET = uStack_a0;
        goto LAB_00733216;
      }
      if (*(int *)(param_1 + 0x35c) == 0) {
        FUN_007359cc(param_1,&PTR_DAT_00733400);
      }
      if (**(int **)(param_1 + 0x5a4) != 0) {
        FUN_00582888(1000,0,0,0,0,FUN_00726050,param_1);
      }
      *(undefined1 *)(param_1 + 0x5b4) = 0;
    }
    else if (*(int *)(param_1 + 0x35c) < 0x32) {
      FUN_007359cc(param_1,&PTR_DAT_00733400);
    }
  }
LAB_007331fa:
  puVar1 = puStack_98;
  *in_FS_OFFSET = uStack_a0;
  puStack_98 = (undefined1 *)0x733216;
  FUN_00407300(&local_c,uStack_a0,puVar1);
LAB_00733216:
  *in_FS_OFFSET = local_94;
  puStack_8c = &LAB_00733269;
  puStack_90 = (undefined1 *)0x733236;
  FUN_00405f54(&local_7c,PTR_DAT_005e53f8,2);
  puStack_90 = (undefined1 *)0x733243;
  FUN_00405a00(&local_74,2);
  puStack_90 = (undefined1 *)0x733251;
  FUN_00405f08(local_6c,PTR_DAT_006cc4e0);
  puStack_90 = (undefined1 *)0x733259;
  FUN_00407300(&local_c);
  puStack_90 = (undefined1 *)0x733261;
  FUN_004052dc(&local_8);
  return;
}

