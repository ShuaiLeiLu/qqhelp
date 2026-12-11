// rea decompile_all
// name: FUN_006a3384
// address: 0x6a3384
// body: available
// range: 0x6a3384-0x6a3852 inclusive
// range: 0x6a385d-0x6a38b2 inclusive
// range: 0x6a38ba-0x6a3a8e inclusive
// range: 0x6a3a96-0x6a3a9f inclusive
// range: 0x6a3aaa-0x6a3ac6 inclusive
// range: 0x6a3ad1-0x6a3b7f inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a33b3 (push 0x6a3b80 followed by fs-segment stack chaining); handler 0x6a3b80 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a33c8 (push 0x6a3ac7 followed by fs-segment stack chaining); handler 0x6a3ac7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a35d9 (push 0x6a3aa0 followed by fs-segment stack chaining); handler 0x6a3aa0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a36ec (push 0x6a38b3 followed by fs-segment stack chaining); handler 0x6a38b3 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a381e (push 0x6a3853 followed by fs-segment stack chaining); handler 0x6a3853 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a3986 (push 0x6a3a8f followed by fs-segment stack chaining); handler 0x6a3a8f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006a3384(int param_1)

{
  undefined1 uVar1;
  int iVar2;
  undefined4 uVar3;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  int extraout_EDX_03;
  int extraout_EDX_04;
  int extraout_EDX_05;
  int extraout_EDX_06;
  int extraout_EDX_07;
  int extraout_EDX_08;
  int *unaff_EBX;
  int iVar4;
  int *in_FS_OFFSET;
  int *local_c0;
  int *local_bc;
  int *local_b8;
  undefined4 local_b4;
  int *local_b0;
  int *local_ac;
  int *local_a8;
  int *local_a4;
  int *local_a0;
  int *local_9c;
  undefined4 local_98;
  int *local_94;
  int *local_90;
  int *local_8c;
  int *local_88;
  int *local_84;
  int *local_80;
  int *local_7c;
  int *local_78;
  undefined4 local_74;
  int *local_70;
  int *local_6c;
  int *local_68;
  int *local_64;
  int local_60;
  undefined1 *local_5c;
  int iStack_58;
  int iStack_54;
  undefined1 *puStack_50;
  int iStack_4c;
  int iStack_48;
  undefined1 *puStack_44;
  int iStack_40;
  undefined4 *puStack_3c;
  undefined4 uStack_38;
  int iStack_34;
  undefined1 *puStack_30;
  int iStack_2c;
  undefined1 *puStack_28;
  undefined1 *local_24;
  int local_20;
  int iVar5;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  local_10 = 0x17;
  do {
    local_8 = 0;
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_20 = 0x6a33a8;
  local_c = param_1;
  FUN_00405e38(&local_5c,PTR_DAT_006cc510);
  local_24 = &LAB_006a3b80;
  puStack_28 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_28;
  local_8 = 0;
  iVar4 = 0;
  puStack_30 = &LAB_006a3ac7;
  iStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_34;
  uStack_38 = 0x6a33e1;
  iStack_2c = (int)register0x00000010 + -4;
  local_20 = (int)register0x00000010 + -4;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_MCGetBag_006a3bd0,
               s_http___mc__s_qq_com_cgi_bin_cgi__006a3b9c);
  uStack_38 = 1;
  puStack_3c = &local_10;
  iStack_40 = 0x6a33f4;
  FUN_0069a0c4(local_c,0x36,&local_5c);
  iStack_40 = 0x6a33ff;
  FUN_00405b74(&local_60,local_10);
  iStack_40 = 0x6a340a;
  FUN_005e5b04(local_60,(int)register0x00000010 + -0x14);
  iStack_40 = 0x6a3415;
  iVar2 = (**(code **)(*unaff_EBX + 0x90))();
  if (-1 < (int)(*(undefined1 **)(iVar2 + 8) + -1)) {
    iVar5 = 0;
    local_24 = *(undefined1 **)(iVar2 + 8);
    do {
      iStack_40 = 0x6a3437;
      uVar3 = (**(code **)(*unaff_EBX + 0x90))();
      iStack_40 = 0x6a3442;
      FUN_005ecadc(uVar3,iVar5,&local_64);
      iStack_40 = 0x6a344f;
      iVar2 = (**(code **)(*local_64 + 0x34))(local_64,u_type_006a3be0);
      if ((extraout_EDX == 0) && (iVar2 == 9)) {
        iStack_40 = 0x6a3464;
        uVar3 = (**(code **)(*unaff_EBX + 0x90))();
        iStack_40 = 0x6a346f;
        FUN_005ecadc(uVar3,iVar5,&local_68);
        iStack_40 = 0x6a347c;
        iVar2 = (**(code **)(*local_68 + 0x34))(local_68,u_amount_006a3bf0);
        if (extraout_EDX_00 == 0) {
          if (iVar2 == 0) goto LAB_006a3492;
        }
        else if (extraout_EDX_00 < 1) goto LAB_006a3492;
        local_8 = local_8 + 1;
      }
      else {
LAB_006a3492:
        iStack_40 = 0x6a349d;
        uVar3 = (**(code **)(*unaff_EBX + 0x90))();
        iStack_40 = 0x6a34a8;
        FUN_005ecadc(uVar3,iVar5,&local_6c);
        iStack_40 = 0x6a34b5;
        iVar2 = (**(code **)(*local_6c + 0x34))(local_6c,u_type_006a3be0);
        if ((extraout_EDX_01 == 0) && (iVar2 == 7)) {
          iStack_40 = 0x6a34ca;
          uVar3 = (**(code **)(*unaff_EBX + 0x90))();
          iStack_40 = 0x6a34d5;
          FUN_005ecadc(uVar3,iVar5,&local_70);
          iStack_40 = 0x6a34e2;
          iVar2 = (**(code **)(*local_70 + 0x34))(local_70,u_amount_006a3bf0);
          if (extraout_EDX_02 == 0) {
            if (iVar2 != 0) {
LAB_006a34f0:
              iStack_40 = 0x6a34fb;
              uVar3 = (**(code **)(*unaff_EBX + 0x90))();
              iStack_40 = 0x6a3506;
              FUN_005ecadc(uVar3,iVar5,&local_78);
              iStack_40 = 0x6a3516;
              (**(code **)(*local_78 + 0x4c))(local_78,u_tDesc_006a3c04,&local_74);
              iStack_40 = 0x6a3523;
              iVar2 = FUN_00405d80(&DAT_006a3c14,local_74);
              if (iVar2 == 0) {
                iVar4 = iVar4 + 1;
              }
            }
          }
          else if (0 < extraout_EDX_02) goto LAB_006a34f0;
        }
      }
      iVar5 = iVar5 + 1;
      local_24 = local_24 + -1;
    } while (local_24 != (undefined1 *)0x0);
  }
  local_20 = 0;
  *(undefined4 *)(local_c + 0x1cc) = 0xffffffff;
  iStack_40 = 0x6a355e;
  FUN_00406b60(local_c + 0xfc,PTR_DAT_00699da8);
  iStack_40 = 0x6a3571;
  FUN_00406b60(local_c + 0x1c8,PTR_DAT_00699e58);
  iStack_40 = local_8;
  puStack_44 = (undefined1 *)0x6a358d;
  FUN_00406a34(local_c + 0xfc,PTR_DAT_00699da8,1);
  puStack_44 = (undefined1 *)0x6a35a9;
  iStack_40 = iVar4;
  FUN_00406a34(local_c + 0x1c8,PTR_DAT_00699e58,1);
  iStack_40 = 0x6a35b7;
  iVar2 = (**(code **)(*unaff_EBX + 0x90))();
  if (-1 < (int)(*(undefined1 **)(iVar2 + 8) + -1)) {
    iVar4 = 0;
    local_24 = *(undefined1 **)(iVar2 + 8);
    do {
      puStack_44 = &LAB_006a3aa0;
      iStack_48 = *in_FS_OFFSET;
      *in_FS_OFFSET = (int)&iStack_48;
      iStack_4c = 0x6a35e7;
      iStack_40 = (int)register0x00000010 + -4;
      uVar3 = (**(code **)(*unaff_EBX + 0x90))();
      iStack_4c = 0x6a35f2;
      FUN_005ecadc(uVar3,iVar4,&local_7c);
      iStack_4c = 0x6a35ff;
      iVar2 = (**(code **)(*local_7c + 0x34))(local_7c,u_type_006a3be0);
      if ((extraout_EDX_03 == 0) && (iVar2 == 4)) {
        iStack_4c = 0x6a3614;
        uVar3 = (**(code **)(*unaff_EBX + 0x90))();
        iStack_4c = 0x6a361f;
        FUN_005ecadc(uVar3,iVar4,&local_80);
        iStack_4c = 0x6a362c;
        iVar2 = (**(code **)(*local_80 + 0x34))(local_80,&DAT_006a3c20);
        if ((extraout_EDX_04 != 0) || (iVar2 != 0x28)) goto LAB_006a3667;
        iStack_4c = 0x6a3641;
        uVar3 = (**(code **)(*unaff_EBX + 0x90))();
        iStack_4c = 0x6a364c;
        FUN_005ecadc(uVar3,iVar4,&local_84);
        iStack_4c = 0x6a3659;
        uVar3 = (**(code **)(*local_84 + 0x34))(local_84,u_amount_006a3bf0);
        *(undefined4 *)(local_c + 0x1c4) = uVar3;
LAB_006a3a96:
        *in_FS_OFFSET = iStack_48;
      }
      else {
LAB_006a3667:
        iStack_4c = 0x6a3672;
        uVar3 = (**(code **)(*unaff_EBX + 0x90))();
        iStack_4c = 0x6a3680;
        FUN_005ecadc(uVar3,iVar4,&local_88);
        iStack_4c = 0x6a3690;
        iVar2 = (**(code **)(*local_88 + 0x34))(local_88,u_type_006a3be0);
        if ((extraout_EDX_05 == 0) && (iVar2 == 9)) {
          iStack_4c = 0x6a36ad;
          uVar3 = (**(code **)(*unaff_EBX + 0x90))();
          iStack_4c = 0x6a36bb;
          FUN_005ecadc(uVar3,iVar4,&local_8c);
          iStack_4c = 0x6a36cb;
          iVar2 = (**(code **)(*local_8c + 0x34))(local_8c,u_amount_006a3bf0);
          if (extraout_EDX_06 == 0) {
            if (iVar2 != 0) {
LAB_006a36e1:
              puStack_50 = &LAB_006a38b3;
              iStack_54 = *in_FS_OFFSET;
              *in_FS_OFFSET = (int)&iStack_54;
              iStack_58 = 0x6a36fa;
              iStack_4c = (int)register0x00000010 + -4;
              uVar3 = (**(code **)(*unaff_EBX + 0x90))();
              iStack_58 = 0x6a3708;
              FUN_005ecadc(uVar3,iVar4,&local_90);
              iStack_58 = 0x6a3718;
              uVar3 = (**(code **)(*local_90 + 0x34))(local_90,&DAT_006a3c20);
              **(undefined4 **)(local_c + 0xfc) = uVar3;
              iStack_58 = 0x6a3735;
              uVar3 = (**(code **)(*unaff_EBX + 0x90))();
              iStack_58 = 0x6a3743;
              FUN_005ecadc(uVar3,iVar4,&local_94);
              iStack_58 = 0x6a3753;
              uVar3 = (**(code **)(*local_94 + 0x34))(local_94,u_amount_006a3bf0);
              *(undefined4 *)(*(int *)(local_c + 0xfc) + 4) = uVar3;
              iStack_58 = 0x6a376b;
              uVar3 = (**(code **)(*unaff_EBX + 0x90))();
              iStack_58 = 0x6a3779;
              FUN_005ecadc(uVar3,iVar4,&local_9c);
              iStack_58 = 0x6a378f;
              (**(code **)(*local_9c + 0x4c))(local_9c,u_tDesc_006a3c04,&local_98);
              iStack_58 = 0x6a37a7;
              FUN_00405564(*(int *)(local_c + 0xfc) + 0xc,local_98);
              iStack_58 = 0x6a37b2;
              uVar3 = (**(code **)(*unaff_EBX + 0x90))();
              iStack_58 = 0x6a37c0;
              FUN_005ecadc(uVar3,iVar4,&local_a0);
              iStack_58 = 0x6a37d0;
              uVar3 = (**(code **)(*local_a0 + 0x34))(local_a0,&PTR_LAB_006a3c2c);
              *(undefined4 *)(*(int *)(local_c + 0xfc) + 8) = uVar3;
              iStack_58 = 0x6a37e8;
              uVar3 = (**(code **)(*unaff_EBX + 0x90))();
              iStack_58 = 0x6a37f6;
              FUN_005ecadc(uVar3,iVar4,&local_a4);
              iStack_58 = 0x6a3806;
              uVar1 = (**(code **)(*local_a4 + 0x2c))(local_a4,u_lock_006a3c38);
              *(undefined1 *)(*(int *)(local_c + 0xfc) + 0x10) = uVar1;
              local_5c = &LAB_006a3853;
              local_60 = *in_FS_OFFSET;
              *in_FS_OFFSET = (int)&local_60;
              local_64 = (int *)0x6a3839;
              iStack_58 = (int)register0x00000010 + -4;
              iVar5 = FUN_00698d4c(*(undefined4 *)PTR_DAT_007871f4,**(undefined4 **)(local_c + 0xfc)
                                  );
              iVar2 = iStack_58;
              *(undefined4 *)(iVar5 + 0x10) = *(undefined4 *)(*(int *)(local_c + 0xfc) + 8);
              *in_FS_OFFSET = local_60;
              iStack_58 = 0;
              local_5c = (undefined1 *)0x2;
              local_60 = 0x6a386c;
              uVar3 = (**(code **)(*unaff_EBX + 0x90))(unaff_EBX,*unaff_EBX,iVar2);
              local_60 = 0x6a387a;
              FUN_005ecadc(uVar3,iVar4,&local_a8);
              local_60 = 0x6a388a;
              (**(code **)(*local_a8 + 0x34))(local_a8,u_price_006a3c48);
              local_60 = 0x6a388f;
              uVar3 = FUN_00406420();
              *(undefined4 *)(*(int *)(local_c + 0xfc) + 0x14) = uVar3;
              *in_FS_OFFSET = iStack_54;
              return;
            }
          }
          else if (0 < extraout_EDX_06) goto LAB_006a36e1;
        }
        iStack_4c = 0x6a38c5;
        uVar3 = (**(code **)(*unaff_EBX + 0x90))();
        iStack_4c = 0x6a38d3;
        FUN_005ecadc(uVar3,iVar4,&local_ac);
        iStack_4c = 0x6a38e3;
        iVar2 = (**(code **)(*local_ac + 0x34))(local_ac,u_type_006a3be0);
        if ((extraout_EDX_07 != 0) || (iVar2 != 7)) goto LAB_006a3a96;
        iStack_4c = 0x6a3900;
        uVar3 = (**(code **)(*unaff_EBX + 0x90))();
        iStack_4c = 0x6a390e;
        FUN_005ecadc(uVar3,iVar4,&local_b0);
        iStack_4c = 0x6a391e;
        iVar2 = (**(code **)(*local_b0 + 0x34))(local_b0,u_amount_006a3bf0);
        if (extraout_EDX_08 != 0) {
          if (0 < extraout_EDX_08) goto LAB_006a3934;
          goto LAB_006a3a96;
        }
        if (iVar2 == 0) goto LAB_006a3a96;
LAB_006a3934:
        iStack_4c = 0x6a393f;
        uVar3 = (**(code **)(*unaff_EBX + 0x90))();
        iStack_4c = 0x6a394d;
        FUN_005ecadc(uVar3,iVar4,&local_b8);
        iStack_4c = 0x6a3963;
        (**(code **)(*local_b8 + 0x4c))(local_b8,u_tDesc_006a3c04,&local_b4);
        iStack_4c = 0x6a3973;
        iVar2 = FUN_00405d80(&DAT_006a3c14,local_b4);
        if (iVar2 != 0) goto LAB_006a3a96;
        puStack_50 = &LAB_006a3a8f;
        iStack_54 = *in_FS_OFFSET;
        *in_FS_OFFSET = (int)&iStack_54;
        iStack_58 = 0x6a3994;
        iStack_4c = (int)register0x00000010 + -4;
        uVar3 = (**(code **)(*unaff_EBX + 0x90))();
        iStack_58 = 0x6a39a2;
        FUN_005ecadc(uVar3,iVar4,&local_bc);
        iStack_58 = 0x6a39b2;
        (**(code **)(*local_bc + 0x34))(local_bc,&DAT_006a3c20);
        iStack_58 = 0x6a39b7;
        uVar3 = FUN_006a31ec();
        *(undefined4 *)(*(int *)(local_c + 0x1c8) + local_20 * 8) = uVar3;
        iStack_58 = 0x6a39d1;
        uVar3 = (**(code **)(*unaff_EBX + 0x90))();
        iStack_58 = 0x6a39df;
        FUN_005ecadc(uVar3,iVar4,&local_c0);
        iStack_58 = 0x6a39ef;
        uVar3 = (**(code **)(*local_c0 + 0x34))(local_c0,u_amount_006a3bf0);
        *(undefined4 *)(*(int *)(local_c + 0x1c8) + 4 + local_20 * 8) = uVar3;
        if ((*(int *)(local_c + 0x1cc) < 0) &&
           (0 < *(int *)(*(int *)(*(int *)(local_c + 0x1c8) + local_20 * 8) + 8))) {
          *(int *)(local_c + 0x1cc) = local_20;
LAB_006a3a42:
          iVar2 = *(int *)(*(int *)(*(int *)(local_c + 0x1c8) + local_20 * 8) + 8);
          if ((iVar2 < *(int *)(*(int *)(*(int *)(local_c + 0x1c8) + *(int *)(local_c + 0x1cc) * 8)
                               + 8)) && (0 < iVar2)) {
            *(int *)(local_c + 0x1cc) = local_20;
          }
          *in_FS_OFFSET = iStack_54;
          return;
        }
        if (-1 < *(int *)(local_c + 0x1cc)) goto LAB_006a3a42;
        iStack_58 = 0x6a3a38;
        FUN_00404cfc();
        *in_FS_OFFSET = iStack_48;
      }
      iVar4 = iVar4 + 1;
      local_24 = local_24 + -1;
    } while (local_24 != (undefined1 *)0x0);
  }
  puStack_44 = (undefined1 *)0x6a3abc;
  iStack_40 = (int)register0x00000010 + -4;
  FUN_006a3240();
  iVar2 = iStack_34;
  *in_FS_OFFSET = (int)puStack_3c;
  iStack_34 = 0x6a3ad9;
  FUN_00407300((int)register0x00000010 + -0x14,puStack_3c,iVar2);
  *in_FS_OFFSET = (int)puStack_30;
  puStack_28 = &LAB_006a3b8a;
  iStack_2c = 0x6a3afc;
  FUN_00405f54(&local_c0,PTR_DAT_005e53f8,3);
  iStack_2c = 0x6a3b07;
  FUN_004059e8(&local_b4);
  iStack_2c = 0x6a3b1d;
  FUN_00405f54(&local_b0,PTR_DAT_005e53f8,6);
  iStack_2c = 0x6a3b28;
  FUN_004059e8(&local_98);
  iStack_2c = 0x6a3b3e;
  FUN_00405f54(&local_94,PTR_DAT_005e53f8,8);
  iStack_2c = 0x6a3b46;
  FUN_004059e8(&local_74);
  iStack_2c = 0x6a3b59;
  FUN_00405f54(&local_70,PTR_DAT_005e53f8,4);
  iStack_2c = 0x6a3b61;
  FUN_004059e8(&local_60);
  iStack_2c = 0x6a3b6f;
  FUN_00405f08(&local_5c,PTR_DAT_006cc510);
  iStack_2c = 0x6a3b77;
  FUN_00407300((int)register0x00000010 + -0x14);
  iStack_2c = 0x6a3b7f;
  FUN_004052dc(&local_10);
  return;
}

