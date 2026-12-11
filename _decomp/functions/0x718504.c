// rea decompile_all
// name: FUN_00718504
// address: 0x718504
// body: available
// range: 0x718504-0x718a38 inclusive
// range: 0x718a43-0x718b9e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x718533 (push 0x718b9f followed by fs-segment stack chaining); handler 0x718b9f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x718545 (push 0x718a39 followed by fs-segment stack chaining); handler 0x718a39 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00718504(int param_1)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  undefined2 extraout_var;
  int unaff_EBX;
  int iVar5;
  int *unaff_ESI;
  int *in_FS_OFFSET;
  undefined1 uVar6;
  float10 in_ST0;
  undefined1 local_f8 [4];
  undefined1 local_f4;
  undefined4 local_f0;
  int *local_ec;
  undefined4 local_e8;
  undefined4 local_e4;
  undefined *local_e0;
  undefined4 local_dc;
  int *local_d8;
  int *local_d4;
  undefined1 *local_d0;
  undefined4 local_cc;
  undefined4 local_c8;
  undefined4 local_c4;
  int *local_c0;
  undefined1 *local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  int *local_ac;
  undefined1 *local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  int *local_98;
  undefined *local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  int *local_84;
  int *local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined1 local_74 [8];
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 uStack_5c;
  undefined *puStack_58;
  undefined *puStack_54;
  undefined4 uStack_50;
  undefined *puStack_4c;
  undefined *puStack_48;
  undefined1 *puStack_44;
  undefined4 *puStack_40;
  undefined4 *puStack_3c;
  undefined4 uStack_38;
  int iStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_20;
  undefined4 local_10;
  undefined1 local_9;
  undefined4 local_8;
  
  local_10 = 0x1e;
  do {
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_20 = (undefined1 *)0x718528;
  local_8 = param_1;
  FUN_00405e38(local_74,PTR_DAT_006cc4e0);
  puStack_24 = &LAB_00718b9f;
  puStack_28 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_28;
  local_9 = 0;
  uVar6 = 1;
  puStack_30 = &LAB_00718a39;
  iStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_34;
  local_6c = 0;
  local_68 = 0;
  local_64 = 0;
  local_60 = 0;
  uStack_38 = 0x71857a;
  puStack_2c = local_74 + 0x70;
  local_20 = local_74 + 0x70;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCFishUsePearl_00718c00,
               s_http___nc_qzone_qq_com_cgi_bin_c_00718bbc);
  uStack_38 = 1;
  puStack_3c = &local_10;
  puStack_40 = (undefined4 *)0x71858f;
  FUN_006ebda4(local_8,CONCAT22(extraout_var,0xc3),local_74);
  puStack_40 = (undefined4 *)0x71859a;
  FUN_00405b74(&local_78,local_10);
  puStack_40 = (undefined4 *)0x7185a5;
  FUN_005e5b04(local_78,local_74 + 0x5c);
  puStack_40 = (undefined4 *)0x7185b5;
  (**(code **)(*unaff_ESI + 0x4c))(unaff_ESI,u_ecode_00718c14,&local_7c);
  puStack_40 = (undefined4 *)0x7185c2;
  FUN_00405cb0(local_7c,&DAT_00718c24);
  if ((bool)uVar6) {
    local_9 = 1;
    puStack_40 = (undefined4 *)0x7185d9;
    puStack_44 = (undefined1 *)(**(code **)(*unaff_ESI + 0x34))(unaff_ESI,u_free_stamp_00718c2c);
    puStack_48 = (undefined *)0x7185e5;
    FUN_006cdb5c(PTR_DAT_006cc700);
    *(double *)(local_8 + 0x5e0) = (double)in_ST0;
    puStack_40 = (undefined4 *)0x7185fc;
    iVar2 = (**(code **)(*unaff_ESI + 0x34))(unaff_ESI,u_free_times_00718c48);
    *(int *)(local_8 + 0x5e8) = 5 - iVar2;
    puStack_40 = (undefined4 *)0x718619;
    iVar2 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,&PTR_DAT_00718c64);
    iVar2 = *(int *)(iVar2 + 8);
    if (-1 < iVar2 + -1) {
      iVar5 = 0;
      do {
        puStack_40 = (undefined4 *)0x718635;
        uVar3 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,&PTR_DAT_00718c64);
        puStack_40 = (undefined4 *)0x71863f;
        FUN_005ecadc(uVar3,iVar5,&local_80);
        puStack_40 = (undefined4 *)0x71864c;
        iVar4 = (**(code **)(*local_80 + 0x34))(local_80,u_type_00718c70);
        if (iVar4 < 0x1f) {
          if (iVar4 == 0x1e) {
            puStack_40 = (undefined4 *)0x71876a;
            FUN_004055e8(&local_a4,unaff_EBX,&DAT_00718cc0);
            puStack_40 = (undefined4 *)0x71877b;
            FUN_00405b74(&local_a0,local_a4);
            puStack_40 = (undefined4 *)local_a0;
            puStack_44 = (undefined1 *)0x71878e;
            uVar3 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,&PTR_DAT_00718c64);
            puStack_44 = (undefined1 *)0x71879b;
            FUN_005ecadc(uVar3,iVar5,&local_ac);
            puStack_44 = (undefined1 *)0x7187b1;
            (**(code **)(*local_ac + 0x4c))(local_ac,&PTR_LAB_00718ca8,&local_a8);
            puStack_44 = local_a8;
            puStack_48 = &DAT_00718cb4;
            puStack_4c = (undefined *)0x7187cc;
            FUN_00405c68(&local_9c,3);
            puStack_40 = (undefined4 *)0x7187da;
            FUN_00405564(local_74 + 0x60,local_9c);
          }
          else if (iVar4 == 6) {
            puStack_40 = (undefined4 *)0x7187f2;
            FUN_004055e8(&local_b8,unaff_EBX,&DAT_00718cd0);
            puStack_40 = (undefined4 *)0x718803;
            FUN_00405b74(&local_b4,local_b8);
            puStack_40 = (undefined4 *)local_b4;
            puStack_44 = (undefined1 *)0x718816;
            uVar3 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,&PTR_DAT_00718c64);
            puStack_44 = (undefined1 *)0x718823;
            FUN_005ecadc(uVar3,iVar5,&local_c0);
            puStack_44 = (undefined1 *)0x718839;
            (**(code **)(*local_c0 + 0x4c))(local_c0,&PTR_LAB_00718ca8,&local_bc);
            puStack_44 = local_bc;
            puStack_48 = &DAT_00718cb4;
            puStack_4c = (undefined *)0x718854;
            FUN_00405c68(&local_b0,3);
            puStack_40 = (undefined4 *)0x718862;
            FUN_00405564(local_74 + 0x60,local_b0);
          }
          else if (iVar4 == 0x18) {
            puStack_40 = (undefined4 *)0x7188fc;
            uVar3 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,&PTR_DAT_00718c64);
            puStack_40 = (undefined4 *)0x718909;
            FUN_005ecadc(uVar3,iVar5,&local_d8);
            puStack_40 = (undefined4 *)0x718919;
            uVar3 = (**(code **)(*local_d8 + 0x34))(local_d8,&DAT_00718c80);
            puStack_40 = (undefined4 *)0x718923;
            local_20 = (undefined1 *)FUN_007057b8(local_8,uVar3);
            if (local_20 != (undefined1 *)0x0) {
              puStack_44 = *(undefined1 **)(local_20 + 4);
              puStack_48 = &DAT_00718ca0;
              puStack_4c = (undefined *)0x71894e;
              FUN_0040565c(&local_e4,3);
              puStack_4c = (undefined *)0x71895f;
              FUN_00405b74(&local_e0,local_e4);
              puStack_4c = local_e0;
              uStack_50 = 0x718972;
              uVar3 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,&PTR_DAT_00718c64);
              uStack_50 = 0x71897f;
              FUN_005ecadc(uVar3,iVar5,&local_ec);
              uStack_50 = 0x718995;
              (**(code **)(*local_ec + 0x4c))(local_ec,&PTR_LAB_00718ca8,&local_e8);
              uStack_50 = local_e8;
              puStack_54 = &DAT_00718cb4;
              puStack_58 = (undefined *)0x7189b0;
              FUN_00405c68(&local_dc,3);
              puStack_40 = (undefined4 *)0x7189be;
              FUN_00405564(local_74 + 0x60,local_dc);
            }
          }
        }
        else if (iVar4 == 0x27) {
          puStack_40 = (undefined4 *)0x71887a;
          FUN_004055e8(&local_cc,unaff_EBX,&DAT_00718ce0);
          puStack_40 = (undefined4 *)0x71888b;
          FUN_00405b74(&local_c8,local_cc);
          puStack_40 = (undefined4 *)local_c8;
          puStack_44 = (undefined1 *)0x71889e;
          uVar3 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,&PTR_DAT_00718c64);
          puStack_44 = (undefined1 *)0x7188ab;
          FUN_005ecadc(uVar3,iVar5,&local_d4);
          puStack_44 = (undefined1 *)0x7188c1;
          (**(code **)(*local_d4 + 0x4c))(local_d4,&PTR_LAB_00718ca8,&local_d0);
          puStack_44 = local_d0;
          puStack_48 = &DAT_00718cb4;
          puStack_4c = (undefined *)0x7188dc;
          FUN_00405c68(&local_c4,3);
          puStack_40 = (undefined4 *)0x7188ea;
          FUN_00405564(local_74 + 0x60,local_c4);
        }
        else if (iVar4 == 0x59) {
          puStack_40 = (undefined4 *)0x71868d;
          uVar3 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,&PTR_DAT_00718c64);
          puStack_40 = (undefined4 *)0x718697;
          FUN_005ecadc(uVar3,iVar5,&local_84);
          puStack_40 = (undefined4 *)0x7186a4;
          uVar3 = (**(code **)(*local_84 + 0x34))(local_84,&DAT_00718c80);
          puStack_40 = (undefined4 *)0x7186b2;
          iVar4 = FUN_006c2724(*(undefined4 *)PTR_DAT_00787630,uVar3);
          if (iVar4 != 0) {
            puStack_44 = &LAB_00718c90;
            puStack_48 = *(undefined **)(iVar4 + 4);
            puStack_4c = &DAT_00718ca0;
            uStack_50 = 0x7186e2;
            FUN_0040565c(&local_90,4);
            uStack_50 = 0x7186f3;
            FUN_00405b74(&local_8c,local_90);
            uStack_50 = local_8c;
            puStack_54 = (undefined *)0x718706;
            uVar3 = (**(code **)(*unaff_ESI + 0x5c))(unaff_ESI,&PTR_DAT_00718c64);
            puStack_54 = (undefined *)0x718713;
            FUN_005ecadc(uVar3,iVar5,&local_98);
            puStack_54 = (undefined *)0x718729;
            (**(code **)(*local_98 + 0x4c))(local_98,&PTR_LAB_00718ca8,&local_94);
            puStack_54 = local_94;
            puStack_58 = &DAT_00718cb4;
            uStack_5c = 0x718744;
            FUN_00405c68(&local_88,3);
            puStack_40 = (undefined4 *)0x718752;
            FUN_00405564(local_74 + 0x60,local_88);
          }
        }
        iVar5 = iVar5 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
    if (unaff_EBX == 0) {
      puStack_40 = (undefined4 *)0x718a20;
      FUN_006d28f8(PTR_DAT_006cc754,&LAB_00718d14,0xff);
      puStack_40 = (undefined4 *)0x718a2f;
      FUN_006d28f8(PTR_DAT_006cc754,local_10,0);
    }
    else {
      puStack_40 = &local_f0;
      local_f4 = 0xb;
      puStack_44 = (undefined1 *)0x7189f5;
      FUN_0040e878(&LAB_00718cf0,local_f8,0);
      puStack_40 = (undefined4 *)0x718a0a;
      FUN_006d28f8(PTR_DAT_006cc754,local_f0,0xff);
    }
  }
  puVar1 = puStack_28;
  *in_FS_OFFSET = (int)puStack_3c;
  *in_FS_OFFSET = (int)puStack_30;
  puStack_28 = &LAB_00718ba9;
  puStack_2c = (undefined1 *)0x718a5b;
  FUN_004052dc(&local_f0,puStack_30,puVar1);
  puStack_2c = (undefined1 *)0x718a66;
  FUN_00407300(&local_ec);
  puStack_2c = (undefined1 *)0x718a71;
  FUN_004059e8(&local_e8);
  puStack_2c = (undefined1 *)0x718a7c;
  FUN_004052dc(&local_e4);
  puStack_2c = (undefined1 *)0x718a8c;
  FUN_00405a00(&local_e0,2);
  puStack_2c = (undefined1 *)0x718aa2;
  FUN_00405f54(&local_d8,PTR_DAT_005e53f8,2);
  puStack_2c = (undefined1 *)0x718aad;
  FUN_004059e8(&local_d0);
  puStack_2c = (undefined1 *)0x718ab8;
  FUN_004052dc(&local_cc);
  puStack_2c = (undefined1 *)0x718ac8;
  FUN_00405a00(&local_c8,2);
  puStack_2c = (undefined1 *)0x718ad3;
  FUN_00407300(&local_c0);
  puStack_2c = (undefined1 *)0x718ade;
  FUN_004059e8(&local_bc);
  puStack_2c = (undefined1 *)0x718ae9;
  FUN_004052dc(&local_b8);
  puStack_2c = (undefined1 *)0x718af9;
  FUN_00405a00(&local_b4,2);
  puStack_2c = (undefined1 *)0x718b04;
  FUN_00407300(&local_ac);
  puStack_2c = (undefined1 *)0x718b0f;
  FUN_004059e8(&local_a8);
  puStack_2c = (undefined1 *)0x718b1a;
  FUN_004052dc(&local_a4);
  puStack_2c = (undefined1 *)0x718b2a;
  FUN_00405a00(&local_a0,2);
  puStack_2c = (undefined1 *)0x718b35;
  FUN_00407300(&local_98);
  puStack_2c = (undefined1 *)0x718b40;
  FUN_004059e8(&local_94);
  puStack_2c = (undefined1 *)0x718b4b;
  FUN_004052dc(&local_90);
  puStack_2c = (undefined1 *)0x718b5b;
  FUN_00405a00(&local_8c,2);
  puStack_2c = (undefined1 *)0x718b6e;
  FUN_00405f54(&local_84,PTR_DAT_005e53f8,2);
  puStack_2c = (undefined1 *)0x718b7b;
  FUN_00405a00(&local_7c,2);
  puStack_2c = (undefined1 *)0x718b89;
  FUN_00405f08(local_74,PTR_DAT_006cc4e0);
  puStack_2c = (undefined1 *)0x718b91;
  FUN_00407300(local_74 + 0x5c);
  puStack_2c = (undefined1 *)0x718b9e;
  FUN_00405300(local_74 + 0x60,2);
  return;
}

