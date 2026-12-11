// rea decompile_all
// name: FUN_0071a284
// address: 0x71a284
// body: available
// range: 0x71a284-0x71b09a inclusive
// range: 0x71b0c4-0x71b1b7 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x71a2b2 (push 0x71b1b8 followed by fs-segment stack chaining); handler 0x71b1b8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x71a2c4 (push 0x71b0ba followed by fs-segment stack chaining); handler 0x71b0ba lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x71a2f5 (push 0x71b09b followed by fs-segment stack chaining); handler 0x71b09b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0071a284(int param_1)

{
  int *piVar1;
  char cVar2;
  byte bVar3;
  byte bVar4;
  undefined4 uVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  undefined1 *puVar9;
  int iVar10;
  undefined2 extraout_var;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  int extraout_EDX_02;
  int extraout_EDX_03;
  int extraout_EDX_04;
  int extraout_EDX_05;
  undefined4 extraout_EDX_06;
  int extraout_EDX_07;
  int extraout_EDX_08;
  undefined4 extraout_EDX_09;
  int extraout_EDX_10;
  undefined4 extraout_EDX_11;
  int *unaff_EBX;
  int *in_FS_OFFSET;
  undefined1 uVar11;
  bool bVar12;
  float10 in_ST0;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  float10 fVar13;
  float10 fVar14;
  float10 in_ST7;
  int *local_154;
  int *local_150;
  int *local_14c;
  int *local_148;
  int *local_144;
  int *local_140;
  int *local_13c;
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
  int local_110;
  float10 local_10c;
  undefined4 local_100;
  undefined1 local_fc;
  undefined4 local_f8;
  undefined1 local_f4;
  float10 *local_f0;
  undefined1 local_ec;
  undefined4 local_e8;
  undefined1 local_e4;
  undefined4 local_e0;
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
  undefined4 local_b4;
  undefined4 local_b0;
  int local_ac;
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
  undefined1 local_7c [8];
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 uStack_58;
  undefined1 *puStack_54;
  int iStack_50;
  undefined8 uStack_4c;
  undefined8 uStack_44;
  int iStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  int iStack_30;
  undefined1 *local_2c;
  undefined1 *local_28;
  int local_24;
  undefined1 *local_20;
  undefined1 *local_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  iVar10 = 0x2a;
  do {
    iVar10 = iVar10 + -1;
  } while (iVar10 != 0);
  local_1c = (undefined1 *)0x71a2a7;
  local_8 = param_1;
  FUN_00405e38(local_7c,PTR_DAT_006cc4e0);
  local_20 = &LAB_0071b1b8;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_24;
  local_2c = &LAB_0071b0ba;
  iStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_30;
  if (*(char *)(local_8 + 0x268) != '\0') {
    *in_FS_OFFSET = iStack_30;
    local_28 = local_7c + 0x78;
    goto LAB_0071b0c4;
  }
  *(undefined1 *)(local_8 + 0x268) = 1;
  uVar11 = 1;
  puStack_38 = &LAB_0071b09b;
  iStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_3c;
  local_74 = 0;
  local_70 = 0;
  local_6c = *(undefined4 *)(local_8 + 0x28);
  local_68 = *(undefined4 *)(local_8 + 0x2c);
  uStack_44 = (double)CONCAT44(0x71a32b,(uint)uStack_44);
  puStack_34 = local_7c + 0x78;
  local_28 = local_7c + 0x78;
  local_1c = local_7c + 0x78;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCXTHome_0071b214,
               s_http___nc_qzone_qq_com_cgi_bin_c_0071b1d4);
  uStack_44 = (double)CONCAT44(1,&local_c);
  uStack_4c = (double)CONCAT44(0x71a340,(undefined4)uStack_4c);
  FUN_006ebda4(local_8,CONCAT22(extraout_var,0xb0),local_7c);
  uStack_4c = (double)CONCAT44(0x71a34b,(undefined4)uStack_4c);
  FUN_00405b74(&local_80,local_c);
  uStack_4c = (double)CONCAT44(0x71a356,(undefined4)uStack_4c);
  FUN_005e5b04(local_80,local_7c + 0x6c);
  uStack_4c = (double)CONCAT44(0x71a366,(undefined4)uStack_4c);
  (**(code **)(*unaff_EBX + 0x4c))(unaff_EBX,u_ecode_0071b224,&local_84);
  uStack_4c = (double)CONCAT44(0x71a373,(undefined4)uStack_4c);
  FUN_00405cb0(local_84,&DAT_0071b234);
  if (!(bool)uVar11) goto LAB_0071b083;
  uStack_4c = (double)CONCAT44(0x71a386,(undefined4)uStack_4c);
  uVar5 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_level_0071b23c);
  *(undefined4 *)(local_8 + 0x25c) = uVar5;
  uStack_4c = (double)CONCAT44(0x71a39e,(undefined4)uStack_4c);
  FUN_0040d0a8(uVar5,&local_90);
  uStack_4c = (double)CONCAT44(0x71a3af,(undefined4)uStack_4c);
  FUN_00405b74(&local_8c,local_90);
  uStack_4c = (double)CONCAT44(0x71a3c7,(undefined4)uStack_4c);
  (**(code **)(**(int **)PTR_DAT_00786460 + 0x24))(*(int **)PTR_DAT_00786460,local_8c,&local_88);
  uStack_4c = (double)CONCAT44(0x71a3d7,(undefined4)uStack_4c);
  iVar10 = (**(code **)(*local_88 + 0x34))(local_88,u_friendTimes_0071b24c);
  uStack_4c = (double)CONCAT44(0x71a3e6,(undefined4)uStack_4c);
  iVar6 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_buyFriendTimes_0071b268);
  *(int *)(local_8 + 0x278) = iVar10 - iVar6;
  uStack_4c = (double)CONCAT44(0x71a405,(undefined4)uStack_4c);
  FUN_0040d0a8(*(undefined4 *)(local_8 + 0x25c),&local_9c);
  uStack_4c = (double)CONCAT44(0x71a416,(undefined4)uStack_4c);
  FUN_00405b74(&local_98,local_9c);
  uStack_4c = (double)CONCAT44(0x71a42e,(undefined4)uStack_4c);
  (**(code **)(**(int **)PTR_DAT_00786460 + 0x24))(*(int **)PTR_DAT_00786460,local_98,&local_94);
  uStack_4c = (double)CONCAT44(0x71a43e,(undefined4)uStack_4c);
  iVar10 = (**(code **)(*local_94 + 0x34))(local_94,u_strangerTimes_0071b28c);
  uStack_4c = (double)CONCAT44(0x71a44d,(undefined4)uStack_4c);
  iVar6 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_buyStrangerTimes_0071b2ac);
  *(int *)(local_8 + 0x27c) = iVar10 - iVar6;
  uStack_4c = (double)CONCAT44(0x71a465,(undefined4)uStack_4c);
  uVar5 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,&DAT_0071b2d4);
  *(undefined4 *)(local_8 + 0x260) = uVar5;
  uStack_4c = (double)CONCAT44(0x71a482,(undefined4)uStack_4c);
  FUN_0040d0a8(*(undefined4 *)(local_8 + 0x25c),&local_a8);
  uStack_4c = (double)CONCAT44(0x71a493,(undefined4)uStack_4c);
  FUN_00405b74(&local_a4,local_a8);
  uStack_4c = (double)CONCAT44(0x71a4ab,(undefined4)uStack_4c);
  (**(code **)(**(int **)PTR_DAT_00786460 + 0x24))(*(int **)PTR_DAT_00786460,local_a4,&local_a0);
  uStack_4c = (double)CONCAT44(0x71a4bb,(undefined4)uStack_4c);
  iVar10 = (**(code **)(*local_a0 + 0x34))(local_a0,u_coupon_0071b2e0);
  *(int *)(local_8 + 0x264) = iVar10;
  if (iVar10 <= *(int *)(local_8 + 0x260)) {
    uStack_4c = (double)CONCAT44(0x71a4e6,(undefined4)uStack_4c);
    FUN_0040d0a8(*(int *)(local_8 + 0x25c) + 1,&local_b4);
    uStack_4c = (double)CONCAT44(0x71a4f7,(undefined4)uStack_4c);
    FUN_00405b74(&local_b0,local_b4);
    uStack_4c = (double)CONCAT44(0x71a50f,(undefined4)uStack_4c);
    (**(code **)(**(int **)PTR_DAT_00786460 + 0x24))(*(int **)PTR_DAT_00786460,local_b0,&local_ac);
    if (local_ac != 0) {
      uStack_4c = (double)CONCAT44(0x71a520,(undefined4)uStack_4c);
      FUN_0071d510(local_8);
    }
  }
  uStack_4c = (double)CONCAT44(0x71a533,(undefined4)uStack_4c);
  iVar10 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_shelf_0071b2f4);
  uStack_4c = (double)CONCAT44(*(undefined4 *)(iVar10 + 8),0x71a54f);
  FUN_00406a34(local_8 + 600,PTR_DAT_006eb734,1);
  uStack_4c = (double)CONCAT44(0x71a55f,(undefined4)uStack_4c);
  iVar10 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_shelf_0071b2f4);
  if (-1 < (int)(*(undefined1 **)(iVar10 + 8) + -1)) {
    iVar6 = 0;
    local_28 = *(undefined1 **)(iVar10 + 8);
    do {
      *(int *)(*(int *)(local_8 + 600) + iVar6 * 0x68) = iVar6;
      uStack_4c = (double)CONCAT44(0x71a58d,(undefined4)uStack_4c);
      uVar5 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_shelf_0071b2f4);
      uStack_4c = (double)CONCAT44(0x71a59a,(undefined4)uStack_4c);
      FUN_005ecadc(uVar5,iVar6,&local_b8);
      uStack_4c = (double)CONCAT44(0x71a5aa,(undefined4)uStack_4c);
      uVar5 = (**(code **)(*local_b8 + 0x34))(local_b8,u_status_0071b304);
      *(undefined4 *)(*(int *)(local_8 + 600) + 0xc + iVar6 * 0x68) = uVar5;
      uStack_4c = (double)CONCAT44(0x71a5c4,(undefined4)uStack_4c);
      uVar5 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_shelf_0071b2f4);
      uStack_4c = (double)CONCAT44(0x71a5d1,(undefined4)uStack_4c);
      FUN_005ecadc(uVar5,iVar6,&local_bc);
      uStack_4c = (double)CONCAT44(0x71a5e1,(undefined4)uStack_4c);
      uVar5 = (**(code **)(*local_bc + 0x34))(local_bc,u_level_0071b23c);
      *(undefined4 *)(*(int *)(local_8 + 600) + 8 + iVar6 * 0x68) = uVar5;
      *(int *)(*(int *)(local_8 + 600) + 4 + iVar6 * 0x68) =
           *(int *)(*(int *)(local_8 + 600) + 8 + iVar6 * 0x68) * 0x96;
      uStack_4c = (double)CONCAT44(0x71a61c,(undefined4)uStack_4c);
      uVar5 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_shelf_0071b2f4);
      uStack_4c = (double)CONCAT44(0x71a629,(undefined4)uStack_4c);
      FUN_005ecadc(uVar5,iVar6,&local_c0);
      uStack_4c = (double)CONCAT44(0x71a639,(undefined4)uStack_4c);
      uVar5 = (**(code **)(*local_c0 + 0x34))(local_c0,u_quality_0071b318);
      *(undefined4 *)(*(int *)(local_8 + 600) + 0x2c + iVar6 * 0x68) = uVar5;
      *(undefined4 *)(*(int *)(local_8 + 600) + 0x28 + iVar6 * 0x68) = 0x28;
      if (0 < *(int *)(*(int *)(local_8 + 600) + 8 + iVar6 * 0x68)) {
        piVar1 = (int *)(*(int *)(local_8 + 600) + 0x28 + iVar6 * 0x68);
        *piVar1 = *piVar1 + (((*(int *)(*(int *)(local_8 + 600) + 8 + iVar6 * 0x68) + -1) / 3 + 1) *
                            200) / 100;
      }
      iVar10 = 0x7080;
      if (1 < *(int *)(*(int *)(local_8 + 600) + 8 + iVar6 * 0x68)) {
        iVar10 = 0x7080 - (((*(int *)(*(int *)(local_8 + 600) + 8 + iVar6 * 0x68) + -2) / 3 + 1) *
                          0x7080) / 100;
      }
      local_1c = (undefined1 *)
                 (0x7080 - ((*(int *)(*(int *)(local_8 + 600) + 8 + iVar6 * 0x68) / 3) * 0x7080) /
                           100);
      uStack_4c = (double)CONCAT44(0x71a720,(undefined4)uStack_4c);
      uVar5 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_shelf_0071b2f4);
      uStack_4c = (double)CONCAT44(0x71a72d,(undefined4)uStack_4c);
      FUN_005ecadc(uVar5,iVar6,&local_c4);
      uStack_4c = (double)CONCAT44(0x71a73d,(undefined4)uStack_4c);
      uVar5 = (**(code **)(*local_c4 + 0x34))(local_c4,u_showTime_0071b32c);
      uStack_4c = (double)CONCAT44(extraout_EDX,uVar5);
      iStack_50 = 0x71a749;
      FUN_006cdb5c(PTR_DAT_006cc700);
      uStack_4c = (double)in_ST0;
      iStack_50 = iVar10 >> 0x1f;
      uStack_58 = 0x71a75b;
      in_ST0 = in_ST7;
      puStack_54 = (undefined1 *)iVar10;
      FUN_004ad774();
      *(double *)(*(int *)(local_8 + 600) + 0x10 + iVar6 * 0x68) = (double)in_ST1;
      uStack_4c = (double)CONCAT44(0x71a776,(undefined4)uStack_4c);
      fVar13 = in_ST7;
      uVar5 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_shelf_0071b2f4);
      uStack_4c = (double)CONCAT44(0x71a783,(undefined4)uStack_4c);
      FUN_005ecadc(uVar5,iVar6,&local_c8);
      uStack_4c = (double)CONCAT44(0x71a793,(undefined4)uStack_4c);
      uVar5 = (**(code **)(*local_c8 + 0x34))(local_c8,u_advsTime_0071b344);
      uStack_4c = (double)CONCAT44(extraout_EDX_00,uVar5);
      iStack_50 = 0x71a79f;
      in_ST1 = in_ST7;
      FUN_006cdb5c(PTR_DAT_006cc700);
      uStack_4c = (double)in_ST2;
      iStack_50 = (int)local_1c >> 0x1f;
      puStack_54 = local_1c;
      uStack_58 = 0x71a7b1;
      in_ST2 = fVar13;
      FUN_004ad774();
      *(double *)(*(int *)(local_8 + 600) + 0x18 + iVar6 * 0x68) = (double)in_ST3;
      uStack_4c = (double)CONCAT44(0x71a7cc,(undefined4)uStack_4c);
      fVar14 = fVar13;
      uVar5 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_shelf_0071b2f4);
      uStack_4c = (double)CONCAT44(0x71a7d9,(undefined4)uStack_4c);
      FUN_005ecadc(uVar5,iVar6,&local_cc);
      uStack_4c = (double)CONCAT44(0x71a7e9,(undefined4)uStack_4c);
      uVar5 = (**(code **)(*local_cc + 0x34))(local_cc,u_advsTime_0071b344);
      uStack_4c = (double)CONCAT44(extraout_EDX_01,uVar5);
      iStack_50 = 0x71a7f5;
      in_ST3 = fVar13;
      FUN_006cdb5c(PTR_DAT_006cc700);
      uStack_4c = (double)in_ST4;
      iStack_50 = 0;
      puStack_54 = (undefined1 *)0x1c20;
      uStack_58 = 0x71a808;
      in_ST4 = fVar14;
      FUN_004ad774();
      *(double *)(*(int *)(local_8 + 600) + 0x20 + iVar6 * 0x68) = (double)in_ST5;
      uStack_4c = (double)CONCAT44(0x71a823,(undefined4)uStack_4c);
      fVar13 = fVar14;
      uVar5 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_shelf_0071b2f4);
      uStack_4c = (double)CONCAT44(0x71a830,(undefined4)uStack_4c);
      FUN_005ecadc(uVar5,iVar6,&local_d0);
      uStack_4c = (double)CONCAT44(0x71a840,(undefined4)uStack_4c);
      uVar5 = (**(code **)(*local_d0 + 0x34))(local_d0,u_saleInfo_saleItemid_0071b35c);
      *(undefined4 *)(*(int *)(local_8 + 600) + 0x38 + iVar6 * 0x68) = uVar5;
      uStack_4c = (double)CONCAT44(0x71a869,(undefined4)uStack_4c);
      uVar5 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,
                           *(undefined4 *)(*(int *)(local_8 + 600) + 0x38 + iVar6 * 0x68));
      *(undefined4 *)(*(int *)(local_8 + 600) + 0x3c + iVar6 * 0x68) = uVar5;
      uStack_4c = (double)CONCAT44(0x71a883,(undefined4)uStack_4c);
      uVar5 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_shelf_0071b2f4);
      uStack_4c = (double)CONCAT44(0x71a890,(undefined4)uStack_4c);
      FUN_005ecadc(uVar5,iVar6,&local_d4);
      uStack_4c = (double)CONCAT44(0x71a8a0,(undefined4)uStack_4c);
      uVar5 = (**(code **)(*local_d4 + 0x34))(local_d4,u_saleInfo_saleItemNum_0071b388);
      *(undefined4 *)(*(int *)(local_8 + 600) + 0x40 + iVar6 * 0x68) = uVar5;
      uStack_4c = (double)CONCAT44(0x71a8ba,(undefined4)uStack_4c);
      uVar5 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_shelf_0071b2f4);
      uStack_4c = (double)CONCAT44(0x71a8c7,(undefined4)uStack_4c);
      FUN_005ecadc(uVar5,iVar6,&local_d8);
      uStack_4c = (double)CONCAT44(0x71a8d7,(undefined4)uStack_4c);
      uVar5 = (**(code **)(*local_d8 + 0x34))(local_d8,u_saleInfo_saleMoneyType_0071b3b8);
      *(undefined4 *)(*(int *)(local_8 + 600) + 0x44 + iVar6 * 0x68) = uVar5;
      iVar10 = *(int *)(*(int *)(local_8 + 600) + 0x44 + iVar6 * 0x68);
      if (iVar10 == 0) {
        uStack_4c = (double)CONCAT44(0x71a914,(undefined4)uStack_4c);
        FUN_00405330(*(int *)(local_8 + 600) + 0x48 + iVar6 * 0x68,&DAT_0071b3f0);
        in_ST5 = fVar14;
      }
      else {
        in_ST5 = fVar14;
        if (iVar10 == 1) {
          uStack_4c = (double)CONCAT44(0x71a92d,(undefined4)uStack_4c);
          FUN_00405330(*(int *)(local_8 + 600) + 0x48 + iVar6 * 0x68,&DAT_0071b400);
          in_ST5 = fVar14;
        }
      }
      uStack_4c = (double)CONCAT44(0x71a93a,(undefined4)uStack_4c);
      uVar5 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_shelf_0071b2f4);
      uStack_4c = (double)CONCAT44(0x71a947,(undefined4)uStack_4c);
      FUN_005ecadc(uVar5,iVar6,&local_dc);
      uStack_4c = (double)CONCAT44(0x71a957,(undefined4)uStack_4c);
      (**(code **)(*local_dc + 0x3c))(local_dc,u_saleInfo_salePerPrice_0071b40c);
      *(double *)(*(int *)(local_8 + 600) + 0x50 + iVar6 * 0x68) = (double)in_ST6;
      in_ST7 = fVar13;
      if (*(int *)(*(int *)(local_8 + 600) + 0x3c + iVar6 * 0x68) == 0) {
        uStack_4c = (double)CONCAT44(0x71aa3f,(undefined4)uStack_4c);
        FUN_004052dc(*(int *)(local_8 + 600) + 0x58 + iVar6 * 0x68);
      }
      else {
        local_100 = *(undefined4 *)(*(int *)(*(int *)(local_8 + 600) + 0x3c + iVar6 * 0x68) + 0x10);
        local_fc = 0xb;
        local_f8 = *(undefined4 *)(*(int *)(local_8 + 600) + 0x40 + iVar6 * 0x68);
        local_f4 = 0;
        local_10c = (float10)*(double *)(*(int *)(local_8 + 600) + 0x50 + iVar6 * 0x68);
        local_f0 = &local_10c;
        local_ec = 3;
        local_e8 = *(undefined4 *)(*(int *)(local_8 + 600) + 0x48 + iVar6 * 0x68);
        local_e4 = 0xb;
        uStack_4c = (double)CONCAT44(&local_e0,0x71aa13);
        FUN_0040e878(&DAT_0071b440,&local_100,3);
        uStack_4c = (double)CONCAT44(0x71aa2b,(undefined4)uStack_4c);
        FUN_00405330(*(int *)(local_8 + 600) + 0x58 + iVar6 * 0x68,local_e0);
      }
      iVar6 = iVar6 + 1;
      local_28 = local_28 + -1;
      in_ST6 = fVar13;
    } while (local_28 != (undefined1 *)0x0);
  }
  uStack_4c = (double)CONCAT44(0x71aa5c,(undefined4)uStack_4c);
  (**(code **)(*unaff_EBX + 0x24))(unaff_EBX,&DAT_0071b45c,&local_110);
  if (local_110 == 0) {
    *(undefined4 *)(local_8 + 0x250) = 0;
    *(undefined4 *)(local_8 + 0x254) = 0;
    uStack_44 = (double)CONCAT44(0x71afb6,(uint)uStack_44);
    puVar9 = (undefined1 *)FUN_00406858(*(undefined4 *)(local_8 + 600));
    if (-1 < (int)(puVar9 + -1)) {
      iVar10 = 0;
      local_28 = puVar9;
      do {
        *(undefined1 *)(*(int *)(local_8 + 600) + 0x30 + iVar10 * 0x68) = 0;
        iVar10 = iVar10 + 1;
        local_28 = local_28 + -1;
      } while (local_28 != (undefined1 *)0x0);
    }
  }
  else {
    uStack_44 = (double)CONCAT44(0x71aa76,(uint)uStack_44);
    uVar5 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,&DAT_0071b45c);
    uStack_44 = (double)CONCAT44(0x71aa83,(uint)uStack_44);
    FUN_005ecadc(uVar5,0,&local_114);
    uStack_44 = (double)CONCAT44(0x71aa93,(uint)uStack_44);
    uVar5 = (**(code **)(*local_114 + 0x34))(local_114,&DAT_0071b468);
    *(undefined4 *)(local_8 + 0x250) = uVar5;
    uStack_44 = (double)CONCAT44(0x71aaa9,(uint)uStack_44);
    uVar5 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,&DAT_0071b45c);
    uStack_44 = (double)CONCAT44(0x71aab9,(uint)uStack_44);
    FUN_005ecadc(uVar5,1,&local_118);
    uStack_44 = (double)CONCAT44(0x71aac9,(uint)uStack_44);
    uVar5 = (**(code **)(*local_118 + 0x34))(local_118,&DAT_0071b468);
    *(undefined4 *)(local_8 + 0x254) = uVar5;
    uStack_44 = (double)CONCAT44(0x71aae3,(uint)uStack_44);
    local_20 = (undefined1 *)FUN_007087d8(local_8,*(undefined4 *)(local_8 + 0x250));
    uStack_44 = (double)CONCAT44(0x71aaf7,(uint)uStack_44);
    local_24 = FUN_007087d8(local_8,*(undefined4 *)(local_8 + 0x254));
    if ((*(char *)(local_8 + 0x140) != '\0') || (*(char *)(local_8 + 0x196) == '\0')) {
      uStack_44 = (double)CONCAT44(0x71ab17,(uint)uStack_44);
      FUN_00404cfc();
      *in_FS_OFFSET = iStack_30;
      goto LAB_0071b0c4;
    }
    uStack_44 = (double)CONCAT44(0x71ab38,(uint)uStack_44);
    cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoSaleNPC_0071b474);
    if (cVar2 != '\0') {
      uStack_44 = (double)CONCAT44(0x71ab54,(uint)uStack_44);
      cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_XTNOFull_0071b490);
      if (cVar2 == '\0') {
        bVar4 = 1;
        uStack_44 = (double)CONCAT44(0x71adb9,(uint)uStack_44);
        iVar10 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,&DAT_0071b45c);
        if (-1 < (int)(*(undefined1 **)(iVar10 + 8) + -1)) {
          iVar6 = 0;
          local_28 = *(undefined1 **)(iVar10 + 8);
          do {
            uStack_44 = (double)CONCAT44(0x71add8,(uint)uStack_44);
            uVar5 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,&DAT_0071b45c);
            uStack_44 = (double)CONCAT44(0x71ade5,(uint)uStack_44);
            FUN_005ecadc(uVar5,iVar6,&local_13c);
            uStack_44 = (double)CONCAT44(0x71adf5,(uint)uStack_44);
            uStack_44._0_4_ = (**(code **)(*local_13c + 0x34))(local_13c,&DAT_0071b4a8);
            uStack_4c = (double)CONCAT44(0x71ae04,(undefined4)uStack_4c);
            uStack_44._4_4_ = extraout_EDX_07;
            uVar5 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,&DAT_0071b45c);
            uStack_4c = (double)CONCAT44(0x71ae11,(undefined4)uStack_4c);
            FUN_005ecadc(uVar5,iVar6,&local_140);
            uStack_4c = (double)CONCAT44(0x71ae21,(undefined4)uStack_4c);
            uVar8 = (**(code **)(*local_140 + 0x34))(local_140,&DAT_0071b4b4);
            if (extraout_EDX_08 == uStack_44._4_4_) {
              if ((uint)uStack_44 <= uVar8) goto LAB_0071aed3;
LAB_0071ae3c:
              uStack_44 = (double)CONCAT44(0x71ae49,(uint)uStack_44);
              uVar5 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,&DAT_0071b45c);
              uStack_44 = (double)CONCAT44(0x71ae56,(uint)uStack_44);
              FUN_005ecadc(uVar5,iVar6,&local_144);
              uStack_44 = (double)CONCAT44(0x71ae66,(uint)uStack_44);
              iVar10 = (**(code **)(*local_144 + 0x34))(local_144,&DAT_0071b4a8);
              uStack_44 = (double)CONCAT44(0x71ae75,(uint)uStack_44);
              uVar5 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,&DAT_0071b45c);
              uStack_44 = (double)CONCAT44(0x71ae82,(uint)uStack_44);
              FUN_005ecadc(uVar5,iVar6,&local_148);
              uStack_44 = (double)CONCAT44(0x71ae92,(uint)uStack_44);
              uStack_44._4_4_ = (**(code **)(*local_148 + 0x34))(local_148,&DAT_0071b4b4);
              uStack_44._4_4_ = iVar10 - uStack_44._4_4_;
              uStack_44._0_4_ = 0x71aea2;
              uVar5 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,&DAT_0071b45c);
              uStack_44._0_4_ = 0x71aeaf;
              FUN_005ecadc(uVar5,iVar6,&local_14c);
              uStack_44 = (double)CONCAT44(uStack_44._4_4_,0x71aebf);
              uVar5 = (**(code **)(*local_14c + 0x34))(local_14c,&DAT_0071b468);
              uStack_44 = (double)CONCAT44(0x71aecb,(uint)uStack_44);
              bVar3 = FUN_00719ed4(local_8,iVar6,uVar5);
              bVar4 = bVar3 & bVar4;
            }
            else {
              if (extraout_EDX_08 < uStack_44._4_4_) goto LAB_0071ae3c;
LAB_0071aed3:
              uStack_44 = (double)CONCAT44(0x71aee0,(uint)uStack_44);
              uVar5 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,&DAT_0071b45c);
              uStack_44 = (double)CONCAT44(0x71aeed,(uint)uStack_44);
              FUN_005ecadc(uVar5,iVar6,&local_150);
              uStack_44 = (double)CONCAT44(0x71aefd,(uint)uStack_44);
              uVar5 = (**(code **)(*local_150 + 0x34))(local_150,&DAT_0071b4a8);
              uStack_44 = (double)CONCAT44(extraout_EDX_09,uVar5);
              uStack_4c = (double)CONCAT44(0x71af0c,(undefined4)uStack_4c);
              uVar5 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,&DAT_0071b45c);
              uStack_4c = (double)CONCAT44(0x71af19,(undefined4)uStack_4c);
              FUN_005ecadc(uVar5,iVar6,&local_154);
              uStack_4c = (double)CONCAT44(0x71af29,(undefined4)uStack_4c);
              iVar10 = (**(code **)(*local_154 + 0x34))(local_154,&DAT_0071b4b4);
              bVar12 = false;
              if (extraout_EDX_10 == uStack_44._4_4_) {
                bVar12 = iVar10 == (uint)uStack_44;
              }
              if (!bVar12) {
                bVar4 = 0;
              }
            }
            iVar6 = iVar6 + 1;
            local_28 = local_28 + -1;
          } while (local_28 != (undefined1 *)0x0);
        }
        if (bVar4 != 0) {
          uStack_44 = (double)CONCAT44(0x71af5b,(uint)uStack_44);
          uVar5 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_gifttime_0071b4c0);
          uStack_44 = (double)CONCAT44(extraout_EDX_11,uVar5);
          uStack_4c = (double)CONCAT44(0x71af67,(undefined4)uStack_4c);
          FUN_006cdb5c(PTR_DAT_006cc700);
          uStack_44 = (double)in_ST0;
          uStack_4c = (double)CONCAT44(0x71af78,(undefined4)uStack_4c);
          FUN_006cee98(PTR_DAT_006cc754);
          uStack_4c = (double)in_ST1;
          iStack_50 = 0x71af84;
          cVar2 = FUN_004ad3b4();
          if (cVar2 == '\0') {
            uStack_44 = (double)CONCAT44(0x71af90,(uint)uStack_44);
            FUN_0071b4f0(local_8);
          }
        }
      }
      else if ((local_20 != (undefined1 *)0x0) && (local_24 != 0)) {
        uStack_44 = (double)CONCAT44(0x71ab7d,(uint)uStack_44);
        uVar5 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,&DAT_0071b45c);
        uStack_44 = (double)CONCAT44(0x71ab8a,(uint)uStack_44);
        FUN_005ecadc(uVar5,0,&local_11c);
        uStack_44 = (double)CONCAT44(0x71ab9a,(uint)uStack_44);
        uStack_44._0_4_ = (**(code **)(*local_11c + 0x34))(local_11c,&DAT_0071b4a8);
        uStack_4c = (double)CONCAT44(0x71aba9,(undefined4)uStack_4c);
        uStack_44._4_4_ = extraout_EDX_02;
        uVar5 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,&DAT_0071b45c);
        uStack_4c = (double)CONCAT44(0x71abb6,(undefined4)uStack_4c);
        FUN_005ecadc(uVar5,0,&local_120);
        uStack_4c = (double)CONCAT44(0x71abc6,(undefined4)uStack_4c);
        uVar7 = (**(code **)(*local_120 + 0x34))(local_120,&DAT_0071b4b4);
        uVar8 = (uint)uStack_44 - uVar7;
        iVar10 = (uStack_44._4_4_ - extraout_EDX_03) - (uint)((uint)uStack_44 < uVar7);
        uStack_44 = (double)CONCAT44(iVar10,uVar8);
        iVar6 = (int)*(uint *)(local_20 + 8) >> 0x1f;
        if (iVar6 == iVar10) {
          if (uVar8 <= *(uint *)(local_20 + 8)) {
LAB_0071abf3:
            uStack_44 = (double)CONCAT44(0x71ac00,uVar8);
            uVar5 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,&DAT_0071b45c);
            uStack_44 = (double)CONCAT44(0x71ac10,(uint)uStack_44);
            FUN_005ecadc(uVar5,1,&local_124);
            uStack_44 = (double)CONCAT44(0x71ac20,(uint)uStack_44);
            uStack_44._0_4_ = (**(code **)(*local_124 + 0x34))(local_124,&DAT_0071b4a8);
            uStack_4c = (double)CONCAT44(0x71ac2f,(undefined4)uStack_4c);
            uStack_44._4_4_ = extraout_EDX_04;
            uVar5 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,&DAT_0071b45c);
            uStack_4c = (double)CONCAT44(0x71ac3f,(undefined4)uStack_4c);
            FUN_005ecadc(uVar5,1,&local_128);
            uStack_4c = (double)CONCAT44(0x71ac4f,(undefined4)uStack_4c);
            uVar7 = (**(code **)(*local_128 + 0x34))(local_128,&DAT_0071b4b4);
            uVar8 = (uint)uStack_44 - uVar7;
            iVar10 = (uStack_44._4_4_ - extraout_EDX_05) - (uint)((uint)uStack_44 < uVar7);
            uStack_44 = (double)CONCAT44(iVar10,uVar8);
            iVar6 = (int)*(uint *)(local_24 + 8) >> 0x1f;
            if (iVar6 == iVar10) {
              if (uVar8 <= *(uint *)(local_24 + 8)) {
LAB_0071ac7c:
                uStack_44 = (double)CONCAT44(0x71ac89,uVar8);
                uVar5 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,&DAT_0071b45c);
                uStack_44 = (double)CONCAT44(0x71ac96,(uint)uStack_44);
                FUN_005ecadc(uVar5,0,&local_12c);
                uStack_44 = (double)CONCAT44(0x71aca6,(uint)uStack_44);
                iVar10 = (**(code **)(*local_12c + 0x34))(local_12c,&DAT_0071b4a8);
                uStack_44 = (double)CONCAT44(0x71acb5,(uint)uStack_44);
                uVar5 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,&DAT_0071b45c);
                uStack_44 = (double)CONCAT44(0x71acc2,(uint)uStack_44);
                FUN_005ecadc(uVar5,0,&local_130);
                uStack_44 = (double)CONCAT44(0x71acd2,(uint)uStack_44);
                uStack_44._4_4_ = (**(code **)(*local_130 + 0x34))(local_130,&DAT_0071b4b4);
                uStack_44._4_4_ = iVar10 - uStack_44._4_4_;
                uStack_44._0_4_ = 0x71ace8;
                FUN_00719ed4(local_8,0,*(undefined4 *)(local_8 + 0x250));
                uStack_44._0_4_ = 0x71acf5;
                uVar5 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,&DAT_0071b45c);
                uStack_44._0_4_ = 0x71ad05;
                FUN_005ecadc(uVar5,1,&local_134);
                uStack_44._0_4_ = 0x71ad15;
                iVar10 = (**(code **)(*local_134 + 0x34))(local_134,&DAT_0071b4a8);
                uStack_44._0_4_ = 0x71ad24;
                uVar5 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,&DAT_0071b45c);
                uStack_44._0_4_ = 0x71ad34;
                FUN_005ecadc(uVar5,1,&local_138);
                uStack_44._0_4_ = 0x71ad44;
                iVar6 = (**(code **)(*local_138 + 0x34))(local_138,&DAT_0071b4b4);
                uStack_44 = (double)CONCAT44(uStack_44._4_4_,iVar10 - iVar6);
                uStack_4c = (double)CONCAT44(0x71ad5d,(undefined4)uStack_4c);
                FUN_00719ed4(local_8,1,*(undefined4 *)(local_8 + 0x254));
                uStack_4c = (double)CONCAT44(0x71ad6a,(undefined4)uStack_4c);
                uVar5 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_gifttime_0071b4c0);
                uStack_44 = (double)CONCAT44(extraout_EDX_06,uVar5);
                uStack_4c = (double)CONCAT44(0x71ad76,(undefined4)uStack_4c);
                FUN_006cdb5c(PTR_DAT_006cc700);
                uStack_44 = (double)in_ST0;
                uStack_4c = (double)CONCAT44(0x71ad87,(undefined4)uStack_4c);
                FUN_006cee98(PTR_DAT_006cc754);
                uStack_4c = (double)in_ST1;
                iStack_50 = 0x71ad93;
                cVar2 = FUN_004ad3b4();
                if (cVar2 == '\0') {
                  uStack_44 = (double)CONCAT44(0x71ada3,(uint)uStack_44);
                  FUN_0071b4f0(local_8);
                }
              }
            }
            else if (iVar10 <= iVar6) goto LAB_0071ac7c;
          }
        }
        else if (iVar10 <= iVar6) goto LAB_0071abf3;
      }
    }
  }
  if ((*(char *)(local_8 + 0x140) == '\0') && (*(char *)(local_8 + 0x196) != '\0')) {
    uStack_44 = (double)CONCAT44(0x71b010,(uint)uStack_44);
    puVar9 = (undefined1 *)FUN_00406858(*(undefined4 *)(local_8 + 600));
    if (-1 < (int)(puVar9 + -1)) {
      iVar10 = 0;
      local_28 = puVar9;
      do {
        if (*(int *)(*(int *)(local_8 + 600) + 0xc + iVar10 * 0x68) == 0) {
          uStack_44 = (double)CONCAT44(0x71b038,(uint)uStack_44);
          FUN_0071d180(local_8,iVar10);
        }
        iVar10 = iVar10 + 1;
        local_28 = local_28 + -1;
      } while (local_28 != (undefined1 *)0x0);
    }
    uStack_44 = (double)CONCAT44(0x71b058,(uint)uStack_44);
    cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_BuyFromFri_0071b4d8);
    if ((cVar2 != '\0') && (0 < *(int *)(local_8 + 0x278))) {
      uStack_4c = (double)CONCAT44(local_8,&LAB_00720124);
      iStack_50 = 0;
      puStack_54 = (undefined1 *)0x0;
      uStack_58 = 0x71b083;
      FUN_00582f0c(*(undefined4 *)PTR_DAT_007874d8,0);
    }
LAB_0071b083:
    *in_FS_OFFSET = (uint)uStack_44;
    *(undefined1 *)(local_8 + 0x268) = 0;
    return;
  }
  uStack_44 = (double)CONCAT44(0x71aff5,(uint)uStack_44);
  FUN_00404cfc();
  *in_FS_OFFSET = iStack_30;
LAB_0071b0c4:
  *in_FS_OFFSET = local_24;
  local_1c = &LAB_0071b1c2;
  local_20 = (undefined1 *)0x71b0e7;
  FUN_00405f54(&local_154,PTR_DAT_005e53f8,0x12);
  local_20 = (undefined1 *)0x71b0f2;
  FUN_004052dc(&local_e0);
  local_20 = (undefined1 *)0x71b108;
  FUN_00405f54(&local_dc,PTR_DAT_005e53f8,10);
  local_20 = (undefined1 *)0x71b113;
  FUN_004052dc(&local_b4);
  local_20 = (undefined1 *)0x71b11e;
  FUN_004059e8(&local_b0);
  local_20 = (undefined1 *)0x71b129;
  FUN_00407300(&local_ac);
  local_20 = (undefined1 *)0x71b134;
  FUN_004052dc(&local_a8);
  local_20 = (undefined1 *)0x71b13f;
  FUN_004059e8(&local_a4);
  local_20 = (undefined1 *)0x71b14a;
  FUN_00407300(&local_a0);
  local_20 = (undefined1 *)0x71b155;
  FUN_004052dc(&local_9c);
  local_20 = (undefined1 *)0x71b160;
  FUN_004059e8(&local_98);
  local_20 = (undefined1 *)0x71b16b;
  FUN_00407300(&local_94);
  local_20 = (undefined1 *)0x71b176;
  FUN_004052dc(&local_90);
  local_20 = (undefined1 *)0x71b181;
  FUN_004059e8(&local_8c);
  local_20 = (undefined1 *)0x71b18c;
  FUN_00407300(&local_88);
  local_20 = (undefined1 *)0x71b199;
  FUN_00405a00(&local_84,2);
  local_20 = (undefined1 *)0x71b1a7;
  FUN_00405f08(local_7c,PTR_DAT_006cc4e0);
  local_20 = (undefined1 *)0x71b1af;
  FUN_00407300(local_7c + 0x6c);
  local_20 = (undefined1 *)0x71b1b7;
  FUN_004052dc(&local_c);
  return;
}

