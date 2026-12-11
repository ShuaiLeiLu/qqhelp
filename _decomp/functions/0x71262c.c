// rea decompile_all
// name: FUN_0071262c
// address: 0x71262c
// body: available
// range: 0x71262c-0x712909 inclusive
// range: 0x71292e-0x713015 inclusive
// range: 0x713020-0x7130ac inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x712665 (push 0x7130ad followed by fs-segment stack chaining); handler 0x7130ad lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x712677 (push 0x713016 followed by fs-segment stack chaining); handler 0x713016 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0071262c(int param_1,int param_2)

{
  uint uVar1;
  char cVar2;
  int iVar3;
  undefined1 *puVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  int extraout_EDX_03;
  int extraout_EDX_04;
  int extraout_EDX_05;
  int extraout_EDX_06;
  int extraout_EDX_07;
  undefined4 unaff_EBX;
  int *unaff_ESI;
  int *in_FS_OFFSET;
  bool bVar8;
  undefined1 uVar9;
  float10 in_ST0;
  undefined4 local_c8;
  undefined4 local_c4;
  undefined4 local_c0;
  undefined4 local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  undefined4 local_ac [2];
  undefined4 *local_a4;
  undefined1 local_a0;
  undefined4 local_9c;
  undefined1 local_98;
  undefined4 local_94;
  undefined4 local_90;
  undefined1 local_8c [8];
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  int local_6c;
  int local_68;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  undefined *puStack_54;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined *puStack_48;
  uint uStack_44;
  undefined1 *puStack_40;
  int *piStack_3c;
  int local_38;
  int local_34;
  undefined1 *local_30;
  undefined1 *local_2c;
  undefined1 *local_28;
  undefined1 *local_24;
  undefined4 local_20;
  undefined4 local_10;
  int local_c;
  undefined1 local_8 [3];
  char cStack_5;
  
  iVar7 = 0x18;
  do {
    local_c = 0;
    iVar7 = iVar7 + -1;
  } while (iVar7 != 0);
  LOCK();
  UNLOCK();
  _local_8 = 0;
  local_20 = (undefined1 *)0x71265a;
  FUN_00405e38(local_8c,PTR_DAT_006cc4e0);
  local_24 = &LAB_007130ad;
  local_28 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_28;
  local_8 = (undefined1  [3])CONCAT12(0,local_8._0_2_);
  local_30 = &LAB_00713016;
  local_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_34;
  local_2c = local_8 + 4;
  local_20 = local_8 + 4;
  if (cStack_5 == '\0') {
    if ((*(char *)(param_1 + 0x140) != '\0') || (*(char *)(param_1 + 0x196) == '\0')) {
      *in_FS_OFFSET = local_34;
      local_20 = local_8 + 4;
      goto LAB_00713028;
    }
    local_38 = 0x7126ae;
    local_2c = local_8 + 4;
    local_20 = local_8 + 4;
    iVar7 = FUN_00406858(*(undefined4 *)(param_1 + 0x664));
    iVar7 = iVar7 + -1;
    if (param_2 - iVar7 == 0 || param_2 < iVar7) {
      local_30 = (undefined1 *)((param_2 - iVar7) + -1);
      do {
        local_38 = 0x7126d8;
        cVar2 = FUN_00716f94(param_1,*(undefined4 *)(*(int *)(param_1 + 0x664) + iVar7 * 0x38),0);
        if (cVar2 != '\0') {
          local_38 = 0x7126f7;
          cVar2 = FUN_00716a58(param_1,*(undefined4 *)(*(int *)(param_1 + 0x664) + iVar7 * 0x38));
          if (cVar2 != '\0') {
            local_38 = 0x712715;
            iVar3 = FUN_00406858(*(undefined4 *)(*(int *)(param_1 + 0x664) + 4 + iVar7 * 0x38));
            if (-1 < iVar3 + -1) {
              local_28 = (undefined1 *)0x0;
              local_34 = iVar3;
              do {
                local_38 = 0x71273f;
                local_38 = FUN_00406858(*(undefined4 *)
                                         (*(int *)(param_1 + 0x664) + -0x34 + param_2 * 0x38));
                if (-1 < local_38 + -1) {
                  local_2c = (undefined1 *)0x0;
                  do {
                    if (*(int *)(*(int *)(*(int *)(param_1 + 0x664) + 4 + iVar7 * 0x38) +
                                (int)local_28 * 0xc) ==
                        *(int *)(*(int *)(*(int *)(param_1 + 0x664) + -0x34 + param_2 * 0x38) +
                                (int)local_2c * 0xc)) {
                      local_38 = 0x7127a7;
                      iVar3 = FUN_007087d8(param_1,*(undefined4 *)
                                                    (*(int *)(*(int *)(param_1 + 0x664) + -0x34 +
                                                             param_2 * 0x38) + iVar7 * 0xc));
                      if ((iVar3 != 0) &&
                         (*(int *)(iVar3 + 8) <
                          *(int *)(*(int *)(*(int *)(param_1 + 0x664) + 4 + iVar7 * 0x38) + 4 +
                                  (int)local_28 * 0xc) +
                          *(int *)(*(int *)(*(int *)(param_1 + 0x664) + -0x34 + param_2 * 0x38) + 4
                                  + (int)local_2c * 0xc))) {
                        *in_FS_OFFSET = local_34;
                        goto LAB_00713028;
                      }
                    }
                    local_2c = local_2c + 1;
                    local_38 = local_38 + -1;
                  } while (local_38 != 0);
                }
                local_28 = local_28 + 1;
                local_34 = local_34 + -1;
              } while (local_34 != 0);
            }
          }
        }
        iVar7 = iVar7 + -1;
        local_30 = local_30 + 1;
      } while (local_30 != (undefined1 *)0x0);
    }
  }
  local_38 = 0x712827;
  FUN_006cee98(PTR_DAT_006cc754);
  if (in_ST0 < (float10)*(double *)(*(int *)(param_1 + 0x664) + -0x20 + param_2 * 0x38)) {
    *in_FS_OFFSET = local_34;
  }
  else {
    local_38 = 0x712860;
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCOrderCommit_00713108,
                 s_http___nc_qzone_qq_com_cgi_bin_c_007130c8);
    local_84 = 0;
    local_80 = 0;
    local_7c = 0;
    local_78 = 0;
    local_68 = param_2 >> 0x1f;
    local_38 = 1;
    piStack_3c = &local_c;
    puStack_40 = (undefined1 *)0x71289c;
    local_6c = param_2;
    FUN_006ebda4(param_1,CONCAT22((short)(param_2 >> 0x1f),0xf2),local_8c);
    uVar9 = local_c == 0;
    if ((bool)uVar9) {
      *in_FS_OFFSET = (int)piStack_3c;
    }
    else {
      local_8 = (undefined1  [3])CONCAT12(1,local_8._0_2_);
      puStack_40 = (undefined1 *)0x7128c1;
      FUN_00405b74(&local_90,local_c);
      puStack_40 = (undefined1 *)0x7128cf;
      FUN_005e5b04(local_90,local_8 + -0x10);
      puStack_40 = (undefined1 *)0x7128e2;
      (**(code **)(*unaff_ESI + 0x4c))(unaff_ESI,u_ecode_0071311c,&local_94);
      puStack_40 = (undefined1 *)0x7128f2;
      FUN_00405cb0(local_94,&DAT_0071312c);
      if ((bool)uVar9) {
        switch(param_2) {
        default:
          puStack_40 = (undefined1 *)0x712995;
          FUN_00405374(&local_10,&DAT_00713198);
          break;
        case 1:
          puStack_40 = (undefined1 *)0x71293b;
          FUN_00405374(&local_10,&DAT_00713138);
          break;
        case 3:
          puStack_40 = (undefined1 *)0x71294a;
          FUN_00405374(&local_10,&DAT_00713148);
          break;
        case 5:
          puStack_40 = (undefined1 *)0x712959;
          FUN_00405374(&local_10,&DAT_00713158);
          break;
        case 6:
          puStack_40 = (undefined1 *)0x712968;
          FUN_00405374(&local_10,&DAT_00713168);
          break;
        case 7:
          puStack_40 = (undefined1 *)0x712977;
          FUN_00405374(&local_10,&DAT_00713178);
          break;
        case 8:
          puStack_40 = (undefined1 *)0x712986;
          FUN_00405374(&local_10,&DAT_00713188);
        }
        puStack_40 = (undefined1 *)0x7129ab;
        puVar4 = (undefined1 *)
                 FUN_00406858(*(undefined4 *)(*(int *)(param_1 + 0x664) + -0x34 + param_2 * 0x38));
        if (-1 < (int)(puVar4 + -1)) {
          iVar7 = 0;
          local_30 = puVar4;
          do {
            iVar3 = *(int *)(*(int *)(*(int *)(param_1 + 0x664) + -0x34 + param_2 * 0x38) + 8 +
                            iVar7 * 0xc);
            if (iVar3 == 5) {
              puStack_40 = (undefined1 *)0x7129ff;
              iVar3 = FUN_007087d8(param_1,*(undefined4 *)
                                            (*(int *)(*(int *)(param_1 + 0x664) + -0x34 +
                                                     param_2 * 0x38) + iVar7 * 0xc));
              if (iVar3 != 0) {
                *(int *)(iVar3 + 8) =
                     *(int *)(iVar3 + 8) -
                     *(int *)(*(int *)(*(int *)(param_1 + 0x664) + -0x34 + param_2 * 0x38) + 4 +
                             iVar7 * 0xc);
              }
            }
            else if (iVar3 == 0x51) {
              puStack_40 = (undefined1 *)0x712a49;
              FUN_00714468(param_1,*(undefined4 *)
                                    (*(int *)(*(int *)(param_1 + 0x664) + -0x34 + param_2 * 0x38) +
                                    iVar7 * 0xc),&local_24);
              if (local_24 != (undefined1 *)0x0) {
                local_20 = local_20 +
                           -*(int *)(*(int *)(*(int *)(param_1 + 0x664) + -0x34 + param_2 * 0x38) +
                                     4 + iVar7 * 0xc);
              }
            }
            iVar7 = iVar7 + 1;
            local_30 = local_30 + -1;
          } while (local_30 != (undefined1 *)0x0);
        }
        puStack_40 = (undefined1 *)0x712a83;
        cVar2 = FUN_006dbe28(PTR_DAT_006cc754,4);
        if (cVar2 == '\0') {
          puStack_40 = &DAT_00713200;
          uStack_44 = local_10;
          puStack_48 = &DAT_007132a0;
          uStack_4c = *(undefined4 *)(*(int *)(param_1 + 0x664) + -0x2c + param_2 * 0x38);
          uStack_50 = 0x712ea7;
          FUN_0040565c(&local_c8,4);
          puStack_40 = (undefined1 *)0x712ebc;
          FUN_006d28f8(PTR_DAT_006cc754,local_c8,0xff);
          iVar7 = *(int *)(*(int *)(param_1 + 0x664) + -0xc + param_2 * 0x38);
          if (iVar7 == 6) {
            puStack_40 = (undefined1 *)0x712f4f;
            uVar6 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x34))
                              (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_NCToday_HMoney_0071325c)
            ;
            uVar1 = *(uint *)(*(int *)(param_1 + 0x664) + -0x28 + param_2 * 0x38);
            uVar5 = *(uint *)(*(int *)(param_1 + 0x664) + -0x24 + param_2 * 0x38);
            uStack_44 = uVar5 + uVar1 + uVar6;
            puStack_40 = (undefined1 *)
                         (((int)uVar5 >> 0x1f) +
                          ((int)uVar1 >> 0x1f) + extraout_EDX_06 + (uint)CARRY4(uVar1,uVar6) +
                         (uint)CARRY4(uVar5,uVar1 + uVar6));
            puStack_48 = (undefined *)0x712f93;
            (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x38))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_NCToday_HMoney_0071325c);
          }
          else if (iVar7 == 0x1e) {
            puStack_40 = (undefined1 *)0x712ef2;
            uVar6 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x34))
                              (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_NCToday_HExp_0071323c);
            uVar1 = *(uint *)(*(int *)(param_1 + 0x664) + -0x28 + param_2 * 0x38);
            uVar5 = *(uint *)(*(int *)(param_1 + 0x664) + -0x24 + param_2 * 0x38);
            uStack_44 = uVar5 + uVar1 + uVar6;
            puStack_40 = (undefined1 *)
                         (((int)uVar5 >> 0x1f) +
                          ((int)uVar1 >> 0x1f) + extraout_EDX_05 + (uint)CARRY4(uVar1,uVar6) +
                         (uint)CARRY4(uVar5,uVar1 + uVar6));
            puStack_48 = (undefined *)0x712f36;
            (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x38))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_NCToday_HExp_0071323c);
          }
          else if (iVar7 == 0x27) {
            puStack_40 = (undefined1 *)0x712fa9;
            uVar6 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x34))
                              (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_NCToday_HDQ_00713280);
            uVar1 = *(uint *)(*(int *)(param_1 + 0x664) + -0x28 + param_2 * 0x38);
            uVar5 = *(uint *)(*(int *)(param_1 + 0x664) + -0x24 + param_2 * 0x38);
            uStack_44 = uVar5 + uVar1 + uVar6;
            puStack_40 = (undefined1 *)
                         (((int)uVar5 >> 0x1f) +
                          ((int)uVar1 >> 0x1f) + extraout_EDX_07 + (uint)CARRY4(uVar1,uVar6) +
                         (uint)CARRY4(uVar5,uVar1 + uVar6));
            puStack_48 = (undefined *)0x712fed;
            (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x38))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_NCToday_HDQ_00713280);
          }
        }
        else {
          iVar7 = *(int *)(*(int *)(param_1 + 0x664) + -0xc + param_2 * 0x38);
          if (iVar7 == 6) {
            puStack_40 = local_8 + -0xc;
            uStack_44 = 0x712b4a;
            puStack_48 = (undefined *)(**(code **)(*unaff_ESI + 0x34))(unaff_ESI,u_times_007131a4);
            iVar7 = *(int *)(*(int *)(param_1 + 0x664) + -0x28 + param_2 * 0x38);
            uStack_4c = 0x712b63;
            local_ac[0] = FUN_004063fc(iVar7,iVar7 >> 0x1f);
            local_a4 = local_ac;
            local_a0 = 0x10;
            local_9c = *(undefined4 *)(*(int *)(param_1 + 0x664) + -0x24 + param_2 * 0x38);
            local_98 = 0;
            uStack_44 = 0x712bb5;
            FUN_0040e878(&DAT_007131d0,&local_a4,1);
          }
          else if (iVar7 == 0x1e) {
            puStack_40 = local_8 + -0xc;
            uStack_44 = 0x712ac9;
            puStack_48 = (undefined *)(**(code **)(*unaff_ESI + 0x34))(unaff_ESI,u_times_007131a4);
            iVar7 = *(int *)(*(int *)(param_1 + 0x664) + -0x28 + param_2 * 0x38);
            uStack_4c = 0x712ae2;
            local_ac[0] = FUN_004063fc(iVar7,iVar7 >> 0x1f);
            local_a4 = local_ac;
            local_a0 = 0x10;
            local_9c = *(undefined4 *)(*(int *)(param_1 + 0x664) + -0x24 + param_2 * 0x38);
            local_98 = 0;
            uStack_44 = 0x712b34;
            FUN_0040e878(&DAT_007131b8,&local_a4,1);
          }
          else if (iVar7 == 0x27) {
            puStack_40 = local_8 + -0xc;
            uStack_44 = 0x712bc8;
            puStack_48 = (undefined *)(**(code **)(*unaff_ESI + 0x34))(unaff_ESI,u_times_007131a4);
            iVar7 = *(int *)(*(int *)(param_1 + 0x664) + -0x28 + param_2 * 0x38);
            uStack_4c = 0x712be1;
            local_ac[0] = FUN_004063fc(iVar7,iVar7 >> 0x1f);
            local_a4 = local_ac;
            local_a0 = 0x10;
            local_9c = *(undefined4 *)(*(int *)(param_1 + 0x664) + -0x24 + param_2 * 0x38);
            local_98 = 0;
            uStack_44 = 0x712c33;
            FUN_0040e878(&DAT_007131e8,&local_a4,1);
          }
          puStack_40 = &DAT_00713200;
          uStack_44 = local_10;
          puStack_48 = &DAT_00713210;
          uStack_4c = 0x712c50;
          FUN_0040565c(&local_bc,3);
          uStack_4c = 0x712c61;
          FUN_00405b74(&local_b8,local_bc);
          uStack_4c = local_b8;
          uStack_50 = 0x712c7a;
          (**(code **)(*unaff_ESI + 0x4c))(unaff_ESI,u_times_007131a4,&local_c0);
          uStack_50 = local_c0;
          puStack_54 = &DAT_0071322c;
          uStack_58 = 0x712c93;
          FUN_00405b74(&local_c4,unaff_EBX);
          uStack_58 = local_c4;
          uStack_5c = 0x712ca9;
          FUN_00405c68(&local_b4,4);
          puStack_40 = (undefined1 *)0x712cba;
          FUN_00405564(&local_b0,local_b4);
          puStack_40 = (undefined1 *)0x712ccf;
          FUN_006d28f8(PTR_DAT_006cc754,local_b0,0xff);
          iVar7 = *(int *)(*(int *)(param_1 + 0x664) + -0xc + param_2 * 0x38);
          if (iVar7 == 6) {
            puStack_40 = (undefined1 *)0x712d8f;
            uStack_44 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x34))
                                  (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),
                                   u_NCToday_HMoney_0071325c);
            puStack_48 = (undefined *)0x712d9e;
            puStack_40 = (undefined1 *)extraout_EDX_01;
            uStack_4c = (**(code **)(*unaff_ESI + 0x34))(unaff_ESI,u_times_007131a4);
            iVar7 = *(int *)(*(int *)(param_1 + 0x664) + -0x28 + param_2 * 0x38);
            uStack_50 = 0x712db7;
            uVar5 = FUN_004063fc(iVar7,iVar7 >> 0x1f);
            bVar8 = CARRY4(uVar5,uStack_44);
            uVar5 = uVar5 + uStack_44;
            uVar1 = *(uint *)(*(int *)(param_1 + 0x664) + -0x24 + param_2 * 0x38);
            uStack_44 = uVar1 + uVar5;
            puStack_40 = (undefined1 *)
                         (((int)uVar1 >> 0x1f) + extraout_EDX_02 + (int)puStack_40 + (uint)bVar8 +
                         (uint)CARRY4(uVar1,uVar5));
            puStack_48 = (undefined *)0x712df5;
            (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x38))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_NCToday_HMoney_0071325c);
          }
          else if (iVar7 == 0x1e) {
            puStack_40 = (undefined1 *)0x712d10;
            uStack_44 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x34))
                                  (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),
                                   u_NCToday_HExp_0071323c);
            puStack_48 = (undefined *)0x712d1f;
            puStack_40 = (undefined1 *)extraout_EDX;
            uStack_4c = (**(code **)(*unaff_ESI + 0x34))(unaff_ESI,u_times_007131a4);
            iVar7 = *(int *)(*(int *)(param_1 + 0x664) + -0x28 + param_2 * 0x38);
            uStack_50 = 0x712d38;
            uVar5 = FUN_004063fc(iVar7,iVar7 >> 0x1f);
            bVar8 = CARRY4(uVar5,uStack_44);
            uVar5 = uVar5 + uStack_44;
            uVar1 = *(uint *)(*(int *)(param_1 + 0x664) + -0x24 + param_2 * 0x38);
            uStack_44 = uVar1 + uVar5;
            puStack_40 = (undefined1 *)
                         (((int)uVar1 >> 0x1f) + extraout_EDX_00 + (int)puStack_40 + (uint)bVar8 +
                         (uint)CARRY4(uVar1,uVar5));
            puStack_48 = (undefined *)0x712d76;
            (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x38))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_NCToday_HExp_0071323c);
          }
          else if (iVar7 == 0x27) {
            puStack_40 = (undefined1 *)0x712e0e;
            uStack_44 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x34))
                                  (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_NCToday_HDQ_00713280
                                  );
            puStack_48 = (undefined *)0x712e1d;
            puStack_40 = (undefined1 *)extraout_EDX_03;
            uStack_4c = (**(code **)(*unaff_ESI + 0x34))(unaff_ESI,u_times_007131a4);
            iVar7 = *(int *)(*(int *)(param_1 + 0x664) + -0x28 + param_2 * 0x38);
            uStack_50 = 0x712e36;
            uVar5 = FUN_004063fc(iVar7,iVar7 >> 0x1f);
            bVar8 = CARRY4(uVar5,uStack_44);
            uVar5 = uVar5 + uStack_44;
            uVar1 = *(uint *)(*(int *)(param_1 + 0x664) + -0x24 + param_2 * 0x38);
            uStack_44 = uVar1 + uVar5;
            puStack_40 = (undefined1 *)
                         (((int)uVar1 >> 0x1f) + extraout_EDX_04 + (int)puStack_40 + (uint)bVar8 +
                         (uint)CARRY4(uVar1,uVar5));
            puStack_48 = (undefined *)0x712e74;
            (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x38))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_NCToday_HDQ_00713280);
          }
        }
        puStack_40 = (undefined1 *)0x712ff9;
        FUN_0075fc9c(*(undefined4 *)PTR_DAT_00786710);
        *(undefined4 *)(*(int *)(param_1 + 0x664) + -0xc + param_2 * 0x38) = 0;
      }
      iVar7 = local_34;
      *in_FS_OFFSET = (int)piStack_3c;
      local_34 = 0x713028;
      FUN_00407300(local_8 + -0x10,piStack_3c,iVar7);
    }
  }
LAB_00713028:
  puVar4 = local_28;
  *in_FS_OFFSET = (int)local_30;
  local_28 = &LAB_007130b4;
  local_2c = (undefined1 *)0x713040;
  FUN_004052dc(&local_c8,local_30,puVar4);
  local_2c = (undefined1 *)0x713050;
  FUN_00405a00(&local_c4,2);
  local_2c = (undefined1 *)0x71305b;
  FUN_004052dc(&local_bc);
  local_2c = (undefined1 *)0x71306b;
  FUN_00405a00(&local_b8,2);
  local_2c = (undefined1 *)0x713076;
  FUN_004052dc(&local_b0);
  local_2c = (undefined1 *)0x713086;
  FUN_00405a00(&local_94,2);
  local_2c = (undefined1 *)0x713097;
  FUN_00405f08(local_8c,PTR_DAT_006cc4e0);
  local_2c = (undefined1 *)0x71309f;
  FUN_00407300(local_8 + -0x10);
  local_2c = (undefined1 *)0x7130ac;
  FUN_00405300(local_8 + -0xc,3);
  return;
}

