// rea decompile_all
// name: FUN_00742bac
// address: 0x742bac
// body: available
// range: 0x742bac-0x74313c inclusive
// range: 0x743147-0x743272 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x742bdd (push 0x743273 followed by fs-segment stack chaining); handler 0x743273 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x742beb (push 0x74313d followed by fs-segment stack chaining); handler 0x74313d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00742bac(int param_1,int param_2)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  int extraout_EDX_03;
  undefined4 unaff_EBX;
  int iVar6;
  int *unaff_ESI;
  int *unaff_EDI;
  int *in_FS_OFFSET;
  bool bVar7;
  undefined1 uVar8;
  undefined4 local_ec;
  undefined4 local_e8;
  undefined4 local_e4;
  undefined4 local_e0;
  undefined4 local_dc;
  undefined4 local_d8;
  undefined4 local_d4;
  int local_d0;
  uint local_cc;
  undefined4 local_c8;
  int local_c4;
  undefined4 local_c0;
  undefined4 local_bc;
  int *local_b8;
  int *local_b4;
  undefined4 local_b0;
  int *local_ac;
  int *local_a8;
  undefined4 local_a4;
  int *local_a0;
  int *local_9c;
  int *local_98;
  int *local_94;
  undefined4 local_90;
  int *local_8c;
  uint local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 uStack_70;
  undefined *local_6c;
  undefined4 local_68;
  undefined *local_64;
  undefined4 local_60;
  undefined1 *puStack_5c;
  undefined4 uStack_58;
  int local_54;
  int local_50;
  undefined *puStack_4c;
  undefined4 uStack_48;
  undefined *puStack_44;
  uint uStack_40;
  undefined *puStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  int iStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  int *local_20;
  undefined4 local_1c;
  undefined1 auStack_a [6];
  
  iVar5 = 0x1d;
  do {
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  local_1c = (undefined1 *)0x742bd2;
  FUN_00405e38(&local_74,PTR_DAT_006cc4e0);
  local_20 = (int *)&LAB_00743273;
  puStack_24 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_24;
  uVar8 = 1;
  puStack_2c = &LAB_0074313d;
  iStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_30;
  uStack_34 = 0x742c04;
  puStack_28 = auStack_a + 6;
  local_1c = auStack_a + 6;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCHBOrderCommit_007432c8,
               s_http___nc__s_qq_com_cgi_bin_cgi__0074328c);
  local_6c = (undefined *)0x0;
  local_68 = 0;
  local_64 = (undefined *)0x0;
  local_60 = 0;
  local_50 = param_2 >> 0x1f;
  uStack_34 = 1;
  puStack_38 = auStack_a + -6;
  puStack_3c = (undefined *)0x742c3f;
  local_54 = param_2;
  FUN_006ebda4(param_1,CONCAT22((short)(param_2 >> 0x1f),0x90),&local_74);
  puStack_3c = (undefined *)0x742c4a;
  FUN_00405b74(&local_78,unaff_EBX);
  puStack_3c = (undefined *)0x742c55;
  FUN_005e5b04(local_78,auStack_a + -10);
  puStack_3c = (undefined *)0x742c65;
  (**(code **)(*unaff_ESI + 0x4c))(unaff_ESI,u_ecode_007432dc,&local_7c);
  puStack_3c = (undefined *)0x742c72;
  FUN_00405cb0(local_7c,&DAT_007432ec);
  if (!(bool)uVar8) {
    puStack_3c = (undefined *)0x743119;
    (**(code **)(*unaff_ESI + 0x4c))(unaff_ESI,u_ecode_007432dc,&local_ec);
    puStack_3c = (undefined *)0x743129;
    FUN_00405cb0(local_ec,&DAT_0074347c);
    if ((bool)uVar8) {
      puStack_3c = (undefined *)0x743133;
      FUN_006ff420(param_1);
    }
    goto LAB_00743133;
  }
  puStack_3c = (undefined *)0x742c8b;
  uVar2 = (**(code **)(**(int **)(param_1 + 0x238) + 0x5c))
                    (*(int **)(param_1 + 0x238),u_tasks_007432f4);
  puStack_3c = (undefined *)0x742c97;
  FUN_005ecadc(uVar2,param_2 + -1,auStack_a + -0xe);
  puStack_3c = (undefined *)0x742ca4;
  iVar5 = (**(code **)(*unaff_EDI + 0x5c))(unaff_EDI,u_rewards_00743304);
  iVar5 = *(int *)(iVar5 + 8);
  puStack_3c = (undefined *)0x742cb4;
  FUN_00405374(&local_1c,&DAT_0074331c);
  if (-1 < iVar5 + -1) {
    iVar6 = 0;
    do {
      puStack_3c = (undefined *)0x742ccd;
      FUN_00405b74(&local_84,local_1c);
      puStack_3c = (undefined *)local_84;
      uStack_40 = 0x742cdd;
      uVar2 = (**(code **)(*unaff_EDI + 0x5c))(unaff_EDI,u_rewards_00743304);
      uStack_40 = 0x742cea;
      FUN_005ecadc(uVar2,iVar6,&local_8c);
      uStack_40 = 0x742d00;
      (**(code **)(*local_8c + 0x4c))(local_8c,u_name_0074332c,&local_88);
      uStack_40 = local_88;
      puStack_44 = &DAT_0074333c;
      uStack_48 = 0x742d18;
      uVar2 = (**(code **)(*unaff_EDI + 0x5c))(unaff_EDI,u_rewards_00743304);
      uStack_48 = 0x742d25;
      FUN_005ecadc(uVar2,iVar6,&local_94);
      uStack_48 = 0x742d3b;
      (**(code **)(*local_94 + 0x4c))(local_94,&DAT_00743344,&local_90);
      uStack_48 = local_90;
      puStack_4c = &DAT_00743350;
      local_50 = 0x742d53;
      FUN_00405c68(&local_80,5);
      local_50 = 0x742d5e;
      FUN_00405564(&local_1c,local_80);
      local_50 = 0x742d6b;
      uVar2 = (**(code **)(*unaff_EDI + 0x5c))(unaff_EDI,u_rewards_00743304);
      local_50 = 0x742d78;
      FUN_005ecadc(uVar2,iVar6,&local_98);
      local_50 = 0x742d88;
      iVar3 = (**(code **)(*local_98 + 0x34))(local_98,u_type_00743358);
      if (iVar3 == 6) {
        puStack_3c = (undefined *)0x742dad;
        uVar2 = (**(code **)(*unaff_EDI + 0x5c))(unaff_EDI,u_rewards_00743304);
        puStack_3c = (undefined *)0x742dba;
        FUN_005ecadc(uVar2,iVar6,&local_9c);
        puStack_3c = (undefined *)0x742dca;
        uStack_40 = (**(code **)(*local_9c + 0x34))(local_9c,&DAT_00743344);
        puStack_44 = (undefined *)0x742de0;
        puStack_3c = (undefined *)extraout_EDX;
        uVar4 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x34))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_NCToday_HMoney_00743368);
        bVar7 = CARRY4(uVar4,uStack_40);
        uStack_40 = uVar4 + uStack_40;
        puStack_3c = (undefined *)(extraout_EDX_00 + (int)puStack_3c + (uint)bVar7);
        puStack_44 = (undefined *)0x742e00;
        (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x38))
                  (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_NCToday_HMoney_00743368);
      }
      else {
        uVar8 = iVar3 == 0x25;
        if ((bool)uVar8) {
          puStack_3c = (undefined *)0x742e77;
          uVar2 = (**(code **)(*unaff_EDI + 0x5c))(unaff_EDI,u_rewards_00743304);
          puStack_3c = (undefined *)0x742e84;
          FUN_005ecadc(uVar2,iVar6,&local_a8);
          puStack_3c = (undefined *)0x742e9a;
          (**(code **)(*local_a8 + 0x4c))(local_a8,u_name_0074332c,&local_a4);
          puStack_3c = (undefined *)0x742eaa;
          FUN_00405cb0(local_a4,&DAT_007433a8);
          if ((bool)uVar8) {
            puStack_3c = (undefined *)0x742eb9;
            uVar2 = (**(code **)(*unaff_EDI + 0x5c))(unaff_EDI,u_rewards_00743304);
            puStack_3c = (undefined *)0x742ec6;
            FUN_005ecadc(uVar2,iVar6,&local_ac);
            puStack_3c = (undefined *)0x742ed6;
            iVar3 = (**(code **)(*local_ac + 0x34))(local_ac,&DAT_00743344);
            *(int *)(param_1 + 0x244) = *(int *)(param_1 + 0x244) + iVar3;
          }
          else {
            puStack_3c = (undefined *)0x742eee;
            uVar2 = (**(code **)(*unaff_EDI + 0x5c))(unaff_EDI,u_rewards_00743304);
            puStack_3c = (undefined *)0x742efb;
            FUN_005ecadc(uVar2,iVar6,&local_b4);
            puStack_3c = (undefined *)0x742f11;
            (**(code **)(*local_b4 + 0x4c))(local_b4,u_name_0074332c,&local_b0);
            puStack_3c = (undefined *)0x742f21;
            FUN_00405cb0(local_b0,&DAT_007433b4);
            if ((bool)uVar8) {
              puStack_3c = (undefined *)0x742f30;
              uVar2 = (**(code **)(*unaff_EDI + 0x5c))(unaff_EDI,u_rewards_00743304);
              puStack_3c = (undefined *)0x742f3d;
              FUN_005ecadc(uVar2,iVar6,&local_b8);
              puStack_3c = (undefined *)0x742f4d;
              iVar3 = (**(code **)(*local_b8 + 0x34))(local_b8,&DAT_00743344);
              *(int *)(param_1 + 0x23c) = *(int *)(param_1 + 0x23c) + iVar3;
            }
          }
        }
        else if (iVar3 == 0x27) {
          puStack_3c = (undefined *)0x742e12;
          uVar2 = (**(code **)(*unaff_EDI + 0x5c))(unaff_EDI,u_rewards_00743304);
          puStack_3c = (undefined *)0x742e1f;
          FUN_005ecadc(uVar2,iVar6,&local_a0);
          puStack_3c = (undefined *)0x742e2f;
          uStack_40 = (**(code **)(*local_a0 + 0x34))(local_a0,&DAT_00743344);
          puStack_44 = (undefined *)0x742e45;
          puStack_3c = (undefined *)extraout_EDX_01;
          uVar4 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x34))
                            (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_NCToday_HDQ_0074338c);
          bVar7 = CARRY4(uVar4,uStack_40);
          uStack_40 = uVar4 + uStack_40;
          puStack_3c = (undefined *)(extraout_EDX_02 + (int)puStack_3c + (uint)bVar7);
          puStack_44 = (undefined *)0x742e65;
          (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x38))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_NCToday_HDQ_0074338c);
        }
      }
      iVar6 = iVar6 + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  puStack_3c = (undefined *)0x742f6b;
  uVar2 = (**(code **)(*unaff_EDI + 0x34))(unaff_EDI,u_needId_007433c0);
  puStack_3c = (undefined *)0x742f75;
  local_20 = (int *)FUN_007087d8(param_1,uVar2);
  if (local_20 != (int *)0x0) {
    puStack_3c = (undefined *)0x742f8f;
    uStack_40 = (**(code **)(*unaff_EDI + 0x34))(unaff_EDI,u_needNum_007433d4);
    iVar5 = local_20[2] >> 0x1f;
    if (iVar5 == extraout_EDX_03) {
      if (uStack_40 <= (uint)local_20[2]) {
LAB_00742fb3:
        puStack_3c = (undefined *)0x742fc0;
        iVar5 = (**(code **)(*unaff_EDI + 0x34))(unaff_EDI,u_needNum_007433d4);
        local_20[2] = local_20[2] - iVar5;
        puStack_3c = &DAT_007433ec;
        uStack_40 = 0x742fd9;
        FUN_0040d0a8(param_2,&local_cc);
        uStack_40 = local_cc;
        puStack_44 = &DAT_00743400;
        uStack_48 = *(undefined4 *)(*local_20 + 0x10);
        puStack_4c = &DAT_00743414;
        local_50 = 0x743001;
        FUN_0040565c(&local_c8,5);
        local_50 = 0x743012;
        FUN_00405b74(&local_c4,local_c8);
        local_50 = local_c4;
        local_54 = 0x74302b;
        (**(code **)(*unaff_EDI + 0x4c))(unaff_EDI,u_needNum_007433d4,&local_d0);
        local_54 = local_d0;
        uStack_58 = 0x74303f;
        FUN_00405b74(&local_d4,local_1c);
        uStack_58 = local_d4;
        puStack_5c = &LAB_0074341c;
        local_60 = 0x74305d;
        (**(code **)(*unaff_ESI + 0x4c))(unaff_ESI,u_finishcount_00743440,&local_d8);
        local_60 = local_d8;
        local_64 = &DAT_0074345c;
        local_68 = 0x74307c;
        FUN_0040d0a8(*(undefined4 *)(param_1 + 0x244),&local_e0);
        local_68 = 0x74308d;
        FUN_00405b74(&local_dc,local_e0);
        local_68 = local_dc;
        local_6c = &DAT_0074346c;
        uStack_70 = 0x7430ac;
        FUN_0040d0a8(*(undefined4 *)(param_1 + 0x23c),&local_e8);
        uStack_70 = 0x7430bd;
        FUN_00405b74(&local_e4,local_e8);
        uStack_70 = local_e4;
        local_74 = 0x7430d3;
        FUN_00405c68(&local_c0,9);
        puStack_3c = (undefined *)0x7430e4;
        FUN_00405564(&local_bc,local_c0);
        puStack_3c = (undefined *)0x7430f9;
        FUN_006d28f8(PTR_DAT_006cc754,local_bc,0xff);
      }
    }
    else if (extraout_EDX_03 <= iVar5) goto LAB_00742fb3;
  }
  puStack_3c = (undefined *)0x743104;
  FUN_00741d8c(param_1,unaff_ESI);
LAB_00743133:
  iVar5 = iStack_30;
  *in_FS_OFFSET = (int)puStack_38;
  iStack_30 = 0x74314f;
  FUN_00407300(auStack_a + -10,puStack_38,iVar5);
  puVar1 = puStack_24;
  *in_FS_OFFSET = (int)puStack_2c;
  puStack_24 = &LAB_0074327d;
  puStack_28 = (undefined1 *)0x743167;
  FUN_004059e8(&local_ec,puStack_2c,puVar1);
  puStack_28 = (undefined1 *)0x743172;
  FUN_004052dc(&local_e8);
  puStack_28 = (undefined1 *)0x74317d;
  FUN_004059e8(&local_e4);
  puStack_28 = (undefined1 *)0x743188;
  FUN_004052dc(&local_e0);
  puStack_28 = (undefined1 *)0x743198;
  FUN_00405a00(&local_dc,4);
  puStack_28 = (undefined1 *)0x7431a8;
  FUN_00405300(&local_cc,2);
  puStack_28 = (undefined1 *)0x7431b8;
  FUN_00405a00(&local_c4,2);
  puStack_28 = (undefined1 *)0x7431c3;
  FUN_004052dc(&local_bc);
  puStack_28 = (undefined1 *)0x7431d9;
  FUN_00405f54(&local_b8,PTR_DAT_005e53f8,2);
  puStack_28 = (undefined1 *)0x7431e4;
  FUN_004059e8(&local_b0);
  puStack_28 = (undefined1 *)0x7431fa;
  FUN_00405f54(&local_ac,PTR_DAT_005e53f8,2);
  puStack_28 = (undefined1 *)0x743205;
  FUN_004059e8(&local_a4);
  puStack_28 = (undefined1 *)0x74321b;
  FUN_00405f54(&local_a0,PTR_DAT_005e53f8,4);
  puStack_28 = (undefined1 *)0x743226;
  FUN_004059e8(&local_90);
  puStack_28 = (undefined1 *)0x743231;
  FUN_00407300(&local_8c);
  puStack_28 = (undefined1 *)0x743241;
  FUN_00405a00(&local_88,5);
  puStack_28 = (undefined1 *)0x74324f;
  FUN_00405f08(&local_74,PTR_DAT_006cc4e0);
  puStack_28 = (undefined1 *)0x743257;
  FUN_004052dc(&local_1c);
  puStack_28 = (undefined1 *)0x74326a;
  FUN_00405f54(auStack_a + -0xe,PTR_DAT_005e53f8,2);
  puStack_28 = (undefined1 *)0x743272;
  FUN_004052dc(auStack_a + -6);
  return;
}

