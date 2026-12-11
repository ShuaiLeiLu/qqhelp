// rea decompile_all
// name: FUN_00700b90
// address: 0x700b90
// body: available
// range: 0x700b90-0x700ef7 inclusive
// range: 0x700f02-0x700f6c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x700bbd (push 0x700f6d followed by fs-segment stack chaining); handler 0x700f6d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x700bcb (push 0x700ef8 followed by fs-segment stack chaining); handler 0x700ef8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00700b90(undefined4 *param_1)

{
  undefined1 *puVar1;
  char cVar2;
  uint uVar3;
  undefined *puVar4;
  int iVar5;
  undefined2 extraout_var;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  int extraout_EDX_02;
  int extraout_EDX_03;
  int extraout_EDX_04;
  undefined2 extraout_var_02;
  undefined2 extraout_var_03;
  int extraout_EDX_05;
  undefined4 *in_FS_OFFSET;
  bool bVar6;
  int *local_84;
  undefined4 *local_80;
  undefined4 local_7c;
  undefined4 local_78;
  int *local_74;
  undefined4 *local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined1 local_5c [12];
  undefined4 uStack_50;
  uint uStack_4c;
  int iStack_48;
  int *piStack_44;
  undefined *puStack_40;
  int *piStack_3c;
  undefined4 *puStack_38;
  undefined *puStack_34;
  undefined4 uStack_30;
  undefined1 *local_2c;
  undefined1 *puStack_28;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  int *local_c;
  undefined4 local_8;
  
  iVar5 = 0x10;
  do {
    local_8 = 0;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  puStack_1c = (undefined1 *)0x700bb2;
  FUN_00405e38(local_5c,PTR_DAT_006cc4e0);
  puStack_20 = &LAB_00700f6d;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  local_2c = &LAB_00700ef8;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_34 = (undefined *)0x700bd9;
  puStack_28 = local_5c + 0x58;
  puStack_1c = local_5c + 0x58;
  iVar5 = FUN_00406858(param_1[0x28]);
  if (iVar5 == *(int *)PTR_DAT_00787210) {
    *in_FS_OFFSET = uStack_30;
    goto LAB_00700f0a;
  }
  puStack_34 = (undefined *)0x700c04;
  cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_OpenLand_00700f80);
  if (cVar2 == '\0') {
    *in_FS_OFFSET = uStack_30;
    goto LAB_00700f0a;
  }
  puStack_34 = (undefined *)0x700c2b;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_CheckNewLand_00700ff0,
               s_http___farm__s_qq_com_cgi_bin_cg_00700f9c);
  puStack_34 = (undefined *)0x1;
  puStack_38 = &local_8;
  piStack_3c = (int *)0x700c3f;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0x26),local_5c);
  piStack_3c = (int *)0x700c4a;
  FUN_00405b74(&local_60,local_8);
  piStack_3c = (int *)0x700c55;
  FUN_005e5b04(local_60,&local_c);
  piStack_3c = (int *)0x700c62;
  iVar5 = (**(code **)(*local_c + 0x34))(local_c,u_code_00701004);
  if ((extraout_EDX == 0) && (iVar5 == 1)) {
    puStack_34 = (undefined *)0x700c7f;
    iVar5 = FUN_00406858(param_1[0x28]);
    if (iVar5 < 0x18) {
      puStack_34 = (undefined *)0x700de6;
      puStack_38 = (undefined4 *)(**(code **)(*local_c + 0x34))(local_c,u_level_00701014);
      iVar5 = (int)param_1[0x19] >> 0x1f;
      if (iVar5 == extraout_EDX_03) {
        if (puStack_38 <= (uint)param_1[0x19]) {
LAB_00700e07:
          puStack_34 = (undefined *)0x700e14;
          uVar3 = (**(code **)(*local_c + 0x34))(local_c,u_money_00701024);
          if (extraout_EDX_04 == param_1[0xd]) {
            if (uVar3 <= (uint)param_1[0xc]) {
LAB_00700e22:
              puStack_34 = (undefined *)0x700e38;
              FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_OpenLand_00701084,
                           s_http___farm__s_qq_com_cgi_bin_cg_00701038);
              puStack_34 = (undefined *)0x1;
              puStack_38 = &local_8;
              piStack_3c = (int *)0x700e4c;
              FUN_006ebda4(param_1,CONCAT22(extraout_var_02,0x25),local_5c);
              piStack_3c = local_c;
              puStack_40 = (undefined *)0x700e61;
              FUN_006d2aac(PTR_DAT_006cc754,CONCAT22(extraout_var_03,0x25),local_5c);
              piStack_44 = (int *)param_1[0xc];
              puStack_40 = (undefined *)param_1[0xd];
              iStack_48 = 0x700e76;
              uVar3 = (**(code **)(*local_c + 0x34))(local_c,u_money_00701024);
              bVar6 = piStack_44 < uVar3;
              piStack_44 = (int *)((int)piStack_44 - uVar3);
              param_1[0xc] = piStack_44;
              param_1[0xd] = ((int)puStack_40 - extraout_EDX_05) - (uint)bVar6;
              puStack_40 = (undefined *)0x700e8d;
              (**(code **)*param_1)(param_1,0);
              goto LAB_00700eee;
            }
          }
          else if (extraout_EDX_04 <= (int)param_1[0xd]) goto LAB_00700e22;
        }
      }
      else if (extraout_EDX_03 <= iVar5) goto LAB_00700e07;
      puStack_34 = &DAT_00701094;
      puStack_38 = (undefined4 *)0x700ea4;
      (**(code **)(*local_c + 0x4c))(local_c,u_level_00701014,&local_80);
      puStack_38 = local_80;
      piStack_3c = (int *)&DAT_007010c8;
      puStack_40 = &DAT_007010bc;
      piStack_44 = (int *)0x700ec1;
      (**(code **)(*local_c + 0x4c))(local_c,u_money_00701024,&local_84);
      piStack_44 = local_84;
      iStack_48 = 0x700ed1;
      FUN_00405c68(&local_7c,5);
      puStack_34 = (undefined *)0x700edc;
      FUN_00405564(&local_78,local_7c);
      puStack_34 = (undefined *)0x700eee;
      FUN_006d28f8(PTR_DAT_006cc754,local_78,0xff);
    }
    else {
      puStack_34 = (undefined *)0x700c95;
      uVar3 = (**(code **)(*local_c + 0x34))(local_c,u_level_00701014);
      if (extraout_EDX_00 == param_1[0x13]) {
        if (uVar3 <= (uint)param_1[0x12]) {
LAB_00700cab:
          puStack_34 = (undefined *)0x700cb8;
          uVar3 = (**(code **)(*local_c + 0x34))(local_c,u_money_00701024);
          if (extraout_EDX_01 == param_1[0xd]) {
            if (uVar3 <= (uint)param_1[0xc]) {
LAB_00700cce:
              puStack_34 = (undefined *)0x700ce4;
              FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_OpenLand_00701084,
                           s_http___farm__s_qq_com_cgi_bin_cg_00701038);
              puStack_34 = (undefined *)0x1;
              puStack_38 = &local_8;
              piStack_3c = (int *)0x700cf8;
              FUN_006ebda4(param_1,CONCAT22(extraout_var_00,0x25),local_5c);
              piStack_3c = (int *)0x700d05;
              puVar4 = (undefined *)(**(code **)(*local_c + 0x34))(local_c,u_money_00701024);
              piStack_3c = (int *)0x700d12;
              FUN_00405b74(&local_64,local_8);
              piStack_3c = (int *)0x700d1d;
              FUN_005e5b04(local_64,&local_c);
              piStack_3c = (int *)((int)puVar4 >> 0x1f);
              piStack_44 = (int *)0x700d2f;
              puStack_40 = puVar4;
              (**(code **)(*local_c + 0x38))(local_c,u_money_00701024);
              piStack_44 = local_c;
              iStack_48 = 0x700d44;
              FUN_006d2aac(PTR_DAT_006cc754,CONCAT22(extraout_var_01,0x25),local_5c);
              uStack_4c = param_1[0xc];
              iStack_48 = param_1[0xd];
              uStack_50 = 0x700d59;
              uVar3 = (**(code **)(*local_c + 0x34))(local_c,u_money_00701024);
              bVar6 = uStack_4c < uVar3;
              uStack_4c = uStack_4c - uVar3;
              param_1[0xc] = uStack_4c;
              param_1[0xd] = (iStack_48 - extraout_EDX_02) - (uint)bVar6;
              iStack_48 = 0x700d70;
              (**(code **)*param_1)(param_1,0);
              goto LAB_00700eee;
            }
          }
          else if (extraout_EDX_01 <= (int)param_1[0xd]) goto LAB_00700cce;
        }
      }
      else if (extraout_EDX_00 <= (int)param_1[0x13]) goto LAB_00700cab;
      puStack_34 = &DAT_00701094;
      puStack_38 = (undefined4 *)0x700d8a;
      (**(code **)(*local_c + 0x4c))(local_c,u_level_00701014,&local_70);
      puStack_38 = local_70;
      piStack_3c = (int *)&DAT_007010b0;
      puStack_40 = &DAT_007010bc;
      piStack_44 = (int *)0x700da7;
      (**(code **)(*local_c + 0x4c))(local_c,u_money_00701024,&local_74);
      piStack_44 = local_74;
      iStack_48 = 0x700db7;
      FUN_00405c68(&local_6c,5);
      puStack_34 = (undefined *)0x700dc2;
      FUN_00405564(&local_68,local_6c);
      puStack_34 = (undefined *)0x700dd4;
      FUN_006d28f8(PTR_DAT_006cc754,local_68,0xff);
    }
  }
LAB_00700eee:
  puVar1 = puStack_28;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = (undefined1 *)0x700f0a;
  FUN_00407300(&local_c,uStack_30,puVar1);
LAB_00700f0a:
  puVar1 = puStack_1c;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_00700f74;
  puStack_20 = (undefined1 *)0x700f24;
  FUN_00405a00(&local_84,3,puVar1);
  puStack_20 = (undefined1 *)0x700f2c;
  FUN_004052dc(&local_78);
  puStack_20 = (undefined1 *)0x700f39;
  FUN_00405a00(&local_74,3);
  puStack_20 = (undefined1 *)0x700f41;
  FUN_004052dc(&local_68);
  puStack_20 = (undefined1 *)0x700f4e;
  FUN_00405a00(&local_64,2);
  puStack_20 = (undefined1 *)0x700f5c;
  FUN_00405f08(local_5c,PTR_DAT_006cc4e0);
  puStack_20 = (undefined1 *)0x700f64;
  FUN_00407300(&local_c);
  puStack_20 = (undefined1 *)0x700f6c;
  FUN_004052dc(&local_8);
  return;
}

