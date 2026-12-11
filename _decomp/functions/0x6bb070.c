// rea decompile_all
// name: FUN_006bb070
// address: 0x6bb070
// body: available
// range: 0x6bb070-0x6bbd5a inclusive
// range: 0x6bbd65-0x6bbdc6 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6bb0a2 (push 0x6bbdc7 followed by fs-segment stack chaining); handler 0x6bbdc7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6bb0b0 (push 0x6bbd5b followed by fs-segment stack chaining); handler 0x6bbd5b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006bb070(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 unaff_ESI;
  int iVar7;
  undefined1 *unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar8;
  undefined4 local_150;
  undefined4 local_14c;
  undefined4 local_148;
  undefined4 local_144;
  undefined4 local_140;
  undefined4 local_13c;
  int *local_138;
  int *local_134;
  int *local_130;
  int *local_12c;
  int *local_128;
  int *local_124;
  int *local_120;
  int *local_11c;
  int *local_118;
  int *local_114;
  int *local_110;
  int *local_10c;
  int *local_108;
  int *local_104;
  int *local_100;
  int *local_fc;
  int *local_f8;
  int *local_f4;
  int *local_f0;
  int *local_ec;
  int *local_e8;
  int *local_e4;
  int *local_e0;
  int *local_dc;
  int *local_d8;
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
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90;
  undefined1 local_8c [8];
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  int local_50;
  int local_4c;
  int local_48;
  undefined1 *local_44;
  undefined1 *local_40;
  undefined1 *local_3c;
  undefined1 *local_38;
  undefined1 *local_34;
  undefined1 *local_30;
  undefined1 *local_2c;
  undefined1 *local_28;
  undefined1 *local_24;
  undefined4 local_20;
  
  iVar5 = 0x29;
  do {
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  local_20 = (int *)0x6bb097;
  FUN_00405e38(local_8c,PTR_DAT_006cc510);
  local_24 = &LAB_006bbdc7;
  local_28 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_30 = &LAB_006bbd5b;
  local_34 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_34;
  local_38 = (undefined1 *)0x6bb0c7;
  local_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_20 = (int *)((int)register0x00000010 + -4);
  cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MCHBookAnimal_006bbddc);
  uVar8 = cVar2 == '\0';
  if ((bool)uVar8) {
    *in_FS_OFFSET = local_34;
  }
  else {
    local_38 = (undefined1 *)0x6bb0ee;
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_MCHBookHome_006bbe38,
                 s_http___mc_qzone_qq_com_cgi_bin_c_006bbe00);
    local_84 = 0;
    local_80 = 0;
    local_7c = *(undefined4 *)(param_1 + 0x28);
    local_78 = *(undefined4 *)(param_1 + 0x2c);
    local_38 = (undefined1 *)0x1;
    local_3c = local_8c + 0x74;
    local_40 = (undefined1 *)0x6bb121;
    FUN_0069a0c4(param_1,CONCAT31((int3)((uint)local_78 >> 8),0x52),local_8c);
    local_40 = (undefined1 *)0x6bb12f;
    FUN_00405b74(&local_90,unaff_ESI);
    local_40 = (undefined1 *)0x6bb13d;
    FUN_005e5b04(local_90,&local_20);
    local_40 = (undefined1 *)0x6bb150;
    (**(code **)(*local_20 + 0x4c))(local_20,u_ecode_006bbe48,&local_94);
    local_38 = (undefined1 *)0x6bb160;
    FUN_00405cb0(local_94,&DAT_006bbe58);
    if ((bool)uVar8) {
      local_38 = (undefined1 *)0x6bb173;
      uVar3 = (**(code **)(*local_20 + 0x34))(local_20,u_green_mn_006bbe60);
      *(undefined4 *)(param_1 + 0x148) = uVar3;
      local_38 = (undefined1 *)0x6bb189;
      uVar3 = (**(code **)(*local_20 + 0x34))(local_20,u_blue_mn_006bbe78);
      *(undefined4 *)(param_1 + 0x14c) = uVar3;
      local_38 = (undefined1 *)0x6bb19f;
      uVar3 = (**(code **)(*local_20 + 0x34))(local_20,u_red_mn_006bbe8c);
      *(undefined4 *)(param_1 + 0x150) = uVar3;
      local_2c = (undefined1 *)0xffffffff;
      local_30 = (undefined1 *)0x7fffffff;
      local_34 = (undefined1 *)0x7fffffff;
      local_38 = (undefined1 *)0x6bb1cc;
      iVar5 = (**(code **)(**(int **)PTR_DAT_007871e8 + 0x90))();
      if (-1 < *(int *)(iVar5 + 8) + -1) {
        iVar7 = 0;
        local_4c = *(int *)(iVar5 + 8);
        do {
          local_40 = (undefined1 *)0x0;
          local_44 = (undefined1 *)0x0;
          local_38 = (undefined1 *)0x6bb1f7;
          uVar3 = (**(code **)(**(int **)PTR_DAT_007871e8 + 0x90))();
          local_38 = (undefined1 *)0x6bb204;
          FUN_005ecadc(uVar3,iVar7,&local_9c);
          local_38 = (undefined1 *)0x6bb21a;
          (**(code **)(*local_9c + 0x4c))(local_9c,u_tj_name_006bbea0,&local_98);
          local_38 = (undefined1 *)0x6bb228;
          FUN_00405564(local_8c + 0x70,local_98);
          local_38 = (undefined1 *)0x6bb237;
          uVar3 = (**(code **)(**(int **)PTR_DAT_007871e8 + 0x90))();
          local_38 = (undefined1 *)0x6bb244;
          FUN_005ecadc(uVar3,iVar7,&local_a0);
          local_38 = (undefined1 *)0x6bb254;
          local_28 = (undefined1 *)(**(code **)(*local_a0 + 0x34))(local_a0,u_zj_index_006bbeb4);
          local_38 = (undefined1 *)0x6bb266;
          uVar3 = (**(code **)(**(int **)PTR_DAT_007871e8 + 0x90))();
          local_38 = (undefined1 *)0x6bb273;
          FUN_005ecadc(uVar3,iVar7,&local_a4);
          local_38 = (undefined1 *)0x6bb283;
          local_24 = (undefined1 *)(**(code **)(*local_a4 + 0x34))(local_a4,u_cj_index_006bbecc);
          local_38 = (undefined1 *)0x6bb295;
          uVar3 = (**(code **)(**(int **)PTR_DAT_007871e8 + 0x90))();
          local_38 = (undefined1 *)0x6bb2a2;
          FUN_005ecadc(uVar3,iVar7,&local_a8);
          local_38 = (undefined1 *)0x6bb2b2;
          local_3c = (undefined1 *)(**(code **)(*local_a8 + 0x34))(local_a8,u_type_006bbee4);
          if ((int)local_28 <= (int)local_30) {
            if (local_2c != local_3c) {
              local_30 = (undefined1 *)0x7fffffff;
              local_34 = (undefined1 *)0x7fffffff;
              local_38 = (undefined1 *)0x6bb2ea;
              uVar3 = (**(code **)(**(int **)PTR_DAT_007871e8 + 0x90))();
              local_38 = (undefined1 *)0x6bb2f7;
              FUN_005ecadc(uVar3,iVar7,&local_ac);
              local_38 = (undefined1 *)0x6bb307;
              iVar5 = (**(code **)(*local_ac + 0x5c))(local_ac,u_c_animal_sec_006bbef4);
              if (-1 < *(int *)(iVar5 + 8) + -1) {
                iVar6 = 0;
                local_50 = *(int *)(iVar5 + 8);
                do {
                  local_38 = (undefined1 *)0x6bb328;
                  uVar3 = (**(code **)(**(int **)PTR_DAT_007871e8 + 0x90))();
                  local_38 = (undefined1 *)0x6bb335;
                  FUN_005ecadc(uVar3,iVar7,&local_b4);
                  local_38 = (undefined1 *)0x6bb345;
                  uVar3 = (**(code **)(*local_b4 + 0x5c))(local_b4,u_c_animal_sec_006bbef4);
                  local_38 = (undefined1 *)0x6bb352;
                  FUN_005ecadc(uVar3,iVar6,&local_b0);
                  local_38 = (undefined1 *)0x6bb362;
                  uVar3 = (**(code **)(*local_b0 + 0x34))(local_b0,u_animal_id_006bbf14);
                  local_38 = (undefined1 *)0x6bb374;
                  local_48 = FUN_00698d4c(*(undefined4 *)PTR_DAT_007871f4,uVar3);
                  local_38 = (undefined1 *)0x6bb386;
                  uVar3 = (**(code **)(**(int **)PTR_DAT_007871e8 + 0x90))();
                  local_38 = (undefined1 *)0x6bb393;
                  FUN_005ecadc(uVar3,iVar7,&local_bc);
                  local_38 = (undefined1 *)0x6bb3a3;
                  uVar3 = (**(code **)(*local_bc + 0x5c))(local_bc,u_c_animal_sec_006bbef4);
                  local_38 = (undefined1 *)0x6bb3b0;
                  FUN_005ecadc(uVar3,iVar6,&local_b8);
                  local_38 = (undefined1 *)0x6bb3c0;
                  iVar5 = (**(code **)(*local_b8 + 0x34))(local_b8,u_green_mn_006bbe60);
                  local_38 = (undefined1 *)0x6bb3d2;
                  uVar3 = (**(code **)(**(int **)PTR_DAT_007871e8 + 0x90))();
                  local_38 = (undefined1 *)0x6bb3df;
                  FUN_005ecadc(uVar3,iVar7,&local_c4);
                  local_38 = (undefined1 *)0x6bb3ef;
                  uVar3 = (**(code **)(*local_c4 + 0x5c))(local_c4,u_c_animal_sec_006bbef4);
                  local_38 = (undefined1 *)0x6bb3fc;
                  FUN_005ecadc(uVar3,iVar6,&local_c0);
                  local_38 = (undefined1 *)0x6bb40c;
                  (**(code **)(*local_c0 + 0x34))(local_c0,u_blue_mn_006bbe78);
                  local_38 = (undefined1 *)0x6bb41e;
                  uVar3 = (**(code **)(**(int **)PTR_DAT_007871e8 + 0x90))();
                  local_38 = (undefined1 *)0x6bb42b;
                  FUN_005ecadc(uVar3,iVar7,&local_cc);
                  local_38 = (undefined1 *)0x6bb43b;
                  uVar3 = (**(code **)(*local_cc + 0x5c))(local_cc,u_c_animal_sec_006bbef4);
                  local_38 = (undefined1 *)0x6bb448;
                  FUN_005ecadc(uVar3,iVar6,&local_c8);
                  local_38 = (undefined1 *)0x6bb458;
                  (**(code **)(*local_c8 + 0x34))(local_c8,u_red_mn_006bbe8c);
                  puVar1 = local_38;
                  if (local_48 != 0) {
                    if (*(int *)(local_48 + 0x84) == -1) {
                      local_38 = (undefined1 *)0x6bb47c;
                      iVar4 = FUN_006a5da8(param_1,puVar1);
                      puVar1 = local_38;
                      if (iVar4 == 0) {
                        local_38 = (undefined1 *)0x6bb48b;
                        cVar2 = FUN_006bbfc8(param_1,puVar1);
                        if (cVar2 == '\0') {
                          if (*(int *)(param_1 + 0x148) < iVar5) {
                            local_38 = (undefined1 *)0x6bb4aa;
                            FUN_006bc02c(param_1,iVar5 - *(int *)(param_1 + 0x148));
                          }
                          local_3c = (undefined1 *)0x6bb4b0;
                          local_38 = (undefined1 *)((int)register0x00000010 + -4);
                          cVar2 = FUN_006bb028();
                          if (cVar2 != '\0') {
                            local_38 = local_28;
                            local_3c = local_24;
                            local_40 = local_24;
                            local_44 = local_28;
                            local_48 = 4;
                            local_4c = 0x6bb4d8;
                            cVar2 = FUN_006ba868(param_1,unaff_EDI,
                                                 CONCAT13(uRam0000000f,
                                                          CONCAT12(DAT_0000000e,
                                                                   CONCAT11(uRam0000000d,
                                                                            uRam0000000c))));
                            if (cVar2 != '\0') {
                              *(int *)(param_1 + 0x148) = *(int *)(param_1 + 0x148) - iVar5;
                            }
                          }
                          goto LAB_006bb4fe;
                        }
                      }
                    }
                    if (*(int *)(local_48 + 0x84) != -1) {
                      local_40 = local_40 + 1;
                      local_44 = local_44 + *(int *)(local_48 + 0x84);
                    }
                  }
LAB_006bb4fe:
                  iVar6 = iVar6 + 1;
                  local_50 = local_50 + -1;
                } while (local_50 != 0);
              }
            }
            if ((int)local_24 <= (int)local_34) {
              local_38 = (undefined1 *)0x6bb523;
              uVar3 = (**(code **)(**(int **)PTR_DAT_007871e8 + 0x90))();
              local_38 = (undefined1 *)0x6bb530;
              FUN_005ecadc(uVar3,iVar7,&local_d0);
              local_38 = (undefined1 *)0x6bb540;
              iVar5 = (**(code **)(*local_d0 + 0x5c))(local_d0,u_b_animal_sec_006bbf2c);
              if (-1 < *(int *)(iVar5 + 8) + -1) {
                iVar6 = 0;
                local_50 = *(int *)(iVar5 + 8);
                do {
                  local_38 = (undefined1 *)0x6bb561;
                  uVar3 = (**(code **)(**(int **)PTR_DAT_007871e8 + 0x90))();
                  local_38 = (undefined1 *)0x6bb56e;
                  FUN_005ecadc(uVar3,iVar7,&local_d8);
                  local_38 = (undefined1 *)0x6bb57e;
                  uVar3 = (**(code **)(*local_d8 + 0x5c))(local_d8,u_b_animal_sec_006bbf2c);
                  local_38 = (undefined1 *)0x6bb58b;
                  FUN_005ecadc(uVar3,iVar6,&local_d4);
                  local_38 = (undefined1 *)0x6bb59b;
                  uVar3 = (**(code **)(*local_d4 + 0x34))(local_d4,u_animal_id_006bbf14);
                  local_38 = (undefined1 *)0x6bb5ad;
                  local_48 = FUN_00698d4c(*(undefined4 *)PTR_DAT_007871f4,uVar3);
                  local_38 = (undefined1 *)0x6bb5bf;
                  uVar3 = (**(code **)(**(int **)PTR_DAT_007871e8 + 0x90))();
                  local_38 = (undefined1 *)0x6bb5cc;
                  FUN_005ecadc(uVar3,iVar7,&local_e0);
                  local_38 = (undefined1 *)0x6bb5dc;
                  uVar3 = (**(code **)(*local_e0 + 0x5c))(local_e0,u_b_animal_sec_006bbf2c);
                  local_38 = (undefined1 *)0x6bb5e9;
                  FUN_005ecadc(uVar3,iVar6,&local_dc);
                  local_38 = (undefined1 *)0x6bb5f9;
                  iVar5 = (**(code **)(*local_dc + 0x34))(local_dc,u_green_mn_006bbe60);
                  local_38 = (undefined1 *)0x6bb60b;
                  uVar3 = (**(code **)(**(int **)PTR_DAT_007871e8 + 0x90))();
                  local_38 = (undefined1 *)0x6bb618;
                  FUN_005ecadc(uVar3,iVar7,&local_e8);
                  local_38 = (undefined1 *)0x6bb628;
                  uVar3 = (**(code **)(*local_e8 + 0x5c))(local_e8,u_b_animal_sec_006bbf2c);
                  local_38 = (undefined1 *)0x6bb635;
                  FUN_005ecadc(uVar3,iVar6,&local_e4);
                  local_38 = (undefined1 *)0x6bb645;
                  (**(code **)(*local_e4 + 0x34))(local_e4,u_blue_mn_006bbe78);
                  local_38 = (undefined1 *)0x6bb657;
                  uVar3 = (**(code **)(**(int **)PTR_DAT_007871e8 + 0x90))();
                  local_38 = (undefined1 *)0x6bb664;
                  FUN_005ecadc(uVar3,iVar7,&local_f0);
                  local_38 = (undefined1 *)0x6bb674;
                  uVar3 = (**(code **)(*local_f0 + 0x5c))(local_f0,u_b_animal_sec_006bbf2c);
                  local_38 = (undefined1 *)0x6bb681;
                  FUN_005ecadc(uVar3,iVar6,&local_ec);
                  local_38 = (undefined1 *)0x6bb691;
                  (**(code **)(*local_ec + 0x34))(local_ec,u_red_mn_006bbe8c);
                  puVar1 = local_38;
                  if (local_48 != 0) {
                    if (*(int *)(local_48 + 0x84) == -1) {
                      local_38 = (undefined1 *)0x6bb6b5;
                      iVar4 = FUN_006a5da8(param_1,puVar1);
                      puVar1 = local_38;
                      if (iVar4 == 0) {
                        local_38 = (undefined1 *)0x6bb6c4;
                        cVar2 = FUN_006bbfc8(param_1,puVar1);
                        if ((cVar2 == '\0') && (local_40 == &DAT_00000004)) {
                          if (*(int *)(param_1 + 0x148) < iVar5) {
                            local_38 = (undefined1 *)0x6bb6e9;
                            FUN_006bc02c(param_1,iVar5 - *(int *)(param_1 + 0x148));
                          }
                          local_3c = (undefined1 *)0x6bb6ef;
                          local_38 = (undefined1 *)((int)register0x00000010 + -4);
                          cVar2 = FUN_006bb028();
                          if (cVar2 != '\0') {
                            local_38 = local_28;
                            local_3c = local_24;
                            local_40 = local_24;
                            local_44 = local_28;
                            local_48 = 3;
                            local_4c = 0x6bb717;
                            cVar2 = FUN_006ba868(param_1,unaff_EDI,
                                                 CONCAT13(DAT_0000000e,
                                                          CONCAT12(uRam0000000d,
                                                                   CONCAT11(uRam0000000c,
                                                                            uRam0000000b))));
                            if (cVar2 != '\0') {
                              *(int *)(param_1 + 0x148) = *(int *)(param_1 + 0x148) - iVar5;
                            }
                          }
                          goto LAB_006bb73d;
                        }
                      }
                    }
                    if (*(int *)(local_48 + 0x84) != -1) {
                      local_40 = local_40 + 1;
                      local_44 = local_44 + *(int *)(local_48 + 0x84);
                    }
                  }
LAB_006bb73d:
                  iVar6 = iVar6 + 1;
                  local_50 = local_50 + -1;
                } while (local_50 != 0);
              }
              local_38 = (undefined1 *)0x6bb756;
              uVar3 = (**(code **)(**(int **)PTR_DAT_007871e8 + 0x90))();
              local_38 = (undefined1 *)0x6bb763;
              FUN_005ecadc(uVar3,iVar7,&local_f4);
              local_38 = (undefined1 *)0x6bb773;
              iVar5 = (**(code **)(*local_f4 + 0x5c))(local_f4,u_a_animal_sec_006bbf4c);
              if (-1 < *(int *)(iVar5 + 8) + -1) {
                iVar6 = 0;
                local_50 = *(int *)(iVar5 + 8);
                do {
                  local_38 = (undefined1 *)0x6bb794;
                  uVar3 = (**(code **)(**(int **)PTR_DAT_007871e8 + 0x90))();
                  local_38 = (undefined1 *)0x6bb7a1;
                  FUN_005ecadc(uVar3,iVar7,&local_fc);
                  local_38 = (undefined1 *)0x6bb7b1;
                  uVar3 = (**(code **)(*local_fc + 0x5c))(local_fc,u_a_animal_sec_006bbf4c);
                  local_38 = (undefined1 *)0x6bb7be;
                  FUN_005ecadc(uVar3,iVar6,&local_f8);
                  local_38 = (undefined1 *)0x6bb7ce;
                  uVar3 = (**(code **)(*local_f8 + 0x34))(local_f8,u_animal_id_006bbf14);
                  local_38 = (undefined1 *)0x6bb7e0;
                  local_48 = FUN_00698d4c(*(undefined4 *)PTR_DAT_007871f4,uVar3);
                  local_38 = (undefined1 *)0x6bb7f2;
                  uVar3 = (**(code **)(**(int **)PTR_DAT_007871e8 + 0x90))();
                  local_38 = (undefined1 *)0x6bb7ff;
                  FUN_005ecadc(uVar3,iVar7,&local_104);
                  local_38 = (undefined1 *)0x6bb80f;
                  uVar3 = (**(code **)(*local_104 + 0x5c))(local_104,u_a_animal_sec_006bbf4c);
                  local_38 = (undefined1 *)0x6bb81c;
                  FUN_005ecadc(uVar3,iVar6,&local_100);
                  local_38 = (undefined1 *)0x6bb82c;
                  iVar5 = (**(code **)(*local_100 + 0x34))(local_100,u_green_mn_006bbe60);
                  local_38 = (undefined1 *)0x6bb83e;
                  uVar3 = (**(code **)(**(int **)PTR_DAT_007871e8 + 0x90))();
                  local_38 = (undefined1 *)0x6bb84b;
                  FUN_005ecadc(uVar3,iVar7,&local_10c);
                  local_38 = (undefined1 *)0x6bb85b;
                  uVar3 = (**(code **)(*local_10c + 0x5c))(local_10c,u_a_animal_sec_006bbf4c);
                  local_38 = (undefined1 *)0x6bb868;
                  FUN_005ecadc(uVar3,iVar6,&local_108);
                  local_38 = (undefined1 *)0x6bb878;
                  (**(code **)(*local_108 + 0x34))(local_108,u_blue_mn_006bbe78);
                  local_38 = (undefined1 *)0x6bb88a;
                  uVar3 = (**(code **)(**(int **)PTR_DAT_007871e8 + 0x90))();
                  local_38 = (undefined1 *)0x6bb897;
                  FUN_005ecadc(uVar3,iVar7,&local_114);
                  local_38 = (undefined1 *)0x6bb8a7;
                  uVar3 = (**(code **)(*local_114 + 0x5c))(local_114,u_a_animal_sec_006bbf4c);
                  local_38 = (undefined1 *)0x6bb8b4;
                  FUN_005ecadc(uVar3,iVar6,&local_110);
                  local_38 = (undefined1 *)0x6bb8c4;
                  (**(code **)(*local_110 + 0x34))(local_110,u_red_mn_006bbe8c);
                  puVar1 = local_38;
                  if (local_48 != 0) {
                    if (*(int *)(local_48 + 0x84) == -1) {
                      local_38 = (undefined1 *)0x6bb8e8;
                      iVar4 = FUN_006a5da8(param_1,puVar1);
                      puVar1 = local_38;
                      if (iVar4 == 0) {
                        local_38 = (undefined1 *)0x6bb8f7;
                        cVar2 = FUN_006bbfc8(param_1,puVar1);
                        if ((cVar2 == '\0') && (local_40 == &DAT_00000007)) {
                          if (*(int *)(param_1 + 0x148) < iVar5) {
                            local_38 = (undefined1 *)0x6bb91c;
                            FUN_006bc02c(param_1,iVar5 - *(int *)(param_1 + 0x148));
                          }
                          local_3c = (undefined1 *)0x6bb922;
                          local_38 = (undefined1 *)((int)register0x00000010 + -4);
                          cVar2 = FUN_006bb028();
                          if (cVar2 != '\0') {
                            local_38 = local_28;
                            local_3c = local_24;
                            local_40 = local_24;
                            local_44 = local_28;
                            local_48 = 2;
                            local_4c = 0x6bb94a;
                            cVar2 = FUN_006ba868(param_1,unaff_EDI,
                                                 CONCAT13(uRam0000000d,
                                                          CONCAT12(uRam0000000c,
                                                                   CONCAT11(uRam0000000b,
                                                                            DAT_0000000a))));
                            if (cVar2 != '\0') {
                              *(int *)(param_1 + 0x148) = *(int *)(param_1 + 0x148) - iVar5;
                            }
                          }
                          goto LAB_006bb970;
                        }
                      }
                    }
                    if (*(int *)(local_48 + 0x84) != -1) {
                      local_40 = local_40 + 1;
                      local_44 = local_44 + *(int *)(local_48 + 0x84);
                    }
                  }
LAB_006bb970:
                  iVar6 = iVar6 + 1;
                  local_50 = local_50 + -1;
                } while (local_50 != 0);
              }
              local_38 = (undefined1 *)0x6bb989;
              uVar3 = (**(code **)(**(int **)PTR_DAT_007871e8 + 0x90))();
              local_38 = (undefined1 *)0x6bb996;
              FUN_005ecadc(uVar3,iVar7,&local_118);
              local_38 = (undefined1 *)0x6bb9a6;
              iVar5 = (**(code **)(*local_118 + 0x5c))(local_118,u_s_animal_sec_006bbf6c);
              if (-1 < *(int *)(iVar5 + 8) + -1) {
                iVar6 = 0;
                local_50 = *(int *)(iVar5 + 8);
                do {
                  local_38 = (undefined1 *)0x6bb9c7;
                  uVar3 = (**(code **)(**(int **)PTR_DAT_007871e8 + 0x90))();
                  local_38 = (undefined1 *)0x6bb9d4;
                  FUN_005ecadc(uVar3,iVar7,&local_120);
                  local_38 = (undefined1 *)0x6bb9e4;
                  uVar3 = (**(code **)(*local_120 + 0x5c))(local_120,u_s_animal_sec_006bbf6c);
                  local_38 = (undefined1 *)0x6bb9f1;
                  FUN_005ecadc(uVar3,iVar6,&local_11c);
                  local_38 = (undefined1 *)0x6bba01;
                  uVar3 = (**(code **)(*local_11c + 0x34))(local_11c,u_animal_id_006bbf14);
                  local_38 = (undefined1 *)0x6bba13;
                  local_48 = FUN_00698d4c(*(undefined4 *)PTR_DAT_007871f4,uVar3);
                  local_38 = (undefined1 *)0x6bba25;
                  uVar3 = (**(code **)(**(int **)PTR_DAT_007871e8 + 0x90))();
                  local_38 = (undefined1 *)0x6bba32;
                  FUN_005ecadc(uVar3,iVar7,&local_128);
                  local_38 = (undefined1 *)0x6bba42;
                  uVar3 = (**(code **)(*local_128 + 0x5c))(local_128,u_s_animal_sec_006bbf6c);
                  local_38 = (undefined1 *)0x6bba4f;
                  FUN_005ecadc(uVar3,iVar6,&local_124);
                  local_38 = (undefined1 *)0x6bba5f;
                  iVar5 = (**(code **)(*local_124 + 0x34))(local_124,u_green_mn_006bbe60);
                  local_38 = (undefined1 *)0x6bba71;
                  uVar3 = (**(code **)(**(int **)PTR_DAT_007871e8 + 0x90))();
                  local_38 = (undefined1 *)0x6bba7e;
                  FUN_005ecadc(uVar3,iVar7,&local_130);
                  local_38 = (undefined1 *)0x6bba8e;
                  uVar3 = (**(code **)(*local_130 + 0x5c))(local_130,u_s_animal_sec_006bbf6c);
                  local_38 = (undefined1 *)0x6bba9b;
                  FUN_005ecadc(uVar3,iVar6,&local_12c);
                  local_38 = (undefined1 *)0x6bbaab;
                  (**(code **)(*local_12c + 0x34))(local_12c,u_blue_mn_006bbe78);
                  local_38 = (undefined1 *)0x6bbabd;
                  uVar3 = (**(code **)(**(int **)PTR_DAT_007871e8 + 0x90))();
                  local_38 = (undefined1 *)0x6bbaca;
                  FUN_005ecadc(uVar3,iVar7,&local_138);
                  local_38 = (undefined1 *)0x6bbada;
                  uVar3 = (**(code **)(*local_138 + 0x5c))(local_138,u_s_animal_sec_006bbf6c);
                  local_38 = (undefined1 *)0x6bbae7;
                  FUN_005ecadc(uVar3,iVar6,&local_134);
                  local_38 = (undefined1 *)0x6bbaf7;
                  (**(code **)(*local_134 + 0x34))(local_134,u_red_mn_006bbe8c);
                  puVar1 = local_38;
                  if (local_48 != 0) {
                    if (*(int *)(local_48 + 0x84) == -1) {
                      local_38 = (undefined1 *)0x6bbb1b;
                      iVar4 = FUN_006a5da8(param_1,puVar1);
                      puVar1 = local_38;
                      if (iVar4 == 0) {
                        local_38 = (undefined1 *)0x6bbb2a;
                        cVar2 = FUN_006bbfc8(param_1,puVar1);
                        if ((cVar2 == '\0') && (local_40 == &DAT_00000009)) {
                          if (*(int *)(param_1 + 0x148) < iVar5) {
                            local_38 = (undefined1 *)0x6bbb4f;
                            FUN_006bc02c(param_1,iVar5 - *(int *)(param_1 + 0x148));
                          }
                          local_3c = (undefined1 *)0x6bbb55;
                          local_38 = (undefined1 *)((int)register0x00000010 + -4);
                          cVar2 = FUN_006bb028();
                          if (cVar2 != '\0') {
                            local_38 = local_28;
                            local_3c = local_24;
                            local_40 = local_24;
                            local_44 = local_28;
                            local_48 = 1;
                            local_4c = 0x6bbb7d;
                            cVar2 = FUN_006ba868(param_1,unaff_EDI,
                                                 CONCAT13(uRam0000000c,
                                                          CONCAT12(uRam0000000b,
                                                                   CONCAT11(DAT_0000000a,
                                                                            DAT_00000009))));
                            if (cVar2 != '\0') {
                              *(int *)(param_1 + 0x148) = *(int *)(param_1 + 0x148) - iVar5;
                            }
                          }
                          goto LAB_006bbba3;
                        }
                      }
                    }
                    if (*(int *)(local_48 + 0x84) != -1) {
                      local_40 = local_40 + 1;
                      local_44 = local_44 + *(int *)(local_48 + 0x84);
                    }
                  }
LAB_006bbba3:
                  iVar6 = iVar6 + 1;
                  local_50 = local_50 + -1;
                } while (local_50 != 0);
              }
              if ((int)local_24 <= (int)local_34) {
                if (2 < (int)local_40) {
                  local_38 = local_28;
                  local_3c = local_24;
                  local_40 = local_24;
                  local_44 = (undefined1 *)0x2;
                  local_48 = 1;
                  local_4c = 0x6bbbe2;
                  (**(code **)(*local_20 + 0x24))(local_20,u_tj_pack_bits_006bbf8c,&local_13c);
                  local_38 = (undefined1 *)0x6bbbf3;
                  FUN_006bad6c(param_1,local_13c,unaff_EDI);
                }
                if (4 < (int)local_40) {
                  local_38 = local_28;
                  local_3c = local_24;
                  local_40 = local_24;
                  local_44 = (undefined1 *)0x2;
                  local_48 = 2;
                  local_4c = 0x6bbc1c;
                  (**(code **)(*local_20 + 0x24))(local_20,u_tj_pack_bits_006bbf8c,&local_140);
                  local_38 = (undefined1 *)0x6bbc2d;
                  FUN_006bad6c(param_1,local_140,unaff_EDI);
                }
                if (9 < (int)local_40) {
                  local_38 = local_28;
                  local_3c = local_24;
                  local_40 = local_24;
                  local_44 = (undefined1 *)0x2;
                  local_48 = 3;
                  local_4c = 0x6bbc56;
                  (**(code **)(*local_20 + 0x24))(local_20,u_tj_pack_bits_006bbf8c,&local_144);
                  local_38 = (undefined1 *)0x6bbc67;
                  cVar2 = FUN_006bad6c(param_1,local_144,unaff_EDI);
                  if (cVar2 != '\0') {
                    local_38 = local_3c;
                    local_40 = (undefined1 *)0x6bbc81;
                    local_3c = unaff_EDI;
                    FUN_006bc24c(param_1,local_28,local_24);
                  }
                }
                if (9 < (int)local_44) {
                  local_38 = local_28;
                  local_3c = local_24;
                  local_40 = local_24;
                  local_44 = (undefined1 *)0x1;
                  local_48 = 1;
                  local_4c = 0x6bbcaa;
                  (**(code **)(*local_20 + 0x24))(local_20,u_tj_star_bits_006bbfac,&local_148);
                  local_38 = (undefined1 *)0x6bbcbb;
                  FUN_006bad6c(param_1,local_148,unaff_EDI);
                }
                if (0x13 < (int)local_44) {
                  local_38 = local_28;
                  local_3c = local_24;
                  local_40 = local_24;
                  local_44 = (undefined1 *)0x1;
                  local_48 = 2;
                  local_4c = 0x6bbce4;
                  (**(code **)(*local_20 + 0x24))(local_20,u_tj_star_bits_006bbfac,&local_14c);
                  local_38 = (undefined1 *)0x6bbcf5;
                  FUN_006bad6c(param_1,local_14c,unaff_EDI);
                }
                if (0x1d < (int)local_44) {
                  local_38 = local_28;
                  local_3c = local_24;
                  local_40 = local_24;
                  local_44 = (undefined1 *)0x1;
                  local_48 = 3;
                  local_4c = 0x6bbd1e;
                  (**(code **)(*local_20 + 0x24))(local_20,u_tj_star_bits_006bbfac,&local_150);
                  local_38 = (undefined1 *)0x6bbd2f;
                  FUN_006bad6c(param_1,local_150,unaff_EDI);
                }
                if ((int)local_40 < 10) {
                  local_2c = local_3c;
                  local_30 = local_28;
                  local_34 = local_24;
                }
              }
            }
          }
          iVar7 = iVar7 + 1;
          local_4c = local_4c + -1;
        } while (local_4c != 0);
      }
    }
    puVar1 = local_2c;
    *in_FS_OFFSET = local_34;
    local_2c = (undefined1 *)0x6bbd6d;
    FUN_00407300(&local_20,local_34,puVar1);
  }
  *in_FS_OFFSET = local_28;
  local_20 = (int *)&LAB_006bbdce;
  local_24 = (undefined1 *)0x6bbd90;
  FUN_00405f54(&local_150,PTR_DAT_005e53f8,0x2e);
  local_24 = (undefined1 *)0x6bbda0;
  FUN_00405a00(&local_98,3);
  local_24 = (undefined1 *)0x6bbdb1;
  FUN_00405f08(local_8c,PTR_DAT_006cc510);
  local_24 = (undefined1 *)0x6bbdb9;
  FUN_00407300(&local_20);
  local_24 = (undefined1 *)0x6bbdc6;
  FUN_00405300(local_8c + 0x70,2);
  return;
}

