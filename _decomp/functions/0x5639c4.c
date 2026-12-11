// rea decompile_all
// name: FUN_005639c4
// address: 0x5639c4
// body: available
// range: 0x5639c4-0x564c0c inclusive
// range: 0x564c14-0x565d71 inclusive
// range: 0x565d79-0x5664fb inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5639f6 (push 0x5664fc followed by fs-segment stack chaining); handler 0x5664fc lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5640c5 (push 0x564c0d followed by fs-segment stack chaining); handler 0x564c0d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x564c59 (push 0x565d72 followed by fs-segment stack chaining); handler 0x565d72 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005639c4(int param_1)

{
  undefined4 *puVar1;
  int *piVar2;
  undefined1 uVar3;
  char cVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  undefined1 *unaff_EBX;
  undefined1 *puVar9;
  int *in_FS_OFFSET;
  float10 in_ST0;
  undefined4 local_278;
  undefined4 local_274;
  undefined4 local_270;
  undefined4 local_26c;
  undefined4 local_268;
  undefined4 local_264;
  undefined4 local_260;
  undefined4 local_25c;
  undefined4 local_258;
  undefined4 local_254;
  undefined4 local_250;
  undefined4 local_24c;
  undefined4 local_248;
  undefined4 local_244;
  undefined4 local_240;
  undefined4 local_23c;
  undefined4 local_238;
  undefined4 local_234;
  undefined4 local_230;
  undefined4 local_22c;
  undefined4 local_228;
  undefined4 local_224;
  undefined4 local_220;
  undefined4 local_21c;
  undefined4 local_218;
  undefined4 local_214;
  undefined4 local_210;
  undefined4 local_20c;
  undefined4 local_208;
  undefined4 local_204;
  undefined4 local_200;
  undefined4 local_1fc;
  undefined4 local_1f8;
  undefined4 local_1f4;
  undefined4 local_1f0;
  undefined4 local_1ec;
  undefined4 local_1e8;
  undefined4 local_1e4;
  undefined4 local_1e0;
  undefined4 local_1dc;
  undefined4 local_1d8;
  undefined4 local_1d4;
  undefined4 local_1d0;
  undefined4 local_1cc;
  undefined4 local_1c8;
  undefined4 local_1c4;
  undefined4 local_1c0;
  undefined4 local_1bc;
  undefined4 local_1b8;
  undefined4 local_1b4;
  undefined4 local_1b0;
  undefined4 local_1ac;
  undefined4 local_1a8;
  undefined4 local_1a4;
  undefined4 local_1a0;
  undefined4 local_19c;
  undefined4 local_198;
  undefined4 local_194;
  undefined4 local_190;
  undefined4 local_18c;
  undefined4 local_188;
  undefined4 local_184;
  undefined4 local_180;
  undefined4 local_17c;
  undefined4 local_178;
  undefined4 local_174;
  undefined4 local_170;
  undefined4 local_16c;
  undefined1 *local_168;
  undefined4 *local_164;
  undefined1 *local_160;
  undefined1 *local_15c;
  undefined1 *local_158;
  undefined1 *local_154;
  undefined1 *local_150;
  undefined1 *local_14c;
  undefined1 *local_148;
  undefined1 *local_144;
  undefined4 **local_140;
  undefined1 *local_13c;
  undefined1 *local_138;
  undefined1 **local_134;
  undefined1 *local_130;
  undefined1 *local_12c;
  undefined1 *local_128;
  undefined1 *local_124;
  undefined1 *puStackY_120;
  undefined1 *local_11c;
  undefined1 *local_118;
  undefined1 *local_114;
  undefined1 *local_110;
  undefined1 *local_10c;
  undefined1 *local_108;
  undefined1 *local_104;
  undefined1 *local_100;
  undefined1 *local_fc;
  undefined1 *local_f8;
  undefined1 *local_f4;
  undefined1 *local_f0;
  undefined1 *local_ec;
  undefined1 *puStackY_e8;
  undefined4 local_e4;
  undefined4 local_e0;
  undefined4 local_dc;
  undefined4 local_d8;
  undefined4 local_d4;
  undefined4 local_d0;
  undefined4 uStackY_cc;
  undefined4 uStackY_c8;
  undefined4 uStackY_c4;
  undefined4 uStackY_c0;
  undefined4 uStackY_bc;
  undefined4 uStackY_b8;
  undefined1 *local_b4;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined1 *local_9c;
  undefined4 local_98;
  undefined4 local_94;
  undefined1 *local_90;
  undefined4 local_8c;
  undefined1 *local_88;
  int local_84;
  int local_80;
  undefined4 local_7c;
  undefined1 *local_78;
  undefined4 local_74;
  undefined1 *local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 *local_64;
  undefined4 local_60;
  undefined4 uStackY_5c;
  undefined4 uStackY_58;
  undefined *local_54;
  undefined4 *puStack_34;
  undefined1 *puStack_30;
  char *pcStack_2c;
  int local_28;
  undefined1 *local_24;
  undefined1 *local_20;
  int *local_10;
  int local_c;
  undefined4 local_8;
  
  local_10 = (int *)0x4e;
  do {
    local_8 = (int *)0x0;
    local_10 = (int *)((int)local_10 + -1);
  } while (local_10 != (int *)0x0);
  local_20 = (undefined1 *)0x5639eb;
  FUN_00405e38(&local_154,PTR_DAT_004b5e5c);
  local_24 = &LAB_005664fc;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_28;
  piVar2 = DAT_0078cd44;
  iVar7 = *(int *)(param_1 + 0x7888);
  if (DAT_0078cd44 != (int *)0x0) {
    local_8 = DAT_0078cd44;
    uVar3 = *PTR_DAT_0078765c;
    *PTR_DAT_0078765c = 0x2e;
    pcStack_2c = (char *)0x0;
    puStack_30 = (undefined1 *)0x0;
    puStack_34 = (undefined4 *)0x563a3d;
    local_20 = (undefined1 *)((int)register0x00000010 + -4);
    (**(code **)(*piVar2 + 0x24))(piVar2,s_GLOBALINFO_00566524,s_VERSION_00566514);
    *(double *)(*(int *)(param_1 + 0x7888) + 0x10) = (double)in_ST0;
    *PTR_DAT_0078765c = uVar3;
    puStack_34 = (undefined4 *)0x0;
    (**(code **)*local_8)(local_8,s_GLOBALINFO_00566524,s_AUTHOR_00566538);
    FUN_00405330(iVar7 + 0x18,local_158);
    (**(code **)*local_8)(local_8,s_GLOBALINFO_00566524,s_DESCRIPTION_00566548);
    FUN_00405330(iVar7 + 0x1c,local_15c);
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_BORDERWIDTH_0056655c);
    *(undefined4 *)(iVar7 + 0x30) = uVar5;
    iVar6 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_TITLEHEIGHT_00566570);
    *(int *)(iVar7 + 0x34) = iVar6;
    if (iVar6 == 0) {
      *(undefined4 *)(iVar7 + 0x34) = 0x1e;
    }
    iVar6 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_MAXHEIGHT_00566584);
    *(int *)(iVar7 + 0x38) = iVar6;
    if (iVar6 == 0) {
      *(undefined4 *)(iVar7 + 0x38) = *(undefined4 *)(iVar7 + 0x34);
    }
    local_54 = (undefined *)0x563b06;
    GetSystemMetrics(0x20);
    local_54 = (undefined *)0x563b19;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_FORMOFFSET_00566598);
    *(undefined4 *)(iVar7 + 0x3c) = uVar5;
    local_54 = (undefined *)0x0;
    uStackY_58 = 0x563b30;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_CENTEROFFSET_005665ac);
    *(undefined4 *)(iVar7 + 0x40) = uVar5;
    uStackY_58 = 0;
    uStackY_5c = 0x563b47;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_BORDERMODE_005665c4);
    *(undefined4 *)(iVar7 + 0x44) = uVar5;
    uStackY_5c = 0xffffffce;
    local_60 = 0x563b5e;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_BRIGHTMIN_005665d8);
    *(undefined4 *)(iVar7 + 0x94) = uVar5;
    local_60 = 0x32;
    local_64 = (undefined1 *)0x563b78;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_BRIGHTMAX_005665ec);
    *(undefined4 *)(iVar7 + 0x98) = uVar5;
    local_64 = (undefined1 *)0x0;
    local_68 = 0x563b92;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_ALIGNOFFSET_00566600);
    *(undefined4 *)(iVar7 + 0x48) = uVar5;
    local_68 = *(undefined4 *)(iVar7 + 0x48);
    local_6c = 0x563bab;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_ALIGNOFFSETR_00566614);
    *(undefined4 *)(iVar7 + 0x4c) = uVar5;
    local_6c = *(undefined4 *)(iVar7 + 0x48);
    local_70 = (undefined1 *)0x563bc4;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_ALIGNOFFSETT_0056662c);
    *(undefined4 *)(iVar7 + 0x50) = uVar5;
    local_70 = *(undefined1 **)(iVar7 + 0x48);
    local_74 = 0x563bdd;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_ALIGNOFFSETB_00566644);
    *(undefined4 *)(iVar7 + 0x54) = uVar5;
    local_74 = 0;
    local_78 = (undefined1 *)0x563bf4;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_BISPACE_0056665c);
    *(undefined4 *)(iVar7 + 0x5c) = uVar5;
    local_78 = (undefined1 *)0x0;
    local_7c = 0x563c0b;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_BIVALIGN_0056666c);
    *(undefined4 *)(iVar7 + 0x60) = uVar5;
    local_7c = 0;
    local_80 = 0x563c22;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_BIRIGHT_00566680);
    *(undefined4 *)(iVar7 + 100) = uVar5;
    local_80 = 0;
    local_84 = 0x563c39;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_BILEFT_00566690);
    *(undefined4 *)(iVar7 + 0x68) = uVar5;
    local_84 = 0;
    local_88 = (undefined1 *)0x563c50;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_BITOP_005666a0);
    *(undefined4 *)(iVar7 + 0x6c) = uVar5;
    local_88 = (undefined1 *)0x0;
    local_8c = 0x563c67;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_BIKEEPHUE_005666b0);
    *(undefined4 *)(iVar7 + 0x70) = uVar5;
    local_8c = 0;
    local_90 = (undefined1 *)0x563c7e;
    iVar6 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_AEROBLUR_005666c4);
    *(bool *)(iVar7 + 0x8c) = iVar6 != 0;
    local_90 = (undefined1 *)0x0;
    local_94 = 0x563c9d;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_BICONCLOSEGLOW_005666d8);
    *(undefined4 *)(iVar7 + 0x74) = uVar5;
    local_94 = 0;
    local_98 = 0x563cb4;
    uVar5 = (**(code **)(*local_8 + 8))
                      (local_8,s_GLOBALINFO_00566524,s_BICONCLOSEGLOWMARGIN_005666f0);
    *(undefined4 *)(iVar7 + 0x78) = uVar5;
    local_98 = 0;
    local_9c = (undefined1 *)0x563ccb;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_BICONMAXGLOW_00566710);
    *(undefined4 *)(iVar7 + 0x7c) = uVar5;
    local_9c = (undefined1 *)0x0;
    local_a0 = 0x563ce2;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_BICONMAXGLOWMARGIN_00566728)
    ;
    *(undefined4 *)(iVar7 + 0x80) = uVar5;
    local_a0 = 0;
    local_a4 = 0x563cfc;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_BICONMINGLOW_00566744);
    *(undefined4 *)(iVar7 + 0x84) = uVar5;
    local_a4 = 0;
    local_a8 = 0x563d16;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_BICONMINGLOWMARGIN_0056675c)
    ;
    *(undefined4 *)(iVar7 + 0x88) = uVar5;
    local_a8 = 0;
    local_ac = 0x563d30;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_SHADOW1COLOR_00566778);
    *(undefined4 *)(iVar7 + 0x20) = uVar5;
    local_ac = 0;
    local_b0 = 0x563d47;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_SHADOW1OFFSET_00566790);
    *(undefined4 *)(iVar7 + 0x24) = uVar5;
    local_b0 = 0xffffffff;
    local_b4 = (undefined1 *)0x563d5e;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_SHADOW1BLUR_005667a8);
    *(undefined4 *)(iVar7 + 0x28) = uVar5;
    local_b4 = (undefined1 *)0x0;
    uStackY_b8 = 0x563d75;
    uVar5 = (**(code **)(*local_8 + 8))
                      (local_8,s_GLOBALINFO_00566524,s_SHADOW1TRANSPARENCY_005667bc);
    *(undefined4 *)(iVar7 + 0x2c) = uVar5;
    uStackY_b8 = 2;
    uStackY_bc = 0x563d8c;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_COMBOMARGIN_005667d8);
    *(undefined4 *)(iVar7 + 0x90) = uVar5;
    uStackY_bc = 0;
    uStackY_c0 = 0x563da6;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_TABSCOVERING_005667ec);
    *(undefined4 *)(iVar7 + 0x9c) = uVar5;
    uStackY_c0 = 2;
    uStackY_c4 = 0x563dc6;
    FUN_00406a34(param_1 + 0x7898,PTR_DAT_004b5d94,1);
    iVar7 = *(int *)(param_1 + 0x7898);
    uStackY_c0 = 0;
    uStackY_c4 = 0x563de9;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_SH_COLORL_00566804);
    *(undefined4 *)(iVar7 + 0x3c) = uVar5;
    uStackY_c4 = 0;
    uStackY_c8 = 0x563dff;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_SH_COLORR_00566818);
    *(undefined4 *)(iVar7 + 0x44) = uVar5;
    uStackY_c8 = 0;
    uStackY_cc = 0x563e16;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_SH_COLORT_0056682c);
    *(undefined4 *)(iVar7 + 0x40) = uVar5;
    uStackY_cc = 0;
    local_d0 = 0x563e2d;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_SH_COLORB_00566840);
    *(undefined4 *)(iVar7 + 0x48) = uVar5;
    local_d0 = 0xffffffff;
    local_d4 = 0x563e44;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_SH_WIDTHL_00566854);
    *(undefined4 *)(iVar7 + 0x5c) = uVar5;
    local_d4 = 0xffffffff;
    local_d8 = 0x563e5b;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_SH_WIDTHR_00566868);
    *(undefined4 *)(iVar7 + 100) = uVar5;
    local_d8 = 0xffffffff;
    local_dc = 0x563e72;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_SH_WIDTHT_0056687c);
    *(undefined4 *)(iVar7 + 0x60) = uVar5;
    local_dc = 0xffffffff;
    local_e0 = 0x563e89;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_SH_WIDTHB_00566890);
    *(undefined4 *)(iVar7 + 0x68) = uVar5;
    local_e0 = 3;
    local_e4 = 0x563ea0;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_SH_OFFSETL_005668a4);
    *(undefined4 *)(iVar7 + 0x4c) = uVar5;
    local_e4 = 3;
    puStackY_e8 = (undefined1 *)0x563eb7;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_SH_OFFSETR_005668b8);
    *(undefined4 *)(iVar7 + 0x54) = uVar5;
    puStackY_e8 = (undefined1 *)0x2;
    local_ec = (undefined1 *)0x563ece;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_SH_OFFSETT_005668cc);
    *(undefined4 *)(iVar7 + 0x50) = uVar5;
    local_ec = &DAT_00000005;
    local_f0 = (undefined1 *)0x563ee5;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_SH_OFFSETB_005668e0);
    *(undefined4 *)(iVar7 + 0x58) = uVar5;
    local_f0 = (undefined1 *)0x2;
    local_f4 = (undefined1 *)0x563efc;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_SH_SOURCE_005668f4);
    *(undefined4 *)(iVar7 + 0x70) = uVar5;
    local_f4 = (undefined1 *)0x3c;
    local_f8 = (undefined1 *)0x563f13;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_SH_OPACITY_00566908);
    *(undefined4 *)(iVar7 + 0x6c) = uVar5;
    local_fc = (undefined1 *)0x563f2d;
    local_f8 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_005633c4(*(int *)(param_1 + 0x7898) + 0x3c,s_SH_MASK_0056691c);
    puVar1 = *(undefined4 **)(param_1 + 0x7898);
    local_f8 = (undefined1 *)0xffffff;
    local_fc = (undefined1 *)0x563f4e;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_LO_COLORL_0056692c);
    *puVar1 = uVar5;
    local_fc = (undefined1 *)0xffffff;
    local_100 = (undefined1 *)0x563f67;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_LO_COLORR_00566940);
    puVar1[2] = uVar5;
    local_100 = (undefined1 *)0x0;
    local_104 = (undefined1 *)0x563f7e;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_LO_COLORT_00566954);
    puVar1[1] = uVar5;
    local_104 = (undefined1 *)0xffffff;
    local_108 = (undefined1 *)0x563f98;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_LO_COLORB_00566968);
    puVar1[3] = uVar5;
    local_108 = (undefined1 *)0xffffffff;
    local_10c = (undefined1 *)0x563faf;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_LO_WIDTHL_0056697c);
    puVar1[8] = uVar5;
    local_10c = (undefined1 *)0xffffffff;
    local_110 = (undefined1 *)0x563fc6;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_LO_WIDTHR_00566990);
    puVar1[10] = uVar5;
    local_110 = (undefined1 *)0xffffffff;
    local_114 = (undefined1 *)0x563fdd;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_LO_WIDTHT_005669a4);
    puVar1[9] = uVar5;
    local_114 = (undefined1 *)0xffffffff;
    local_118 = (undefined1 *)0x563ff4;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_LO_WIDTHB_005669b8);
    puVar1[0xb] = uVar5;
    local_118 = (undefined1 *)0x2;
    local_11c = (undefined1 *)0x56400b;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_LO_OFFSETL_005669cc);
    puVar1[4] = uVar5;
    local_11c = (undefined1 *)0x2;
    puStackY_120 = (undefined1 *)0x564022;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_LO_OFFSETR_005669e0);
    puVar1[6] = uVar5;
    puStackY_120 = (undefined1 *)0x2;
    local_124 = (undefined1 *)0x564039;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_LO_OFFSETT_005669f4);
    puVar1[5] = uVar5;
    local_124 = &DAT_00000004;
    local_128 = (undefined1 *)0x564050;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_LO_OFFSETB_00566a08);
    puVar1[7] = uVar5;
    local_128 = (undefined1 *)0x2;
    local_12c = (undefined1 *)0x564067;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_LO_SOURCE_00566a1c);
    puVar1[0xd] = uVar5;
    local_12c = (undefined1 *)0xc8;
    local_130 = (undefined1 *)0x564081;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_LO_OPACITY_00566a30);
    puVar1[0xc] = uVar5;
    local_134 = (undefined1 **)0x564098;
    local_130 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_005633c4(*(undefined4 *)(param_1 + 0x7898),s_LO_MASK_00566a44);
    local_130 = (undefined1 *)0x5640a1;
    FUN_00568a1c(param_1);
    local_130 = (undefined1 *)0x5640ad;
    local_10 = (int *)FUN_0040437c(PTR_PTR_00426744,1);
    local_130 = (undefined1 *)0x5640ba;
    FUN_0042bab0(local_10,1);
    local_134 = (undefined1 **)&LAB_00564c0d;
    local_138 = (undefined1 *)*in_FS_OFFSET;
    *in_FS_OFFSET = (int)&local_138;
    local_13c = (undefined1 *)0x0;
    local_140 = (undefined4 **)0x5640e2;
    local_130 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_00406a34(param_1 + 0x7894,PTR_DAT_004b5f0c,1);
    local_13c = (undefined1 *)0x5640f0;
    (**(code **)(*local_8 + 0x44))(local_8,local_10);
    local_13c = (undefined1 *)0x5640f8;
    iVar7 = (**(code **)(*local_10 + 0x14))();
    if (-1 < iVar7 + -1) {
      iVar6 = 0;
      local_28 = iVar7;
      do {
        local_13c = (undefined1 *)0x56411a;
        (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_24);
        local_13c = (undefined1 *)0x564128;
        iVar7 = FUN_00406858(*(undefined4 *)(param_1 + 0x7894));
        local_13c = (undefined1 *)(iVar7 + 1);
        local_140 = (undefined4 **)0x564148;
        FUN_00406a34(param_1 + 0x7894,PTR_DAT_004b5f0c,1);
        local_13c = (undefined1 *)0x56415c;
        (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_160);
        local_13c = (undefined1 *)0x564178;
        FUN_00405330(*(int *)(param_1 + 0x7894) + 4 + iVar6 * 300,local_160);
        local_13c = (undefined1 *)0x0;
        local_140 = &local_164;
        local_144 = (undefined1 *)0x564190;
        (**(code **)*local_8)(local_8,local_24,s_PARENTCLASS_00566a54);
        puStackY_e8 = (undefined1 *)0x5641ab;
        FUN_00405330(*(int *)(param_1 + 0x7894) + iVar6 * 300,local_164);
        local_ec = (undefined1 *)0x5641bb;
        puStackY_e8 = (undefined1 *)((int)register0x00000010 + -4);
        uVar3 = FUN_00562fe4(local_24,s_RESERVEDBOOLEAN_00566a68,0);
        *(undefined1 *)(*(int *)(param_1 + 0x7894) + 0x7d + iVar6 * 300) = uVar3;
        local_ec = (undefined1 *)0x5641dd;
        puStackY_e8 = (undefined1 *)((int)register0x00000010 + -4);
        uVar3 = FUN_00562fe4(local_24,s_GIVEOWNFONT_00566a80,0);
        *(undefined1 *)(*(int *)(param_1 + 0x7894) + 0x7c + iVar6 * 300) = uVar3;
        local_ec = (undefined1 *)0xff;
        local_f0 = (undefined1 *)0x564204;
        puStackY_e8 = (undefined1 *)((int)register0x00000010 + -4);
        uVar5 = FUN_00563128(local_24,&DAT_00566a94,0);
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x80 + iVar6 * 300) = uVar5;
        local_f0 = (undefined1 *)0xff;
        local_f4 = (undefined1 *)0x56422e;
        local_ec = (undefined1 *)((int)register0x00000010 + -4);
        uVar5 = FUN_00563128(local_24,s_GLOWMARGIN_00566aa4,0);
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x84 + iVar6 * 300) = uVar5;
        local_f4 = (undefined1 *)0xff;
        local_f8 = (undefined1 *)0x56425b;
        local_f0 = (undefined1 *)((int)register0x00000010 + -4);
        uVar5 = FUN_00563128(local_24,s_STATES_00566ab8,3);
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 8 + iVar6 * 300) = uVar5;
        local_f8 = (undefined1 *)0x7fffffff;
        local_fc = (undefined1 *)0x564285;
        local_f4 = (undefined1 *)((int)register0x00000010 + -4);
        uVar5 = FUN_00563128(local_24,s_OUTERMODE_00566ac8,2);
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x110 + iVar6 * 300) = uVar5;
        local_fc = (undefined1 *)0xff;
        local_100 = (undefined1 *)0x5642b2;
        local_f8 = (undefined1 *)((int)register0x00000010 + -4);
        uVar5 = FUN_00563128(local_24,s_OUTOPACITY_00566adc,200);
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x128 + iVar6 * 300) = uVar5;
        local_100 = (undefined1 *)0xff;
        local_104 = (undefined1 *)0x5642dc;
        local_fc = (undefined1 *)((int)register0x00000010 + -4);
        uVar5 = FUN_00563128(local_24,s_OUTOFFSL_00566af0,0);
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x114 + iVar6 * 300) = uVar5;
        local_104 = (undefined1 *)0xff;
        local_108 = (undefined1 *)0x564306;
        local_100 = (undefined1 *)((int)register0x00000010 + -4);
        uVar5 = FUN_00563128(local_24,s_OUTOFFST_00566b04,0);
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x118 + iVar6 * 300) = uVar5;
        local_108 = (undefined1 *)0xff;
        local_10c = (undefined1 *)0x564330;
        local_104 = (undefined1 *)((int)register0x00000010 + -4);
        uVar5 = FUN_00563128(local_24,s_OUTOFFSR_00566b18,0);
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x11c + iVar6 * 300) = uVar5;
        local_10c = (undefined1 *)0xff;
        local_110 = (undefined1 *)0x56435a;
        local_108 = (undefined1 *)((int)register0x00000010 + -4);
        uVar5 = FUN_00563128(local_24,s_OUTOFFSB_00566b2c,0);
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x120 + iVar6 * 300) = uVar5;
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x8c + iVar6 * 300) = 0xffffffff;
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x90 + iVar6 * 300) = 0xffffffff;
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x94 + iVar6 * 300) = 0xffffffff;
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x98 + iVar6 * 300) = 0xffffffff;
        local_110 = (undefined1 *)0x7fffffff;
        local_114 = (undefined1 *)0x5643e7;
        local_10c = (undefined1 *)((int)register0x00000010 + -4);
        uVar5 = FUN_00563128(local_24,s_COLOR_00566b40,0xffffff);
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0xc + iVar6 * 300) = uVar5;
        local_114 = (undefined1 *)0x7fffffff;
        local_118 = (undefined1 *)0x56440e;
        local_110 = (undefined1 *)((int)register0x00000010 + -4);
        uVar5 = FUN_00563128(local_24,s_FONTCOLOR_00566b50,0);
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x10 + iVar6 * 300) = uVar5;
        local_118 = (undefined1 *)0x7fffffff;
        local_11c = (undefined1 *)0x564436;
        local_114 = (undefined1 *)((int)register0x00000010 + -4);
        uVar5 = FUN_00563128(local_24,s_TCLEFT_00566b64,0xffffffff);
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x14 + iVar6 * 300) = uVar5;
        local_11c = (undefined1 *)0x7fffffff;
        puStackY_120 = (undefined1 *)0x56445e;
        local_118 = (undefined1 *)((int)register0x00000010 + -4);
        uVar5 = FUN_00563128(local_24,s_TCTOP_00566b74,0xffffffff);
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x18 + iVar6 * 300) = uVar5;
        puStackY_120 = (undefined1 *)0x7fffffff;
        local_124 = (undefined1 *)0x564486;
        local_11c = (undefined1 *)((int)register0x00000010 + -4);
        uVar5 = FUN_00563128(local_24,s_TCRIGHT_00566b84,0xffffffff);
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x1c + iVar6 * 300) = uVar5;
        local_124 = (undefined1 *)0x7fffffff;
        local_128 = (undefined1 *)0x5644ae;
        puStackY_120 = (undefined1 *)((int)register0x00000010 + -4);
        uVar5 = FUN_00563128(local_24,s_TCBOTTOM_00566b94,0xffffffff);
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x20 + iVar6 * 300) = uVar5;
        local_128 = (undefined1 *)0x7fffffff;
        local_12c = (undefined1 *)0x5644d8;
        local_124 = (undefined1 *)((int)register0x00000010 + -4);
        uVar5 = FUN_00563128(local_24,&DAT_00566ba8,0xffffff);
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x38 + iVar6 * 300) = uVar5;
        local_12c = (undefined1 *)0xff;
        local_130 = (undefined1 *)0x5644ff;
        local_128 = (undefined1 *)((int)register0x00000010 + -4);
        uVar5 = FUN_00563128(local_24,s_GSIZE_00566bb8,0);
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x3c + iVar6 * 300) = uVar5;
        local_130 = (undefined1 *)0x64;
        local_134 = (undefined1 **)0x564523;
        local_12c = (undefined1 *)((int)register0x00000010 + -4);
        uVar5 = FUN_00563128(local_24,s_GRADIENTPERCENT_00566bc8,0);
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x24 + iVar6 * 300) = uVar5;
        local_134 = &local_168;
        local_138 = (undefined1 *)0x56454f;
        local_130 = (undefined1 *)((int)register0x00000010 + -4);
        FUN_00562ee8(local_24,s_GRADIENTDATA_00566bec,&DAT_00566be0);
        local_134 = (undefined1 **)0x56456c;
        FUN_00405330(*(int *)(param_1 + 0x7894) + 0x28 + iVar6 * 300,local_168);
        local_138 = (undefined1 *)0x64;
        local_13c = (undefined1 *)0x56457e;
        local_134 = (undefined1 **)((int)register0x00000010 + -4);
        uVar5 = FUN_00563128(local_24,s_IMAGEPERCENT_00566c04,0);
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x30 + iVar6 * 300) = uVar5;
        local_13c = (undefined1 *)0x64;
        local_140 = (undefined4 **)0x5645a2;
        local_138 = (undefined1 *)((int)register0x00000010 + -4);
        uVar5 = FUN_00563128(local_24,s_TRANSPARENCY_00566c1c,0);
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x40 + iVar6 * 300) = uVar5;
        local_13c = (undefined1 *)0x5645ca;
        iVar7 = FUN_0040559c(*(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x28 + iVar6 * 300));
        if (iVar7 < 2) {
          *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x24 + iVar6 * 300) = 0;
        }
        else {
          local_13c = (undefined1 *)0x5645f0;
          FUN_004b7284(*(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x28 + iVar6 * 300),
                       *(int *)(param_1 + 0x7894) + 0x2c + iVar6 * 300);
        }
        if (*(int *)(*(int *)(param_1 + 0x7894) + 8 + iVar6 * 300) < 2) {
          puVar1 = (undefined4 *)(*(int *)(param_1 + 0x7894) + 0xc + iVar6 * 300);
          *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x44 + iVar6 * 300) = *puVar1;
          *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x48 + iVar6 * 300) = puVar1[1];
          *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x4c + iVar6 * 300) = puVar1[2];
          *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x50 + iVar6 * 300) = puVar1[3];
          *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x54 + iVar6 * 300) = puVar1[4];
          *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x58 + iVar6 * 300) = puVar1[5];
          *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x70 + iVar6 * 300) = puVar1[0xb];
          *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x74 + iVar6 * 300) = puVar1[0xc];
          *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x5c + iVar6 * 300) = puVar1[6];
          local_13c = (undefined1 *)0x5648dc;
          FUN_00405330(*(int *)(param_1 + 0x7894) + 0x60 + iVar6 * 300,puVar1[7]);
          *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x68 + iVar6 * 300) = puVar1[9];
          *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x78 + iVar6 * 300) = puVar1[0xd];
        }
        else {
          local_140 = (undefined4 **)0x7fffffff;
          local_144 = (undefined1 *)0x564635;
          local_13c = (undefined1 *)((int)register0x00000010 + -4);
          uVar5 = FUN_00563128(local_24,s_HOTCOLOR_00566c34,0xffffff);
          *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x44 + iVar6 * 300) = uVar5;
          local_144 = (undefined1 *)0x7fffffff;
          local_148 = (undefined1 *)0x56465c;
          local_140 = (undefined4 **)((int)register0x00000010 + -4);
          uVar5 = FUN_00563128(local_24,s_HOTFONTCOLOR_00566c48,0);
          *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x48 + iVar6 * 300) = uVar5;
          local_148 = (undefined1 *)0x7fffffff;
          local_14c = (undefined1 *)0x564684;
          local_144 = (undefined1 *)((int)register0x00000010 + -4);
          uVar5 = FUN_00563128(local_24,s_HOTTCLEFT_00566c60,0xffffffff);
          *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x4c + iVar6 * 300) = uVar5;
          local_14c = (undefined1 *)0x7fffffff;
          local_150 = (undefined1 *)0x5646ac;
          local_148 = (undefined1 *)((int)register0x00000010 + -4);
          uVar5 = FUN_00563128(local_24,s_HOTTCTOP_00566c74,0xffffffff);
          *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x50 + iVar6 * 300) = uVar5;
          local_150 = (undefined1 *)0x7fffffff;
          local_154 = (undefined1 *)0x5646d4;
          local_14c = (undefined1 *)((int)register0x00000010 + -4);
          uVar5 = FUN_00563128(local_24,s_HOTTCRIGHT_00566c88,0xffffffff);
          *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x54 + iVar6 * 300) = uVar5;
          local_154 = (undefined1 *)0x7fffffff;
          local_158 = (undefined1 *)0x5646fc;
          local_150 = (undefined1 *)((int)register0x00000010 + -4);
          uVar5 = FUN_00563128(local_24,s_HOTTCBOTTOM_00566c9c,0xffffffff);
          *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x58 + iVar6 * 300) = uVar5;
          local_158 = (undefined1 *)0x7fffffff;
          local_15c = (undefined1 *)0x564726;
          local_154 = (undefined1 *)((int)register0x00000010 + -4);
          uVar5 = FUN_00563128(local_24,s_HGCOL_00566cb0,0xffffff);
          *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x70 + iVar6 * 300) = uVar5;
          local_15c = (undefined1 *)0xff;
          local_160 = (undefined1 *)0x56474d;
          local_158 = (undefined1 *)((int)register0x00000010 + -4);
          uVar5 = FUN_00563128(local_24,s_HGSIZE_00566cc0,0);
          *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x74 + iVar6 * 300) = uVar5;
          local_160 = (undefined1 *)0x64;
          local_164 = (undefined4 *)0x564771;
          local_15c = (undefined1 *)((int)register0x00000010 + -4);
          uVar5 = FUN_00563128(local_24,s_HOTGRADIENTPERCENT_00566cd0,0);
          *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x5c + iVar6 * 300) = uVar5;
          local_164 = &local_16c;
          local_168 = (undefined1 *)0x56479d;
          local_160 = (undefined1 *)((int)register0x00000010 + -4);
          FUN_00562ee8(local_24,s_HOTGRADIENTDATA_00566cec,&DAT_00566be0);
          local_164 = (undefined4 *)0x5647ba;
          FUN_00405330(*(int *)(param_1 + 0x7894) + 0x60 + iVar6 * 300,local_16c);
          local_168 = (undefined1 *)0x64;
          local_16c = 0x5647cc;
          local_164 = (undefined4 *)((int)register0x00000010 + -4);
          uVar5 = FUN_00563128(local_24,s_HOTIMAGEPERCENT_00566d04,0);
          *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x68 + iVar6 * 300) = uVar5;
          local_16c = 100;
          local_170 = 0x5647f0;
          local_168 = (undefined1 *)((int)register0x00000010 + -4);
          uVar5 = FUN_00563128(local_24,s_HOTTRANSPARENCY_00566d1c,0);
          *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x78 + iVar6 * 300) = uVar5;
        }
        local_13c = (undefined1 *)0x56491a;
        iVar7 = FUN_0040559c(*(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x60 + iVar6 * 300));
        if (iVar7 < 6) {
          *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x5c + iVar6 * 300) = 0;
        }
        else {
          local_13c = (undefined1 *)0x564942;
          FUN_004b7284(*(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x60 + iVar6 * 300),
                       *(int *)(param_1 + 0x7894) + 100 + iVar6 * 300);
        }
        puVar1 = (undefined4 *)(*(int *)(param_1 + 0x7894) + 0xc + iVar6 * 300);
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0xa0 + iVar6 * 300) = *puVar1;
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0xb8 + iVar6 * 300) = puVar1[1];
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0xbc + iVar6 * 300) = puVar1[2];
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0xc0 + iVar6 * 300) = puVar1[3];
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0xc4 + iVar6 * 300) = puVar1[4];
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 200 + iVar6 * 300) = puVar1[5];
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x104 + iVar6 * 300) = puVar1[0xb];
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x10c + iVar6 * 300) = puVar1[0xc];
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0xa8 + iVar6 * 300) = puVar1[6];
        local_13c = (undefined1 *)0x564a4e;
        FUN_00405330(*(int *)(param_1 + 0x7894) + 0xac + iVar6 * 300,puVar1[7]);
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0xb4 + iVar6 * 300) = puVar1[9];
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0xa4 + iVar6 * 300) = puVar1[0xd];
        local_13c = (undefined1 *)0x564a9e;
        FUN_00406b9c(*(int *)(param_1 + 0x7894) + 0xb0 + iVar6 * 300,puVar1[8],PTR_DAT_004ae694);
        puVar1 = (undefined4 *)(*(int *)(param_1 + 0x7894) + 0x44 + iVar6 * 300);
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0xcc + iVar6 * 300) = *puVar1;
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0xe4 + iVar6 * 300) = puVar1[1];
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0xe8 + iVar6 * 300) = puVar1[2];
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0xec + iVar6 * 300) = puVar1[3];
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0xf0 + iVar6 * 300) = puVar1[4];
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0xf4 + iVar6 * 300) = puVar1[5];
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x100 + iVar6 * 300) = puVar1[0xb];
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x108 + iVar6 * 300) = puVar1[0xc];
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0xd4 + iVar6 * 300) = puVar1[6];
        local_13c = (undefined1 *)0x564b95;
        FUN_00405330(*(int *)(param_1 + 0x7894) + 0xd8 + iVar6 * 300,puVar1[7]);
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0xe0 + iVar6 * 300) = puVar1[9];
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0xd0 + iVar6 * 300) = puVar1[0xd];
        local_13c = (undefined1 *)0x564be5;
        FUN_00406b9c(*(int *)(param_1 + 0x7894) + 0xdc + iVar6 * 300,puVar1[8],PTR_DAT_004ae694);
        iVar6 = iVar6 + 1;
        local_28 = local_28 + -1;
      } while (local_28 != 0);
    }
    puVar9 = local_130;
    *in_FS_OFFSET = (int)local_138;
    local_130 = (undefined1 *)0x564c14;
    if (local_10 != (int *)0x0) {
      local_134 = (undefined1 **)0x564c0c;
      FUN_00414340(&local_10,local_138,puVar9);
    }
    return;
  }
  pcStack_2c = (char *)0x564c1f;
  local_20 = (undefined1 *)((int)register0x00000010 + -4);
  iVar7 = (**(code **)(**(int **)(param_1 + 0x5c) + 0x14))();
  if (iVar7 < 1) {
    pcStack_2c = (char *)0x565d81;
    FUN_0055f948(param_1);
    pcStack_2c = (char *)0x565d8b;
    pcStack_2c = (char *)FUN_004358a0(0xff00000f);
    puStack_30 = (undefined1 *)0x565d9e;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_COLOR_00566b40);
    *(undefined4 *)(param_1 + 0x7ab4) = uVar5;
    puStack_30 = (undefined1 *)0x0;
    puStack_34 = (undefined4 *)0x565dbb;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_FONTCOLOR_00566b50);
    *(undefined4 *)(param_1 + 0x7ab8) = uVar5;
    puStack_34 = (undefined4 *)0x565dce;
    puStack_34 = (undefined4 *)FUN_004358a0(0xff0000);
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_TCBOTTOM_00566b94);
    *(undefined4 *)(param_1 + 0x7abc) = uVar5;
    FUN_004358a0(0xff);
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_TCTOP_00566b74);
    *(undefined4 *)(param_1 + 0x7ac0) = uVar5;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_BORDERCOLOR_00566d40);
    *(undefined4 *)(param_1 + 0x7b20) = uVar5;
    iVar7 = FUN_00566eac(param_1,&DAT_00566d54);
    if (iVar7 < 0) {
      uVar5 = FUN_004358a0(0xff000008);
      *(undefined4 *)(param_1 + 0x7ac4) = uVar5;
      uVar5 = FUN_004358a0(0xff000005);
      *(undefined4 *)(param_1 + 0x7ac8) = uVar5;
    }
    else {
      uVar5 = FUN_004358a0(*(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x10 + iVar7 * 300));
      *(undefined4 *)(param_1 + 0x7ac4) = uVar5;
      uVar5 = FUN_004358a0(*(undefined4 *)(*(int *)(param_1 + 0x7894) + 0xc + iVar7 * 300));
      *(undefined4 *)(param_1 + 0x7ac8) = uVar5;
    }
    iVar7 = FUN_00566eac(param_1,s_SELECTION_00566d64);
    cVar4 = FUN_005606e4(param_1,iVar7);
    if (cVar4 == '\0') {
      *(undefined4 *)(param_1 + 0x7ad8) = 0xffffffff;
      *(undefined4 *)(param_1 + 0x7ad0) = 0xffffffff;
      *(undefined4 *)(param_1 + 0x7ad4) = 0xffffffff;
      *(undefined4 *)(param_1 + 0x7acc) = 0xffffffff;
    }
    else {
      if (*(int *)(*(int *)(param_1 + 0x7894) + 8 + iVar7 * 300) < 2) {
        *(undefined4 *)(param_1 + 0x7ad8) =
             *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x10 + iVar7 * 300);
        *(undefined4 *)(param_1 + 0x7ad4) =
             *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0xc + iVar7 * 300);
      }
      else {
        *(undefined4 *)(param_1 + 0x7ad8) =
             *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x48 + iVar7 * 300);
        *(undefined4 *)(param_1 + 0x7ad4) =
             *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x44 + iVar7 * 300);
      }
      *(undefined4 *)(param_1 + 0x7ad0) =
           *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x10 + iVar7 * 300);
      *(undefined4 *)(param_1 + 0x7acc) =
           *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0xc + iVar7 * 300);
    }
    if ((*(int *)(param_1 + 0x7ad0) == -1) || (*(int *)(param_1 + 0x7ad0) == 0xff00ff)) {
      iVar7 = FUN_00566eac(param_1,s_MENUITEM_00566d78);
      cVar4 = FUN_005606e4(param_1,iVar7);
      if (cVar4 == '\0') {
        uVar5 = FUN_004358a0(0xff00000e);
        *(undefined4 *)(param_1 + 0x7ad8) = uVar5;
        uVar5 = FUN_004358a0(0xff00000e);
        *(undefined4 *)(param_1 + 0x7ad0) = uVar5;
        uVar5 = FUN_004358a0(0xff00000d);
        *(undefined4 *)(param_1 + 0x7acc) = uVar5;
        uVar5 = FUN_004358a0(0xff00000d);
        *(undefined4 *)(param_1 + 0x7ad4) = uVar5;
      }
      else {
        *(undefined4 *)(param_1 + 0x7ad0) =
             *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x48 + iVar7 * 300);
        *(undefined4 *)(param_1 + 0x7acc) =
             *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x44 + iVar7 * 300);
        *(undefined4 *)(param_1 + 0x7ad4) =
             *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x44 + iVar7 * 300);
        if ((*(int *)(param_1 + 0x7ad0) == -1) || (*(int *)(param_1 + 0x7ad0) == 0xff00ff)) {
          *(undefined4 *)(param_1 + 0x7ad0) = 0xff00000e;
        }
        else {
          uVar5 = FUN_004358a0(*(undefined4 *)(param_1 + 0x7ad0));
          *(undefined4 *)(param_1 + 0x7ad0) = uVar5;
        }
        *(undefined4 *)(param_1 + 0x7ad8) = *(undefined4 *)(param_1 + 0x7ad0);
      }
    }
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_EDITTEXT_OK_00566d8c);
    *(undefined4 *)(param_1 + 0x7aec) = uVar5;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_EDITTEXT_WARN_00566da0);
    *(undefined4 *)(param_1 + 0x7af0) = uVar5;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_EDITTEXT_ALERT_00566db8);
    *(undefined4 *)(param_1 + 0x7af4) = uVar5;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_EDITTEXT_ALERT_00566db8);
    *(undefined4 *)(param_1 + 0x7af8) = uVar5;
    local_54 = (undefined *)0x566176;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_EDITTEXT_ALERT_00566db8);
    *(undefined4 *)(param_1 + 0x7afc) = uVar5;
    local_54 = &DAT_006cc2a5;
    uStackY_58 = 0x566196;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_EDITBG_OK_00566dd0);
    *(undefined4 *)(param_1 + 0x7b00) = uVar5;
    uStackY_58 = 0x40ffff;
    uStackY_5c = 0x5661b6;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_EDITBG_WARN_00566de4);
    *(undefined4 *)(param_1 + 0x7b04) = uVar5;
    uStackY_5c = 0x95a7e9;
    local_60 = 0x5661d6;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_EDITBG_ALERT_00566df8);
    *(undefined4 *)(param_1 + 0x7b08) = uVar5;
    local_60 = 0x8597d9;
    local_64 = (undefined1 *)0x5661f6;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_EDITBG_ALERT_00566df8);
    *(undefined4 *)(param_1 + 0x7b0c) = uVar5;
    local_64 = (undefined1 *)0x4ab28f;
    local_68 = 0x566216;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_EDITBG_ALERT_00566df8);
    *(undefined4 *)(param_1 + 0x7b10) = uVar5;
    local_68 = 0;
    local_6c = 0x566233;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_EDITTEXT_H1_00566e10);
    *(undefined4 *)(param_1 + 0x7b14) = uVar5;
    local_6c = 0;
    local_70 = (undefined1 *)0x566250;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_EDITTEXT_H2_00566e24);
    *(undefined4 *)(param_1 + 0x7b18) = uVar5;
    local_70 = (undefined1 *)0x0;
    local_74 = 0x56626d;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_EDITTEXT_H3_00566e38);
    *(undefined4 *)(param_1 + 0x7b1c) = uVar5;
    local_74 = *(undefined4 *)(param_1 + 0x7ac8);
    local_78 = (undefined1 *)0x566292;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_EDITTEXT_INV_00566e4c);
    *(undefined4 *)(param_1 + 0x7ae0) = uVar5;
    local_78 = *(undefined1 **)(param_1 + 0x7ac4);
    local_7c = 0x5662b7;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_EDITBG_INV_00566e64);
    *(undefined4 *)(param_1 + 0x7adc) = uVar5;
    local_7c = *(undefined4 *)(param_1 + 0x7ac8);
    local_80 = 0x5662dc;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_EDITBG_ODD_00566e78);
    *(undefined4 *)(param_1 + 0x7ae4) = uVar5;
    local_80 = 0x3fa99999;
    local_84 = 0x9999999a;
    local_88 = (undefined1 *)0x566306;
    local_80 = FUN_00515eb8(*(undefined4 *)(param_1 + 0x7ac4),*(undefined4 *)(param_1 + 0x7ac8));
    local_84 = 0x566319;
    uVar5 = (**(code **)(*local_8 + 8))(local_8,s_GLOBALINFO_00566524,s_EDITBG_EVEN_00566e8c);
    *(undefined4 *)(param_1 + 0x7ae8) = uVar5;
    local_84 = 0x56632f;
    iVar7 = FUN_00566eac(param_1,s_TRANSPARENT_00566ea0);
    if (iVar7 < 0) {
      local_84 = 0x566345;
      iVar6 = FUN_00406858(*(undefined4 *)(param_1 + 0x7894));
      local_84 = iVar6 + 1;
      local_88 = (undefined1 *)0x566365;
      FUN_00406a34(param_1 + 0x7894,PTR_DAT_004b5f0c,1);
      local_84 = 0x566383;
      FUN_00405330(*(int *)(param_1 + 0x7894) + 4 + iVar6 * 300,s_TRANSPARENT_00566ea0);
      local_84 = 0x566394;
      FUN_004052dc(*(int *)(param_1 + 0x7894) + iVar6 * 300);
      *(undefined4 *)(*(int *)(param_1 + 0x7894) + 8 + iVar6 * 300) = 1;
      iVar7 = 0;
      do {
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + iVar6 * 300 + 0x40 + iVar7 * 0x38) = 100;
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + iVar6 * 300 + 0xc + iVar7 * 0x38) = 0xffffff;
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + iVar6 * 300 + 0x10 + iVar7 * 0x38) =
             *(undefined4 *)(param_1 + 0x7ab8);
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + iVar6 * 300 + 0x14 + iVar7 * 0x38) = 0xffffffff
        ;
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + iVar6 * 300 + 0x18 + iVar7 * 0x38) = 0xffffffff
        ;
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + iVar6 * 300 + 0x1c + iVar7 * 0x38) = 0xffffffff
        ;
        *(undefined4 *)(*(int *)(param_1 + 0x7894) + iVar6 * 300 + 0x20 + iVar7 * 0x38) = 0xffffffff
        ;
        iVar7 = iVar7 + 1;
      } while (iVar7 != 2);
    }
    local_84 = 0x5664a3;
    FUN_0055e008(param_1,*(undefined4 *)(param_1 + 0x7aa0));
    local_84 = 0x5664b4;
    FUN_0055d7a0(param_1,*(undefined4 *)(param_1 + 0x7aa4));
    local_84 = 0x5664c5;
    FUN_0055dadc(param_1,*(undefined4 *)(param_1 + 0x7aa8));
    puVar9 = local_78;
    *in_FS_OFFSET = local_80;
    local_78 = &LAB_00566503;
    local_7c = 0x5664e2;
    FUN_00405300(&local_278,0x49,puVar9);
    local_7c = 0x5664f3;
    FUN_00405f08(&local_154,PTR_DAT_004b5e5c);
    local_7c = 0x5664fb;
    FUN_004052dc(&local_24);
    return;
  }
  pcStack_2c = (char *)0x564c33;
  local_10 = (int *)FUN_0040437c(PTR_PTR_00426744,1);
  pcStack_2c = (char *)0x564c40;
  FUN_0042bab0(local_10,1);
  pcStack_2c = (char *)0x564c4e;
  FUN_0055a628(*(undefined4 *)(param_1 + 0x5c),local_10);
  puStack_30 = &LAB_00565d72;
  puStack_34 = (undefined4 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_34;
  pcStack_2c = (char *)((int)register0x00000010 + -4);
  iVar7 = (**(code **)(*local_10 + 0x14))();
  if (-1 < iVar7 + -1) {
    iVar6 = 0;
    local_28 = iVar7;
    do {
      iVar7 = FUN_00406858(*(undefined4 *)(param_1 + 0x7894));
      FUN_004052dc(&local_150);
      local_20 = (undefined1 *)0xffffffff;
      if (-1 < iVar7 + -1) {
        unaff_EBX = (undefined1 *)0x0;
        uVar3 = true;
        iVar8 = iVar7;
        do {
          (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_170);
          FUN_004056e8(*(undefined4 *)(*(int *)(param_1 + 0x7894) + 4 + (int)unaff_EBX * 300),
                       local_170);
          if ((bool)uVar3) {
            FUN_0040616c(&local_154,*(int *)(param_1 + 0x7894) + (int)unaff_EBX * 300,
                         PTR_DAT_004b5e5c);
            local_20 = unaff_EBX;
            break;
          }
          unaff_EBX = unaff_EBX + 1;
          iVar8 = iVar8 + -1;
          uVar3 = iVar8 == 0;
        } while (!(bool)uVar3);
      }
      local_c = 0;
      if (local_150 == (undefined1 *)0x0) {
        iVar7 = FUN_00406858(*(undefined4 *)(param_1 + 0x7894));
        iVar7 = iVar7 + 1;
        FUN_00406a34(param_1 + 0x7894,PTR_DAT_004b5f0c,1);
        (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_174);
        pcStack_2c = (char *)0x564d62;
        FUN_00405374(&local_150,local_174);
        local_c = *(int *)(param_1 + 0x5c);
        pcStack_2c = s_PARENTCLASS_00566a54;
        puStack_30 = &DAT_00566d34;
        puStack_34 = &local_17c;
        FUN_0055a764(local_c,local_10,local_150);
        FUN_0040c810(local_17c,&local_178);
        FUN_00405374(&local_154,local_178);
        unaff_EBX = (undefined1 *)0xffffffff;
        iVar8 = FUN_00406858(*(undefined4 *)(param_1 + 0x7894));
        if (-1 < iVar8 + -1) {
          puVar9 = (undefined1 *)0x0;
          uVar3 = true;
          do {
            FUN_0040c810(*(undefined4 *)(*(int *)(param_1 + 0x7894) + 4 + (int)puVar9 * 300),
                         &local_180);
            FUN_004056e8(local_180,local_154);
            if ((bool)uVar3) {
              unaff_EBX = puVar9;
              break;
            }
            puVar9 = puVar9 + 1;
            iVar8 = iVar8 + -1;
            uVar3 = iVar8 == 0;
          } while (!(bool)uVar3);
        }
      }
      if (local_c != 0) {
        if ((int)unaff_EBX < 0) {
          (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_200);
          local_14c = (undefined1 *)FUN_00563220(local_200,s_STATES_00566ab8,3);
          (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_204);
          local_148 = (undefined1 *)FUN_00563220(local_204,s_COLOR_00566b40,0xffffff);
          (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_208);
          local_144 = (undefined1 *)FUN_00563220(local_208,s_FONTCOLOR_00566b50,0xffffffff);
          (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_20c);
          local_140 = (undefined4 **)FUN_00563220(local_20c,s_TCLEFT_00566b64,0xffffffff);
          (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_210);
          local_13c = (undefined1 *)FUN_00563220(local_210,s_TCTOP_00566b74,0xffffffff);
          (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_214);
          local_138 = (undefined1 *)FUN_00563220(local_214,s_TCRIGHT_00566b84,0xffffffff);
          (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_218);
          local_134 = (undefined1 **)FUN_00563220(local_218,s_TCBOTTOM_00566b94,0xffffffff);
          (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_21c);
          local_11c = (undefined1 *)FUN_00563220(local_21c,&DAT_00566ba8,0xffffff);
          (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_220);
          local_118 = (undefined1 *)FUN_00563220(local_220,s_GSIZE_00566bb8,0);
          (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_224);
          local_130 = (undefined1 *)FUN_00563220(local_224,s_GRADIENTPERCENT_00566bc8,0);
          (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_22c);
          FUN_00563328(local_22c,s_GRADIENTDATA_00566bec,&DAT_00566be0);
          FUN_00405374(&local_12c,local_228,&local_228);
          (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_230);
          local_124 = (undefined1 *)FUN_00563220(local_230,s_IMAGEPERCENT_00566c04,0);
          (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_234);
          local_114 = (undefined1 *)FUN_00563220(local_234,s_TRANSPARENCY_00566c1c,0);
          if ((int)local_14c < 2) {
            local_110 = local_148;
            local_10c = local_144;
            local_108 = (undefined1 *)local_140;
            local_104 = local_13c;
            local_100 = local_138;
            local_fc = (undefined1 *)local_134;
            local_e4 = local_11c;
            local_e0 = local_118;
            local_f8 = local_130;
            FUN_00405374(&local_f4,local_12c,(int)register0x00000010 + -4);
            local_ec = local_124;
            local_dc = local_114;
          }
          else {
            (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_238);
            local_110 = (undefined1 *)FUN_00563220(local_238,s_HOTCOLOR_00566c34,0xffffff);
            (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_23c);
            local_10c = (undefined1 *)FUN_00563220(local_23c,s_HOTFONTCOLOR_00566c48,0xffffffff);
            (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_240);
            local_108 = (undefined1 *)FUN_00563220(local_240,s_HOTTCLEFT_00566c60,0xffffffff);
            (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_244);
            local_104 = (undefined1 *)FUN_00563220(local_244,s_HOTTCTOP_00566c74,0xffffffff);
            (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_248);
            local_100 = (undefined1 *)FUN_00563220(local_248,s_HOTTCRIGHT_00566c88,0xffffffff);
            (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_24c);
            local_fc = (undefined1 *)FUN_00563220(local_24c,s_HOTTCBOTTOM_00566c9c,0xffffffff);
            (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_250);
            local_e4 = FUN_00563220(local_250,s_HGCOL_00566cb0,0xffffff);
            (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_254);
            local_e0 = FUN_00563220(local_254,s_HGSIZE_00566cc0,0);
            (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_258);
            local_f8 = (undefined1 *)FUN_00563220(local_258,s_HOTGRADIENTPERCENT_00566cd0,0);
            (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_260);
            FUN_00563328(local_260,s_HOTGRADIENTDATA_00566cec,&DAT_00566be0);
            FUN_00405374(&local_f4,local_25c,&local_25c);
            (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_264);
            local_ec = (undefined1 *)FUN_00563220(local_264,s_HOTIMAGEPERCENT_00566d04,0);
            (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_268);
            local_dc = FUN_00563220(local_268,s_HOTTRANSPARENCY_00566d1c,0);
          }
          (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_26c);
          uVar3 = FUN_00563248(local_26c,s_RESERVEDBOOLEAN_00566a68,0);
          local_d8._0_2_ = CONCAT11(uVar3,(undefined1)local_d8);
          (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_270);
          uVar3 = FUN_00563248(local_270,s_GIVEOWNFONT_00566a80,0);
          local_d8 = CONCAT31(local_d8._1_3_,uVar3);
          (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_274);
          local_d4 = FUN_00563220(local_274,&DAT_00566a94,0);
          unaff_EBX = (undefined1 *)*local_10;
          (**(code **)(unaff_EBX + 0xc))(local_10,iVar6,&local_278);
          local_d0 = FUN_00563220(local_278,s_GLOWMARGIN_00566aa4,0);
        }
        else {
          (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_184);
          local_14c = (undefined1 *)
                      FUN_00563220(local_184,s_STATES_00566ab8,
                                   *(undefined4 *)
                                    (*(int *)(param_1 + 0x7894) + 8 + (int)unaff_EBX * 300));
          (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_188);
          local_148 = (undefined1 *)
                      FUN_00563220(local_188,s_COLOR_00566b40,
                                   *(undefined4 *)
                                    (*(int *)(param_1 + 0x7894) + 0xc + (int)unaff_EBX * 300));
          (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_18c);
          local_144 = (undefined1 *)
                      FUN_00563220(local_18c,s_FONTCOLOR_00566b50,
                                   *(undefined4 *)
                                    (*(int *)(param_1 + 0x7894) + 0x10 + (int)unaff_EBX * 300));
          (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_190);
          local_140 = (undefined4 **)
                      FUN_00563220(local_190,s_TCLEFT_00566b64,
                                   *(undefined4 *)
                                    (*(int *)(param_1 + 0x7894) + 0x14 + (int)unaff_EBX * 300));
          (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_194);
          local_13c = (undefined1 *)
                      FUN_00563220(local_194,s_TCTOP_00566b74,
                                   *(undefined4 *)
                                    (*(int *)(param_1 + 0x7894) + 0x18 + (int)unaff_EBX * 300));
          (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_198);
          local_138 = (undefined1 *)
                      FUN_00563220(local_198,s_TCRIGHT_00566b84,
                                   *(undefined4 *)
                                    (*(int *)(param_1 + 0x7894) + 0x1c + (int)unaff_EBX * 300));
          (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_19c);
          local_134 = (undefined1 **)
                      FUN_00563220(local_19c,s_TCBOTTOM_00566b94,
                                   *(undefined4 *)
                                    (*(int *)(param_1 + 0x7894) + 0x20 + (int)unaff_EBX * 300));
          (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_1a0);
          local_11c = (undefined1 *)
                      FUN_00563220(local_1a0,&DAT_00566ba8,
                                   *(undefined4 *)
                                    (*(int *)(param_1 + 0x7894) + 0x38 + (int)unaff_EBX * 300));
          (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_1a4);
          local_118 = (undefined1 *)
                      FUN_00563220(local_1a4,s_GSIZE_00566bb8,
                                   *(undefined4 *)
                                    (*(int *)(param_1 + 0x7894) + 0x3c + (int)unaff_EBX * 300));
          (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_1a8);
          local_130 = (undefined1 *)
                      FUN_00563220(local_1a8,s_GRADIENTPERCENT_00566bc8,
                                   *(undefined4 *)
                                    (*(int *)(param_1 + 0x7894) + 0x24 + (int)unaff_EBX * 300));
          (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_1b0);
          FUN_00563328(local_1b0,s_GRADIENTDATA_00566bec,
                       *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x28 + (int)unaff_EBX * 300));
          FUN_00405374(&local_12c,local_1ac,&local_1ac);
          (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_1b4);
          local_124 = (undefined1 *)
                      FUN_00563220(local_1b4,s_IMAGEPERCENT_00566c04,
                                   *(undefined4 *)
                                    (*(int *)(param_1 + 0x7894) + 0x30 + (int)unaff_EBX * 300));
          (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_1b8);
          local_114 = (undefined1 *)
                      FUN_00563220(local_1b8,s_TRANSPARENCY_00566c1c,
                                   *(undefined4 *)
                                    (*(int *)(param_1 + 0x7894) + 0x40 + (int)unaff_EBX * 300));
          if ((int)local_14c < 2) {
            local_110 = local_148;
            local_10c = local_144;
            local_108 = (undefined1 *)local_140;
            local_104 = local_13c;
            local_100 = local_138;
            local_fc = (undefined1 *)local_134;
            local_e4 = local_11c;
            local_e0 = local_118;
            local_f8 = local_130;
            FUN_00405374(&local_f4,local_12c,(int)register0x00000010 + -4);
            local_ec = local_124;
            local_dc = local_114;
          }
          else {
            (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_1bc);
            local_110 = (undefined1 *)
                        FUN_00563220(local_1bc,s_HOTCOLOR_00566c34,
                                     *(undefined4 *)
                                      (*(int *)(param_1 + 0x7894) + 0x44 + (int)unaff_EBX * 300));
            (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_1c0);
            local_10c = (undefined1 *)
                        FUN_00563220(local_1c0,s_HOTFONTCOLOR_00566c48,
                                     *(undefined4 *)
                                      (*(int *)(param_1 + 0x7894) + 0x48 + (int)unaff_EBX * 300));
            (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_1c4);
            local_108 = (undefined1 *)
                        FUN_00563220(local_1c4,s_HOTTCLEFT_00566c60,
                                     *(undefined4 *)
                                      (*(int *)(param_1 + 0x7894) + 0x4c + (int)unaff_EBX * 300));
            (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_1c8);
            local_104 = (undefined1 *)
                        FUN_00563220(local_1c8,s_HOTTCTOP_00566c74,
                                     *(undefined4 *)
                                      (*(int *)(param_1 + 0x7894) + 0x50 + (int)unaff_EBX * 300));
            (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_1cc);
            local_100 = (undefined1 *)
                        FUN_00563220(local_1cc,s_HOTTCRIGHT_00566c88,
                                     *(undefined4 *)
                                      (*(int *)(param_1 + 0x7894) + 0x54 + (int)unaff_EBX * 300));
            (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_1d0);
            local_fc = (undefined1 *)
                       FUN_00563220(local_1d0,s_HOTTCBOTTOM_00566c9c,
                                    *(undefined4 *)
                                     (*(int *)(param_1 + 0x7894) + 0x58 + (int)unaff_EBX * 300));
            (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_1d4);
            local_e4 = FUN_00563220(local_1d4,s_HGCOL_00566cb0,
                                    *(undefined4 *)
                                     (*(int *)(param_1 + 0x7894) + 0x70 + (int)unaff_EBX * 300));
            (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_1d8);
            local_e0 = FUN_00563220(local_1d8,s_HGSIZE_00566cc0,
                                    *(undefined4 *)
                                     (*(int *)(param_1 + 0x7894) + 0x74 + (int)unaff_EBX * 300));
            (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_1dc);
            local_f8 = (undefined1 *)
                       FUN_00563220(local_1dc,s_HOTGRADIENTPERCENT_00566cd0,
                                    *(undefined4 *)
                                     (*(int *)(param_1 + 0x7894) + 0x5c + (int)unaff_EBX * 300));
            (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_1e4);
            FUN_00563328(local_1e4,s_HOTGRADIENTDATA_00566cec,
                         *(undefined4 *)(*(int *)(param_1 + 0x7894) + 0x60 + (int)unaff_EBX * 300));
            FUN_00405374(&local_f4,local_1e0,&local_1e0);
            (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_1e8);
            local_ec = (undefined1 *)
                       FUN_00563220(local_1e8,s_HOTIMAGEPERCENT_00566d04,
                                    *(undefined4 *)
                                     (*(int *)(param_1 + 0x7894) + 0x68 + (int)unaff_EBX * 300));
            (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_1ec);
            local_dc = FUN_00563220(local_1ec,s_HOTTRANSPARENCY_00566d1c,
                                    *(undefined4 *)
                                     (*(int *)(param_1 + 0x7894) + 0x78 + (int)unaff_EBX * 300));
          }
          (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_1f0);
          uVar3 = FUN_00563248(local_1f0,s_RESERVEDBOOLEAN_00566a68,
                               *(undefined1 *)
                                (*(int *)(param_1 + 0x7894) + 0x7d + (int)unaff_EBX * 300));
          local_d8._0_2_ = CONCAT11(uVar3,(undefined1)local_d8);
          (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_1f4);
          uVar3 = FUN_00563248(local_1f4,s_GIVEOWNFONT_00566a80,
                               *(undefined1 *)
                                (*(int *)(param_1 + 0x7894) + 0x7c + (int)unaff_EBX * 300));
          local_d8 = CONCAT31(local_d8._1_3_,uVar3);
          (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_1f8);
          local_d4 = FUN_00563220(local_1f8,&DAT_00566a94,
                                  *(undefined4 *)
                                   (*(int *)(param_1 + 0x7894) + 0x80 + (int)unaff_EBX * 300));
          (**(code **)(*local_10 + 0xc))(local_10,iVar6,&local_1fc);
          local_d0 = FUN_00563220(local_1fc,s_GLOWMARGIN_00566aa4,
                                  *(undefined4 *)
                                   (*(int *)(param_1 + 0x7894) + 0x84 + (int)unaff_EBX * 300));
        }
        iVar8 = FUN_0040559c(local_12c);
        if (5 < iVar8) {
          FUN_004b7284(local_12c,&local_128);
        }
        iVar8 = FUN_0040559c(local_f4);
        if (5 < iVar8) {
          FUN_004b7284(local_f4,&local_f0);
        }
        local_b4 = local_148;
        local_9c = local_144;
        local_98 = local_140;
        local_94 = local_13c;
        local_90 = local_138;
        local_8c = local_134;
        local_ac = local_130;
        FUN_00405374(&local_a8,local_12c);
        local_a0 = local_124;
        local_b0 = local_114;
        FUN_00406b9c(&local_a4,local_128,PTR_DAT_004ae694);
        local_88 = local_110;
        local_70 = local_10c;
        local_6c = local_108;
        local_68 = local_104;
        local_64 = local_100;
        local_60 = local_fc;
        local_54 = (undefined *)local_e4;
        local_80 = (int)local_f8;
        FUN_00405374(&local_7c,local_f4);
        local_74 = local_ec;
        local_84 = local_dc;
        FUN_00406b9c(&local_78,local_f0,PTR_DAT_004ae694);
        if (local_150 != (undefined1 *)0x0) {
          if ((int)local_20 < 0) {
            FUN_0040616c(*(int *)(param_1 + 0x7894) + -300 + iVar7 * 300,&local_154,PTR_DAT_004b5e5c
                        );
          }
          else {
            FUN_0040616c(*(int *)(param_1 + 0x7894) + (int)local_20 * 300,&local_154,
                         PTR_DAT_004b5e5c);
          }
          FUN_004052dc(&local_150);
        }
      }
      iVar6 = iVar6 + 1;
      local_28 = local_28 + -1;
    } while (local_28 != 0);
  }
  *in_FS_OFFSET = (int)puStack_34;
  pcStack_2c = (char *)0x565d79;
  if (local_10 != (int *)0x0) {
    while( true ) {
      puStack_30 = (undefined1 *)0x565d65;
      iVar7 = (**(code **)(*local_10 + 0x14))();
      if (iVar7 < 1) break;
      puStack_30 = (undefined1 *)0x565d40;
      iVar7 = (**(code **)(*local_10 + 0x18))(local_10,0);
      if (iVar7 != 0) {
        puStack_30 = (undefined1 *)0x565d4e;
        (**(code **)(*local_10 + 0x18))(local_10,0);
        puStack_30 = (undefined1 *)0x565d53;
        FUN_004043ac();
      }
      puStack_30 = (undefined1 *)0x565d5d;
      (**(code **)(*local_10 + 0x48))(local_10,0);
    }
    puStack_30 = (undefined1 *)0x565d71;
    FUN_00414340(&local_10);
  }
  return;
}

