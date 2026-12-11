// rea decompile_all
// name: FUN_00752694
// address: 0x752694
// body: available
// range: 0x752694-0x752f34 inclusive
// range: 0x752f3f-0x752f54 inclusive
// range: 0x752f5c-0x75310a inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7526b5 (push 0x75310b followed by fs-segment stack chaining); handler 0x75310b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7526cb (push 0x752f55 followed by fs-segment stack chaining); handler 0x752f55 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7526d9 (push 0x752f35 followed by fs-segment stack chaining); handler 0x752f35 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00752694(int param_1)

{
  int *piVar1;
  char cVar2;
  undefined1 uVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  undefined4 uVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  undefined4 extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int iVar11;
  int extraout_EDX_02;
  int extraout_EDX_03;
  int extraout_EDX_04;
  int extraout_EDX_05;
  int extraout_EDX_06;
  int extraout_EDX_07;
  int extraout_EDX_08;
  int extraout_EDX_09;
  int iVar12;
  int *unaff_EDI;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  float10 in_ST1;
  float10 fVar13;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  float10 in_ST7;
  float10 fVar14;
  undefined4 local_e8;
  undefined4 local_e4;
  int *local_e0;
  undefined4 local_dc;
  undefined4 local_d8;
  int *local_d4;
  undefined4 local_d0;
  undefined4 local_cc;
  int *local_c8;
  undefined4 local_c4;
  undefined4 local_c0;
  int *local_bc;
  int *local_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  int *local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  int *local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  int *local_94;
  undefined4 local_90;
  undefined4 local_8c;
  int *local_88;
  undefined4 local_84;
  undefined4 local_80;
  int *local_7c;
  undefined4 local_78;
  undefined4 local_74;
  int *local_70;
  undefined4 local_6c;
  undefined4 local_68;
  int *local_64;
  int *local_60;
  int *local_5c;
  int *local_58;
  int *local_54;
  undefined8 local_50;
  undefined8 local_48;
  undefined4 local_40;
  undefined1 *local_3c;
  int *local_38;
  int *local_34;
  int *local_30;
  int *local_2c;
  int *local_28;
  int *local_24;
  undefined4 local_20;
  
  local_20 = (int *)((int)register0x00000010 + -4);
  iVar10 = 0x1c;
  do {
    iVar10 = iVar10 + -1;
  } while (iVar10 != 0);
  local_24 = &DAT_0075310b;
  local_28 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_2c = (int *)0x7526bd;
  iVar10 = FUN_006ebd64();
  local_30 = &DAT_00752f55;
  local_34 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_34;
  local_3c = &LAB_00752f35;
  local_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_40;
  if ((*(char *)(param_1 + 0x140) == '\0') && (*(char *)(param_1 + 0x196) != '\0')) {
    if (*(char *)(iVar10 + 8) == '\0') {
      *in_FS_OFFSET = local_40;
      local_38 = (int *)0x75271c;
      local_2c = (int *)((int)register0x00000010 + -4);
      FUN_00404cfc(0,local_40,(int)register0x00000010 + -4);
    }
    else if ((*(char *)(iVar10 + 7) == '\0') && (*(int *)(param_1 + 0x6a8) < 5)) {
      *in_FS_OFFSET = local_40;
      local_38 = (int *)0x752743;
      local_2c = (int *)((int)register0x00000010 + -4);
      FUN_00404cfc(0,local_40,(int)register0x00000010 + -4);
    }
    else {
      local_48 = (double)CONCAT44(0x75275e,(int *)local_48);
      local_38 = (int *)((int)register0x00000010 + -4);
      local_2c = (int *)((int)register0x00000010 + -4);
      (**(code **)(**(int **)(param_1 + 0x698) + 0x24))
                (*(int **)(param_1 + 0x698),u_room_00753120,(int)register0x00000010 + -0x1c);
      local_48 = (double)CONCAT44(0x752769,(int *)local_48);
      iVar4 = (**(code **)(*unaff_EDI + 0x90))();
      iVar4 = *(int *)(iVar4 + 8);
      if (-1 < iVar4 + -1) {
        iVar12 = 0;
        do {
          local_48 = (double)CONCAT44(0x75278a,(int *)local_48);
          (**(code **)(**(int **)(param_1 + 0x698) + 0x24))
                    (*(int **)(param_1 + 0x698),u_room_00753120,&local_24);
          local_48 = (double)CONCAT44(0x752795,(int *)local_48);
          uVar5 = (**(code **)(*local_24 + 0x90))();
          local_48 = (double)CONCAT44(0x75279f,(int *)local_48);
          FUN_005ecadc(uVar5,iVar12,&local_20);
          local_48 = (double)CONCAT44(0x7527ac,(int *)local_48);
          iVar6 = (**(code **)(*local_20 + 0x34))(local_20,u_roomstatus_00753130);
          piVar1 = local_38;
          if (iVar6 != 1) {
            *in_FS_OFFSET = local_40;
            local_38 = (int *)0x7527bc;
            FUN_00404cfc(0,local_40,piVar1);
            goto LAB_00752f5c;
          }
          iVar12 = iVar12 + 1;
          iVar4 = iVar4 + -1;
        } while (iVar4 != 0);
      }
      local_48 = (double)CONCAT44(0x7527db,(int *)local_48);
      (**(code **)(**(int **)(param_1 + 0x698) + 0x24))
                (*(int **)(param_1 + 0x698),u_room_00753120,&local_28);
      local_48 = (double)CONCAT44(0x7527e6,(int *)local_48);
      iVar4 = (**(code **)(*local_28 + 0x90))();
      iVar4 = *(int *)(iVar4 + 8);
      if (-1 < iVar4 + -1) {
        iVar12 = 0;
        do {
          local_48 = (double)CONCAT44(0x75280b,(int *)local_48);
          (**(code **)(**(int **)(param_1 + 0x698) + 0x24))
                    (*(int **)(param_1 + 0x698),u_room_00753120,&local_30);
          local_48 = (double)CONCAT44(0x752816,(int *)local_48);
          uVar5 = (**(code **)(*local_30 + 0x90))();
          local_48 = (double)CONCAT44(0x752820,(int *)local_48);
          FUN_005ecadc(uVar5,iVar12,&local_2c);
          local_48 = (double)CONCAT44(0x75282d,(int *)local_48);
          iVar6 = (**(code **)(*local_2c + 0x34))(local_2c,u_roomstatus_00753130);
          if (iVar6 == 1) {
            local_48 = (double)CONCAT44(0x75284a,(int *)local_48);
            (**(code **)(**(int **)(param_1 + 0x698) + 0x24))
                      (*(int **)(param_1 + 0x698),u_room_00753120,&local_38);
            local_48 = (double)CONCAT44(0x752855,(int *)local_48);
            uVar5 = (**(code **)(*local_38 + 0x90))();
            local_48 = (double)CONCAT44(0x75285f,(int *)local_48);
            FUN_005ecadc(uVar5,iVar12,&local_34);
            local_48 = (double)CONCAT44(0x75286c,(int *)local_48);
            iVar6 = (**(code **)(*local_34 + 0x34))(local_34,u_vistorid_0075314c);
            if (0 < iVar6) {
              local_48._4_4_ = (undefined1 *)0x752884;
              FUN_0040d0a8(iVar6,(int)&local_48 + 4);
              uVar5 = local_48._4_4_;
              local_48 = (double)CONCAT44(0x75288f,(int *)local_48);
              FUN_00405b74(&local_40,uVar5);
              local_48 = (double)CONCAT44(0x7528a3,(int *)local_48);
              (**(code **)(**(int **)(param_1 + 0x69c) + 0x24))
                        (*(int **)(param_1 + 0x69c),local_40,&local_3c);
              if (local_3c != (undefined1 *)0x0) {
                local_48 = (double)CONCAT44(0x7528b8,(int *)local_48);
                FUN_0040d0a8(iVar6,&local_50);
                local_48 = (double)CONCAT44(0x7528c3,(int *)local_48);
                FUN_00405b74((int)&local_50 + 4,(undefined4)local_50);
                local_48 = (double)CONCAT44(0x7528d7,(int *)local_48);
                (**(code **)(**(int **)(param_1 + 0x69c) + 0x24))
                          (*(int **)(param_1 + 0x69c),local_50._4_4_,&local_48);
                local_48 = (double)CONCAT44(0x7528e4,(int *)local_48);
                (**(code **)(*(int *)local_48 + 0x34))((int *)local_48,&PTR_DAT_00753164);
                local_48 = (double)CONCAT44(0x7528fd,(int *)local_48);
                (**(code **)(**(int **)(param_1 + 0x698) + 0x24))
                          (*(int **)(param_1 + 0x698),u_room_00753120,&local_58);
                local_48 = (double)CONCAT44(0x752908,(int *)local_48);
                uVar5 = (**(code **)(*local_58 + 0x90))();
                local_48 = (double)CONCAT44(0x752912,(int *)local_48);
                FUN_005ecadc(uVar5,iVar12,&local_54);
                local_48 = (double)CONCAT44(0x75291f,(int *)local_48);
                uVar5 = (**(code **)(*local_54 + 0x34))(local_54,&PTR_DAT_0075317c);
                fVar13 = in_ST1;
                if (*(char *)(param_1 + 0x6b0) == '\0') {
                  local_48 = (double)CONCAT44(0x752938,(int *)local_48);
                  fVar13 = in_ST3;
                  in_ST3 = in_ST5;
                  in_ST5 = in_ST7;
                  FUN_006cee98(PTR_DAT_006cc754);
                  local_48 = (double)in_ST0;
                  local_50 = (double)CONCAT44(0x752955,(undefined4)local_50);
                  fVar14 = in_ST5;
                  (**(code **)(**(int **)(param_1 + 0x698) + 0x24))
                            (*(int **)(param_1 + 0x698),u_room_00753120,&local_60);
                  local_50 = (double)CONCAT44(0x752960,(undefined4)local_50);
                  uVar7 = (**(code **)(*local_60 + 0x90))();
                  local_50 = (double)CONCAT44(0x75296a,(undefined4)local_50);
                  FUN_005ecadc(uVar7,iVar12,&local_5c);
                  local_50 = (double)CONCAT44(0x752977,(undefined4)local_50);
                  uVar7 = (**(code **)(*local_5c + 0x34))(local_5c,u_endts_00753198);
                  local_50 = (double)CONCAT44(extraout_EDX,uVar7);
                  local_54 = (int *)0x752983;
                  in_ST0 = in_ST2;
                  in_ST2 = in_ST4;
                  in_ST4 = in_ST6;
                  in_ST6 = fVar14;
                  FUN_006cdb5c(PTR_DAT_006cc700);
                  local_50 = (double)in_ST1;
                  local_54 = (int *)0x75298f;
                  in_ST7 = in_ST6;
                  cVar2 = FUN_004ad3b4();
                  if (cVar2 != '\0') goto LAB_00752997;
                  uVar3 = 0;
                  in_ST1 = fVar13;
                }
                else {
LAB_00752997:
                  uVar3 = 1;
                  in_ST1 = fVar13;
                }
                *(undefined1 *)(param_1 + 0x6b0) = uVar3;
                local_48 = (double)CONCAT44(0x7529ad,(int *)local_48);
                FUN_0040d0a8(iVar6,&local_6c);
                local_48 = (double)CONCAT44(0x7529b8,(int *)local_48);
                FUN_00405b74(&local_68,local_6c);
                local_48 = (double)CONCAT44(0x7529cc,(int *)local_48);
                (**(code **)(**(int **)(param_1 + 0x69c) + 0x24))
                          (*(int **)(param_1 + 0x69c),local_68,&local_64);
                local_48 = (double)CONCAT44(0x7529d9,(int *)local_48);
                uVar8 = (**(code **)(*local_64 + 0x34))(local_64,u_favor_lv_007531a8);
                if (extraout_EDX_00 == 0) {
                  if (uVar8 < 100) {
LAB_007529e7:
                    local_48 = (double)CONCAT44(0x7529f2,(int *)local_48);
                    FUN_0040d0a8(iVar6,&local_78);
                    local_48 = (double)CONCAT44(0x7529fd,(int *)local_48);
                    FUN_00405b74(&local_74,local_78);
                    local_48 = (double)CONCAT44(0x752a11,(int *)local_48);
                    (**(code **)(**(int **)(param_1 + 0x69c) + 0x24))
                              (*(int **)(param_1 + 0x69c),local_74,&local_70);
                    local_48 = (double)CONCAT44(0x752a1e,(int *)local_48);
                    uVar8 = (**(code **)(*local_70 + 0x34))(local_70,u_npc_power_007531c0);
                    local_48 = (double)CONCAT44(extraout_EDX_01,uVar8);
                    iVar11 = (int)*(uint *)(param_1 + 0x6a0) >> 0x1f;
                    if (iVar11 == extraout_EDX_01) {
                      if (*(uint *)(param_1 + 0x6a0) <= uVar8) {
LAB_00752a44:
                        local_48 = (double)CONCAT44((int)register0x00000010 + -4,0x752a54);
                        FUN_00751cec(5,uVar5,0);
                        goto LAB_00752a55;
                      }
                    }
                    else if (iVar11 <= extraout_EDX_01) goto LAB_00752a44;
                    goto LAB_00752caf;
                  }
                }
                else if (extraout_EDX_00 < 0) goto LAB_007529e7;
LAB_00752a55:
                local_48 = (double)CONCAT44(0x752a60,(int *)local_48);
                FUN_0040d0a8(iVar6,&local_84);
                local_48 = (double)CONCAT44(0x752a6b,(int *)local_48);
                FUN_00405b74(&local_80,local_84);
                local_48 = (double)CONCAT44(0x752a7f,(int *)local_48);
                (**(code **)(**(int **)(param_1 + 0x69c) + 0x24))
                          (*(int **)(param_1 + 0x69c),local_80,&local_7c);
                local_48 = (double)CONCAT44(0x752a8c,(int *)local_48);
                uVar8 = (**(code **)(*local_7c + 0x34))(local_7c,u_npc_power_007531c0);
                iVar11 = (int)*(uint *)(param_1 + 0x6a0) >> 0x1f;
                if (iVar11 == extraout_EDX_02) {
                  if (*(uint *)(param_1 + 0x6a0) <= uVar8) goto LAB_00752b1d;
LAB_00752aab:
                  local_48 = (double)CONCAT44(0x752ab9,uVar8);
                  FUN_0040d0a8(iVar6,&local_90);
                  local_48 = (double)CONCAT44(0x752aca,(int *)local_48);
                  FUN_00405b74(&local_8c,local_90);
                  local_48 = (double)CONCAT44(0x752ae4,(int *)local_48);
                  (**(code **)(**(int **)(param_1 + 0x69c) + 0x24))
                            (*(int **)(param_1 + 0x69c),local_8c,&local_88);
                  local_48 = (double)CONCAT44(0x752af4,(int *)local_48);
                  uVar8 = (**(code **)(*local_88 + 0x34))(local_88,u_favor_lv_007531a8);
                  if (extraout_EDX_03 == 0) {
                    if (uVar8 < 100) {
LAB_00752b0a:
                      local_48 = (double)CONCAT44((int)register0x00000010 + -4,0x752b1a);
                      FUN_00751cec(4,uVar5,1);
                    }
                  }
                  else if (extraout_EDX_03 < 0) goto LAB_00752b0a;
                }
                else {
                  if (extraout_EDX_02 < iVar11) goto LAB_00752aab;
LAB_00752b1d:
                  local_48 = (double)CONCAT44(0x752b2b,uVar8);
                  FUN_0040d0a8(iVar6,&local_9c);
                  local_48 = (double)CONCAT44(0x752b3c,(int *)local_48);
                  FUN_00405b74(&local_98,local_9c);
                  local_48 = (double)CONCAT44(0x752b56,(int *)local_48);
                  (**(code **)(**(int **)(param_1 + 0x69c) + 0x24))
                            (*(int **)(param_1 + 0x69c),local_98,&local_94);
                  local_48 = (double)CONCAT44(0x752b66,(int *)local_48);
                  uVar8 = (**(code **)(*local_94 + 0x34))(local_94,u_favor_lv_007531a8);
                  if (extraout_EDX_04 == 0) {
                    if (99 < uVar8) {
LAB_00752b74:
                      local_48 = (double)CONCAT44((int)register0x00000010 + -4,0x752b84);
                      FUN_00751cec(4,uVar5,1);
                      goto LAB_00752b98;
                    }
                  }
                  else if (-1 < extraout_EDX_04) goto LAB_00752b74;
                  local_48 = (double)CONCAT44((int)register0x00000010 + -4,0x752b97);
                  FUN_00751cec(4,uVar5,0);
                }
LAB_00752b98:
                local_48 = (double)CONCAT44(0x752ba6,(int *)local_48);
                FUN_0040d0a8(iVar6,&local_a8);
                local_48 = (double)CONCAT44(0x752bb7,(int *)local_48);
                FUN_00405b74(&local_a4,local_a8);
                local_48 = (double)CONCAT44(0x752bd1,(int *)local_48);
                (**(code **)(**(int **)(param_1 + 0x69c) + 0x24))
                          (*(int **)(param_1 + 0x69c),local_a4,&local_a0);
                local_48 = (double)CONCAT44(0x752be1,(int *)local_48);
                uVar8 = (**(code **)(*local_a0 + 0x34))(local_a0,u_npc_power_007531c0);
                iVar11 = (int)*(uint *)(param_1 + 0x6a0) >> 0x1f;
                if (iVar11 == extraout_EDX_05) {
                  if (*(uint *)(param_1 + 0x6a0) <= uVar8) {
LAB_00752c7e:
                    local_48._0_4_ = (int *)0x752c8e;
                    local_48._4_4_ = (undefined1 *)((int)register0x00000010 + -4);
                    FUN_00751cec(3,uVar5,0);
                    local_48 = (double)CONCAT44((int)register0x00000010 + -4,0x752c9e);
                    FUN_00751cec(3,0,1);
                    local_48 = (double)CONCAT44((int)register0x00000010 + -4,0x752cae);
                    FUN_00751cec(3,0,0);
                    goto LAB_00752caf;
                  }
                }
                else if (iVar11 <= extraout_EDX_05) goto LAB_00752c7e;
                local_48 = (double)CONCAT44(0x752c12,uVar8);
                FUN_0040d0a8(iVar6,&local_b4);
                local_48 = (double)CONCAT44(0x752c23,(int *)local_48);
                FUN_00405b74(&local_b0,local_b4);
                local_48 = (double)CONCAT44(0x752c3d,(int *)local_48);
                (**(code **)(**(int **)(param_1 + 0x69c) + 0x24))
                          (*(int **)(param_1 + 0x69c),local_b0,&local_ac);
                local_48 = (double)CONCAT44(0x752c4d,(int *)local_48);
                uVar8 = (**(code **)(*local_ac + 0x34))(local_ac,u_favor_lv_007531a8);
                if (extraout_EDX_06 == 0) {
                  if (uVar8 < 100) {
LAB_00752c5b:
                    local_48._0_4_ = (int *)0x752c6b;
                    local_48._4_4_ = (undefined1 *)((int)register0x00000010 + -4);
                    FUN_00751cec(3,uVar5,0);
                    local_48 = (double)CONCAT44((int)register0x00000010 + -4,0x752c7b);
                    FUN_00751cec(3,0,1);
                  }
                }
                else if (extraout_EDX_06 < 0) goto LAB_00752c5b;
              }
            }
          }
LAB_00752caf:
          iVar12 = iVar12 + 1;
          iVar4 = iVar4 + -1;
        } while (iVar4 != 0);
      }
      piVar1 = local_38;
      if (*(char *)(iVar10 + 9) == '\0') {
        if (*(char *)(param_1 + 0x6b0) == '\0') {
          local_48 = (double)CONCAT44(0x752d03,(int *)local_48);
          iVar4 = (**(code **)(**(int **)(param_1 + 0x69c) + 0x5c))
                            (*(int **)(param_1 + 0x69c),&DAT_007531d8);
          iVar4 = *(int *)(iVar4 + 8);
          if (-1 < iVar4 + -1) {
            iVar12 = 0;
            do {
              local_48 = (double)CONCAT44(0x752d25,(int *)local_48);
              uVar5 = (**(code **)(**(int **)(param_1 + 0x69c) + 0x5c))
                                (*(int **)(param_1 + 0x69c),&DAT_007531d8);
              local_48 = (double)CONCAT44(0x752d32,(int *)local_48);
              FUN_005ecadc(uVar5,iVar12,&local_b8);
              local_48 = (double)CONCAT44(0x752d42,(int *)local_48);
              uVar5 = (**(code **)(*local_b8 + 0x34))(local_b8,u_npc_id_007531e4);
              local_48 = (double)CONCAT44(0x752d53,(int *)local_48);
              FUN_0040d0a8(uVar5,&local_c4);
              local_48 = (double)CONCAT44(0x752d64,(int *)local_48);
              FUN_00405b74(&local_c0,local_c4);
              local_48 = (double)CONCAT44(0x752d7e,(int *)local_48);
              (**(code **)(**(int **)(param_1 + 0x69c) + 0x24))
                        (*(int **)(param_1 + 0x69c),local_c0,&local_bc);
              local_48 = (double)CONCAT44(0x752d8e,(int *)local_48);
              uVar8 = (**(code **)(*local_bc + 0x34))(local_bc,&PTR_DAT_00753164);
              local_48 = (double)CONCAT44(0x752d9f,(int *)local_48);
              FUN_0040d0a8(uVar5,&local_d0);
              local_48 = (double)CONCAT44(0x752db0,(int *)local_48);
              FUN_00405b74(&local_cc,local_d0);
              local_48 = (double)CONCAT44(0x752dca,(int *)local_48);
              (**(code **)(**(int **)(param_1 + 0x69c) + 0x24))
                        (*(int **)(param_1 + 0x69c),local_cc,&local_c8);
              local_48 = (double)CONCAT44(0x752dda,(int *)local_48);
              uVar9 = (**(code **)(*local_c8 + 0x34))(local_c8,u_npc_power_007531c0);
              local_48 = (double)CONCAT44(extraout_EDX_07,uVar9);
              if ((int)uVar8 >> 0x1f == extraout_EDX_07) {
                if (uVar8 < uVar9) {
LAB_00752dfb:
                  local_48 = (double)CONCAT44(0x752e09,uVar9);
                  FUN_0040d0a8(uVar5,&local_dc);
                  local_48 = (double)CONCAT44(0x752e1a,(int *)local_48);
                  FUN_00405b74(&local_d8,local_dc);
                  local_48 = (double)CONCAT44(0x752e34,(int *)local_48);
                  (**(code **)(**(int **)(param_1 + 0x69c) + 0x24))
                            (*(int **)(param_1 + 0x69c),local_d8,&local_d4);
                  local_48 = (double)CONCAT44(0x752e44,(int *)local_48);
                  uVar8 = (**(code **)(*local_d4 + 0x34))(local_d4,u_npc_power_007531c0);
                  local_48 = (double)CONCAT44(extraout_EDX_08,uVar8);
                  iVar6 = (int)*(uint *)(param_1 + 0x6a0) >> 0x1f;
                  if (iVar6 == extraout_EDX_08) {
                    if (*(uint *)(param_1 + 0x6a0) <= uVar8) {
LAB_00752e6a:
                      local_48 = (double)CONCAT44(0x752e78,uVar8);
                      FUN_0040d0a8(uVar5,&local_e8);
                      local_48 = (double)CONCAT44(0x752e89,(int *)local_48);
                      FUN_00405b74(&local_e4,local_e8);
                      local_48 = (double)CONCAT44(0x752ea3,(int *)local_48);
                      (**(code **)(**(int **)(param_1 + 0x69c) + 0x24))
                                (*(int **)(param_1 + 0x69c),local_e4,&local_e0);
                      local_48 = (double)CONCAT44(0x752eb3,(int *)local_48);
                      uVar8 = (**(code **)(*local_e0 + 0x34))(local_e0,u_favor_lv_007531a8);
                      if (extraout_EDX_09 == 0) {
                        if (uVar8 < 100) {
LAB_00752ef3:
                          local_48._0_4_ = (int *)0x752f02;
                          local_48._4_4_ = (undefined1 *)((int)register0x00000010 + -4);
                          FUN_00751cec(4,0,1);
                          local_48 = (double)CONCAT44((int)register0x00000010 + -4,0x752f12);
                          FUN_00751cec(3,0,1);
                          local_48 = (double)CONCAT44((int)register0x00000010 + -4,0x752f22);
                          FUN_00751cec(4,0,0);
                          goto LAB_00752f23;
                        }
                      }
                      else if (extraout_EDX_09 < 0) goto LAB_00752ef3;
                      local_48 = (double)CONCAT44((int)register0x00000010 + -4,0x752ed0);
                      FUN_00751cec(3,0,1);
                      local_48 = (double)CONCAT44((int)register0x00000010 + -4,0x752ee0);
                      FUN_00751cec(3,0,0);
                      local_48 = (double)CONCAT44((int)register0x00000010 + -4,0x752ef0);
                      FUN_00751cec(4,0,0);
                    }
                  }
                  else if (iVar6 <= extraout_EDX_08) goto LAB_00752e6a;
                }
              }
              else if ((int)uVar8 >> 0x1f < extraout_EDX_07) goto LAB_00752dfb;
LAB_00752f23:
              iVar12 = iVar12 + 1;
              iVar4 = iVar4 + -1;
            } while (iVar4 != 0);
          }
          piVar1 = local_2c;
          *in_FS_OFFSET = local_40;
          *in_FS_OFFSET = local_34;
          local_2c = (int *)0x752f5c;
          local_30 = (int *)0x752f54;
          FUN_004043ac(iVar10,local_34,piVar1);
          return;
        }
        *in_FS_OFFSET = local_40;
        local_38 = (int *)0x752ceb;
        FUN_00404cfc(0,local_40,piVar1);
      }
      else {
        *in_FS_OFFSET = local_40;
        local_38 = (int *)0x752ccd;
        FUN_00404cfc(0,local_40,piVar1);
      }
    }
  }
  else {
    *in_FS_OFFSET = local_40;
    local_38 = (int *)0x752701;
    local_2c = (int *)((int)register0x00000010 + -4);
    FUN_00404cfc(0,local_40,(int)register0x00000010 + -4);
  }
LAB_00752f5c:
  piVar1 = local_20;
  *in_FS_OFFSET = local_28;
  local_20 = (int *)&LAB_00753115;
  local_24 = (int *)0x752f74;
  FUN_004052dc(&local_e8,local_28,piVar1);
  local_24 = (int *)0x752f7f;
  FUN_004059e8(&local_e4);
  local_24 = (int *)0x752f8a;
  FUN_00407300(&local_e0);
  local_24 = (int *)0x752f95;
  FUN_004052dc(&local_dc);
  local_24 = (int *)0x752fa0;
  FUN_004059e8(&local_d8);
  local_24 = (int *)0x752fab;
  FUN_00407300(&local_d4);
  local_24 = (int *)0x752fb6;
  FUN_004052dc(&local_d0);
  local_24 = (int *)0x752fc1;
  FUN_004059e8(&local_cc);
  local_24 = (int *)0x752fcc;
  FUN_00407300(&local_c8);
  local_24 = (int *)0x752fd7;
  FUN_004052dc(&local_c4);
  local_24 = (int *)0x752fe2;
  FUN_004059e8(&local_c0);
  local_24 = (int *)0x752ff8;
  FUN_00405f54(&local_bc,PTR_DAT_005e53f8,2);
  local_24 = (int *)0x753003;
  FUN_004052dc(&local_b4);
  local_24 = (int *)0x75300e;
  FUN_004059e8(&local_b0);
  local_24 = (int *)0x753019;
  FUN_00407300(&local_ac);
  local_24 = (int *)0x753024;
  FUN_004052dc(&local_a8);
  local_24 = (int *)0x75302f;
  FUN_004059e8(&local_a4);
  local_24 = (int *)0x75303a;
  FUN_00407300(&local_a0);
  local_24 = (int *)0x753045;
  FUN_004052dc(&local_9c);
  local_24 = (int *)0x753050;
  FUN_004059e8(&local_98);
  local_24 = (int *)0x75305b;
  FUN_00407300(&local_94);
  local_24 = (int *)0x753066;
  FUN_004052dc(&local_90);
  local_24 = (int *)0x753071;
  FUN_004059e8(&local_8c);
  local_24 = (int *)0x75307c;
  FUN_00407300(&local_88);
  local_24 = (int *)0x753084;
  FUN_004052dc(&local_84);
  local_24 = (int *)0x75308c;
  FUN_004059e8(&local_80);
  local_24 = (int *)0x753094;
  FUN_00407300(&local_7c);
  local_24 = (int *)0x75309c;
  FUN_004052dc(&local_78);
  local_24 = (int *)0x7530a4;
  FUN_004059e8(&local_74);
  local_24 = (int *)0x7530ac;
  FUN_00407300(&local_70);
  local_24 = (int *)0x7530b4;
  FUN_004052dc(&local_6c);
  local_24 = (int *)0x7530bc;
  FUN_004059e8(&local_68);
  local_24 = (int *)0x7530cf;
  FUN_00405f54(&local_64,PTR_DAT_005e53f8,5);
  local_24 = (int *)0x7530d7;
  FUN_004052dc(&local_50);
  local_24 = (int *)0x7530df;
  FUN_004059e8((int)&local_50 + 4);
  local_24 = (int *)0x7530e7;
  FUN_00407300(&local_48);
  local_24 = (int *)0x7530ef;
  FUN_004052dc((int)&local_48 + 4);
  local_24 = (int *)0x7530f7;
  FUN_004059e8(&local_40);
  local_24 = (int *)0x75310a;
  FUN_00405f54(&local_3c,PTR_DAT_005e53f8,9);
  return;
}

