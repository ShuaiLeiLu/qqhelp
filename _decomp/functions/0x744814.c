// rea decompile_all
// name: FUN_00744814
// address: 0x744814
// body: available
// range: 0x744814-0x7449af inclusive
// range: 0x744ba7-0x744c3b inclusive
// range: 0x744d68-0x744da0 inclusive
// range: 0x744dab-0x744e13 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x744842 (push 0x744e14 followed by fs-segment stack chaining); handler 0x744e14 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x744850 (push 0x744da1 followed by fs-segment stack chaining); handler 0x744da1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00744814(int param_1)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined2 extraout_var;
  int *unaff_EBX;
  int iVar6;
  int *in_FS_OFFSET;
  undefined1 uVar7;
  int *local_90;
  int *local_8c;
  int *local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined1 local_74 [8];
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 uStack_48;
  int iStack_44;
  int iStack_40;
  undefined4 *puStack_3c;
  undefined4 uStack_38;
  int iStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined1 *local_24;
  undefined1 *local_20;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_10 = 0x11;
  do {
    local_8 = 0;
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_20 = (undefined1 *)0x744837;
  FUN_00405e38(local_74,PTR_DAT_006cc4e0);
  local_24 = &LAB_00744e14;
  puStack_28 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_28;
  uVar7 = 1;
  puStack_30 = &LAB_00744da1;
  iStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_34;
  uStack_38 = 0x744869;
  puStack_2c = local_74 + 0x70;
  local_20 = local_74 + 0x70;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCHBSkillHome_00744e68,
               s_http___nc__s_qq_com_cgi_bin_cgi__00744e2c);
  local_6c = 0;
  local_68 = 0;
  local_64 = 0;
  local_60 = 0;
  local_20 = (undefined1 *)0x1e;
  uStack_38 = 1;
  puStack_3c = &local_8;
  iStack_40 = 0x7448a0;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0x95),local_74);
  iStack_40 = 0x7448ab;
  FUN_00405b74(&local_78,local_8);
  iStack_40 = 0x7448b6;
  FUN_005e5b04(local_78,local_74 + 0x60);
  iStack_40 = 0x7448c6;
  (**(code **)(*unaff_EBX + 0x4c))(unaff_EBX,u_ecode_00744e7c,&local_7c);
  iStack_40 = 0x7448d3;
  FUN_00405cb0(local_7c,&DAT_00744e8c);
  if ((bool)uVar7) {
    iStack_40 = 0x7448e6;
    uVar2 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,&PTR_DAT_00744e94);
    *(undefined4 *)(param_1 + 0x240) = uVar2;
    iStack_40 = 0x7448f8;
    FUN_0040d0a8(uVar2,&local_84);
    iStack_40 = 0x744908;
    FUN_004055e8(&local_80,&DAT_00744eb4,local_84);
    iStack_40 = 0x74491a;
    FUN_006d28f8(PTR_DAT_006cc754,local_80,0xff);
    if (*(char *)(DAT_0078dc08 + 0x140) != '\0') {
      *in_FS_OFFSET = (int)puStack_3c;
      goto LAB_00744db3;
    }
    iStack_40 = 0x744949;
    cVar1 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),&PTR_LAB_00420044_4_00744ec8);
    if (cVar1 != '\0') {
      iStack_40 = 0x74495e;
      iVar3 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_skillList_00744ee4);
      if (-1 < (int)(*(undefined1 **)(iVar3 + 8) + -1)) {
        iVar6 = 0;
        local_24 = *(undefined1 **)(iVar3 + 8);
        do {
          iStack_40 = 0x74497d;
          uVar2 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_skillList_00744ee4);
          iStack_40 = 0x74498a;
          FUN_005ecadc(uVar2,iVar6,&local_88);
          iStack_40 = 0x74499a;
          iVar3 = (**(code **)(*local_88 + 0x34))(local_88,&DAT_00744efc);
          switch(iVar3) {
          case 1:
            iStack_40 = 0x744a21;
            FUN_00405374(&local_c,&DAT_00744f0c);
            break;
          case 2:
            iStack_40 = 0x744a33;
            FUN_00405374(&local_c,&LAB_00744f1c);
            break;
          case 3:
            iStack_40 = 0x744a45;
            FUN_00405374(&local_c,&DAT_00744f2c);
            break;
          case 4:
            iStack_40 = 0x744a57;
            FUN_00405374(&local_c,&DAT_00744f3c);
            break;
          case 5:
            iStack_40 = 0x744a69;
            FUN_00405374(&local_c,&DAT_00744f4c);
            break;
          case 6:
            iStack_40 = 0x744a7b;
            FUN_00405374(&local_c,&DAT_00744f5c);
            break;
          case 7:
            iStack_40 = 0x744a8d;
            FUN_00405374(&local_c,&DAT_00744f6c);
            break;
          case 8:
            iStack_40 = 0x744a9f;
            FUN_00405374(&local_c,&DAT_00744f7c);
            break;
          case 9:
            iStack_40 = 0x744ab1;
            FUN_00405374(&local_c,&DAT_00744f8c);
            break;
          case 10:
            iStack_40 = 0x744ac3;
            FUN_00405374(&local_c,&DAT_00744f9c);
            break;
          case 0xb:
            iStack_40 = 0x744ad5;
            FUN_00405374(&local_c,&DAT_00744fac);
            break;
          case 0xc:
            iStack_40 = 0x744ae7;
            FUN_00405374(&local_c,&LAB_00744fbc);
            break;
          case 0xd:
            iStack_40 = 0x744af9;
            FUN_00405374(&local_c,&DAT_00744fcc);
            break;
          case 0xe:
            iStack_40 = 0x744b0b;
            FUN_00405374(&local_c,&LAB_00744fdc);
            break;
          case 0xf:
            iStack_40 = 0x744b1d;
            FUN_00405374(&local_c,&LAB_00744fec);
            break;
          case 0x10:
            iStack_40 = 0x744b2f;
            FUN_00405374(&local_c,&DAT_00744ffc);
            break;
          case 0x11:
            iStack_40 = 0x744b3e;
            FUN_00405374(&local_c,&DAT_0074500c);
            break;
          case 0x12:
            iStack_40 = 0x744b4d;
            FUN_00405374(&local_c,&DAT_0074501c);
            break;
          case 0x13:
            iStack_40 = 0x744b5c;
            FUN_00405374(&local_c,&DAT_0074502c);
            break;
          case 0x14:
            iStack_40 = 0x744b6b;
            FUN_00405374(&local_c,&DAT_0074503c);
            break;
          case 0x15:
            iStack_40 = 0x744b7a;
            FUN_00405374(&local_c,&DAT_0074504c);
            break;
          case 0x16:
            iStack_40 = 0x744b89;
            FUN_00405374(&local_c,&DAT_0074505c);
            break;
          case 0x17:
            iStack_40 = 0x744b98;
            FUN_00405374(&local_c,&DAT_0074506c);
            break;
          case 0x18:
            iStack_40 = 0x744ba7;
            FUN_00405374(&local_c,&DAT_0074507c);
          }
          iStack_40 = 0x744bb4;
          uVar2 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_skillList_00744ee4);
          iStack_40 = 0x744bc1;
          FUN_005ecadc(uVar2,iVar6,&local_8c);
          iStack_40 = 0x744bd1;
          iVar4 = (**(code **)(*local_8c + 0x34))(local_8c,u_needExp_00745088);
          iStack_40 = 0x744be1;
          uVar2 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_skillList_00744ee4);
          iStack_40 = 0x744bee;
          FUN_005ecadc(uVar2,iVar6,&local_90);
          iStack_40 = 0x744bfe;
          iVar5 = (**(code **)(*local_90 + 0x34))(local_90,&PTR_LAB_0074509c);
          if ((iVar5 < (int)local_20) && (iVar4 <= *(int *)(param_1 + 0x240))) {
            iStack_40 = 0x744c2c;
            uVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                              (*(int **)(*(int *)PTR_DAT_00786530 + 4),&PTR_LAB_00420044_4_007450a8)
            ;
            switch(uVar2) {
            case 0:
              iStack_40 = 0x744c61;
              FUN_00405374(&local_10,&DAT_007450d0);
              if (((iVar3 != 3) && (iVar3 != 0xd)) && ((iVar3 != 0x10 && (iVar3 != 0x16))))
              goto LAB_00744d8d;
              break;
            case 1:
              iStack_40 = 0x744c9a;
              FUN_00405374(&local_10,&DAT_007450ec);
              if (((iVar3 != 4) && (iVar3 != 6)) && ((iVar3 != 0x13 && (iVar3 != 0x15))))
              goto LAB_00744d8d;
              break;
            case 2:
              iStack_40 = 0x744cd3;
              FUN_00405374(&local_10,&LAB_00745108);
              if ((((iVar3 != 5) && (iVar3 != 10)) && (iVar3 != 0xf)) && (iVar3 != 0x18))
              goto LAB_00744d8d;
              break;
            case 3:
              iStack_40 = 0x744d05;
              FUN_00405374(&local_10,&DAT_00745128);
              if (((iVar3 != 9) && (iVar3 != 0xb)) && ((iVar3 != 0xe && (iVar3 != 0x14))))
              goto LAB_00744d8d;
              break;
            case 4:
              iStack_40 = 0x744d2b;
              FUN_00405374(&local_10,&LAB_00745144);
              if (((iVar3 != 1) && (iVar3 != 8)) && ((iVar3 != 0x12 && (iVar3 != 0x17))))
              goto LAB_00744d8d;
              break;
            case 5:
              iStack_40 = 0x744d51;
              FUN_00405374(&local_10,&DAT_00745158);
              if ((((iVar3 != 2) && (iVar3 != 7)) && (iVar3 != 0xc)) && (iVar3 != 0x11))
              goto LAB_00744d8d;
            }
            if ((iVar5 < (int)local_20) && (iVar4 <= *(int *)(param_1 + 0x240))) {
              iStack_40 = local_10;
              uStack_48 = 0x744d8d;
              iStack_44 = iVar4;
              FUN_00745164(param_1,iVar3,local_c);
            }
          }
LAB_00744d8d:
          iVar6 = iVar6 + 1;
          local_24 = local_24 + -1;
        } while (local_24 != (undefined1 *)0x0);
      }
    }
  }
  iVar3 = iStack_34;
  *in_FS_OFFSET = (int)puStack_3c;
  iStack_34 = 0x744db3;
  FUN_00407300(local_74 + 0x60,puStack_3c,iVar3);
LAB_00744db3:
  *in_FS_OFFSET = (int)puStack_30;
  puStack_28 = &LAB_00744e1b;
  puStack_2c = (undefined1 *)0x744dd6;
  FUN_00405f54(&local_90,PTR_DAT_005e53f8,3);
  puStack_2c = (undefined1 *)0x744de3;
  FUN_00405300(&local_84,2);
  puStack_2c = (undefined1 *)0x744df0;
  FUN_00405a00(&local_7c,2);
  puStack_2c = (undefined1 *)0x744dfe;
  FUN_00405f08(local_74,PTR_DAT_006cc4e0);
  puStack_2c = (undefined1 *)0x744e06;
  FUN_00407300(local_74 + 0x60);
  puStack_2c = (undefined1 *)0x744e13;
  FUN_00405300(&local_10,3);
  return;
}

