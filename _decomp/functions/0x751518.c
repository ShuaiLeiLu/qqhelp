// rea decompile_all
// name: FUN_00751518
// address: 0x751518
// body: available
// range: 0x751518-0x75186a inclusive
// range: 0x751875-0x7519c5 inclusive
// range: 0x7519d0-0x751b23 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x75154f (push 0x751b24 followed by fs-segment stack chaining); handler 0x751b24 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x751561 (push 0x7519c6 followed by fs-segment stack chaining); handler 0x7519c6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x75177d (push 0x75186b followed by fs-segment stack chaining); handler 0x75186b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00751518(int param_1,undefined *param_2)

{
  int *piVar1;
  undefined1 *puVar2;
  char cVar3;
  int iVar4;
  undefined4 uVar5;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 uVar6;
  int extraout_EDX;
  undefined *unaff_EBX;
  int iVar7;
  undefined4 unaff_ESI;
  int *unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar8;
  int *local_fc;
  undefined4 local_f8;
  undefined4 local_f4;
  undefined4 local_f0;
  undefined4 local_ec;
  undefined4 local_e8;
  undefined4 local_e4;
  undefined4 local_e0;
  int local_dc;
  undefined4 local_d8;
  undefined4 local_d4;
  int *local_d0;
  undefined1 *local_cc;
  int *local_c8;
  undefined *local_c4;
  undefined4 local_c0;
  undefined4 local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  int *local_a0;
  int *local_9c;
  undefined4 local_98;
  undefined4 local_94;
  undefined *local_90;
  int *local_8c;
  undefined *local_88;
  undefined4 local_84;
  undefined *local_80;
  undefined4 local_7c;
  undefined *local_78;
  undefined4 local_74;
  undefined4 uStack_70;
  undefined *local_6c;
  undefined4 local_68;
  undefined *local_64;
  undefined *local_60;
  undefined1 *puStack_5c;
  undefined *puStack_58;
  undefined *local_54;
  int local_50;
  undefined *local_4c;
  undefined1 *local_48;
  undefined *puStack_44;
  undefined4 *puStack_40;
  int *piStack_3c;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined4 uStack_24;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 uStack_c;
  undefined4 local_8;
  
  local_14 = (undefined *)0x1e;
  do {
    uStack_c = 0;
    local_14 = local_14 + -1;
  } while (local_14 != (undefined *)0x0);
  LOCK();
  UNLOCK();
  uStack_24 = (undefined1 *)0x751544;
  local_8 = param_2;
  FUN_00405e38(&local_74,PTR_DAT_006cc4e0);
  puStack_28 = &LAB_00751b24;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  uStack_c = uStack_c & 0xffffff;
  puStack_34 = &LAB_007519c6;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  piStack_3c = (int *)0x75157a;
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  uStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCTimeNPCGift_00751b84,
               s_https___nc_qzone_qq_com_cgi_bin__00751b40);
  local_6c = (undefined *)0x0;
  local_68 = 0;
  local_64 = (undefined *)0x0;
  local_60 = (undefined *)0x0;
  local_50 = (int)local_8 >> 0x1f;
  local_54 = local_8;
  local_4c = (undefined *)0x0;
  local_48 = (undefined1 *)0x0;
  piStack_3c = (int *)0x7515b3;
  FUN_0040d0a8(0,&local_7c);
  piStack_3c = (int *)0x7515be;
  FUN_00405b74(&local_78,local_7c);
  piStack_3c = (int *)0x7515cc;
  iVar4 = (**(code **)(**(int **)(param_1 + 0x68c) + 0x34))(*(int **)(param_1 + 0x68c),local_78);
  uVar8 = iVar4 == 0;
  uVar6 = extraout_var;
  if (iVar4 < 1) {
    piStack_3c = (int *)0x7515de;
    cVar3 = FUN_007507e4(param_1,0,1);
    uVar8 = false;
    uVar6 = extraout_var_00;
    if (cVar3 == '\0') {
      *in_FS_OFFSET = uStack_38;
      goto LAB_007519d8;
    }
  }
  piStack_3c = (int *)0x1;
  puStack_40 = &local_10;
  puStack_44 = (undefined *)0x751603;
  FUN_006ebda4(param_1,CONCAT22(uVar6,0x47),&local_74);
  puStack_44 = (undefined *)0x75160e;
  FUN_00405b74(&local_80,local_10);
  puStack_44 = (undefined *)0x751619;
  FUN_005e5b04(local_80,(int)register0x00000010 + -0x20);
  puStack_44 = (undefined *)0x751629;
  (**(code **)(*unaff_EDI + 0x4c))(unaff_EDI,u_ecode_00751b98,&local_84);
  piStack_3c = (int *)0x751636;
  FUN_00405cb0(local_84,&DAT_00751ba8);
  if ((bool)uVar8) {
    uStack_c = CONCAT13(1,(undefined3)uStack_c);
    piStack_3c = (int *)0x75164e;
    FUN_0040d0a8(local_8,&local_94);
    piStack_3c = (int *)0x75165f;
    FUN_00405b74(&local_90,local_94);
    piStack_3c = (int *)0x751676;
    (**(code **)(**(int **)(param_1 + 0x69c) + 0x24))(*(int **)(param_1 + 0x69c),local_90,&local_8c)
    ;
    piStack_3c = (int *)0x75168c;
    (**(code **)(*local_8c + 0x4c))(local_8c,u_name_00751bb0,&local_88);
    piStack_3c = (int *)0x75169a;
    FUN_00405564(&local_14,local_88);
    piStack_3c = (int *)0x7516b1;
    (**(code **)(**(int **)PTR_DAT_00786944 + 0x24))
              (*(int **)PTR_DAT_00786944,u_product_00751bc0,&local_a0);
    piStack_3c = local_a0;
    puStack_40 = (undefined4 *)0x7516c5;
    FUN_0040d0a8(0,&local_a8);
    puStack_40 = (undefined4 *)0x7516d6;
    FUN_00405b74(&local_a4,local_a8);
    piVar1 = piStack_3c;
    iVar4 = *piStack_3c;
    piStack_3c = (int *)0x7516e8;
    (**(code **)(iVar4 + 0x24))(piVar1,local_a4,&local_9c);
    piStack_3c = (int *)0x7516fe;
    (**(code **)(*local_9c + 0x4c))(local_9c,u_name_00751bb0,&local_98);
    piStack_3c = (int *)0x75170c;
    FUN_00405564((int)register0x00000010 + -0x18,local_98);
    piStack_3c = (int *)0x751719;
    FUN_0040d0a8(0,&local_b0);
    piStack_3c = (int *)0x75172a;
    FUN_00405b74(&local_ac,local_b0);
    piStack_3c = (int *)0x75173b;
    iVar4 = (**(code **)(**(int **)(param_1 + 0x68c) + 0x34))(*(int **)(param_1 + 0x68c),local_ac);
    puStack_40 = (undefined4 *)(iVar4 + -1);
    piStack_3c = (int *)(extraout_EDX - (uint)(iVar4 == 0));
    puStack_44 = (undefined *)0x751750;
    FUN_0040d0a8(0,&local_b8);
    puStack_44 = (undefined *)0x751761;
    FUN_00405b74(&local_b4,local_b8);
    puStack_44 = (undefined *)0x751772;
    (**(code **)(**(int **)(param_1 + 0x68c) + 0x38))(*(int **)(param_1 + 0x68c),local_b4);
    local_48 = &LAB_0075186b;
    local_4c = (undefined *)*in_FS_OFFSET;
    *in_FS_OFFSET = &local_4c;
    local_50 = 0x75178d;
    puStack_44 = (undefined1 *)((int)register0x00000010 + -4);
    iVar4 = (**(code **)(*unaff_EDI + 0x5c))(unaff_EDI,&PTR_DAT_00751bd4);
    if (iVar4 != 0) {
      local_50 = 0x7517a2;
      iVar4 = (**(code **)(*unaff_EDI + 0x5c))(unaff_EDI,&PTR_DAT_00751bd4);
      iVar4 = *(int *)(iVar4 + 8);
      if (-1 < iVar4 + -1) {
        iVar7 = 0;
        do {
          local_50 = 0x7517bf;
          FUN_00405b74(&local_c0,unaff_ESI);
          local_50 = local_c0;
          local_54 = (undefined *)0x7517d2;
          uVar5 = (**(code **)(*unaff_EDI + 0x5c))(unaff_EDI,&PTR_DAT_00751bd4);
          local_54 = (undefined *)0x7517df;
          FUN_005ecadc(uVar5,iVar7,&local_c8);
          local_54 = (undefined *)0x7517f5;
          (**(code **)(*local_c8 + 0x4c))(local_c8,u_name_00751bb0,&local_c4);
          local_54 = local_c4;
          puStack_58 = &DAT_00751be0;
          puStack_5c = (undefined1 *)0x75180d;
          uVar5 = (**(code **)(*unaff_EDI + 0x5c))(unaff_EDI,&PTR_DAT_00751bd4);
          puStack_5c = (undefined1 *)0x75181a;
          FUN_005ecadc(uVar5,iVar7,&local_d0);
          puStack_5c = (undefined1 *)0x751830;
          (**(code **)(*local_d0 + 0x4c))(local_d0,&DAT_00751be8,&local_cc);
          puStack_5c = local_cc;
          local_60 = &DAT_00751bf4;
          local_64 = (undefined *)0x75184b;
          FUN_00405c68(&local_bc,5);
          local_50 = 0x751859;
          FUN_00405564((int)register0x00000010 + -0x1c,local_bc);
          iVar7 = iVar7 + 1;
          iVar4 = iVar4 + -1;
        } while (iVar4 != 0);
      }
    }
    *in_FS_OFFSET = local_4c;
    puStack_44 = &DAT_00751bfc;
    local_48 = (undefined1 *)0x75188d;
    (**(code **)(*unaff_EDI + 0x4c))(unaff_EDI,u_add_silver_00751c10,&local_d8);
    local_48 = (undefined1 *)local_d8;
    local_4c = &DAT_00751bf4;
    local_50 = 0x7518a6;
    FUN_00405b74(&local_dc,unaff_ESI);
    local_50 = local_dc;
    local_54 = (undefined *)0x7518bc;
    FUN_00405c68(&local_d4,4);
    local_54 = (undefined *)0x7518ca;
    FUN_00405564((int)register0x00000010 + -0x1c,local_d4);
    local_54 = &DAT_00751c30;
    puStack_58 = local_14;
    puStack_5c = &LAB_00751c4c;
    local_64 = &DAT_00751c60;
    local_6c = &DAT_00751c6c;
    uStack_70 = 0x7518f7;
    local_68 = unaff_ESI;
    local_60 = unaff_EBX;
    FUN_0040565c(&local_ec,7);
    uStack_70 = 0x751908;
    FUN_00405b74(&local_e8,local_ec);
    uStack_70 = local_e8;
    local_74 = 0x751921;
    (**(code **)(*unaff_EDI + 0x4c))(unaff_EDI,u_add_favor_00751c7c,&local_f0);
    local_74 = local_f0;
    local_78 = &DAT_00751bf4;
    local_7c = 0x75193f;
    (**(code **)(*unaff_EDI + 0x4c))(unaff_EDI,u_favor_lv_00751c94,&local_f4);
    local_7c = local_f4;
    local_80 = &DAT_00751cac;
    local_84 = 0x75195d;
    (**(code **)(*unaff_EDI + 0x4c))(unaff_EDI,u_favor_00751cb8,&local_f8);
    local_84 = local_f8;
    local_88 = &DAT_00751cc8;
    local_8c = (int *)0x75197b;
    (**(code **)(*unaff_EDI + 0x4c))(unaff_EDI,u_favormax_00751cd0,&local_fc);
    local_8c = local_fc;
    local_90 = &DAT_00751ce8;
    local_94 = 0x751996;
    FUN_00405c68(&local_e4,9);
    piStack_3c = (int *)0x7519a7;
    FUN_00405564(&local_e0,local_e4);
    piStack_3c = (int *)0x7519bc;
    FUN_006d28f8(PTR_DAT_006cc754,local_e0,0xff);
  }
  puVar2 = puStack_30;
  *in_FS_OFFSET = uStack_38;
  puStack_30 = (undefined1 *)0x7519d8;
  FUN_00407300((int)register0x00000010 + -0x20,uStack_38,puVar2);
LAB_007519d8:
  puVar2 = uStack_24;
  *in_FS_OFFSET = uStack_2c;
  uStack_24 = &LAB_00751b2e;
  puStack_28 = (undefined1 *)0x7519f5;
  FUN_00405a00(&local_fc,4,puVar2);
  puStack_28 = (undefined1 *)0x751a00;
  FUN_004052dc(&local_ec);
  puStack_28 = (undefined1 *)0x751a10;
  FUN_00405a00(&local_e8,2);
  puStack_28 = (undefined1 *)0x751a1b;
  FUN_004052dc(&local_e0);
  puStack_28 = (undefined1 *)0x751a2b;
  FUN_00405a00(&local_dc,3);
  puStack_28 = (undefined1 *)0x751a36;
  FUN_00407300(&local_d0);
  puStack_28 = (undefined1 *)0x751a41;
  FUN_004059e8(&local_cc);
  puStack_28 = (undefined1 *)0x751a4c;
  FUN_00407300(&local_c8);
  puStack_28 = (undefined1 *)0x751a5c;
  FUN_00405a00(&local_c4,3);
  puStack_28 = (undefined1 *)0x751a67;
  FUN_004052dc(&local_b8);
  puStack_28 = (undefined1 *)0x751a72;
  FUN_004059e8(&local_b4);
  puStack_28 = (undefined1 *)0x751a7d;
  FUN_004052dc(&local_b0);
  puStack_28 = (undefined1 *)0x751a88;
  FUN_004059e8(&local_ac);
  puStack_28 = (undefined1 *)0x751a93;
  FUN_004052dc(&local_a8);
  puStack_28 = (undefined1 *)0x751a9e;
  FUN_004059e8(&local_a4);
  puStack_28 = (undefined1 *)0x751ab4;
  FUN_00405f54(&local_a0,PTR_DAT_005e53f8,2);
  puStack_28 = (undefined1 *)0x751abf;
  FUN_004059e8(&local_98);
  puStack_28 = (undefined1 *)0x751aca;
  FUN_004052dc(&local_94);
  puStack_28 = (undefined1 *)0x751ad5;
  FUN_004059e8(&local_90);
  puStack_28 = (undefined1 *)0x751ae0;
  FUN_00407300(&local_8c);
  puStack_28 = (undefined1 *)0x751af0;
  FUN_00405a00(&local_88,3);
  puStack_28 = (undefined1 *)0x751af8;
  FUN_004052dc(&local_7c);
  puStack_28 = (undefined1 *)0x751b00;
  FUN_004059e8(&local_78);
  puStack_28 = (undefined1 *)0x751b0e;
  FUN_00405f08(&local_74,PTR_DAT_006cc4e0);
  puStack_28 = (undefined1 *)0x751b16;
  FUN_00407300((int)register0x00000010 + -0x20);
  puStack_28 = (undefined1 *)0x751b23;
  FUN_00405300((int)register0x00000010 + -0x1c,4);
  return;
}

