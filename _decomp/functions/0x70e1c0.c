// rea decompile_all
// name: FUN_0070e1c0
// address: 0x70e1c0
// body: available
// range: 0x70e1c0-0x70e5f3 inclusive
// range: 0x70e5fe-0x70e941 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x70e1ee (push 0x70f063 followed by fs-segment stack chaining); handler 0x70f063 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x70e1fc (push 0x70ee69 followed by fs-segment stack chaining); handler 0x70ee69 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x70e236 (push 0x70e5f4 followed by fs-segment stack chaining); handler 0x70e5f4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x70e618 (push 0x70ee58 followed by fs-segment stack chaining); handler 0x70ee58 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x70e626 (push 0x70e953 followed by fs-segment stack chaining); handler 0x70e953 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x70e68f (push 0x70e942 followed by fs-segment stack chaining); handler 0x70e942 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0070e1c0(undefined4 param_1)

{
  undefined4 *puVar1;
  undefined *puVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  int extraout_EDX_03;
  int extraout_EDX_04;
  int extraout_EDX_05;
  undefined4 unaff_EBX;
  int iVar7;
  int *in_FS_OFFSET;
  undefined1 uVar8;
  undefined4 local_100;
  int *local_fc;
  undefined4 local_f8;
  undefined4 local_f4;
  undefined4 local_f0;
  int *local_ec;
  int *local_e8;
  int *local_e4;
  int *local_e0;
  undefined4 local_dc;
  undefined4 local_d8;
  undefined4 local_d4;
  undefined1 local_d0;
  undefined4 local_cc;
  undefined4 local_c8;
  int *local_c4;
  undefined4 local_c0;
  undefined4 local_bc;
  undefined4 local_b8;
  int *local_b4;
  int *local_b0;
  int *local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  int *local_9c;
  int *local_98;
  int *local_94;
  undefined4 local_90;
  int *local_8c;
  undefined4 local_88;
  undefined4 local_84;
  int *local_80;
  undefined4 local_7c;
  undefined *local_78;
  undefined4 local_74;
  undefined *puStack_70;
  undefined4 *local_6c;
  int local_68;
  undefined4 *local_64;
  undefined *local_60;
  int iStack_5c;
  undefined *puStack_58;
  undefined4 *puStack_54;
  int *piStack_50;
  undefined1 *puStack_4c;
  undefined4 *puStack_48;
  undefined4 uStack_44;
  int iStack_40;
  undefined1 *puStack_3c;
  int iStack_38;
  int iStack_34;
  undefined1 *puStack_30;
  int iStack_2c;
  int iStack_28;
  undefined1 *local_24;
  int *local_20;
  undefined4 local_10;
  int *local_c;
  undefined4 local_8;
  
  local_10 = 0x26;
  do {
    local_8 = 0;
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_20 = (int *)0x70e1e3;
  FUN_00405e38(&local_74,PTR_DAT_006cc4e0);
  local_24 = &LAB_0070f063;
  iStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_28;
  puStack_30 = &LAB_0070ee69;
  iStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_34;
  iStack_38 = 0x70e215;
  iStack_2c = (int)register0x00000010 + -4;
  local_20 = (int *)((int)register0x00000010 + -4);
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCNewAndroid_0070f0c0,
               s_http___nc_qzone_qq_com_cgi_bin_c_0070f07c);
  iStack_38 = 0x70e22b;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCNewAndroidHome_0070f11c,
               s_http___nc_qzone_qq_com_cgi_bin_c_0070f0d8);
  uVar8 = 1;
  puStack_3c = &LAB_0070e5f4;
  iStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_40;
  local_6c = (undefined4 *)0x0;
  local_68 = 0;
  local_64 = (undefined4 *)0x0;
  local_60 = (undefined *)0x0;
  uStack_44 = 1;
  puStack_48 = &local_10;
  puStack_4c = (undefined1 *)0x70e269;
  iStack_38 = (int)register0x00000010 + -4;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0x35),&local_74);
  puStack_4c = (undefined1 *)0x1;
  piStack_50 = &local_10;
  puStack_54 = (undefined4 *)0x70e27d;
  FUN_006ebda4(param_1,CONCAT22(extraout_var_00,0x34),&local_74);
  puStack_54 = (undefined4 *)0x70e288;
  FUN_00405b74(&local_78,local_10);
  puStack_54 = (undefined4 *)0x70e293;
  FUN_005e5b04(local_78,&local_20);
  puStack_54 = (undefined4 *)0x70e29b;
  FUN_004052dc((int)register0x00000010 + -0x14);
  puStack_54 = (undefined4 *)0x70e2ab;
  (**(code **)(*local_20 + 0x4c))(local_20,u_ecode_0070f134,&local_7c);
  puStack_54 = (undefined4 *)0x70e2b8;
  FUN_00405cb0(local_7c,&DAT_0070f144);
  if ((bool)uVar8) {
    puStack_54 = (undefined4 *)0x70e2cb;
    iVar3 = (**(code **)(*local_20 + 0x5c))(local_20,u_gift_0070f14c);
    iVar3 = *(int *)(iVar3 + 8);
    if (-1 < iVar3 + -1) {
      iVar7 = 0;
      do {
        puStack_54 = (undefined4 *)0x70e2e7;
        uVar4 = (**(code **)(*local_20 + 0x5c))(local_20,u_gift_0070f14c);
        puStack_54 = (undefined4 *)0x70e2f1;
        FUN_005ecadc(uVar4,iVar7,&local_80);
        puStack_54 = (undefined4 *)0x70e2fe;
        iVar5 = (**(code **)(*local_80 + 0x34))(local_80,u_type_0070f15c);
        if ((extraout_EDX == 0) && (iVar5 == 1)) {
          puStack_58 = &DAT_0070f170;
          iStack_5c = 0x70e325;
          puStack_54 = (undefined4 *)unaff_EBX;
          uVar4 = (**(code **)(*local_20 + 0x5c))(local_20,u_gift_0070f14c);
          iStack_5c = 0x70e332;
          FUN_005ecadc(uVar4,iVar7,&local_8c);
          iStack_5c = 0x70e342;
          uVar4 = (**(code **)(*local_8c + 0x34))(local_8c,&DAT_0070f178);
          iStack_5c = 0x70e350;
          iVar5 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,uVar4);
          iStack_5c = *(int *)(iVar5 + 0x10);
          local_60 = &DAT_0070f188;
          local_64 = (undefined4 *)0x70e368;
          FUN_0040565c(&local_88,4);
          local_64 = (undefined4 *)0x70e376;
          FUN_00405b74(&local_84,local_88);
          local_64 = &local_84;
          local_68 = 0x70e387;
          uVar4 = (**(code **)(*local_20 + 0x5c))(local_20,u_gift_0070f14c);
          local_68 = 0x70e394;
          FUN_005ecadc(uVar4,iVar7,&local_94);
          local_68 = 0x70e3aa;
          (**(code **)(*local_94 + 0x4c))(local_94,&DAT_0070f190,&local_90);
          puVar1 = puStack_54;
          puStack_54 = (undefined4 *)0x70e3b6;
          FUN_00405ba0(puVar1,local_90);
          puStack_54 = (undefined4 *)0x70e3c1;
          FUN_00405564((int)register0x00000010 + -0x14,local_84);
        }
        else {
          puStack_54 = (undefined4 *)0x70e3d3;
          uVar4 = (**(code **)(*local_20 + 0x5c))(local_20,u_gift_0070f14c);
          puStack_54 = (undefined4 *)0x70e3e0;
          FUN_005ecadc(uVar4,iVar7,&local_98);
          puStack_54 = (undefined4 *)0x70e3f0;
          iVar5 = (**(code **)(*local_98 + 0x34))(local_98,u_type_0070f15c);
          if ((extraout_EDX_00 == 0) && (iVar5 == 6)) {
            puStack_54 = (undefined4 *)0x70e40f;
            uVar4 = (**(code **)(*local_20 + 0x5c))(local_20,u_gift_0070f14c);
            puStack_54 = (undefined4 *)0x70e41c;
            FUN_005ecadc(uVar4,iVar7,&local_9c);
            puStack_54 = (undefined4 *)0x70e42c;
            iVar5 = (**(code **)(*local_9c + 0x34))(local_9c,&DAT_0070f190);
            if (extraout_EDX_01 == 0) {
              if (iVar5 == 0) goto LAB_0070e4b4;
            }
            else if (extraout_EDX_01 < 1) goto LAB_0070e4b4;
            puStack_54 = (undefined4 *)0x70e44d;
            FUN_004055e8(&local_a4,unaff_EBX,&DAT_0070f1a0);
            puStack_54 = (undefined4 *)0x70e45e;
            FUN_00405b74(&local_a0,local_a4);
            puStack_54 = &local_a0;
            puStack_58 = (undefined *)0x70e472;
            uVar4 = (**(code **)(*local_20 + 0x5c))(local_20,u_gift_0070f14c);
            puStack_58 = (undefined *)0x70e47f;
            FUN_005ecadc(uVar4,iVar7,&local_ac);
            puStack_58 = (undefined *)0x70e495;
            (**(code **)(*local_ac + 0x4c))(local_ac,&DAT_0070f190,&local_a8);
            puVar1 = puStack_54;
            puStack_54 = (undefined4 *)0x70e4a1;
            FUN_00405ba0(puVar1,local_a8);
            puStack_54 = (undefined4 *)0x70e4af;
            FUN_00405564((int)register0x00000010 + -0x14,local_a0);
          }
          else {
LAB_0070e4b4:
            puStack_54 = (undefined4 *)0x70e4c1;
            uVar4 = (**(code **)(*local_20 + 0x5c))(local_20,u_gift_0070f14c);
            puStack_54 = (undefined4 *)0x70e4ce;
            FUN_005ecadc(uVar4,iVar7,&local_b0);
            puStack_54 = (undefined4 *)0x70e4de;
            iVar5 = (**(code **)(*local_b0 + 0x34))(local_b0,u_type_0070f15c);
            if ((extraout_EDX_02 == 0) && (iVar5 == 0x17)) {
              puStack_54 = (undefined4 *)0x70e4fd;
              uVar4 = (**(code **)(*local_20 + 0x5c))(local_20,u_gift_0070f14c);
              puStack_54 = (undefined4 *)0x70e50a;
              FUN_005ecadc(uVar4,iVar7,&local_b4);
              puStack_54 = (undefined4 *)0x70e51a;
              uVar4 = (**(code **)(*local_b4 + 0x34))(local_b4,&DAT_0070f178);
              puStack_54 = (undefined4 *)0x70e528;
              local_24 = (undefined1 *)FUN_006c2724(*(undefined4 *)PTR_DAT_00787630,uVar4);
              if (local_24 != (undefined1 *)0x0) {
                puStack_58 = &DAT_0070f170;
                iStack_5c = *(int *)(local_24 + 4);
                local_60 = &DAT_0070f188;
                local_64 = (undefined4 *)0x70e558;
                puStack_54 = (undefined4 *)unaff_EBX;
                FUN_0040565c(&local_bc,4);
                local_64 = (undefined4 *)0x70e569;
                FUN_00405b74(&local_b8,local_bc);
                local_64 = &local_b8;
                local_68 = 0x70e57d;
                uVar4 = (**(code **)(*local_20 + 0x5c))(local_20,u_gift_0070f14c);
                local_68 = 0x70e58a;
                FUN_005ecadc(uVar4,iVar7,&local_c4);
                local_68 = 0x70e5a0;
                (**(code **)(*local_c4 + 0x4c))(local_c4,&DAT_0070f190,&local_c0);
                puVar1 = puStack_54;
                puStack_54 = (undefined4 *)0x70e5ac;
                FUN_00405ba0(puVar1,local_c0);
                puStack_54 = (undefined4 *)0x70e5ba;
                FUN_00405564((int)register0x00000010 + -0x14,local_b8);
              }
            }
          }
        }
        iVar7 = iVar7 + 1;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
    }
    puStack_54 = (undefined4 *)0x70e5d5;
    FUN_004055e8(&local_c8,&LAB_0070f1b0,unaff_EBX);
    puStack_54 = (undefined4 *)0x70e5ea;
    FUN_006d28f8(PTR_DAT_006cc754,local_c8,0xff);
  }
  puVar1 = puStack_48;
  *in_FS_OFFSET = (int)piStack_50;
  puStack_48 = (undefined4 *)0x70e60a;
  local_c = (int *)FUN_0040437c(PTR_PTR_00426744,1,puVar1);
  puStack_4c = &LAB_0070ee58;
  piStack_50 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&piStack_50;
  puStack_58 = &LAB_0070e953;
  iStack_5c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_5c;
  local_60 = (undefined *)0x70e63e;
  puStack_54 = (undefined4 *)((int)register0x00000010 + -4);
  puStack_48 = (undefined4 *)((int)register0x00000010 + -4);
  FUN_004055e8(&local_8,s_https___hydra_qzone_qq_com_cgi_b_0070f1d0,*(undefined4 *)PTR_DAT_00787348)
  ;
  local_60 = (undefined *)0x70e646;
  (**(code **)(*local_c + 0x44))();
  local_60 = (undefined *)0x70e658;
  FUN_0042afa4(local_c,s_packid_0070f220,&DAT_0070f214);
  local_60 = (undefined *)0x70e66a;
  FUN_0042afa4(local_c,s_actid_0070f240,&DAT_0070f230);
  local_60 = (undefined *)0x70e67c;
  FUN_0042afa4(local_c,s_appid_0070f25c,&DAT_0070f250);
  local_60 = (undefined *)0x70e681;
  iVar3 = FUN_0061d548();
  local_64 = (undefined4 *)&LAB_0070e942;
  local_68 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_68;
  local_6c = &local_cc;
  local_d4 = *(undefined4 *)PTR_DAT_00787348;
  local_d0 = 0xb;
  puStack_70 = (undefined *)0x70e6bd;
  local_60 = (undefined *)((int)register0x00000010 + -4);
  FUN_0040e878(local_8,&local_d4,0);
  local_6c = (undefined4 *)0x70e6ce;
  FUN_00405330(iVar3 + 0x38,local_cc);
  uVar8 = iVar3 + 0x4c == 0;
  local_6c = (undefined4 *)0x70e6e1;
  FUN_00405330(iVar3 + 0x4c,*(undefined4 *)PTR_DAT_00787388);
  *(undefined4 *)(iVar3 + 0x50) = *(undefined4 *)PTR_DAT_0078681c;
  *(undefined4 *)(iVar3 + 0x3c) = *(undefined4 *)PTR_DAT_00786504;
  local_6c = (undefined4 *)0x70e709;
  (**(code **)(**(int **)(iVar3 + 0x30) + 8))(*(int **)(iVar3 + 0x30),local_c);
  local_6c = (undefined4 *)0x70e711;
  FUN_0061e39c(iVar3);
  local_6c = (undefined4 *)0x70e71c;
  FUN_0061d6b4(iVar3,&local_10);
  local_6c = (undefined4 *)0x70e72a;
  FUN_00405b74(&local_d8,local_10);
  local_6c = (undefined4 *)0x70e738;
  FUN_005e5b04(local_d8,&local_20);
  local_6c = (undefined4 *)0x70e740;
  FUN_004052dc((int)register0x00000010 + -0x14);
  local_6c = (undefined4 *)0x70e753;
  (**(code **)(*local_20 + 0x4c))(local_20,u_ecode_0070f134,&local_dc);
  local_6c = (undefined4 *)0x70e763;
  FUN_00405cb0(local_dc,&DAT_0070f144);
  if ((bool)uVar8) {
    local_6c = (undefined4 *)0x70e776;
    iVar7 = (**(code **)(*local_20 + 0x5c))(local_20,u_item_0070f268);
    iVar7 = *(int *)(iVar7 + 8);
    if (-1 < iVar7 + -1) {
      iVar5 = 0;
      do {
        local_6c = (undefined4 *)0x70e792;
        uVar4 = (**(code **)(*local_20 + 0x5c))(local_20,u_item_0070f268);
        local_6c = (undefined4 *)0x70e79f;
        FUN_005ecadc(uVar4,iVar5,&local_e0);
        local_6c = (undefined4 *)0x70e7af;
        iVar6 = (**(code **)(*local_e0 + 0x34))(local_e0,u_type_0070f15c);
        if ((extraout_EDX_03 == 0) && (iVar6 == 0x65)) {
          puStack_70 = &DAT_0070f170;
          local_74 = 0x70e7ce;
          uVar4 = (**(code **)(*local_20 + 0x5c))(local_20,u_item_0070f268);
          local_74 = 0x70e7db;
          FUN_005ecadc(uVar4,iVar5,&local_e4);
          local_74 = 0x70e7eb;
          uVar4 = (**(code **)(*local_e4 + 0x34))(local_e4,&DAT_0070f178);
          local_74 = 0x70e7f9;
          iVar6 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,uVar4);
          local_74 = *(undefined4 *)(iVar6 + 0x10);
          local_78 = &DAT_0070f27c;
          local_7c = 0x70e80e;
          FUN_0040565c((int)register0x00000010 + -0x14,4);
        }
        else {
          local_6c = (undefined4 *)0x70e820;
          uVar4 = (**(code **)(*local_20 + 0x5c))(local_20,u_item_0070f268);
          local_6c = (undefined4 *)0x70e82d;
          FUN_005ecadc(uVar4,iVar5,&local_e8);
          local_6c = (undefined4 *)0x70e83d;
          iVar6 = (**(code **)(*local_e8 + 0x34))(local_e8,u_type_0070f15c);
          if ((extraout_EDX_04 == 0) && (iVar6 == 0x6a)) {
            local_6c = (undefined4 *)0x70e85c;
            uVar4 = (**(code **)(*local_20 + 0x5c))(local_20,u_item_0070f268);
            local_6c = (undefined4 *)0x70e869;
            FUN_005ecadc(uVar4,iVar5,&local_ec);
            local_6c = (undefined4 *)0x70e879;
            iVar6 = (**(code **)(*local_ec + 0x34))(local_ec,&DAT_0070f190);
            if (extraout_EDX_05 == 0) {
              if (iVar6 != 0) {
LAB_0070e887:
                local_6c = (undefined4 *)0x70e89a;
                FUN_004055e8(&local_f4,unaff_EBX,&DAT_0070f1a0);
                local_6c = (undefined4 *)0x70e8ab;
                FUN_00405b74(&local_f0,local_f4);
                local_6c = &local_f0;
                puStack_70 = (undefined *)0x70e8bf;
                uVar4 = (**(code **)(*local_20 + 0x5c))(local_20,u_item_0070f268);
                puStack_70 = (undefined *)0x70e8cc;
                FUN_005ecadc(uVar4,iVar5,&local_fc);
                puStack_70 = (undefined *)0x70e8e2;
                (**(code **)(*local_fc + 0x4c))(local_fc,&DAT_0070f190,&local_f8);
                puVar1 = local_6c;
                local_6c = (undefined4 *)0x70e8ee;
                FUN_00405ba0(puVar1,local_f8);
                local_6c = (undefined4 *)0x70e8fc;
                FUN_00405564((int)register0x00000010 + -0x14,local_f0);
              }
            }
            else if (0 < extraout_EDX_05) goto LAB_0070e887;
          }
        }
        iVar5 = iVar5 + 1;
        iVar7 = iVar7 + -1;
      } while (iVar7 != 0);
    }
    local_6c = (undefined4 *)0x70e917;
    FUN_004055e8(&local_100,&LAB_0070f288,unaff_EBX);
    local_6c = (undefined4 *)0x70e92c;
    FUN_006d28f8(PTR_DAT_006cc754,local_100,0xff);
  }
  puVar2 = local_60;
  *in_FS_OFFSET = local_68;
  local_60 = &LAB_0070e949;
  local_64 = (undefined4 *)0x70e941;
  FUN_0061d554(iVar3,local_68,puVar2);
  return;
}

