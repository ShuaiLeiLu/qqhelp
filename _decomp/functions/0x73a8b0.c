// rea decompile_all
// name: FUN_0073a8b0
// address: 0x73a8b0
// body: available
// range: 0x73a8b0-0x73b1f4 inclusive
// range: 0x73b1ff-0x73b268 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x73a8de (push 0x73b269 followed by fs-segment stack chaining); handler 0x73b269 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x73a8ec (push 0x73b1f5 followed by fs-segment stack chaining); handler 0x73b1f5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0073a8b0(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  undefined1 *puVar4;
  int iVar5;
  undefined2 extraout_var;
  int extraout_EDX;
  int iVar6;
  int extraout_EDX_00;
  undefined4 unaff_EBX;
  int iVar7;
  int *in_FS_OFFSET;
  undefined1 uVar8;
  float10 in_ST0;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  float10 in_ST7;
  float10 fVar9;
  int *local_d4;
  int *local_d0;
  int *local_cc;
  int *local_c8;
  int *local_c4;
  int *local_c0;
  int *local_bc;
  int *local_b8;
  int *local_b4;
  int *local_b0;
  int *local_ac;
  int *local_a8;
  int *local_a4;
  int *local_a0;
  int *local_9c;
  int *local_98;
  int *local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined1 local_7c [8];
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 uStack_44;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  int iStack_30;
  undefined1 *local_2c;
  undefined1 *local_28;
  undefined1 *local_24;
  undefined1 *local_20;
  undefined1 *local_1c;
  int iVar10;
  undefined1 auStack_a [2];
  undefined4 local_8;
  
  iVar5 = 0x1a;
  do {
    local_8 = (int *)0x0;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  local_1c = (undefined1 *)0x73a8d3;
  FUN_00405e38(local_7c,PTR_DAT_006cc4e0);
  local_20 = &LAB_0073b269;
  local_24 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_24;
  uVar8 = 1;
  local_2c = &LAB_0073b1f5;
  iStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_30;
  local_74 = 0;
  local_70 = 0;
  local_6c = 0;
  local_68 = 0;
  puStack_34 = (undefined1 *)0x73a921;
  local_28 = auStack_a + 6;
  local_1c = auStack_a + 6;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCQTHome_0073b2bc,
               s_http___nc_qzone_qq_com_cgi_bin_q_0073b280);
  puStack_34 = (undefined1 *)0x1;
  puStack_38 = auStack_a + -6;
  puStack_3c = (undefined1 *)0x73a936;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0x60),local_7c);
  puStack_3c = (undefined1 *)0x73a941;
  FUN_00405b74(&local_80,unaff_EBX);
  puStack_3c = (undefined1 *)0x73a94c;
  FUN_005e5b04(local_80,&local_8);
  puStack_3c = (undefined1 *)0x73a95c;
  (**(code **)(*local_8 + 0x4c))(local_8,u_ecode_0073b2cc,&local_84);
  puStack_3c = (undefined1 *)0x73a969;
  FUN_00405cb0(local_84,&DAT_0073b2dc);
  if ((bool)uVar8) {
    puStack_3c = (undefined1 *)0x73a97c;
    iVar5 = (**(code **)(*local_8 + 0x34))(local_8,u_stamp_0073b2e4);
    if ((extraout_EDX == 0) && (iVar5 == 0)) {
      local_5c = 1;
      local_58 = 0;
      puStack_34 = (undefined1 *)0x1;
      puStack_38 = auStack_a + -6;
      puStack_3c = (undefined1 *)0x73a9a9;
      FUN_006ebda4(param_1,0x60,local_7c);
      puStack_3c = (undefined1 *)0x73a9b1;
      FUN_0073a8b0(param_1);
      *in_FS_OFFSET = (int)puStack_38;
      goto LAB_0073b207;
    }
    puStack_34 = (undefined1 *)0x73a9cb;
    uVar3 = (**(code **)(*local_8 + 0x34))(local_8,u_level_0073b2f4);
    *(undefined4 *)(param_1 + 0x2a4) = uVar3;
    iVar5 = 1;
    do {
      puStack_34 = (undefined1 *)0x73a9ea;
      FUN_0040d0a8(iVar5 + 0x622,&local_90);
      puStack_34 = (undefined1 *)0x73aa00;
      FUN_004055e8(&local_8c,&DAT_0073b308,local_90);
      puStack_34 = (undefined1 *)0x73aa11;
      FUN_00405b74(&local_88,local_8c);
      puStack_34 = (undefined1 *)0x73aa1f;
      uVar3 = (**(code **)(*local_8 + 0x34))(local_8,local_88);
      *(undefined4 *)(param_1 + 0x2e0 + iVar5 * 4) = uVar3;
      iVar5 = iVar5 + 1;
    } while (iVar5 != 5);
    puStack_34 = (undefined1 *)0x73aa3c;
    uVar3 = (**(code **)(*local_8 + 0x34))(local_8,u_coin_0073b310);
    *(undefined4 *)(param_1 + 700) = uVar3;
    puStack_34 = (undefined1 *)0x73aa52;
    uVar3 = (**(code **)(*local_8 + 0x34))(local_8,&DAT_0073b320);
    *(undefined4 *)(param_1 + 0x2b4) = uVar3;
    puStack_34 = (undefined1 *)0x73aa69;
    uVar3 = FUN_0073a5d4(*(undefined4 *)(param_1 + 0x2a4));
    *(undefined4 *)(param_1 + 0x2b8) = uVar3;
    puStack_34 = (undefined1 *)0x73aa7f;
    uVar3 = (**(code **)(*local_8 + 0x34))(local_8,&PTR_DAT_0073b32c);
    *(undefined4 *)(param_1 + 0x2a0) = uVar3;
    *(int *)(param_1 + 0x2c0) = *(int *)(param_1 + 0x2a4) * 10 + 0x96;
    puStack_34 = (undefined1 *)0x73aaac;
    cVar2 = FUN_00724158(param_1);
    if (cVar2 != '\0') {
      *(int *)(param_1 + 0x2c0) = *(int *)(param_1 + 0x2c0) + *(int *)(param_1 + 0x158) * 5;
    }
    local_20 = (undefined1 *)(*(int *)(param_1 + 0x2c0) / 5);
    puStack_34 = (undefined1 *)0x73aae6;
    uVar3 = (**(code **)(*local_8 + 0x34))(local_8,&PTR_DAT_0073b338);
    *(undefined4 *)(param_1 + 0x2c4) = uVar3;
    puStack_34 = (undefined1 *)0x73ab02;
    FUN_00406b60(param_1 + 0x2b0,PTR_DAT_006eb9f8);
    puStack_34 = (undefined1 *)0x73ab0f;
    iVar5 = (**(code **)(*local_8 + 0x5c))(local_8,u_vOil_0073b354);
    puVar1 = *(undefined1 **)(iVar5 + 8);
    puStack_38 = (undefined1 *)0x73ab2b;
    puStack_34 = puVar1;
    FUN_00406a34(param_1 + 0x2b0,PTR_DAT_006eb9f8,1);
    local_1c = (undefined1 *)0x0;
    iVar5 = 0;
    puStack_34 = (undefined1 *)0x73ab45;
    uVar3 = (**(code **)(*local_8 + 0x34))(local_8,u_vt1579_0073b364);
    *(undefined4 *)(param_1 + 0x2cc) = uVar3;
    puStack_34 = (undefined1 *)0x73ab5b;
    uVar3 = (**(code **)(*local_8 + 0x34))(local_8,u_vt1580_0073b378);
    *(undefined4 *)(param_1 + 0x2d0) = uVar3;
    iVar6 = param_1;
    if (-1 < (int)(puVar1 + -1)) {
      iVar7 = 0;
      local_28 = puVar1;
      do {
        puStack_34 = (undefined1 *)0x73ab7e;
        uVar3 = (**(code **)(*local_8 + 0x5c))(local_8,u_vOil_0073b354);
        puStack_34 = (undefined1 *)0x73ab8b;
        FUN_005ecadc(uVar3,iVar7,&local_94);
        puStack_34 = (undefined1 *)0x73ab99;
        uVar3 = (**(code **)(*local_94 + 0x80))();
        iVar6 = *(int *)(param_1 + 0x2b0);
        *(undefined4 *)(iVar6 + iVar7 * 4) = uVar3;
        iVar5 = iVar5 + *(int *)(*(int *)(param_1 + 0x2b0) + iVar7 * 4);
        if (0 < *(int *)(*(int *)(param_1 + 0x2b0) + iVar7 * 4)) {
          local_1c = local_1c + 1;
        }
        iVar7 = iVar7 + 1;
        local_28 = local_28 + -1;
      } while (local_28 != (undefined1 *)0x0);
    }
    if ((puVar1 == local_1c) ||
       (iVar6 = (int)((ulonglong)((longlong)(int)local_20 * (longlong)(int)local_1c) >> 0x20),
       (int)((longlong)(int)local_20 * (longlong)(int)local_1c) < iVar5)) {
      puStack_34 = (undefined1 *)0x73abe4;
      FUN_0073cc30(param_1,iVar6);
      local_1c = (undefined1 *)0x0;
      iVar5 = 0;
    }
    if ((*(char *)(DAT_0078dc08 + 0x140) == '\0') && (*(char *)(DAT_0078dc08 + 0x196) != '\0')) {
      puStack_34 = (undefined1 *)0x73ac26;
      cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_QTAuto_0073b38c);
      if (cVar2 != '\0') {
        puStack_34 = (undefined1 *)0x73ac3c;
        puVar4 = (undefined1 *)FUN_00406858(*(undefined4 *)(param_1 + 0x2b0));
        if (-1 < (int)(puVar4 + -1)) {
          iVar6 = 0;
          local_28 = puVar4;
          do {
            if (*(char *)(param_1 + 0x29c) == '\0') {
              if (*(int *)(param_1 + 0x2cc) < 1) break;
            }
            else if (*(int *)(param_1 + 0x2d0) < 1) {
              *(undefined1 *)(param_1 + 0x29c) = 0;
              break;
            }
            if (*(int *)(*(int *)(param_1 + 0x2b0) + iVar6 * 4) == 0) {
              puStack_34 = (undefined1 *)0x73ac94;
              iVar7 = FUN_0073b450(param_1,iVar6);
              *(int *)(*(int *)(param_1 + 0x2b0) + iVar6 * 4) = iVar7;
              iVar5 = iVar5 + iVar7;
              local_1c = local_1c + 1;
              if ((puVar1 == local_1c) || ((int)local_20 * (int)local_1c < iVar5)) {
                puStack_34 = (undefined1 *)0x73acc0;
                FUN_0073cc30(param_1);
                local_1c = (undefined1 *)0x0;
                iVar5 = 0;
              }
            }
            iVar6 = iVar6 + 1;
            local_28 = local_28 + -1;
          } while (local_28 != (undefined1 *)0x0);
        }
      }
    }
    puStack_34 = (undefined1 *)0x73ace7;
    FUN_00406b60(param_1 + 0x2ac,PTR_DAT_006eb9d0);
    puStack_34 = (undefined1 *)0x73acf4;
    iVar5 = (**(code **)(*local_8 + 0x5c))(local_8,u_vSubmarine_0073b3a0);
    if (-1 < (int)(*(undefined1 **)(iVar5 + 8) + -1)) {
      iVar6 = 0;
      local_28 = *(undefined1 **)(iVar5 + 8);
      do {
        puStack_3c = (undefined1 *)0x73ad14;
        iVar5 = FUN_00406858(*(undefined4 *)(param_1 + 0x2ac));
        puStack_3c = (undefined1 *)(iVar5 + 1);
        uStack_40 = 0x73ad32;
        FUN_00406a34(param_1 + 0x2ac,PTR_DAT_006eb9d0,1);
        puStack_3c = (undefined1 *)0x73ad42;
        uVar3 = (**(code **)(*local_8 + 0x5c))(local_8,u_vSubmarine_0073b3a0);
        puStack_3c = (undefined1 *)0x73ad4f;
        FUN_005ecadc(uVar3,iVar6,&local_98);
        puStack_3c = (undefined1 *)0x73ad5f;
        uVar3 = (**(code **)(*local_98 + 0x34))(local_98,u_areaid_0073b3bc);
        *(undefined4 *)(*(int *)(param_1 + 0x2ac) + iVar5 * 0x38) = uVar3;
        puStack_3c = (undefined1 *)0x73ad7f;
        uVar3 = (**(code **)(*local_8 + 0x5c))(local_8,u_vSubmarine_0073b3a0);
        puStack_3c = (undefined1 *)0x73ad8c;
        FUN_005ecadc(uVar3,iVar6,&local_9c);
        puStack_3c = (undefined1 *)0x73ad9c;
        uVar3 = (**(code **)(*local_9c + 0x34))(local_9c,u_index_0073b3d0);
        *(undefined4 *)(*(int *)(param_1 + 0x2ac) + 4 + iVar5 * 0x38) = uVar3;
        puStack_3c = (undefined1 *)0x73adbd;
        uVar3 = (**(code **)(*local_8 + 0x5c))(local_8,u_vSubmarine_0073b3a0);
        puStack_3c = (undefined1 *)0x73adca;
        FUN_005ecadc(uVar3,iVar6,&local_a0);
        puStack_3c = (undefined1 *)0x73adda;
        uVar3 = (**(code **)(*local_a0 + 0x34))(local_a0,u_level_0073b2f4);
        *(undefined4 *)(*(int *)(param_1 + 0x2ac) + 8 + iVar5 * 0x38) = uVar3;
        puStack_3c = (undefined1 *)0x73adfb;
        uVar3 = (**(code **)(*local_8 + 0x5c))(local_8,u_vSubmarine_0073b3a0);
        puStack_3c = (undefined1 *)0x73ae08;
        FUN_005ecadc(uVar3,iVar6,&local_a4);
        puStack_3c = (undefined1 *)0x73ae18;
        uVar3 = (**(code **)(*local_a4 + 0x34))(local_a4,u_high_0073b3e0);
        *(undefined4 *)(*(int *)(param_1 + 0x2ac) + 0xc + iVar5 * 0x38) = uVar3;
        puStack_3c = (undefined1 *)0x73ae39;
        uVar3 = (**(code **)(*local_8 + 0x5c))(local_8,u_vSubmarine_0073b3a0);
        puStack_3c = (undefined1 *)0x73ae46;
        FUN_005ecadc(uVar3,iVar6,&local_a8);
        puStack_3c = (undefined1 *)0x73ae56;
        iVar7 = (**(code **)(*local_a8 + 0x5c))(local_a8,u_skill_0073b3f0);
        if (-1 < (int)(*(undefined1 **)(iVar7 + 8) + -1)) {
          iVar10 = 0;
          local_2c = *(undefined1 **)(iVar7 + 8);
          do {
            puStack_3c = (undefined1 *)0x73ae7a;
            uVar3 = (**(code **)(*local_8 + 0x5c))(local_8,u_vSubmarine_0073b3a0);
            puStack_3c = (undefined1 *)0x73ae87;
            FUN_005ecadc(uVar3,iVar6,&local_b0);
            puStack_3c = (undefined1 *)0x73ae97;
            uVar3 = (**(code **)(*local_b0 + 0x5c))(local_b0,u_skill_0073b3f0);
            puStack_3c = (undefined1 *)0x73aea5;
            FUN_005ecadc(uVar3,iVar10,&local_ac);
            puStack_3c = (undefined1 *)0x73aeb3;
            iVar7 = (**(code **)(*local_ac + 0x80))();
            if (extraout_EDX_00 == 0) {
              if (iVar7 != 0) {
LAB_0073aec9:
                uStack_40 = 0x73aed7;
                puStack_3c = auStack_a + 6;
                uVar3 = (**(code **)(*local_8 + 0x5c))(local_8,u_vSubmarine_0073b3a0);
                uStack_40 = 0x73aee4;
                FUN_005ecadc(uVar3,iVar6,&local_b8);
                uStack_40 = 0x73aef4;
                uVar3 = (**(code **)(*local_b8 + 0x5c))(local_b8,u_skill_0073b3f0);
                uStack_40 = 0x73af02;
                FUN_005ecadc(uVar3,iVar10,&local_b4);
                uStack_40 = 0x73af10;
                uVar3 = (**(code **)(*local_b4 + 0x80))();
                uStack_40 = 0x73af18;
                iVar7 = FUN_0073a474(uVar3,&local_24);
                if (local_24 == (undefined1 *)0x3) {
                  *(int *)(*(int *)(param_1 + 0x2ac) + 0x10 + iVar5 * 0x38) = iVar7 * 2;
                }
                else if (local_24 == (undefined1 *)0x4) {
                  if (iVar7 == 1) {
                    *(undefined4 *)(*(int *)(param_1 + 0x2ac) + 0x14 + iVar5 * 0x38) = 2;
                  }
                  else {
                    *(int *)(*(int *)(param_1 + 0x2ac) + 0x14 + iVar5 * 0x38) = (iVar7 + -1) * 4 + 2
                    ;
                  }
                }
              }
            }
            else if (0 < extraout_EDX_00) goto LAB_0073aec9;
            iVar10 = iVar10 + 1;
            local_2c = local_2c + -1;
          } while (local_2c != (undefined1 *)0x0);
        }
        puStack_3c = (undefined1 *)0x73afba;
        uVar3 = FUN_0043db50(*(undefined4 *)(param_1 + 0x2d8),
                             *(int *)(*(int *)(param_1 + 0x2ac) + 0xc + iVar5 * 0x38) +
                             *(int *)(*(int *)(param_1 + 0x2ac) + 0x10 + iVar5 * 0x38));
        *(undefined4 *)(param_1 + 0x2d8) = uVar3;
        puStack_3c = (undefined1 *)0x73afd0;
        uVar3 = (**(code **)(*local_8 + 0x5c))(local_8,u_vSubmarine_0073b3a0);
        puStack_3c = (undefined1 *)0x73afdd;
        FUN_005ecadc(uVar3,iVar6,&local_bc);
        puStack_3c = (undefined1 *)0x73afed;
        uVar3 = (**(code **)(*local_bc + 0x34))(local_bc,&PTR_u_FY_00670054_0x16_0073b400);
        *(undefined4 *)(*(int *)(param_1 + 0x2ac) + 0x18 + iVar5 * 0x38) = uVar3;
        puStack_3c = (undefined1 *)0x73b00e;
        uVar3 = (**(code **)(*local_8 + 0x5c))(local_8,u_vSubmarine_0073b3a0);
        puStack_3c = (undefined1 *)0x73b01b;
        FUN_005ecadc(uVar3,iVar6,&local_c0);
        puStack_3c = (undefined1 *)0x73b02b;
        uVar3 = (**(code **)(*local_c0 + 0x34))(local_c0,&PTR_LAB_0073b40c);
        *(undefined4 *)(*(int *)(param_1 + 0x2ac) + 0x1c + iVar5 * 0x38) = uVar3;
        puStack_3c = (undefined1 *)0x73b04c;
        uVar3 = (**(code **)(*local_8 + 0x5c))(local_8,u_vSubmarine_0073b3a0);
        puStack_3c = (undefined1 *)0x73b059;
        FUN_005ecadc(uVar3,iVar6,&local_c4);
        puStack_3c = (undefined1 *)0x73b069;
        uVar3 = (**(code **)(*local_c4 + 0x34))(local_c4,u_status_0073b418);
        *(undefined4 *)(*(int *)(param_1 + 0x2ac) + 0x28 + iVar5 * 0x38) = uVar3;
        puStack_3c = (undefined1 *)0x73b08a;
        uVar3 = (**(code **)(*local_8 + 0x5c))(local_8,u_vSubmarine_0073b3a0);
        puStack_3c = (undefined1 *)0x73b097;
        FUN_005ecadc(uVar3,iVar6,&local_c8);
        puStack_3c = (undefined1 *)0x73b0a7;
        uVar3 = (**(code **)(*local_c8 + 0x34))(local_c8,&PTR_DAT_0073b42c);
        *(undefined4 *)(*(int *)(param_1 + 0x2ac) + 0x2c + iVar5 * 0x38) = uVar3;
        puStack_3c = (undefined1 *)0x73b0c8;
        uVar3 = (**(code **)(*local_8 + 0x5c))(local_8,u_vSubmarine_0073b3a0);
        puStack_3c = (undefined1 *)0x73b0d5;
        FUN_005ecadc(uVar3,iVar6,&local_cc);
        puStack_3c = (undefined1 *)0x73b0e5;
        uVar3 = (**(code **)(*local_cc + 0x34))(local_cc,&DAT_0073b438);
        *(undefined4 *)(*(int *)(param_1 + 0x2ac) + 0x30 + iVar5 * 0x38) = uVar3;
        puStack_3c = (undefined1 *)0x73b106;
        uVar3 = (**(code **)(*local_8 + 0x5c))(local_8,u_vSubmarine_0073b3a0);
        puStack_3c = (undefined1 *)0x73b113;
        FUN_005ecadc(uVar3,iVar6,&local_d0);
        puStack_3c = (undefined1 *)0x73b123;
        uStack_40 = (**(code **)(*local_d0 + 0x34))(local_d0,u_stamp_0073b2e4);
        uStack_44 = 0x73b12f;
        FUN_006cdb5c(PTR_DAT_006cc700);
        *(double *)(*(int *)(param_1 + 0x2ac) + 0x20 + iVar5 * 0x38) = (double)in_ST0;
        puStack_3c = (undefined1 *)0x73b151;
        fVar9 = in_ST7;
        uVar3 = (**(code **)(*local_8 + 0x5c))(local_8,u_vSubmarine_0073b3a0);
        puStack_3c = (undefined1 *)0x73b15e;
        FUN_005ecadc(uVar3,iVar6,&local_d4);
        puStack_3c = (undefined1 *)0x73b16e;
        uVar3 = (**(code **)(*local_d4 + 0x34))(local_d4,u_extra_0073b444);
        *(undefined4 *)(*(int *)(param_1 + 0x2ac) + 0x34 + iVar5 * 0x38) = uVar3;
        iVar6 = iVar6 + 1;
        local_28 = local_28 + -1;
        in_ST0 = in_ST1;
        in_ST1 = in_ST2;
        in_ST2 = in_ST3;
        in_ST3 = in_ST4;
        in_ST4 = in_ST5;
        in_ST5 = in_ST6;
        in_ST6 = in_ST7;
        in_ST7 = fVar9;
      } while (local_28 != (undefined1 *)0x0);
    }
    puStack_3c = (undefined1 *)0x73b194;
    cVar2 = FUN_0073e45c(param_1);
    if (cVar2 != '\0') {
      puStack_3c = (undefined1 *)0x73b1a0;
      FUN_0073a8b0(param_1);
      *in_FS_OFFSET = (int)puStack_38;
      goto LAB_0073b207;
    }
    puStack_3c = (undefined1 *)0x73b1b2;
    cVar2 = FUN_0073e770(param_1);
    if (cVar2 != '\0') {
      puStack_3c = (undefined1 *)0x73b1be;
      FUN_0073a8b0(param_1);
      *in_FS_OFFSET = (int)puStack_38;
      goto LAB_0073b207;
    }
    puStack_3c = (undefined1 *)0x73b1d3;
    FUN_0073e0bc(param_1,local_8);
    puStack_3c = (undefined1 *)0x73b1db;
    FUN_0073d178(param_1);
    puStack_3c = (undefined1 *)0x73b1e3;
    FUN_0073f510(param_1);
    puStack_3c = (undefined1 *)0x73b1eb;
    FUN_006f4554(param_1);
  }
  iVar5 = iStack_30;
  *in_FS_OFFSET = (int)puStack_38;
  iStack_30 = 0x73b207;
  FUN_00407300(&local_8,puStack_38,iVar5);
LAB_0073b207:
  *in_FS_OFFSET = (int)local_2c;
  local_24 = &LAB_0073b270;
  local_28 = (undefined1 *)0x73b22a;
  FUN_00405f54(&local_d4,PTR_DAT_005e53f8,0x11);
  local_28 = (undefined1 *)0x73b23a;
  FUN_00405300(&local_90,2);
  local_28 = (undefined1 *)0x73b24a;
  FUN_00405a00(&local_88,3);
  local_28 = (undefined1 *)0x73b258;
  FUN_00405f08(local_7c,PTR_DAT_006cc4e0);
  local_28 = (undefined1 *)0x73b260;
  FUN_004052dc(auStack_a + -6);
  local_28 = (undefined1 *)0x73b268;
  FUN_00407300(&local_8);
  return;
}

