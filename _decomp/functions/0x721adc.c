// rea decompile_all
// name: FUN_00721adc
// address: 0x721adc
// body: available
// range: 0x721adc-0x721d8c inclusive
// range: 0x721db1-0x722028 inclusive
// range: 0x722033-0x722089 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x721b0a (push 0x72208a followed by fs-segment stack chaining); handler 0x72208a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x721b18 (push 0x722029 followed by fs-segment stack chaining); handler 0x722029 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00721adc(int param_1)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  undefined2 extraout_var;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  int extraout_EDX_03;
  int extraout_EDX_04;
  int *unaff_EBX;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar7;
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
  int *local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 uStack_44;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined4 *puStack_38;
  int iStack_34;
  undefined4 uStack_30;
  undefined1 *local_2c;
  undefined1 *puStack_28;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  iVar5 = 0x15;
  do {
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  puStack_1c = (undefined1 *)0x721aff;
  local_8 = param_1;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_20 = &LAB_0072208a;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  local_2c = &LAB_00722029;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  if ((*(char *)(local_8 + 0x140) != '\0') ||
     (uVar7 = *(char *)(local_8 + 0x196) == '\0', (bool)uVar7)) {
    *in_FS_OFFSET = uStack_30;
    puStack_28 = local_64 + 0x60;
  }
  else {
    iStack_34 = 0x721b56;
    puStack_28 = local_64 + 0x60;
    puStack_1c = local_64 + 0x60;
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCNewLandHome_007220dc,
                 s_http___nc_qzone_qq_com_cgi_bin_q_007220a0);
    local_5c = 0;
    local_58 = 0;
    local_54 = 0;
    local_50 = 0;
    iStack_34 = 1;
    puStack_38 = &local_c;
    uStack_3c = 0x721b87;
    FUN_006ebda4(local_8,CONCAT22(extraout_var,0xbb),local_64);
    uStack_3c = 0x721b92;
    FUN_00405b74(&local_68,local_c);
    uStack_3c = 0x721b9d;
    FUN_005e5b04(local_68,local_64 + 0x54);
    uStack_3c = 0x721bad;
    (**(code **)(*unaff_EBX + 0x4c))(unaff_EBX,u_ecode_007220f0,&local_6c);
    iStack_34 = 0x721bba;
    FUN_00405cb0(local_6c,&DAT_00722100);
    if ((bool)uVar7) {
      iStack_34 = 0x721bd0;
      (**(code **)(*unaff_EBX + 0x4c))(unaff_EBX,u_ex_times_00722108,&local_70);
      iStack_34 = 0x721bdd;
      FUN_00405cb0(local_70,&DAT_00722100);
      if ((bool)uVar7) {
        iStack_34 = local_8;
        puStack_38 = (undefined4 *)&LAB_007218f4;
        uStack_3c = 0;
        uStack_40 = 0;
        uStack_44 = 0x721bfa;
        FUN_00582f0c(*(undefined4 *)PTR_DAT_007874d8,0);
      }
      iStack_34 = 0x721c07;
      iVar5 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_red_task_status_00722120);
      iVar5 = *(int *)(iVar5 + 8);
      if (-1 < iVar5 + -1) {
        iVar6 = 0;
        do {
          iStack_34 = 0x721c23;
          uVar2 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_red_task_status_00722120);
          iStack_34 = 0x721c2d;
          FUN_005ecadc(uVar2,iVar6,&local_74);
          iStack_34 = 0x721c3a;
          iStack_34 = (**(code **)(*local_74 + 0x34))(local_74,u_taskid_00722144);
          iStack_34 = iStack_34 + -1;
          puStack_38 = (undefined4 *)0x721c4e;
          (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_draw_limit_00722158);
          iStack_34 = 0x721c54;
          uVar3 = FUN_00406538();
          if ((uVar3 & 1) == 0) {
            iStack_34 = 0x721c73;
            uVar2 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_red_task_status_00722120);
            iStack_34 = 0x721c7d;
            FUN_005ecadc(uVar2,iVar6,&local_78);
            iStack_34 = 0x721c8a;
            iVar4 = (**(code **)(*local_78 + 0x34))(local_78,u_compeleted_num_00722174);
            if (extraout_EDX == 0) {
              if (iVar4 != 0) {
LAB_00721c98:
                iStack_34 = 0x721ca5;
                uVar2 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_red_task_status_00722120);
                iStack_34 = 0x721caf;
                FUN_005ecadc(uVar2,iVar6,&local_7c);
                iStack_34 = 0x721cbc;
                uVar2 = (**(code **)(*local_7c + 0x34))(local_7c,u_taskid_00722144);
                iStack_34 = 0x721ccb;
                FUN_007221bc(local_8,1,uVar2);
              }
            }
            else if (-1 < extraout_EDX) goto LAB_00721c98;
          }
          iVar6 = iVar6 + 1;
          iVar5 = iVar5 + -1;
        } while (iVar5 != 0);
      }
      iStack_34 = 0x721ce0;
      iVar5 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_huang_task_status_00722198);
      iVar5 = *(int *)(iVar5 + 8);
      if (-1 < iVar5 + -1) {
        iVar6 = 0;
        do {
          iStack_34 = 0;
          puStack_38 = (undefined4 *)0x8;
          uStack_3c = 0x721d05;
          uVar2 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_huang_task_status_00722198);
          uStack_3c = 0x721d0f;
          FUN_005ecadc(uVar2,iVar6,&local_80);
          uStack_3c = 0x721d1c;
          iVar4 = (**(code **)(*local_80 + 0x34))(local_80,u_taskid_00722144);
          iStack_34 = ((int)puStack_38 - iVar4) + 8;
          puStack_38 = (undefined4 *)0x721d39;
          (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_draw_limit_00722158);
          iStack_34 = 0x721d3f;
          uVar3 = FUN_00406538();
          if ((uVar3 & 1) == 0) {
            iStack_34 = 0x721d66;
            uVar2 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_huang_task_status_00722198);
            iStack_34 = 0x721d70;
            FUN_005ecadc(uVar2,iVar6,&local_84);
            iStack_34 = 0x721d7d;
            uVar2 = (**(code **)(*local_84 + 0x34))(local_84,u_taskid_00722144);
            switch(uVar2) {
            case 1:
              iStack_34 = 0x721dbe;
              uVar2 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_huang_task_status_00722198);
              iStack_34 = 0x721dcb;
              FUN_005ecadc(uVar2,iVar6,&local_88);
              iStack_34 = 0x721ddb;
              uVar3 = (**(code **)(*local_88 + 0x34))(local_88,u_compeleted_num_00722174);
              if (extraout_EDX_00 == 0) {
                if (9 < uVar3) {
LAB_00721df1:
                  iStack_34 = 0x721dfe;
                  uVar2 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_huang_task_status_00722198);
                  iStack_34 = 0x721e0b;
                  FUN_005ecadc(uVar2,iVar6,&local_8c);
                  iStack_34 = 0x721e1b;
                  uVar2 = (**(code **)(*local_8c + 0x34))(local_8c,u_taskid_00722144);
                  iStack_34 = 0x721e2a;
                  FUN_007221bc(local_8,2,uVar2);
                }
              }
              else if (-1 < extraout_EDX_00) goto LAB_00721df1;
              break;
            case 2:
            case 3:
            case 4:
              iStack_34 = 0x721e3c;
              uVar2 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_huang_task_status_00722198);
              iStack_34 = 0x721e49;
              FUN_005ecadc(uVar2,iVar6,&local_90);
              iStack_34 = 0x721e59;
              uVar3 = (**(code **)(*local_90 + 0x34))(local_90,u_compeleted_num_00722174);
              if (extraout_EDX_01 == 0) {
                if (4 < uVar3) {
LAB_00721e6f:
                  iStack_34 = 0x721e7c;
                  uVar2 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_huang_task_status_00722198);
                  iStack_34 = 0x721e89;
                  FUN_005ecadc(uVar2,iVar6,&local_94);
                  iStack_34 = 0x721e99;
                  uVar2 = (**(code **)(*local_94 + 0x34))(local_94,u_taskid_00722144);
                  iStack_34 = 0x721ea8;
                  FUN_007221bc(local_8,2,uVar2);
                }
              }
              else if (-1 < extraout_EDX_01) goto LAB_00721e6f;
              break;
            case 5:
              iStack_34 = 0x721eba;
              uVar2 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_huang_task_status_00722198);
              iStack_34 = 0x721ec7;
              FUN_005ecadc(uVar2,iVar6,&local_98);
              iStack_34 = 0x721ed7;
              iVar4 = (**(code **)(*local_98 + 0x34))(local_98,u_compeleted_num_00722174);
              if (extraout_EDX_02 == 0) {
                if (iVar4 != 0) {
LAB_00721eed:
                  iStack_34 = 0x721efa;
                  uVar2 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_huang_task_status_00722198);
                  iStack_34 = 0x721f07;
                  FUN_005ecadc(uVar2,iVar6,&local_9c);
                  iStack_34 = 0x721f17;
                  uVar2 = (**(code **)(*local_9c + 0x34))(local_9c,u_taskid_00722144);
                  iStack_34 = 0x721f26;
                  FUN_007221bc(local_8,2,uVar2);
                }
              }
              else if (-1 < extraout_EDX_02) goto LAB_00721eed;
              break;
            case 6:
              iStack_34 = 0x721f38;
              uVar2 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_huang_task_status_00722198);
              iStack_34 = 0x721f45;
              FUN_005ecadc(uVar2,iVar6,&local_a0);
              iStack_34 = 0x721f55;
              uVar3 = (**(code **)(*local_a0 + 0x34))(local_a0,u_compeleted_num_00722174);
              if (extraout_EDX_03 == 0) {
                if (0x1d < uVar3) {
LAB_00721f6b:
                  iStack_34 = 0x721f78;
                  uVar2 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_huang_task_status_00722198);
                  iStack_34 = 0x721f85;
                  FUN_005ecadc(uVar2,iVar6,&local_a4);
                  iStack_34 = 0x721f95;
                  uVar2 = (**(code **)(*local_a4 + 0x34))(local_a4,u_taskid_00722144);
                  iStack_34 = 0x721fa4;
                  FUN_007221bc(local_8,2,uVar2);
                }
              }
              else if (-1 < extraout_EDX_03) goto LAB_00721f6b;
              break;
            case 7:
            case 8:
              iStack_34 = 0x721fb3;
              uVar2 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_huang_task_status_00722198);
              iStack_34 = 0x721fc0;
              FUN_005ecadc(uVar2,iVar6,&local_a8);
              iStack_34 = 0x721fd0;
              uVar3 = (**(code **)(*local_a8 + 0x34))(local_a8,u_compeleted_num_00722174);
              if (extraout_EDX_04 == 0) {
                if (0xe < uVar3) {
LAB_00721fde:
                  iStack_34 = 0x721feb;
                  uVar2 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_huang_task_status_00722198);
                  iStack_34 = 0x721ff8;
                  FUN_005ecadc(uVar2,iVar6,&local_ac);
                  iStack_34 = 0x722008;
                  uVar2 = (**(code **)(*local_ac + 0x34))(local_ac,u_taskid_00722144);
                  iStack_34 = 0x722017;
                  FUN_007221bc(local_8,2,uVar2);
                }
              }
              else if (-1 < extraout_EDX_04) goto LAB_00721fde;
            }
          }
          iVar6 = iVar6 + 1;
          iVar5 = iVar5 + -1;
        } while (iVar5 != 0);
      }
    }
    puVar1 = puStack_28;
    *in_FS_OFFSET = uStack_30;
    puStack_28 = (undefined1 *)0x72203b;
    FUN_00407300(local_64 + 0x54,uStack_30,puVar1);
  }
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_00722091;
  puStack_20 = (undefined1 *)0x72205e;
  FUN_00405f54(&local_ac,PTR_DAT_005e53f8,0xf);
  puStack_20 = (undefined1 *)0x72206b;
  FUN_00405a00(&local_70,3);
  puStack_20 = (undefined1 *)0x722079;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_20 = (undefined1 *)0x722081;
  FUN_00407300(local_64 + 0x54);
  puStack_20 = (undefined1 *)0x722089;
  FUN_004052dc(&local_c);
  return;
}

