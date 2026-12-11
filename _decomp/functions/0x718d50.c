// rea decompile_all
// name: FUN_00718d50
// address: 0x718d50
// body: available
// range: 0x718d50-0x7192d3 inclusive
// range: 0x7192de-0x719394 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x718d7f (push 0x719395 followed by fs-segment stack chaining); handler 0x719395 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x718d91 (push 0x7192d4 followed by fs-segment stack chaining); handler 0x7192d4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00718d50(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  byte bVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  int iVar7;
  undefined2 extraout_var;
  int extraout_EDX;
  int extraout_EDX_00;
  int iVar8;
  undefined4 *unaff_ESI;
  undefined4 *unaff_EDI;
  int *in_FS_OFFSET;
  undefined1 uVar9;
  float10 in_ST0;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 fVar10;
  float10 in_ST6;
  float10 fVar11;
  float10 in_ST7;
  float10 fVar12;
  int *local_b0;
  undefined4 local_ac;
  int *local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  int *local_98;
  undefined4 local_94;
  int *local_90;
  int *local_8c;
  int *local_88;
  double local_84;
  undefined4 local_7c;
  undefined4 local_78;
  undefined1 local_74 [8];
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 uStack_48;
  undefined4 uStack_44;
  int iStack_40;
  undefined4 *puStack_3c;
  int iStack_38;
  int iStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 uStack_20;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_10 = (int *)&DAT_00000015;
  do {
    local_10 = (int *)((int)local_10 + -1);
  } while (local_10 != (int *)0x0);
  uStack_20 = 0x718d74;
  local_8 = param_1;
  FUN_00405e38(local_74,PTR_DAT_006cc4e0);
  puStack_24 = &LAB_00719395;
  puStack_28 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_28;
  uStack_20 = (uint)(local_74 + 0x70) & 0xffffff;
  puStack_30 = &LAB_007192d4;
  iStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_34;
  iStack_38 = 0x718da2;
  puStack_2c = local_74 + 0x70;
  iVar4 = FUN_00406858(*(undefined4 *)(local_8 + 0xc0));
  if (-1 < iVar4 + -1) {
    iVar8 = 0;
    do {
      if (*(char *)(*(int *)(*(int *)(local_8 + 0xc0) + 0xc + iVar8 * 0x40) + 0x65) != '\0') {
        iVar7 = *(int *)(*(int *)(local_8 + 0xc0) + 0x1c + iVar8 * 0x40);
        if (iVar7 == 1) {
          iStack_38 = 0x718de5;
          iVar7 = FUN_00406858(unaff_ESI);
          iStack_38 = iVar7 + 1;
          puStack_3c = (undefined4 *)0x718dfe;
          FUN_00406a34(local_74 + 0x5c,PTR_DAT_00718d28,1);
          unaff_ESI[iVar7] = iVar8;
        }
        else if (iVar7 == 2) {
          iStack_38 = 0x718e11;
          iVar7 = FUN_00406858(unaff_EDI);
          iStack_38 = iVar7 + 1;
          puStack_3c = (undefined4 *)0x718e2a;
          FUN_00406a34(local_74 + 0x58,PTR_DAT_00718d28,1);
          unaff_EDI[iVar7] = iVar8;
        }
      }
      iVar8 = iVar8 + 1;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
  }
  iStack_38 = 0x718e49;
  iVar4 = FUN_00406858(*(undefined4 *)(local_8 + 0xc0));
  if (-1 < iVar4 + -1) {
    iVar8 = 0;
    do {
      if (*(char *)(*(int *)(*(int *)(local_8 + 0xc0) + 0xc + iVar8 * 0x40) + 0x65) == '\0') {
        iVar7 = *(int *)(*(int *)(local_8 + 0xc0) + 0x1c + iVar8 * 0x40);
        if (iVar7 == 1) {
          iStack_38 = 0x718e8c;
          iVar7 = FUN_00406858(unaff_ESI);
          iStack_38 = iVar7 + 1;
          puStack_3c = (undefined4 *)0x718ea5;
          FUN_00406a34(local_74 + 0x5c,PTR_DAT_00718d28,1);
          unaff_ESI[iVar7] = iVar8;
        }
        else if (iVar7 == 2) {
          iStack_38 = 0x718eb8;
          iVar7 = FUN_00406858(unaff_EDI);
          iStack_38 = iVar7 + 1;
          puStack_3c = (undefined4 *)0x718ed1;
          FUN_00406a34(local_74 + 0x58,PTR_DAT_00718d28,1);
          unaff_EDI[iVar7] = iVar8;
        }
      }
      iVar8 = iVar8 + 1;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
  }
  uVar9 = 1;
  local_6c = 0;
  local_68 = 0;
  local_64 = 0;
  local_60 = 0;
  iStack_38 = 0x718f1b;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCFishPDHome_007193f0,
               s_http___nc_qzone_qq_com_cgi_bin_c_007193b0);
  iStack_38 = 1;
  puStack_3c = &local_c;
  iStack_40 = 0x718f30;
  FUN_006ebda4(local_8,CONCAT22(extraout_var,0xc4),local_74);
  iStack_40 = 0x718f3b;
  FUN_00405b74(&local_78,local_c);
  iStack_40 = 0x718f46;
  FUN_005e5b04(local_78,&local_10);
  iStack_40 = 0x718f56;
  (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_00719404,&local_7c);
  iStack_40 = 0x718f63;
  FUN_00405cb0(local_7c,&DAT_00719414);
  if (!(bool)uVar9) goto LAB_007192ca;
  iStack_40 = 0x718f76;
  uStack_44 = (**(code **)(*local_10 + 0x34))(local_10,u_male_stamp_0071941c);
  uStack_48 = 0x718f82;
  FUN_006cdb5c(PTR_DAT_006cc700);
  local_84 = (double)in_ST0;
  iStack_40 = 0x718f90;
  fVar11 = in_ST7;
  FUN_006cee98(PTR_DAT_006cc754);
  fVar10 = fVar11;
  if ((float10)local_84 <= in_ST1) {
    iStack_40 = 0x718fa9;
    iVar4 = (**(code **)(*local_10 + 0x5c))(local_10,u_list_00719438);
    if (*(int *)(iVar4 + 8) == 0) {
      puStack_3c = (undefined4 *)0x718fbb;
      iVar4 = FUN_00406858(unaff_ESI);
      if (0 < iVar4) {
        puStack_3c = (undefined4 *)0xffffffff;
        iStack_40 = 0x718fd4;
        cVar2 = FUN_0071828c(local_8,1,*unaff_ESI);
        if (cVar2 != '\0') {
          iStack_40 = 0xffffffff;
          uStack_44 = 0x718feb;
          iVar4 = (**(code **)(*local_10 + 0x5c))(local_10,u_pair_list_00719448);
          uStack_44 = 0x718ff3;
          uStack_44 = FUN_00403acc(*(undefined4 *)(iVar4 + 8));
          uStack_48 = 0x719001;
          uVar5 = (**(code **)(*local_10 + 0x5c))(local_10,u_pair_list_00719448);
          uVar6 = uStack_44;
          uStack_44 = 0x71900d;
          FUN_005ecadc(uVar5,uVar6,&local_88);
          uStack_44 = 0x71901d;
          uVar6 = (**(code **)(*local_88 + 0x34))(local_88,&DAT_00719460);
          iStack_40 = 0x71902c;
          bVar3 = FUN_00717964(local_8,uVar6,1);
          uStack_20 = CONCAT13(bVar3 | uStack_20._3_1_,(undefined3)uStack_20);
        }
        goto LAB_00719084;
      }
    }
    puStack_3c = (undefined4 *)0xffffffff;
    iStack_40 = 0x719043;
    iVar4 = (**(code **)(*local_10 + 0x5c))(local_10,u_pair_list_00719448);
    iStack_40 = 0x71904b;
    iStack_40 = FUN_00403acc(*(undefined4 *)(iVar4 + 8));
    uStack_44 = 0x719059;
    uVar6 = (**(code **)(*local_10 + 0x5c))(local_10,u_pair_list_00719448);
    iVar4 = iStack_40;
    iStack_40 = 0x719065;
    FUN_005ecadc(uVar6,iVar4,&local_8c);
    iStack_40 = 0x719075;
    uVar6 = (**(code **)(*local_8c + 0x34))(local_8c,&DAT_00719460);
    iStack_40 = 0x719084;
    FUN_00717964(local_8,uVar6,1);
  }
LAB_00719084:
  iStack_40 = 0x719091;
  iVar4 = (**(code **)(*local_10 + 0x5c))(local_10,&PTR_DAT_0071946c);
  iVar4 = *(int *)(iVar4 + 8);
  if (-1 < iVar4 + -1) {
    iVar8 = 0;
    do {
      if (iVar8 == 0) {
        iStack_40 = 0x7190b5;
        uStack_44 = (**(code **)(*local_10 + 0x34))(local_10,u_fmale_stamp_00719484);
        uStack_48 = 0x7190c1;
        FUN_006cdb5c(PTR_DAT_006cc700);
        local_84 = (double)in_ST2;
        iStack_40 = 0x7190cf;
        in_ST2 = in_ST4;
        in_ST4 = in_ST6;
        in_ST6 = fVar11;
        fVar11 = fVar10;
        FUN_006cee98(PTR_DAT_006cc754);
        fVar12 = fVar11;
        if ((float10)local_84 <= in_ST3) {
          iStack_40 = 0x7190e8;
          uVar6 = (**(code **)(*local_10 + 0x5c))(local_10,&PTR_DAT_0071946c);
          iStack_40 = 0x7190f5;
          FUN_005ecadc(uVar6,0,&local_90);
          iStack_40 = 0x719105;
          iVar7 = (**(code **)(*local_90 + 0x34))(local_90,&DAT_00719460);
          uVar9 = extraout_EDX == 0;
          if (((bool)uVar9) && (uVar9 = iVar7 == 0, (bool)uVar9)) {
            iStack_40 = 0x719117;
            iVar7 = FUN_00406858(unaff_EDI);
            if (0 < iVar7) {
              iStack_40 = 1;
              uStack_44 = 0x719139;
              bVar3 = FUN_0071828c(local_8,2,*unaff_EDI);
              uStack_20 = CONCAT13(bVar3 | uStack_20._3_1_,(undefined3)uStack_20);
            }
          }
          else {
            iStack_40 = 0x719151;
            uVar6 = (**(code **)(*local_10 + 0x5c))(local_10,&PTR_DAT_0071946c);
            iStack_40 = 0x71915e;
            FUN_005ecadc(uVar6,0,&local_98);
            iStack_40 = 0x719174;
            (**(code **)(*local_98 + 0x4c))(local_98,u_stamp_007194a0,&local_94);
            iStack_40 = 0x719184;
            FUN_00405cb0(local_94,&DAT_00719414);
            if ((bool)uVar9) {
              iStack_40 = 1;
              uStack_44 = 0x71919d;
              FUN_00717964(local_8,0,2);
            }
          }
        }
      }
      else {
        iStack_40 = 0x7191b0;
        FUN_0040d0a8(iVar8 + 1,&local_a4);
        iStack_40 = 0x7191c6;
        FUN_004055e8(&local_a0,s_fmale_stamp_007194b4,local_a4);
        iStack_40 = 0x7191d7;
        FUN_00405b74(&local_9c,local_a0);
        iStack_40 = 0x7191e5;
        uStack_44 = (**(code **)(*local_10 + 0x34))(local_10,local_9c);
        uStack_48 = 0x7191f1;
        FUN_006cdb5c(PTR_DAT_006cc700);
        local_84 = (double)in_ST2;
        iStack_40 = 0x7191ff;
        in_ST2 = in_ST4;
        in_ST4 = in_ST6;
        in_ST6 = fVar11;
        fVar11 = fVar10;
        FUN_006cee98(PTR_DAT_006cc754);
        fVar12 = fVar11;
        if ((float10)local_84 <= in_ST3) {
          iStack_40 = 0x719218;
          uVar6 = (**(code **)(*local_10 + 0x5c))(local_10,&PTR_DAT_0071946c);
          iStack_40 = 0x719225;
          FUN_005ecadc(uVar6,iVar8,&local_a8);
          iStack_40 = 0x719235;
          iVar7 = (**(code **)(*local_a8 + 0x34))(local_a8,&DAT_00719460);
          uVar9 = extraout_EDX_00 == 0;
          if (((bool)uVar9) && (uVar9 = iVar7 == 0, (bool)uVar9)) {
            iStack_40 = 0x719247;
            iVar7 = FUN_00406858(unaff_EDI);
            if (0 < iVar7) {
              iStack_40 = iVar8 + 1;
              uStack_44 = 0x719265;
              bVar3 = FUN_0071828c(local_8,2,*unaff_EDI);
              uStack_20 = CONCAT13(bVar3 | uStack_20._3_1_,(undefined3)uStack_20);
            }
          }
          else {
            iStack_40 = 0x71927a;
            uVar6 = (**(code **)(*local_10 + 0x5c))(local_10,&PTR_DAT_0071946c);
            iStack_40 = 0x719287;
            FUN_005ecadc(uVar6,iVar8,&local_b0);
            iStack_40 = 0x71929d;
            (**(code **)(*local_b0 + 0x4c))(local_b0,u_stamp_007194a0,&local_ac);
            iStack_40 = 0x7192ad;
            FUN_00405cb0(local_ac,&DAT_00719414);
            if ((bool)uVar9) {
              iStack_40 = iVar8 + 1;
              uStack_44 = 0x7192c2;
              FUN_00717964(local_8,0,2);
            }
          }
        }
      }
      iVar8 = iVar8 + 1;
      iVar4 = iVar4 + -1;
      in_ST3 = in_ST5;
      in_ST5 = in_ST7;
      in_ST7 = fVar10;
      fVar10 = fVar12;
    } while (iVar4 != 0);
  }
LAB_007192ca:
  puVar1 = puStack_28;
  *in_FS_OFFSET = (int)puStack_3c;
  *in_FS_OFFSET = (int)puStack_30;
  puStack_28 = &LAB_0071939f;
  puStack_2c = (undefined1 *)0x7192f9;
  FUN_00407300(&local_b0,puStack_30,puVar1);
  puStack_2c = (undefined1 *)0x719304;
  FUN_004059e8(&local_ac);
  puStack_2c = (undefined1 *)0x71930f;
  FUN_00407300(&local_a8);
  puStack_2c = (undefined1 *)0x71931f;
  FUN_00405300(&local_a4,2);
  puStack_2c = (undefined1 *)0x71932a;
  FUN_004059e8(&local_9c);
  puStack_2c = (undefined1 *)0x719335;
  FUN_00407300(&local_98);
  puStack_2c = (undefined1 *)0x719340;
  FUN_004059e8(&local_94);
  puStack_2c = (undefined1 *)0x719356;
  FUN_00405f54(&local_90,PTR_DAT_005e53f8,3);
  puStack_2c = (undefined1 *)0x719363;
  FUN_00405a00(&local_7c,2);
  puStack_2c = (undefined1 *)0x719371;
  FUN_00405f08(local_74,PTR_DAT_006cc4e0);
  puStack_2c = (undefined1 *)0x719384;
  FUN_00405f54(local_74 + 0x58,PTR_DAT_00718d28,2);
  puStack_2c = (undefined1 *)0x71938c;
  FUN_00407300(&local_10);
  puStack_2c = (undefined1 *)0x719394;
  FUN_004052dc(&local_c);
  return;
}

