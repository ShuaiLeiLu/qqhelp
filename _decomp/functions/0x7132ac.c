// rea decompile_all
// name: FUN_007132ac
// address: 0x7132ac
// body: available
// range: 0x7132ac-0x713db4 inclusive
// range: 0x713dbf-0x713e5b inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7132da (push 0x713e5c followed by fs-segment stack chaining); handler 0x713e5c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7132e8 (push 0x713db5 followed by fs-segment stack chaining); handler 0x713db5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_007132ac(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  int iVar4;
  undefined2 extraout_var;
  int iVar5;
  int *in_FS_OFFSET;
  undefined1 uVar6;
  float10 in_ST0;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  float10 in_ST7;
  float10 fVar7;
  undefined4 local_e0;
  undefined4 local_dc;
  undefined4 local_d8;
  undefined1 local_d4;
  undefined4 local_d0;
  undefined1 local_cc;
  undefined4 local_c8;
  int *local_c4;
  int *local_c0;
  int local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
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
  undefined4 local_7c;
  undefined4 local_78;
  undefined1 local_74 [8];
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 uStack_54;
  undefined *puStack_50;
  undefined4 uStack_4c;
  undefined *puStack_48;
  undefined4 uStack_44;
  undefined4 *puStack_40;
  undefined4 *puStack_3c;
  undefined4 uStack_38;
  int iStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined1 *local_24;
  undefined1 *local_20;
  int iVar8;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_10 = (int *)0x1b;
  do {
    local_8 = 0;
    local_10 = (int *)((int)local_10 + -1);
  } while (local_10 != (int *)0x0);
  local_20 = (undefined1 *)0x7132cf;
  FUN_00405e38(local_74,PTR_DAT_006cc4e0);
  local_24 = &LAB_00713e5c;
  puStack_28 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_28;
  puStack_30 = &LAB_00713db5;
  iStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_34;
  uStack_38 = 0x713301;
  puStack_2c = local_74 + 0x70;
  local_20 = local_74 + 0x70;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCOrderHome_00713eb4,
               s_http___nc_qzone_qq_com_cgi_bin_c_00713e78);
  local_6c = 0;
  local_68 = 0;
  local_64 = 0;
  local_60 = 0;
  uStack_38 = 1;
  puStack_3c = &local_8;
  puStack_40 = (undefined4 *)0x713331;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0xf0),local_74);
  uVar6 = local_8 == 0;
  if ((bool)uVar6) {
    *in_FS_OFFSET = (int)puStack_3c;
  }
  else {
    puStack_40 = (undefined4 *)0x71334f;
    FUN_00405b74(&local_78,local_8);
    puStack_40 = (undefined4 *)0x71335a;
    FUN_005e5b04(local_78,&local_10);
    puStack_40 = (undefined4 *)0x71336a;
    (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_00713ec4,&local_7c);
    puStack_40 = (undefined4 *)0x713377;
    FUN_00405cb0(local_7c,&DAT_00713ed4);
    if ((bool)uVar6) {
      puStack_40 = (undefined4 *)0x71338a;
      uVar3 = (**(code **)(*local_10 + 0x34))(local_10,u_freeCDTimes_00713edc);
      *(undefined4 *)(param_1 + 0x1f0) = uVar3;
      puStack_40 = (undefined4 *)0x71339d;
      uVar3 = (**(code **)(*local_10 + 0x34))(local_10,u_CDTool_00713ef8);
      *(undefined4 *)(param_1 + 500) = uVar3;
      puStack_40 = (undefined4 *)0x7133b0;
      uVar3 = (**(code **)(*local_10 + 0x34))(local_10,u_level_00713f0c);
      *(undefined4 *)(param_1 + 0x1f8) = uVar3;
      puStack_40 = (undefined4 *)0x7133c3;
      uVar3 = (**(code **)(*local_10 + 0x34))(local_10,&DAT_00713f1c);
      *(undefined4 *)(param_1 + 0x1fc) = uVar3;
      puStack_40 = (undefined4 *)0x7133da;
      FUN_00406b60(param_1 + 0x664,PTR_DAT_006ebb88);
      puStack_40 = (undefined4 *)0x7133e7;
      iVar4 = (**(code **)(*local_10 + 0x5c))(local_10,u_info_00713f28);
      puStack_40 = *(undefined4 **)(iVar4 + 8);
      uStack_44 = 0x713401;
      FUN_00406a34(param_1 + 0x664,PTR_DAT_006ebb88,1);
      puStack_40 = (undefined4 *)0x713411;
      iVar4 = (**(code **)(*local_10 + 0x5c))(local_10,u_info_00713f28);
      if (-1 < (int)(*(undefined1 **)(iVar4 + 8) + -1)) {
        iVar5 = 0;
        local_20 = *(undefined1 **)(iVar4 + 8);
        do {
          puStack_40 = (undefined4 *)0x713430;
          uVar3 = (**(code **)(*local_10 + 0x5c))(local_10,u_info_00713f28);
          puStack_40 = (undefined4 *)0x71343a;
          FUN_005ecadc(uVar3,iVar5,&local_80);
          puStack_40 = (undefined4 *)0x713447;
          uStack_44 = (**(code **)(*local_80 + 0x34))(local_80,u_timestamp_00713f38);
          puStack_48 = (undefined *)0x713453;
          FUN_006cdb5c(PTR_DAT_006cc700);
          *(double *)(*(int *)(param_1 + 0x664) + 0x18 + iVar5 * 0x38) = (double)in_ST0;
          puStack_40 = (undefined4 *)0x713472;
          fVar7 = in_ST7;
          uVar3 = (**(code **)(*local_10 + 0x5c))(local_10,u_info_00713f28);
          puStack_40 = (undefined4 *)0x71347c;
          FUN_005ecadc(uVar3,iVar5,&local_84);
          puStack_40 = (undefined4 *)0x713489;
          uStack_44 = (**(code **)(*local_84 + 0x34))(local_84,u_canRefreshTime_00713f50);
          puStack_48 = (undefined *)0x713495;
          in_ST0 = in_ST2;
          in_ST2 = in_ST4;
          in_ST4 = in_ST6;
          in_ST6 = fVar7;
          FUN_006cdb5c(PTR_DAT_006cc700);
          *(double *)(*(int *)(param_1 + 0x664) + 0x20 + iVar5 * 0x38) = (double)in_ST1;
          puStack_40 = (undefined4 *)0x7134b4;
          fVar7 = in_ST6;
          uVar3 = (**(code **)(*local_10 + 0x5c))(local_10,u_info_00713f28);
          puStack_40 = (undefined4 *)0x7134c1;
          FUN_005ecadc(uVar3,iVar5,&local_88);
          puStack_40 = (undefined4 *)0x7134d1;
          uVar3 = (**(code **)(*local_88 + 0x34))(local_88,u_level_00713f0c);
          *(undefined4 *)(*(int *)(param_1 + 0x664) + iVar5 * 0x38) = uVar3;
          puStack_40 = (undefined4 *)0x7134ee;
          uVar3 = (**(code **)(*local_10 + 0x5c))(local_10,u_info_00713f28);
          puStack_40 = (undefined4 *)0x7134fb;
          FUN_005ecadc(uVar3,iVar5,&local_90);
          puStack_40 = (undefined4 *)0x71350b;
          uVar3 = (**(code **)(*local_90 + 0x5c))(local_90,u_reward_00713f74);
          puStack_40 = (undefined4 *)0x713518;
          FUN_005ecadc(uVar3,0,&local_8c);
          puStack_40 = (undefined4 *)0x713528;
          uVar3 = (**(code **)(*local_8c + 0x34))(local_8c,u_type_00713f88);
          *(undefined4 *)(*(int *)(param_1 + 0x664) + 0x2c + iVar5 * 0x38) = uVar3;
          iVar4 = *(int *)(param_1 + 0x664);
          *(undefined4 *)(iVar4 + 0x30 + iVar5 * 0x38) = 0;
          *(undefined4 *)(iVar4 + 0x34 + iVar5 * 0x38) = 0;
          *(undefined1 *)(*(int *)(param_1 + 0x664) + 0x29 + iVar5 * 0x38) = 1;
          puStack_40 = (undefined4 *)0x71356a;
          FUN_004052dc(&local_c);
          puStack_40 = (undefined4 *)0x713577;
          uVar3 = (**(code **)(*local_10 + 0x5c))(local_10,u_info_00713f28);
          puStack_40 = (undefined4 *)0x713584;
          FUN_005ecadc(uVar3,iVar5,&local_94);
          puStack_40 = (undefined4 *)0x713594;
          iVar4 = (**(code **)(*local_94 + 0x5c))(local_94,u_condition_00713f98);
          puStack_40 = *(undefined4 **)(iVar4 + 8);
          uStack_44 = 0x7135b9;
          FUN_00406a34(*(int *)(param_1 + 0x664) + 4 + iVar5 * 0x38,PTR_DAT_006eb47c,1);
          puStack_40 = (undefined4 *)0x7135c9;
          uVar3 = (**(code **)(*local_10 + 0x5c))(local_10,u_info_00713f28);
          puStack_40 = (undefined4 *)0x7135d6;
          FUN_005ecadc(uVar3,iVar5,&local_98);
          puStack_40 = (undefined4 *)0x7135e6;
          iVar4 = (**(code **)(*local_98 + 0x5c))(local_98,u_condition_00713f98);
          in_ST1 = in_ST3;
          in_ST3 = in_ST5;
          if (-1 < (int)(*(undefined1 **)(iVar4 + 8) + -1)) {
            iVar8 = 0;
            local_24 = *(undefined1 **)(iVar4 + 8);
            do {
              puStack_40 = (undefined4 *)0x71360a;
              uVar3 = (**(code **)(*local_10 + 0x5c))(local_10,u_info_00713f28);
              puStack_40 = (undefined4 *)0x713617;
              FUN_005ecadc(uVar3,iVar5,&local_a0);
              puStack_40 = (undefined4 *)0x713627;
              uVar3 = (**(code **)(*local_a0 + 0x5c))(local_a0,u_condition_00713f98);
              puStack_40 = (undefined4 *)0x713635;
              FUN_005ecadc(uVar3,iVar8,&local_9c);
              puStack_40 = (undefined4 *)0x713645;
              uVar3 = (**(code **)(*local_9c + 0x34))(local_9c,u_itemid_00713fb0);
              *(undefined4 *)(*(int *)(*(int *)(param_1 + 0x664) + 4 + iVar5 * 0x38) + iVar8 * 0xc)
                   = uVar3;
              puStack_40 = (undefined4 *)0x71366c;
              uVar3 = (**(code **)(*local_10 + 0x5c))(local_10,u_info_00713f28);
              puStack_40 = (undefined4 *)0x713679;
              FUN_005ecadc(uVar3,iVar5,&local_a8);
              puStack_40 = (undefined4 *)0x713689;
              uVar3 = (**(code **)(*local_a8 + 0x5c))(local_a8,u_condition_00713f98);
              puStack_40 = (undefined4 *)0x713697;
              FUN_005ecadc(uVar3,iVar8,&local_a4);
              puStack_40 = (undefined4 *)0x7136a7;
              uVar3 = (**(code **)(*local_a4 + 0x34))(local_a4,&PTR_LAB_00713fc4);
              *(undefined4 *)
               (*(int *)(*(int *)(param_1 + 0x664) + 4 + iVar5 * 0x38) + 4 + iVar8 * 0xc) = uVar3;
              puStack_40 = (undefined4 *)0x7136cf;
              uVar3 = (**(code **)(*local_10 + 0x5c))(local_10,u_info_00713f28);
              puStack_40 = (undefined4 *)0x7136dc;
              FUN_005ecadc(uVar3,iVar5,&local_b0);
              puStack_40 = (undefined4 *)0x7136ec;
              uVar3 = (**(code **)(*local_b0 + 0x5c))(local_b0,u_condition_00713f98);
              puStack_40 = (undefined4 *)0x7136fa;
              FUN_005ecadc(uVar3,iVar8,&local_ac);
              puStack_40 = (undefined4 *)0x71370a;
              uVar3 = (**(code **)(*local_ac + 0x34))(local_ac,u_type_00713f88);
              *(undefined4 *)
               (*(int *)(*(int *)(param_1 + 0x664) + 4 + iVar5 * 0x38) + 8 + iVar8 * 0xc) = uVar3;
              iVar4 = *(int *)(*(int *)(*(int *)(param_1 + 0x664) + 4 + iVar5 * 0x38) + 8 +
                              iVar8 * 0xc);
              if (iVar4 == 5) {
                puStack_40 = (undefined4 *)0x713779;
                iVar4 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,
                                     *(undefined4 *)
                                      (*(int *)(*(int *)(param_1 + 0x664) + 4 + iVar5 * 0x38) +
                                      iVar8 * 0xc));
                puStack_40 = (undefined4 *)local_c;
                uStack_44 = *(undefined4 *)(iVar4 + 0x10);
                puStack_48 = &DAT_00713fd4;
                uStack_4c = 0x7137b0;
                FUN_0040d0a8(*(undefined4 *)
                              (*(int *)(*(int *)(param_1 + 0x664) + 4 + iVar5 * 0x38) + 4 +
                              iVar8 * 0xc),&local_b4);
                uStack_4c = local_b4;
                puStack_50 = &DAT_00713fe0;
                uStack_54 = 0x7137c8;
                FUN_0040565c(&local_c,5);
                puStack_40 = (undefined4 *)0x7137d7;
                FUN_006c3ab8(*(undefined4 *)PTR_DAT_00787630,iVar4);
                *(double *)(*(int *)(param_1 + 0x664) + 0x30 + iVar5 * 0x38) =
                     (double)((float10)*(int *)(*(int *)(*(int *)(param_1 + 0x664) + 4 +
                                                        iVar5 * 0x38) + 4 + iVar8 * 0xc) * in_ST0 +
                             (float10)*(double *)(*(int *)(param_1 + 0x664) + 0x30 + iVar5 * 0x38));
                in_ST0 = in_ST1;
                in_ST1 = in_ST2;
                in_ST2 = in_ST5;
                in_ST5 = in_ST4;
                in_ST4 = in_ST7;
                in_ST7 = in_ST6;
                fVar7 = in_ST6;
              }
              else if (iVar4 == 0x51) {
                puStack_40 = (undefined4 *)0x71383d;
                iVar4 = FUN_0070c0e4(param_1,*(undefined4 *)
                                              (*(int *)(*(int *)(param_1 + 0x664) + 4 + iVar5 * 0x38
                                                       ) + iVar8 * 0xc));
                puStack_40 = (undefined4 *)local_c;
                uStack_44 = *(undefined4 *)(iVar4 + 0x10);
                puStack_48 = &DAT_00713fd4;
                uStack_4c = 0x713874;
                FUN_0040d0a8(*(undefined4 *)
                              (*(int *)(*(int *)(param_1 + 0x664) + 4 + iVar5 * 0x38) + 4 +
                              iVar8 * 0xc),&local_b8);
                uStack_4c = local_b8;
                puStack_50 = &DAT_00713fe0;
                uStack_54 = 0x71388c;
                FUN_0040565c(&local_c,5);
                local_bc = *(int *)(*(int *)(*(int *)(param_1 + 0x664) + 4 + iVar5 * 0x38) + 4 +
                                   iVar8 * 0xc) * *(int *)(iVar4 + 8);
                *(double *)(*(int *)(param_1 + 0x664) + 0x30 + iVar5 * 0x38) =
                     (double)local_bc + *(double *)(*(int *)(param_1 + 0x664) + 0x30 + iVar5 * 0x38)
                ;
                fVar7 = in_ST6;
              }
              iVar8 = iVar8 + 1;
              local_24 = local_24 + -1;
              in_ST3 = in_ST5;
            } while (local_24 != (undefined1 *)0x0);
          }
          in_ST5 = in_ST7;
          puStack_40 = (undefined4 *)0x7138f5;
          uVar3 = (**(code **)(*local_10 + 0x5c))(local_10,u_info_00713f28);
          puStack_40 = (undefined4 *)0x713902;
          FUN_005ecadc(uVar3,iVar5,&local_c4);
          puStack_40 = (undefined4 *)0x713912;
          uVar3 = (**(code **)(*local_c4 + 0x5c))(local_c4,u_reward_00713f74);
          puStack_40 = (undefined4 *)0x71391f;
          FUN_005ecadc(uVar3,0,&local_c0);
          puStack_40 = (undefined4 *)0x71392f;
          uVar3 = (**(code **)(*local_c0 + 0x34))(local_c0,&PTR_LAB_00713fc4);
          *(undefined4 *)(*(int *)(param_1 + 0x664) + 0x10 + iVar5 * 0x38) = uVar3;
          if (*(int *)(param_1 + 0x1f8) < 2) {
            *(undefined4 *)(*(int *)(param_1 + 0x664) + 0x14 + iVar5 * 0x38) = 0;
          }
          else {
            *(int *)(*(int *)(param_1 + 0x664) + 0x14 + iVar5 * 0x38) =
                 (*(int *)(*(int *)(param_1 + 0x664) + 0x10 + iVar5 * 0x38) *
                  (*(int *)(param_1 + 0x1f8) + -1) * 10) / 100;
          }
          puStack_40 = (undefined4 *)0x7139ab;
          FUN_00405330(*(int *)(param_1 + 0x664) + 8 + iVar5 * 0x38,local_c);
          iVar4 = *(int *)(*(int *)(param_1 + 0x664) + 0x2c + iVar5 * 0x38);
          if (iVar4 == 6) {
            puStack_40 = &local_dc;
            local_d8 = *(undefined4 *)(*(int *)(param_1 + 0x664) + 0x10 + iVar5 * 0x38);
            local_d4 = 0;
            local_d0 = *(undefined4 *)(*(int *)(param_1 + 0x664) + 0x14 + iVar5 * 0x38);
            local_cc = 0;
            uStack_44 = 0x713aa9;
            FUN_0040e878(&DAT_00714004,&local_d8,1);
            puStack_40 = (undefined4 *)0x713ac5;
            FUN_00405330(*(int *)(param_1 + 0x664) + 0xc + iVar5 * 0x38,local_dc);
          }
          else if (iVar4 == 0x1e) {
            puStack_40 = &local_c8;
            local_d8 = *(undefined4 *)(*(int *)(param_1 + 0x664) + 0x10 + iVar5 * 0x38);
            local_d4 = 0;
            local_d0 = *(undefined4 *)(*(int *)(param_1 + 0x664) + 0x14 + iVar5 * 0x38);
            local_cc = 0;
            uStack_44 = 0x713a30;
            FUN_0040e878(&DAT_00713fec,&local_d8,1);
            puStack_40 = (undefined4 *)0x713a4c;
            FUN_00405330(*(int *)(param_1 + 0x664) + 0xc + iVar5 * 0x38,local_c8);
          }
          else if (iVar4 == 0x27) {
            puStack_40 = &local_e0;
            local_d8 = *(undefined4 *)(*(int *)(param_1 + 0x664) + 0x10 + iVar5 * 0x38);
            local_d4 = 0;
            local_d0 = *(undefined4 *)(*(int *)(param_1 + 0x664) + 0x14 + iVar5 * 0x38);
            local_cc = 0;
            uStack_44 = 0x713b1f;
            FUN_0040e878(&DAT_0071401c,&local_d8,1);
            puStack_40 = (undefined4 *)0x713b3b;
            FUN_00405330(*(int *)(param_1 + 0x664) + 0xc + iVar5 * 0x38,local_e0);
          }
          in_ST7 = fVar7;
          if ((5 < *(int *)(*(int *)(param_1 + 0x664) + iVar5 * 0x38)) &&
             (in_ST7 = in_ST6,
             (double)_DAT_0071402c < *(double *)(*(int *)(param_1 + 0x664) + 0x30 + iVar5 * 0x38)))
          {
            if (*(int *)(*(int *)(param_1 + 0x664) + 0x2c + iVar5 * 0x38) == 0x27) {
              iVar4 = *(int *)(*(int *)(param_1 + 0x664) + iVar5 * 0x38);
              if (iVar4 == 6) {
                *(bool *)(*(int *)(param_1 + 0x664) + 0x29 + iVar5 * 0x38) =
                     1999 < *(int *)(*(int *)(param_1 + 0x664) + 0x10 + iVar5 * 0x38);
              }
              else if (iVar4 == 7) {
                *(bool *)(*(int *)(param_1 + 0x664) + 0x29 + iVar5 * 0x38) =
                     2999 < *(int *)(*(int *)(param_1 + 0x664) + 0x10 + iVar5 * 0x38);
              }
              else if (iVar4 == 8) {
                *(bool *)(*(int *)(param_1 + 0x664) + 0x29 + iVar5 * 0x38) =
                     3999 < *(int *)(*(int *)(param_1 + 0x664) + 0x10 + iVar5 * 0x38);
              }
              if ((*(char *)(*(int *)(param_1 + 0x664) + 0x29 + iVar5 * 0x38) == '\0') ||
                 (in_ST6 = in_ST5,
                 (float10)*(int *)(*(int *)(param_1 + 0x664) + 0x10 + iVar5 * 0x38) <
                 _DAT_00714030 *
                 (float10)*(double *)(*(int *)(param_1 + 0x664) + 0x30 + iVar5 * 0x38))) {
                uVar6 = 0;
              }
              else {
                uVar6 = 1;
              }
              *(undefined1 *)(*(int *)(param_1 + 0x664) + 0x29 + iVar5 * 0x38) = uVar6;
              if ((*(char *)(*(int *)(param_1 + 0x664) + 0x29 + iVar5 * 0x38) != '\0') ||
                 (in_ST6 = in_ST5,
                 *(double *)(*(int *)(param_1 + 0x664) + 0x30 + iVar5 * 0x38) *
                 (double)_DAT_0071403c <=
                 (double)*(int *)(*(int *)(param_1 + 0x664) + 0x10 + iVar5 * 0x38))) {
                uVar6 = 1;
              }
              else {
                uVar6 = 0;
              }
              *(undefined1 *)(*(int *)(param_1 + 0x664) + 0x29 + iVar5 * 0x38) = uVar6;
              in_ST7 = in_ST6;
            }
            else {
              iVar4 = *(int *)(*(int *)(param_1 + 0x664) + iVar5 * 0x38);
              if (iVar4 == 6) {
                *(bool *)(*(int *)(param_1 + 0x664) + 0x29 + iVar5 * 0x38) =
                     (double)_DAT_00714040 <=
                     *(double *)(*(int *)(param_1 + 0x664) + 0x30 + iVar5 * 0x38);
              }
              else if (iVar4 == 7) {
                *(bool *)(*(int *)(param_1 + 0x664) + 0x29 + iVar5 * 0x38) =
                     (double)_DAT_00714044 <=
                     *(double *)(*(int *)(param_1 + 0x664) + 0x30 + iVar5 * 0x38);
              }
              else if (iVar4 == 8) {
                *(bool *)(*(int *)(param_1 + 0x664) + 0x29 + iVar5 * 0x38) =
                     (double)_DAT_00714048 <=
                     *(double *)(*(int *)(param_1 + 0x664) + 0x30 + iVar5 * 0x38);
              }
            }
          }
          iVar5 = iVar5 + 1;
          local_20 = local_20 + -1;
        } while (local_20 != (undefined1 *)0x0);
      }
      puStack_40 = (undefined4 *)0x713d81;
      cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_BuyFromAD_00714050);
      if (cVar2 != '\0') {
        puStack_40 = (undefined4 *)0x713d99;
        cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_XTBuyOrder_00714068);
        if (cVar2 != '\0') {
          puStack_40 = (undefined4 *)0x713da4;
          FUN_0071ea80(param_1);
        }
      }
    }
    puStack_40 = (undefined4 *)0x713dab;
    FUN_0070dd54(param_1);
    iVar4 = iStack_34;
    *in_FS_OFFSET = (int)puStack_3c;
    iStack_34 = 0x713dc7;
    FUN_00407300(&local_10,puStack_3c,iVar4);
  }
  puVar1 = puStack_28;
  *in_FS_OFFSET = (int)puStack_30;
  puStack_28 = &LAB_00713e66;
  puStack_2c = (undefined1 *)0x713de4;
  FUN_00405300(&local_e0,2,puVar1);
  puStack_2c = (undefined1 *)0x713def;
  FUN_004052dc(&local_c8);
  puStack_2c = (undefined1 *)0x713e05;
  FUN_00405f54(&local_c4,PTR_DAT_005e53f8,2);
  puStack_2c = (undefined1 *)0x713e15;
  FUN_00405300(&local_b8,2);
  puStack_2c = (undefined1 *)0x713e2b;
  FUN_00405f54(&local_b0,PTR_DAT_005e53f8,0xd);
  puStack_2c = (undefined1 *)0x713e38;
  FUN_00405a00(&local_7c,2);
  puStack_2c = (undefined1 *)0x713e46;
  FUN_00405f08(local_74,PTR_DAT_006cc4e0);
  puStack_2c = (undefined1 *)0x713e4e;
  FUN_00407300(&local_10);
  puStack_2c = (undefined1 *)0x713e5b;
  FUN_00405300(&local_c,2);
  return;
}

