// rea decompile_all
// name: FUN_0074b488
// address: 0x74b488
// body: available
// range: 0x74b488-0x74b845 inclusive
// range: 0x74b850-0x74b8f0 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74b4b5 (push 0x74b8f1 followed by fs-segment stack chaining); handler 0x74b8f1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74b4c3 (push 0x74b846 followed by fs-segment stack chaining); handler 0x74b846 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x0074b710) */
/* WARNING: Removing unreachable block (ram,0x0074b5e3) */

void FUN_0074b488(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  uint uVar3;
  undefined4 uVar4;
  int iVar5;
  int extraout_EDX;
  undefined2 extraout_var;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  undefined4 unaff_EBX;
  int iVar6;
  int *unaff_ESI;
  int *in_FS_OFFSET;
  undefined1 uVar7;
  float10 in_ST0;
  float10 in_ST1;
  int *local_a4;
  undefined4 local_a0;
  int *local_9c;
  int *local_98;
  undefined4 local_94;
  undefined4 local_90;
  undefined1 local_8c [4];
  undefined1 local_88 [4];
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined1 local_78 [4];
  undefined1 local_74 [4];
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_48;
  undefined1 *puStack_44;
  undefined8 local_40;
  int *piStack_38;
  undefined4 *puStack_34;
  undefined1 *puStack_30;
  undefined1 *local_2c;
  undefined1 *puStack_28;
  int iStack_24;
  undefined1 *puStack_20;
  undefined4 uStack_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  iVar5 = 0x14;
  do {
    local_8 = 0;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  uStack_1c = (undefined1 *)0x74b4aa;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_20 = &LAB_0074b8f1;
  iStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_24;
  local_2c = &LAB_0074b846;
  puStack_30 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_30;
  puStack_34 = *(undefined4 **)(param_1 + 0x67c);
  piStack_38 = *(int **)(param_1 + 0x678);
  local_40 = (double)CONCAT44(0x74b4dc,(undefined4)local_40);
  puStack_28 = local_64 + 0x60;
  uStack_1c = local_64 + 0x60;
  FUN_006e7914(PTR_DAT_006cc700);
  local_40 = (double)in_ST0;
  puStack_44 = (undefined1 *)0x74b4e8;
  uVar3 = FUN_004ad508();
  uVar7 = extraout_EDX == 0;
  if ((bool)uVar7) {
    uVar7 = uVar3 == 8;
    if (7 < uVar3) {
LAB_0074b503:
      puStack_34 = (undefined4 *)0x74b50d;
      FUN_006e7914(PTR_DAT_006cc700);
      *(double *)(param_1 + 0x678) = (double)in_ST1;
      puStack_34 = (undefined4 *)0x74b52a;
      FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCTimeAskNPC_0074b944,
                   s_https___nc__s_qq_com_cgi_bin_que_0074b90c);
      local_5c = 0;
      local_58 = 0;
      local_54 = 0;
      local_50 = 0;
      puStack_34 = (undefined4 *)0x1;
      piStack_38 = &local_8;
      local_40 = (double)CONCAT44(0x74b55a,(undefined4)local_40);
      FUN_006ebda4(param_1,CONCAT22(extraout_var,0x59),local_64);
      local_40 = (double)CONCAT44(0x74b565,(undefined4)local_40);
      FUN_00405b74(&local_68,local_8);
      local_40 = (double)CONCAT44(0x74b570,(undefined4)local_40);
      FUN_005e5b04(local_68,local_64 + 0x50);
      local_40 = (double)CONCAT44(0x74b580,(undefined4)local_40);
      (**(code **)(*unaff_ESI + 0x4c))(unaff_ESI,u_ecode_0074b958,&local_6c);
      puStack_34 = (undefined4 *)0x74b58d;
      FUN_00405cb0(local_6c,&DAT_0074b968);
      if ((bool)uVar7) {
        puStack_34 = (undefined4 *)0x74b5a3;
        (**(code **)(*unaff_ESI + 0x4c))(unaff_ESI,u_qinfo_title_0074b970,&local_70);
        puStack_34 = (undefined4 *)0x74b5ae;
        FUN_00405564(local_64 + 0x54,local_70);
        puStack_34 = (undefined4 *)0x74b5bb;
        cVar2 = (**(code **)(*unaff_ESI + 0x2c))(unaff_ESI,&PTR_DAT_0074b98c);
        if (cVar2 != '\0') {
          if (*(char *)(param_1 + 0x672) == '\0') {
            puStack_34 = (undefined4 *)0x74b5d9;
            (**(code **)(*unaff_ESI + 0x34))(unaff_ESI,u_result_0074b998);
            if ((extraout_EDX_00 == 0) || (-1 < extraout_EDX_00)) {
              puStack_34 = (undefined4 *)0x74b618;
              iVar5 = (**(code **)(*unaff_ESI + 0x34))(unaff_ESI,u_result_0074b998);
              if ((extraout_EDX_01 == 0) && (iVar5 == 1)) {
                puStack_34 = (undefined4 *)local_78;
                piStack_38 = (int *)0x74b633;
                uVar4 = (**(code **)(*unaff_ESI + 0x34))(unaff_ESI,&DAT_0074b9ac);
                puStack_34 = (undefined4 *)0x74b642;
                FUN_006dcf90(PTR_DAT_006cc754,unaff_EBX,uVar4);
              }
            }
            else {
              puStack_34 = (undefined4 *)local_74;
              piStack_38 = (int *)0x74b5f8;
              iVar5 = (**(code **)(*unaff_ESI + 0x34))(unaff_ESI,&DAT_0074b9ac);
              puStack_34 = (undefined4 *)0x74b609;
              FUN_006dcf90(PTR_DAT_006cc754,unaff_EBX,-iVar5);
            }
          }
          *(undefined1 *)(param_1 + 0x672) = 1;
          *in_FS_OFFSET = (int)puStack_30;
          goto LAB_0074b858;
        }
        puStack_34 = (undefined4 *)0x74b66c;
        FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCTimeAnswerNPC_0074b9f8,
                     s_https___nc__s_qq_com_cgi_bin_exc_0074b9bc);
        local_5c = 0;
        local_58 = 0;
        local_54 = 0;
        local_50 = 0;
        puStack_34 = &local_7c;
        piStack_38 = (int *)0x74b69b;
        FUN_006dcf90(PTR_DAT_006cc754,unaff_EBX,0);
        uVar7 = 1;
        piStack_38 = (int *)0x74b6a5;
        puStack_44 = (undefined1 *)FUN_0040d250(local_7c);
        piStack_38 = (int *)0x1;
        local_40._4_4_ = &local_8;
        local_40._0_4_ = 0x74b6c0;
        FUN_006ebda4(param_1,CONCAT22((short)((int)puStack_44 >> 0x1f),0x58),local_64);
        local_40._0_4_ = 0x74b6cb;
        FUN_00405b74(&local_80,local_8);
        local_40._0_4_ = 0x74b6d6;
        FUN_005e5b04(local_80,local_64 + 0x50);
        local_40 = (double)CONCAT44(local_40._4_4_,0x74b6e6);
        (**(code **)(*unaff_ESI + 0x4c))(unaff_ESI,u_ecode_0074b958,&local_84);
        puStack_34 = (undefined4 *)0x74b6f3;
        FUN_00405cb0(local_84,&DAT_0074b968);
        if ((bool)uVar7) {
          puStack_34 = (undefined4 *)0x74b706;
          (**(code **)(*unaff_ESI + 0x34))(unaff_ESI,u_result_0074b998);
          if ((extraout_EDX_02 != 0) && (extraout_EDX_02 < 0)) {
            puStack_30 = local_88;
            puStack_34 = (undefined4 *)0x74b72d;
            FUN_006dcf90(PTR_DAT_006cc754,unaff_EBX,-(int)puStack_44);
            *in_FS_OFFSET = (int)puStack_30;
            goto LAB_0074b858;
          }
          puStack_30 = local_8c;
          puStack_34 = (undefined4 *)0x74b751;
          FUN_006dcf90(PTR_DAT_006cc754,unaff_EBX,puStack_44);
          puStack_34 = (undefined4 *)0x74b75e;
          FUN_00405374(&local_c,&LAB_0074ba10);
          puStack_34 = (undefined4 *)0x74b76b;
          iVar5 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,&PTR_DAT_0074ba30);
          iVar5 = *(int *)(iVar5 + 8);
          if (-1 < iVar5 + -1) {
            iVar6 = 0;
            do {
              puStack_34 = (undefined4 *)0x74b788;
              FUN_00405b74(&local_94,local_c);
              puStack_34 = (undefined4 *)local_94;
              piStack_38 = (int *)0x74b79b;
              uVar4 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,&PTR_DAT_0074ba30);
              piStack_38 = (int *)0x74b7a8;
              FUN_005ecadc(uVar4,iVar6,&local_9c);
              piStack_38 = (int *)0x74b7be;
              (**(code **)(*local_9c + 0x4c))(local_9c,u_name_0074ba3c,&local_98);
              piStack_38 = local_98;
              local_40 = 1.8448285121126037e-306;
              uVar4 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,&PTR_DAT_0074ba30);
              local_40._0_4_ = 0x74b7e3;
              FUN_005ecadc(uVar4,iVar6,&local_a4);
              local_40._0_4_ = 0x74b7f9;
              (**(code **)(*local_a4 + 0x4c))(local_a4,&PTR_LAB_0074ba54,&local_a0);
              local_40 = (double)CONCAT44(local_40._4_4_,local_a0);
              puStack_44 = &LAB_0074ba60;
              local_48 = 0x74b814;
              FUN_00405c68(&local_90,5);
              puStack_34 = (undefined4 *)0x74b822;
              FUN_00405564(&local_c,local_90);
              iVar6 = iVar6 + 1;
              iVar5 = iVar5 + -1;
            } while (iVar5 != 0);
          }
          puStack_34 = (undefined4 *)0x74b83c;
          FUN_006d28f8(PTR_DAT_006cc754,local_c,0xff);
        }
      }
      puVar1 = puStack_28;
      *in_FS_OFFSET = (int)puStack_30;
      puStack_28 = (undefined1 *)0x74b858;
      FUN_00407300(local_64 + 0x50,puStack_30,puVar1);
      goto LAB_0074b858;
    }
  }
  else if (-1 < extraout_EDX) goto LAB_0074b503;
  *in_FS_OFFSET = (int)puStack_30;
LAB_0074b858:
  puVar1 = uStack_1c;
  *in_FS_OFFSET = iStack_24;
  uStack_1c = &LAB_0074b8fb;
  puStack_20 = (undefined1 *)0x74b870;
  FUN_00407300(&local_a4,iStack_24,puVar1);
  puStack_20 = (undefined1 *)0x74b87b;
  FUN_004059e8(&local_a0);
  puStack_20 = (undefined1 *)0x74b886;
  FUN_00407300(&local_9c);
  puStack_20 = (undefined1 *)0x74b896;
  FUN_00405a00(&local_98,3);
  puStack_20 = (undefined1 *)0x74b8a6;
  FUN_00405300(local_8c,2);
  puStack_20 = (undefined1 *)0x74b8b3;
  FUN_00405a00(&local_84,2);
  puStack_20 = (undefined1 *)0x74b8c0;
  FUN_00405300(&local_7c,3);
  puStack_20 = (undefined1 *)0x74b8cd;
  FUN_00405a00(&local_70,3);
  puStack_20 = (undefined1 *)0x74b8db;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_20 = (undefined1 *)0x74b8e3;
  FUN_00407300(local_64 + 0x50);
  puStack_20 = (undefined1 *)0x74b8f0;
  FUN_00405300(local_64 + 0x54,3);
  return;
}

