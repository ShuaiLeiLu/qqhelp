// rea decompile_all
// name: FUN_00753e94
// address: 0x753e94
// body: available
// range: 0x753e94-0x754421 inclusive
// range: 0x75442c-0x754441 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x753ec1 (push 0x7544a0 followed by fs-segment stack chaining); handler 0x7544a0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x753edb (push 0x754442 followed by fs-segment stack chaining); handler 0x754442 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x753ee9 (push 0x754422 followed by fs-segment stack chaining); handler 0x754422 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00753e94(int param_1)

{
  undefined1 *puVar1;
  byte bVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  undefined2 extraout_var;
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
  int extraout_EDX_09;
  int extraout_EDX_10;
  int extraout_EDX_11;
  int extraout_EDX_12;
  int extraout_EDX_13;
  int extraout_EDX_14;
  int *unaff_EBX;
  int iVar8;
  int *in_FS_OFFSET;
  undefined1 uVar9;
  int *local_b4;
  int *local_b0;
  int *local_ac;
  int *local_a8;
  int *local_a4;
  int *local_a0;
  int *local_9c;
  int *local_98;
  int *local_94;
  int *local_90;
  int *local_8c;
  int *local_88;
  int *local_84;
  int *local_80;
  int *local_7c;
  int *local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined1 local_6c [8];
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  uint uStack_4c;
  int iStack_48;
  undefined4 *puStack_44;
  undefined4 uStack_40;
  int iStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  int iStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_c;
  undefined3 uStack_8;
  byte local_5;
  
  iVar7 = 0x16;
  do {
    uStack_8 = 0;
    local_5 = 0;
    iVar7 = iVar7 + -1;
  } while (iVar7 != 0);
  puStack_1c = (undefined1 *)0x753eb6;
  FUN_00405e38(local_6c,PTR_DAT_006cc4e0);
  puStack_20 = &LAB_007544a0;
  iStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_24;
  local_5 = 0;
  puStack_28 = (undefined1 *)0x753ecd;
  puStack_1c = local_6c + 0x68;
  iVar7 = FUN_006ebd64();
  puStack_2c = &LAB_00754442;
  puStack_30 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_30;
  uVar9 = 1;
  puStack_38 = &LAB_00754422;
  iStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_3c;
  uStack_40 = 0x753f02;
  puStack_34 = local_6c + 0x68;
  puStack_28 = local_6c + 0x68;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCTimeUpgradeCheck_00754508,
               s_https___nc_qzone_qq_com_cgi_bin__007544bc);
  local_64 = 0;
  local_60 = 0;
  local_5c = 0;
  local_58 = 0;
  uStack_40 = 1;
  puStack_44 = &local_c;
  iStack_48 = 0x753f32;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0x5a),local_6c);
  iStack_48 = 0x753f3d;
  FUN_00405b74(&local_70,local_c);
  iStack_48 = 0x753f48;
  FUN_005e5b04(local_70,local_6c + 0x5c);
  iStack_48 = 0x753f58;
  (**(code **)(*unaff_EBX + 0x4c))(unaff_EBX,u_ecode_00754520,&local_74);
  iStack_48 = 0x753f65;
  FUN_00405cb0(local_74,&DAT_00754530);
  if ((bool)uVar9) {
    iStack_48 = 0x753f78;
    iVar3 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_landupconds_00754538);
    iVar3 = *(int *)(iVar3 + 8);
    if (-1 < iVar3 + -1) {
      iVar8 = 0;
      do {
        if (*(char *)(iVar7 + 0xf) != '\0') {
          iStack_48 = 0x753fa4;
          uVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_landupconds_00754538);
          iStack_48 = 0x753fae;
          FUN_005ecadc(uVar4,iVar8,&local_78);
          iStack_48 = 0x753fbb;
          iVar5 = (**(code **)(*local_78 + 0x34))(local_78,u_target_00754554);
          if ((extraout_EDX == 0) && (iVar5 == 8)) {
            iStack_48 = 0x753fda;
            uVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_landupconds_00754538);
            iStack_48 = 0x753fe4;
            FUN_005ecadc(uVar4,iVar8,&local_7c);
            iStack_48 = 0x753ff1;
            uStack_4c = (**(code **)(*local_7c + 0x34))(local_7c,u_needlv_00754568);
            iVar5 = (int)*(uint *)(param_1 + 0x84) >> 0x1f;
            iStack_48 = extraout_EDX_00;
            if (iVar5 == extraout_EDX_00) {
              if (uStack_4c <= *(uint *)(param_1 + 0x84)) {
LAB_00754015:
                iStack_48 = 0x754022;
                uVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_landupconds_00754538);
                iStack_48 = 0x75402c;
                FUN_005ecadc(uVar4,iVar8,&local_80);
                iStack_48 = 0x754039;
                uStack_4c = (**(code **)(*local_80 + 0x34))(local_80,u_needenergy_0075457c);
                iVar5 = (int)*(uint *)(param_1 + 0x98) >> 0x1f;
                iStack_48 = extraout_EDX_01;
                if (iVar5 == extraout_EDX_01) {
                  if (uStack_4c <= *(uint *)(param_1 + 0x98)) {
LAB_00754055:
                    iStack_48 = 0x754062;
                    uVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_landupconds_00754538);
                    iStack_48 = 0x75406c;
                    FUN_005ecadc(uVar4,iVar8,&local_84);
                    iStack_48 = 0x754079;
                    uVar6 = (**(code **)(*local_84 + 0x34))(local_84,u_needtimemoney_00754598);
                    if (extraout_EDX_02 == *(int *)(param_1 + 0x3c)) {
                      if (uVar6 <= *(uint *)(param_1 + 0x38)) {
LAB_00754087:
                        iStack_48 = 0x754093;
                        bVar2 = FUN_00753bf8(param_1,8);
                        local_5 = bVar2 | local_5;
                      }
                    }
                    else if (extraout_EDX_02 <= *(int *)(param_1 + 0x3c)) goto LAB_00754087;
                  }
                }
                else if (extraout_EDX_01 <= iVar5) goto LAB_00754055;
              }
            }
            else if (extraout_EDX_00 <= iVar5) goto LAB_00754015;
          }
        }
        if (*(char *)(iVar7 + 0xe) != '\0') {
          iStack_48 = 0x7540b3;
          uVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_landupconds_00754538);
          iStack_48 = 0x7540c0;
          FUN_005ecadc(uVar4,iVar8,&local_88);
          iStack_48 = 0x7540d0;
          iVar5 = (**(code **)(*local_88 + 0x34))(local_88,u_target_00754554);
          if ((extraout_EDX_03 == 0) && (iVar5 == 4)) {
            iStack_48 = 0x7540ef;
            uVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_landupconds_00754538);
            iStack_48 = 0x7540fc;
            FUN_005ecadc(uVar4,iVar8,&local_8c);
            iStack_48 = 0x75410c;
            uStack_4c = (**(code **)(*local_8c + 0x34))(local_8c,u_needlv_00754568);
            iVar5 = (int)*(uint *)(param_1 + 0x84) >> 0x1f;
            iStack_48 = extraout_EDX_04;
            if (iVar5 == extraout_EDX_04) {
              if (uStack_4c <= *(uint *)(param_1 + 0x84)) {
LAB_00754130:
                iStack_48 = 0x75413d;
                uVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_landupconds_00754538);
                iStack_48 = 0x75414a;
                FUN_005ecadc(uVar4,iVar8,&local_90);
                iStack_48 = 0x75415a;
                uStack_4c = (**(code **)(*local_90 + 0x34))(local_90,u_needenergy_0075457c);
                iVar5 = (int)*(uint *)(param_1 + 0x98) >> 0x1f;
                iStack_48 = extraout_EDX_05;
                if (iVar5 == extraout_EDX_05) {
                  if (uStack_4c <= *(uint *)(param_1 + 0x98)) {
LAB_00754176:
                    iStack_48 = 0x754183;
                    uVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_landupconds_00754538);
                    iStack_48 = 0x754190;
                    FUN_005ecadc(uVar4,iVar8,&local_94);
                    iStack_48 = 0x7541a0;
                    uVar6 = (**(code **)(*local_94 + 0x34))(local_94,u_needtimemoney_00754598);
                    if (extraout_EDX_06 == *(int *)(param_1 + 0x3c)) {
                      if (uVar6 <= *(uint *)(param_1 + 0x38)) {
LAB_007541ae:
                        iStack_48 = 0x7541ba;
                        bVar2 = FUN_00753bf8(param_1,4);
                        local_5 = bVar2 | local_5;
                      }
                    }
                    else if (extraout_EDX_06 <= *(int *)(param_1 + 0x3c)) goto LAB_007541ae;
                  }
                }
                else if (extraout_EDX_05 <= iVar5) goto LAB_00754176;
              }
            }
            else if (extraout_EDX_04 <= iVar5) goto LAB_00754130;
          }
        }
        if (*(char *)(iVar7 + 0xd) != '\0') {
          iStack_48 = 0x7541da;
          uVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_landupconds_00754538);
          iStack_48 = 0x7541e7;
          FUN_005ecadc(uVar4,iVar8,&local_98);
          iStack_48 = 0x7541f7;
          iVar5 = (**(code **)(*local_98 + 0x34))(local_98,u_target_00754554);
          if ((extraout_EDX_07 == 0) && (iVar5 == 2)) {
            iStack_48 = 0x754216;
            uVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_landupconds_00754538);
            iStack_48 = 0x754223;
            FUN_005ecadc(uVar4,iVar8,&local_9c);
            iStack_48 = 0x754233;
            uStack_4c = (**(code **)(*local_9c + 0x34))(local_9c,u_needlv_00754568);
            iVar5 = (int)*(uint *)(param_1 + 0x84) >> 0x1f;
            iStack_48 = extraout_EDX_08;
            if (iVar5 == extraout_EDX_08) {
              if (uStack_4c <= *(uint *)(param_1 + 0x84)) {
LAB_00754257:
                iStack_48 = 0x754264;
                uVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_landupconds_00754538);
                iStack_48 = 0x754271;
                FUN_005ecadc(uVar4,iVar8,&local_a0);
                iStack_48 = 0x754281;
                uStack_4c = (**(code **)(*local_a0 + 0x34))(local_a0,u_needenergy_0075457c);
                iVar5 = (int)*(uint *)(param_1 + 0x98) >> 0x1f;
                iStack_48 = extraout_EDX_09;
                if (iVar5 == extraout_EDX_09) {
                  if (uStack_4c <= *(uint *)(param_1 + 0x98)) {
LAB_0075429d:
                    iStack_48 = 0x7542aa;
                    uVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_landupconds_00754538);
                    iStack_48 = 0x7542b7;
                    FUN_005ecadc(uVar4,iVar8,&local_a4);
                    iStack_48 = 0x7542c7;
                    uVar6 = (**(code **)(*local_a4 + 0x34))(local_a4,u_needtimemoney_00754598);
                    if (extraout_EDX_10 == *(int *)(param_1 + 0x3c)) {
                      if (uVar6 <= *(uint *)(param_1 + 0x38)) {
LAB_007542d5:
                        iStack_48 = 0x7542e1;
                        bVar2 = FUN_00753bf8(param_1,2);
                        local_5 = bVar2 | local_5;
                      }
                    }
                    else if (extraout_EDX_10 <= *(int *)(param_1 + 0x3c)) goto LAB_007542d5;
                  }
                }
                else if (extraout_EDX_09 <= iVar5) goto LAB_0075429d;
              }
            }
            else if (extraout_EDX_08 <= iVar5) goto LAB_00754257;
          }
        }
        if (*(char *)(iVar7 + 0xc) != '\0') {
          iStack_48 = 0x754301;
          uVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_landupconds_00754538);
          iStack_48 = 0x75430e;
          FUN_005ecadc(uVar4,iVar8,&local_a8);
          iStack_48 = 0x75431e;
          iVar5 = (**(code **)(*local_a8 + 0x34))(local_a8,u_target_00754554);
          if ((extraout_EDX_11 == 0) && (iVar5 == 1)) {
            iStack_48 = 0x75433d;
            uVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_landupconds_00754538);
            iStack_48 = 0x75434a;
            FUN_005ecadc(uVar4,iVar8,&local_ac);
            iStack_48 = 0x75435a;
            uStack_4c = (**(code **)(*local_ac + 0x34))(local_ac,u_needlv_00754568);
            iVar5 = (int)*(uint *)(param_1 + 0x84) >> 0x1f;
            iStack_48 = extraout_EDX_12;
            if (iVar5 == extraout_EDX_12) {
              if (uStack_4c <= *(uint *)(param_1 + 0x84)) {
LAB_0075437e:
                iStack_48 = 0x75438b;
                uVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_landupconds_00754538);
                iStack_48 = 0x754398;
                FUN_005ecadc(uVar4,iVar8,&local_b0);
                iStack_48 = 0x7543a8;
                uStack_4c = (**(code **)(*local_b0 + 0x34))(local_b0,u_needenergy_0075457c);
                iVar5 = (int)*(uint *)(param_1 + 0x98) >> 0x1f;
                iStack_48 = extraout_EDX_13;
                if (iVar5 == extraout_EDX_13) {
                  if (uStack_4c <= *(uint *)(param_1 + 0x98)) {
LAB_007543c4:
                    iStack_48 = 0x7543d1;
                    uVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_landupconds_00754538);
                    iStack_48 = 0x7543de;
                    FUN_005ecadc(uVar4,iVar8,&local_b4);
                    iStack_48 = 0x7543ee;
                    uVar6 = (**(code **)(*local_b4 + 0x34))(local_b4,u_needtimemoney_00754598);
                    if (extraout_EDX_14 == *(int *)(param_1 + 0x3c)) {
                      if (uVar6 <= *(uint *)(param_1 + 0x38)) {
LAB_007543fc:
                        iStack_48 = 0x754408;
                        bVar2 = FUN_00753bf8(param_1,1);
                        local_5 = bVar2 | local_5;
                      }
                    }
                    else if (extraout_EDX_14 <= *(int *)(param_1 + 0x3c)) goto LAB_007543fc;
                  }
                }
                else if (extraout_EDX_13 <= iVar5) goto LAB_007543c4;
              }
            }
            else if (extraout_EDX_12 <= iVar5) goto LAB_0075437e;
          }
        }
        iVar8 = iVar8 + 1;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
    }
  }
  puVar1 = puStack_30;
  *in_FS_OFFSET = (int)puStack_44;
  *in_FS_OFFSET = (int)puStack_38;
  puStack_30 = &LAB_00754449;
  puStack_34 = (undefined1 *)0x754441;
  FUN_004043ac(iVar7,puStack_38,puVar1);
  return;
}

