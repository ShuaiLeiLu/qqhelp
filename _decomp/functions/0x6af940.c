// rea decompile_all
// name: FUN_006af940
// address: 0x6af940
// body: available
// range: 0x6af940-0x6b0061 inclusive
// range: 0x6b022f-0x6b02c0 inclusive
// range: 0x6b02cb-0x6b02fc inclusive
// range: 0x6b0304-0x6b030d inclusive
// range: 0x6b0318-0x6b0430 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6af96e (push 0x6b0431 followed by fs-segment stack chaining); handler 0x6b0431 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6af980 (push 0x6b030e followed by fs-segment stack chaining); handler 0x6b030e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6afa0d (push 0x6b02fd followed by fs-segment stack chaining); handler 0x6b02fd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6aff4f (push 0x6b02c1 followed by fs-segment stack chaining); handler 0x6b02c1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006af940(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  byte bVar3;
  byte bVar4;
  uint uVar5;
  undefined4 uVar6;
  int iVar7;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  undefined4 extraout_EDX_03;
  int extraout_EDX_04;
  undefined4 extraout_EDX_05;
  undefined4 extraout_EDX_06;
  int extraout_EDX_07;
  int extraout_EDX_08;
  int extraout_EDX_09;
  int *unaff_EBX;
  int iVar8;
  int *in_FS_OFFSET;
  undefined1 uVar9;
  float10 in_ST0;
  float10 fVar10;
  float10 in_ST1;
  float10 in_ST2;
  float10 fVar11;
  float10 in_ST3;
  float10 fVar12;
  float10 in_ST4;
  float10 fVar13;
  float10 in_ST5;
  float10 fVar14;
  float10 in_ST6;
  float10 fVar15;
  float10 in_ST7;
  float10 fVar16;
  int *local_cc;
  undefined4 local_c8;
  int *local_c4;
  int *piStack_c0;
  undefined4 local_bc;
  undefined4 uStack_b8;
  int *local_b4;
  int *local_b0;
  int *local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  int *local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  int *local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined1 local_84;
  undefined4 local_80;
  undefined1 local_7c;
  undefined4 local_78;
  int *local_74;
  int *local_70;
  int *local_6c;
  undefined4 local_68;
  int *local_64;
  int *local_60;
  undefined4 local_5c;
  undefined1 local_58 [8];
  int iStack_50;
  undefined8 local_4c;
  int local_44;
  undefined1 *local_40;
  undefined1 *puStack_3c;
  undefined4 *puStack_38;
  undefined4 uStack_34;
  int iStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined1 *local_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  iVar7 = 0x19;
  do {
    iVar7 = iVar7 + -1;
  } while (iVar7 != 0);
  local_1c = (undefined1 *)0x6af963;
  local_8 = param_1;
  FUN_00405e38(local_58 + 4,PTR_DAT_006cc510);
  puStack_20 = &LAB_006b0431;
  puStack_24 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_24;
  bVar3 = 0;
  uVar9 = 1;
  puStack_2c = &LAB_006b030e;
  iStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_30;
  uStack_34 = 0x6af999;
  puStack_28 = local_58 + 0x54;
  local_1c = local_58 + 0x54;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_GetTreeHome_006b048c,
               s_http___mc_qzone_qq_com_cgi_bin_c_006b044c);
  local_4c = *(double *)(local_8 + 0x20);
  local_44 = 0;
  local_40 = (undefined1 *)0x0;
  uStack_34 = 1;
  puStack_38 = &local_c;
  puStack_3c = (undefined1 *)0x6af9c9;
  FUN_0069a0c4(local_8,CONCAT31((int3)((uint)*(undefined4 *)(local_8 + 0x24) >> 8),0x22),
               local_58 + 4);
  puStack_3c = (undefined1 *)0x6af9d4;
  FUN_00405b74(local_58,local_c);
  puStack_3c = (undefined1 *)0x6af9df;
  FUN_005e5b04(local_58._0_4_,local_58 + 0x48);
  puStack_3c = (undefined1 *)0x6af9ef;
  (**(code **)(*unaff_EBX + 0x4c))(unaff_EBX,u_ecode_006b049c,&local_5c);
  puStack_3c = (undefined1 *)0x6af9fc;
  FUN_00405cb0(local_5c,&DAT_006b04ac);
  if (!(bool)uVar9) {
    *in_FS_OFFSET = (int)puStack_38;
    goto LAB_006b0318;
  }
  local_40 = &LAB_006b02fd;
  local_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_44;
  *(undefined1 *)(local_8 + 0x145) = 0;
  local_4c._4_4_ = 0x6afa27;
  puStack_3c = local_58 + 0x54;
  iVar7 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_sz_s_006b04b4);
  fVar10 = in_ST0;
  if (extraout_EDX == 0) {
    unique0x10000bb6 = (double)CONCAT44(iStack_50,local_58._4_4_);
    if (iVar7 == 0) goto LAB_006afa72;
LAB_006afa35:
    local_4c = (double)CONCAT44(0x6afa42,(uint)local_4c);
    local_4c._0_4_ = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_sz_t_006b04c4);
    iStack_50 = 0x6afa4e;
    fVar10 = in_ST1;
    in_ST1 = in_ST2;
    in_ST2 = in_ST3;
    in_ST3 = in_ST4;
    in_ST4 = in_ST5;
    in_ST5 = in_ST6;
    in_ST6 = in_ST7;
    local_4c._4_4_ = extraout_EDX_00;
    FUN_006dd1dc(PTR_DAT_006cc7a8);
    unique0x0000aa00 = (double)in_ST0;
    local_58._0_4_ = 0x6afa5f;
    in_ST7 = in_ST6;
    uVar5 = FUN_006cc9f0(PTR_DAT_006cc700);
    if (extraout_EDX_01 == local_4c._4_4_) {
      if ((uint)local_4c <= uVar5) goto LAB_006afa72;
    }
    else if (local_4c._4_4_ <= extraout_EDX_01) goto LAB_006afa72;
    uVar9 = 1;
  }
  else {
    if (0 < extraout_EDX) goto LAB_006afa35;
LAB_006afa72:
    uVar9 = 0;
  }
  *(undefined1 *)(local_8 + 0x144) = uVar9;
  local_4c = (double)CONCAT44(0x6afa8e,(uint)local_4c);
  uVar6 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_tree_lv_006b04d4);
  *(undefined4 *)(local_8 + 0x130) = uVar6;
  local_4c = (double)CONCAT44(0x6afaa4,(uint)local_4c);
  uVar6 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_piece_006b04e8);
  *(undefined4 *)(local_8 + 0x134) = uVar6;
  local_4c = (double)CONCAT44(0x6afaba,(uint)local_4c);
  uVar6 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_power_006b04f8);
  *(undefined4 *)(local_8 + 0x138) = uVar6;
  local_4c = (double)CONCAT44(0x6afad0,(uint)local_4c);
  uVar6 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_feather_006b0508);
  *(undefined4 *)(local_8 + 0x13c) = uVar6;
  local_4c = (double)CONCAT44(0x6afae6,(uint)local_4c);
  iVar7 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,&DAT_006b051c);
  if ((extraout_EDX_02 == 0) && (iVar7 == 0)) {
    local_4c = (double)CONCAT44(0x6afaf8,(uint)local_4c);
    FUN_006b25e4(local_8);
    local_4c = (double)CONCAT44(0x6afb00,(uint)local_4c);
    FUN_006af940(local_8);
    local_4c = (double)CONCAT44(0x6afb05,(uint)local_4c);
    FUN_00404cfc();
    *in_FS_OFFSET = (int)puStack_38;
LAB_006b0318:
    puVar1 = puStack_24;
    *in_FS_OFFSET = (int)puStack_2c;
    puStack_24 = &LAB_006b043b;
    puStack_28 = (undefined1 *)0x6b0330;
    FUN_00407300(&local_cc,puStack_2c,puVar1);
    puStack_28 = (undefined1 *)0x6b033b;
    FUN_004052dc(&local_c8);
    puStack_28 = (undefined1 *)0x6b0351;
    FUN_00405f54(&local_c4,PTR_DAT_005e53f8,2);
    puStack_28 = (undefined1 *)0x6b0361;
    FUN_00405a00(&local_bc,2);
    puStack_28 = (undefined1 *)0x6b0377;
    FUN_00405f54(&local_b4,PTR_DAT_005e53f8,3);
    puStack_28 = (undefined1 *)0x6b0382;
    FUN_004052dc(&local_a8);
    puStack_28 = (undefined1 *)0x6b038d;
    FUN_004059e8(&local_a4);
    puStack_28 = (undefined1 *)0x6b0398;
    FUN_00407300(&local_a0);
    puStack_28 = (undefined1 *)0x6b03a3;
    FUN_004052dc(&local_9c);
    puStack_28 = (undefined1 *)0x6b03ae;
    FUN_004059e8(&local_98);
    puStack_28 = (undefined1 *)0x6b03b9;
    FUN_00407300(&local_94);
    puStack_28 = (undefined1 *)0x6b03c4;
    FUN_004052dc(&local_90);
    puStack_28 = (undefined1 *)0x6b03cf;
    FUN_004059e8(&local_8c);
    puStack_28 = (undefined1 *)0x6b03d7;
    FUN_004052dc(&local_78);
    puStack_28 = (undefined1 *)0x6b03ea;
    FUN_00405f54(&local_74,PTR_DAT_005e53f8,3);
    puStack_28 = (undefined1 *)0x6b03f2;
    FUN_004059e8(&local_68);
    puStack_28 = (undefined1 *)0x6b0405;
    FUN_00405f54(&local_64,PTR_DAT_005e53f8,2);
    puStack_28 = (undefined1 *)0x6b0412;
    FUN_00405a00(&local_5c,2);
    puStack_28 = (undefined1 *)0x6b0420;
    FUN_00405f08(local_58 + 4,PTR_DAT_006cc510);
    puStack_28 = (undefined1 *)0x6b0428;
    FUN_00407300(local_58 + 0x48);
    puStack_28 = (undefined1 *)0x6b0430;
    FUN_004052dc(&local_c);
    return;
  }
  local_4c = (double)CONCAT44(0x6afb25,(uint)local_4c);
  FUN_00406b60(local_8 + 300,PTR_DAT_00699bd4);
  local_4c = (double)CONCAT44(0x6afb32,(uint)local_4c);
  iVar7 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_list_006b0528);
  local_4c = (double)CONCAT44(*(undefined4 *)(iVar7 + 8),0x6afb4e);
  FUN_00406a34(local_8 + 300,PTR_DAT_00699bd4,1);
  *(undefined4 *)(local_8 + 0x140) = 0;
  local_4c = (double)CONCAT44(0x6afb69,(uint)local_4c);
  iVar7 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_list_006b0528);
  if (-1 < (int)(*(undefined1 **)(iVar7 + 8) + -1)) {
    iVar8 = 0;
    local_1c = *(undefined1 **)(iVar7 + 8);
    do {
      *(char *)(*(int *)(local_8 + 300) + iVar8 * 0x28) = (char)iVar8;
      local_4c = (double)CONCAT44(0x6afb97,(uint)local_4c);
      uVar6 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_list_006b0528);
      local_4c = (double)CONCAT44(0x6afba1,(uint)local_4c);
      FUN_005ecadc(uVar6,iVar8,&local_60);
      local_4c = (double)CONCAT44(0x6afbae,(uint)local_4c);
      uVar9 = (**(code **)(*local_60 + 0x34))(local_60,&DAT_006b0538);
      *(undefined1 *)(*(int *)(local_8 + 300) + 1 + iVar8 * 0x28) = uVar9;
      local_4c = (double)CONCAT44(0x6afbc8,(uint)local_4c);
      uVar6 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_list_006b0528);
      local_4c = (double)CONCAT44(0x6afbd2,(uint)local_4c);
      FUN_005ecadc(uVar6,iVar8,&local_64);
      local_4c = (double)CONCAT44(0x6afbdf,(uint)local_4c);
      uVar6 = (**(code **)(*local_64 + 0x34))(local_64,&PTR_LAB_006b0544);
      *(undefined4 *)(*(int *)(local_8 + 300) + 4 + iVar8 * 0x28) = uVar6;
      local_4c = (double)CONCAT44(0x6afbf9,(uint)local_4c);
      uVar6 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_list_006b0528);
      local_4c = (double)CONCAT44(0x6afc03,(uint)local_4c);
      FUN_005ecadc(uVar6,iVar8,&local_6c);
      local_4c = (double)CONCAT44(0x6afc13,(uint)local_4c);
      (**(code **)(*local_6c + 0x4c))(local_6c,u_name_006b0550,&local_68);
      local_4c = (double)CONCAT44(0x6afc28,(uint)local_4c);
      FUN_00405564(*(int *)(local_8 + 300) + 8 + iVar8 * 0x28,local_68);
      local_4c = (double)CONCAT44(0x6afc35,(uint)local_4c);
      uVar6 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_list_006b0528);
      local_4c = (double)CONCAT44(0x6afc3f,(uint)local_4c);
      FUN_005ecadc(uVar6,iVar8,&local_70);
      local_4c = (double)CONCAT44(0x6afc4c,(uint)local_4c);
      uVar6 = (**(code **)(*local_70 + 0x34))(local_70,u_status_006b0560);
      *(undefined4 *)(*(int *)(local_8 + 300) + 0x14 + iVar8 * 0x28) = uVar6;
      local_4c = (double)CONCAT44(0x6afc66,(uint)local_4c);
      uVar6 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_list_006b0528);
      local_4c = (double)CONCAT44(0x6afc70,(uint)local_4c);
      FUN_005ecadc(uVar6,iVar8,&local_74);
      local_4c = (double)CONCAT44(0x6afc7d,(uint)local_4c);
      iVar7 = (**(code **)(*local_74 + 0x34))(local_74,u_rank_006b0574);
      if (iVar7 == 1) {
        local_4c = (double)CONCAT44(0x6afca2,(uint)local_4c);
        FUN_00405330(*(int *)(local_8 + 300) + 0x10 + iVar8 * 0x28,&DAT_006b0588);
      }
      else if (iVar7 == 2) {
        local_4c = (double)CONCAT44(0x6afcbb,(uint)local_4c);
        FUN_00405330(*(int *)(local_8 + 300) + 0x10 + iVar8 * 0x28,&DAT_006b0594);
      }
      else if (iVar7 == 3) {
        local_4c = (double)CONCAT44(0x6afcd4,(uint)local_4c);
        FUN_00405330(*(int *)(local_8 + 300) + 0x10 + iVar8 * 0x28,&DAT_006b05a0);
      }
      else if (iVar7 == 4) {
        local_4c = (double)CONCAT44(0x6afced,(uint)local_4c);
        FUN_00405330(*(int *)(local_8 + 300) + 0x10 + iVar8 * 0x28,&DAT_006b05ac);
      }
      local_88 = *(undefined4 *)(*(int *)(local_8 + 300) + 0x10 + iVar8 * 0x28);
      local_84 = 0xb;
      local_80 = *(undefined4 *)(*(int *)(local_8 + 300) + 4 + iVar8 * 0x28);
      local_7c = 0;
      local_4c = (double)CONCAT44(&local_78,0x6afd31);
      FUN_0040e878(&DAT_006b05b8,&local_88,1);
      local_4c = (double)CONCAT44(0x6afd46,(uint)local_4c);
      FUN_00405330(*(int *)(local_8 + 300) + 0xc + iVar8 * 0x28,local_78);
      local_4c = (double)CONCAT44(0x6afd5f,(uint)local_4c);
      FUN_0040d0a8(*(undefined1 *)(*(int *)(local_8 + 300) + 1 + iVar8 * 0x28),&local_90);
      local_4c = (double)CONCAT44(0x6afd6f,(uint)local_4c);
      FUN_004055a4(&local_90,s__sale_type_006b05cc);
      local_4c = (double)CONCAT44(0x6afd80,(uint)local_4c);
      FUN_00405b74(&local_8c,local_90);
      local_4c = (double)CONCAT44(0x6afd92,(uint)local_4c);
      uVar6 = (**(code **)(**(int **)PTR_DAT_00787528 + 0x34))(*(int **)PTR_DAT_00787528,local_8c);
      *(undefined4 *)(*(int *)(local_8 + 300) + 0x18 + iVar8 * 0x28) = uVar6;
      iVar7 = *(int *)(*(int *)(local_8 + 300) + 0x14 + iVar8 * 0x28);
      if (iVar7 == 1) {
        local_4c = (double)CONCAT44(0x6afdc8,(uint)local_4c);
        uVar6 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_list_006b0528);
        local_4c = (double)CONCAT44(0x6afdd5,(uint)local_4c);
        FUN_005ecadc(uVar6,iVar8,&local_94);
        local_4c = (double)CONCAT44(0x6afde5,(uint)local_4c);
        uVar6 = (**(code **)(*local_94 + 0x34))(local_94,u_work_t_006b05dc);
        local_4c = (double)CONCAT44(extraout_EDX_03,uVar6);
        iStack_50 = 0x6afdf1;
        FUN_006cdb5c(PTR_DAT_006cc700);
        local_4c = (double)fVar10;
        iStack_50 = 0;
        local_58._4_4_ = 2;
        local_58._0_4_ = 0x6afe01;
        fVar15 = in_ST7;
        FUN_004ad71c();
        *(double *)(*(int *)(local_8 + 300) + 0x20 + iVar8 * 0x28) = (double)in_ST1;
        local_4c = (double)CONCAT44(0x6afe17,(uint)local_4c);
        fVar16 = fVar15;
        cVar2 = FUN_006b3fb0(local_8);
        fVar10 = in_ST2;
        in_ST1 = in_ST3;
        fVar11 = in_ST4;
        fVar12 = in_ST5;
        fVar13 = in_ST6;
        fVar14 = in_ST7;
        if (cVar2 != '\0') {
          local_4c = (double)CONCAT44(*(undefined4 *)(*(int *)(local_8 + 300) + 0x24 + iVar8 * 0x28)
                                      ,*(undefined4 *)
                                        (*(int *)(local_8 + 300) + 0x20 + iVar8 * 0x28));
          iStack_50 = 0x6afe44;
          FUN_0040d0a8(*(undefined4 *)(local_8 + 0xe4),&local_9c);
          iStack_50 = 0x6afe54;
          FUN_004055a4(&local_9c,s__flybird_idle_006b05f4);
          iStack_50 = 0x6afe65;
          FUN_00405b74(&local_98,local_9c);
          iStack_50 = 0x6afe77;
          iVar7 = (**(code **)(**(int **)PTR_DAT_00787608 + 0x34))
                            (*(int **)PTR_DAT_00787608,local_98);
          local_58._4_4_ = -iVar7;
          iStack_50 = -(extraout_EDX_04 + (uint)(iVar7 != 0));
          local_58._0_4_ = 0x6afe85;
          fVar10 = in_ST3;
          in_ST1 = in_ST4;
          FUN_004ad774();
          *(double *)(*(int *)(local_8 + 300) + 0x20 + iVar8 * 0x28) = (double)in_ST2;
          fVar11 = in_ST5;
          fVar12 = in_ST6;
          fVar13 = in_ST7;
          fVar14 = fVar15;
          fVar15 = fVar16;
        }
      }
      else {
        fVar11 = in_ST2;
        fVar12 = in_ST3;
        fVar13 = in_ST4;
        fVar14 = in_ST5;
        fVar15 = in_ST6;
        fVar16 = in_ST7;
        if (iVar7 == 2) {
          local_4c = (double)CONCAT44(0x6afea2,(uint)local_4c);
          uVar6 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_list_006b0528);
          local_4c = (double)CONCAT44(0x6afeaf,(uint)local_4c);
          FUN_005ecadc(uVar6,iVar8,&local_a0);
          local_4c = (double)CONCAT44(0x6afebf,(uint)local_4c);
          uVar6 = (**(code **)(*local_a0 + 0x34))(local_a0,u_work_t_006b05dc);
          local_4c = (double)CONCAT44(extraout_EDX_05,uVar6);
          iStack_50 = 0x6afecb;
          FUN_006cdb5c(PTR_DAT_006cc700);
          local_4c = (double)fVar10;
          iStack_50 = 0;
          local_58._4_4_ = 4;
          local_58._0_4_ = 0x6afedb;
          fVar14 = in_ST7;
          FUN_004ad71c();
          *(double *)(*(int *)(local_8 + 300) + 0x20 + iVar8 * 0x28) = (double)in_ST1;
          local_4c = (double)CONCAT44(0x6afef3,(uint)local_4c);
          fVar15 = fVar14;
          FUN_006dd1dc(PTR_DAT_006cc7a8);
          fVar10 = in_ST3;
          in_ST1 = in_ST4;
          fVar11 = in_ST5;
          fVar12 = in_ST6;
          fVar13 = in_ST7;
          fVar16 = fVar15;
          unique0x10000bbe = (double)CONCAT44(iStack_50,local_58._4_4_);
          if (in_ST2 < (float10)*(double *)(*(int *)(local_8 + 300) + 0x20 + iVar8 * 0x28)) {
            *(int *)(local_8 + 0x140) = *(int *)(local_8 + 0x140) + 1;
            unique0x10000bc6 = (double)CONCAT44(iStack_50,local_58._4_4_);
          }
        }
      }
      iVar8 = iVar8 + 1;
      local_1c = local_1c + -1;
      in_ST2 = fVar11;
      in_ST3 = fVar12;
      in_ST4 = fVar13;
      in_ST5 = fVar14;
      in_ST6 = fVar15;
      in_ST7 = fVar16;
    } while (local_1c != (undefined1 *)0x0);
  }
  if ((*(char *)(local_8 + 0xf8) != '\0') || (*(char *)(DAT_0078d9f8 + 0x129) == '\0'))
  goto LAB_006b02d9;
  uVar5 = 1;
  local_4c = (double)CONCAT44(local_58 + 0x54,&LAB_006b02c1);
  iStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_50;
  local_58._4_4_ = 0x6aff5a;
  cVar2 = FUN_006b3fb0(local_8);
  if (cVar2 != '\0') {
    local_58._4_4_ = 0;
    local_5c = 0x6aff78;
    local_58._0_4_ = uVar5;
    FUN_0040d0a8(*(undefined4 *)(local_8 + 0xe4),&local_a8);
    local_5c = 0x6aff88;
    FUN_004055a4(&local_a8,s__help_flybird_006b060c);
    local_5c = 0x6aff99;
    FUN_00405b74(&local_a4,local_a8);
    local_5c = 0x6affab;
    local_60 = (int *)(**(code **)(**(int **)PTR_DAT_00787608 + 0x34))
                                (*(int **)PTR_DAT_00787608,local_a4);
    local_64 = (int *)0x6affb2;
    local_5c = extraout_EDX_06;
    uVar5 = FUN_0043db58();
  }
  local_58._4_4_ = 0x6affc8;
  (**(code **)(*unaff_EBX + 0x24))(unaff_EBX,u_fbird_006b0620,&local_ac);
  local_58._4_4_ = 0x6affd8;
  iVar7 = (**(code **)(*local_ac + 0x34))(local_ac,&DAT_006b0538);
  if (extraout_EDX_07 == 0) {
    if (iVar7 != 0) {
LAB_006affee:
      local_58._4_4_ = 0x6afffc;
      iVar7 = FUN_00406858(*(undefined4 *)(local_8 + 300));
      local_58._4_4_ = iVar7 + 1;
      local_58._0_4_ = 0x6b001a;
      FUN_00406a34(local_8 + 300,PTR_DAT_00699bd4,1);
      *(char *)(*(int *)(local_8 + 300) + iVar7 * 0x28) = (char)iVar7;
      local_58._4_4_ = 0x6b003f;
      (**(code **)(*unaff_EBX + 0x24))(unaff_EBX,u_fbird_006b0620,&local_b0);
      local_58._4_4_ = 0x6b004f;
      uVar9 = (**(code **)(*local_b0 + 0x34))(local_b0,&DAT_006b0538);
      *(undefined1 *)(*(int *)(local_8 + 300) + 1 + iVar7 * 0x28) = uVar9;
      local_58._4_4_ = &DAT_006b006f;
      (**(code **)(*unaff_EBX + 0x24))(unaff_EBX,u_fbird_006b0620,&local_b4);
      local_58._4_4_ = 0x6b007f;
      uVar6 = (**(code **)(*local_b4 + 0x34))(local_b4,&PTR_LAB_006b0544);
      *(undefined4 *)(*(int *)(local_8 + 300) + 4 + iVar7 * 0x28) = uVar6;
      local_58._4_4_ = 0x6b009f;
      (**(code **)(*unaff_EBX + 0x24))(unaff_EBX,u_fbird_006b0620,&piStack_c0);
      local_58._4_4_ = 0x6b00b5;
      (**(code **)(*piStack_c0 + 0x4c))(piStack_c0,&DAT_006b0538,&local_bc);
      local_58._4_4_ = 0x6b00c5;
      FUN_00405ba0(&local_bc,u__name_006b0630);
      local_58._4_4_ = 0x6b00dd;
      (**(code **)(**(int **)PTR_DAT_00787528 + 0x4c))
                (*(int **)PTR_DAT_00787528,local_bc,&uStack_b8);
      local_58._4_4_ = 0x6b00f5;
      FUN_00405564(*(int *)(local_8 + 300) + 8 + iVar7 * 0x28,uStack_b8);
      *(undefined4 *)(*(int *)(local_8 + 300) + 0x14 + iVar7 * 0x28) = 3;
      local_58._4_4_ = 0x6b0119;
      (**(code **)(*unaff_EBX + 0x24))(unaff_EBX,u_fbird_006b0620,&local_c4);
      local_58._4_4_ = 0x6b0129;
      iVar8 = (**(code **)(*local_c4 + 0x34))(local_c4,u_rank_006b0574);
      if (iVar8 == 1) {
        local_58._4_4_ = 0x6b014e;
        FUN_00405330(*(int *)(local_8 + 300) + 0x10 + iVar7 * 0x28,&DAT_006b0588);
      }
      else if (iVar8 == 2) {
        local_58._4_4_ = 0x6b0167;
        FUN_00405330(*(int *)(local_8 + 300) + 0x10 + iVar7 * 0x28,&DAT_006b0594);
      }
      else if (iVar8 == 3) {
        local_58._4_4_ = 0x6b0180;
        FUN_00405330(*(int *)(local_8 + 300) + 0x10 + iVar7 * 0x28,&DAT_006b05a0);
      }
      else if (iVar8 == 4) {
        local_58._4_4_ = 0x6b0199;
        FUN_00405330(*(int *)(local_8 + 300) + 0x10 + iVar7 * 0x28,&DAT_006b05ac);
      }
      local_58._4_4_ = &local_c8;
      local_88 = *(undefined4 *)(*(int *)(local_8 + 300) + 0x10 + iVar7 * 0x28);
      local_84 = 0xb;
      local_80 = *(undefined4 *)(*(int *)(local_8 + 300) + 4 + iVar7 * 0x28);
      local_7c = 0;
      local_58._0_4_ = 0x6b01e0;
      FUN_0040e878(&DAT_006b05b8,&local_88,1);
      local_58._4_4_ = 0x6b01f8;
      FUN_00405330(*(int *)(local_8 + 300) + 0xc + iVar7 * 0x28,local_c8);
      local_58._4_4_ = 0x6b0205;
      local_58._0_4_ = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_ftime_006b0640);
      local_5c = 0x6b0211;
      FUN_006cdb5c(PTR_DAT_006cc700);
      local_58 = (undefined1  [8])(double)fVar10;
      local_5c = 0;
      local_60 = (int *)&DAT_00000004;
      local_64 = (int *)0x6b0221;
      FUN_004ad71c();
      *(double *)(*(int *)(local_8 + 300) + 0x20 + iVar7 * 0x28) = (double)in_ST1;
    }
  }
  else if (0 < extraout_EDX_07) goto LAB_006affee;
  local_58._4_4_ = 0x6b0243;
  cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoCallFlyHelp_006b0650);
  if (cVar2 != '\0') {
    local_58._4_4_ = 0x6b0254;
    local_58._0_4_ = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_flimit_006b0674);
    local_58._4_4_ = extraout_EDX_08;
    if ((int)uVar5 >> 0x1f == extraout_EDX_08) {
      if ((uint)local_58._0_4_ < uVar5) {
LAB_006b026d:
        local_58._4_4_ = 0x6b0280;
        (**(code **)(*unaff_EBX + 0x24))(unaff_EBX,u_fbird_006b0620,&local_cc);
        local_58._4_4_ = 0x6b0290;
        iVar7 = (**(code **)(*local_cc + 0x34))(local_cc,&DAT_006b0538);
        if ((extraout_EDX_09 == 0) && (iVar7 == 0)) {
          local_58._4_4_ = 0x6b02a8;
          iVar7 = FUN_00406858(*(undefined4 *)(local_8 + 0xf4));
          if (0 < iVar7) {
            local_58._4_4_ = 0x6b02b4;
            bVar3 = FUN_006b0684(local_8);
          }
        }
      }
    }
    else if (extraout_EDX_08 < (int)uVar5 >> 0x1f) goto LAB_006b026d;
  }
  uVar6 = local_4c._4_4_;
  *in_FS_OFFSET = iStack_50;
  local_4c = (double)CONCAT44(0x6b02d3,(uint)local_4c);
  bVar4 = FUN_006b26fc(local_8,iStack_50,uVar6);
  bVar3 = bVar4 | bVar3;
LAB_006b02d9:
  if (bVar3 != 0) {
    local_4c = (double)CONCAT44(0x6b02e7,(uint)local_4c);
    FUN_006af940(local_8);
  }
  puVar1 = puStack_3c;
  *in_FS_OFFSET = local_44;
  puStack_3c = (undefined1 *)0x6b0304;
  local_40 = (undefined1 *)0x6b02fc;
  FUN_0069f1b8(local_8,local_44,puVar1);
  return;
}

