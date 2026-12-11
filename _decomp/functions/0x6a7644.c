// rea decompile_all
// name: FUN_006a7644
// address: 0x6a7644
// body: available
// range: 0x6a7644-0x6a78cc inclusive
// range: 0x6a78e5-0x6a78fa inclusive
// range: 0x6a7905-0x6a7a83 inclusive
// range: 0x6a7aba-0x6a7bf0 inclusive
// range: 0x6a7c32-0x6a7d60 inclusive
// range: 0x6a7d9d-0x6a7dd5 inclusive
// range: 0x6a7df9-0x6a7e91 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a7672 (push 0x6a7e92 followed by fs-segment stack chaining); handler 0x6a7e92 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a7680 (push 0x6a7de7 followed by fs-segment stack chaining); handler 0x6a7de7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a76c4 (push 0x6a7dd6 followed by fs-segment stack chaining); handler 0x6a7dd6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a7755 (push 0x6a78fb followed by fs-segment stack chaining); handler 0x6a78fb lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a7801 (push 0x6a78cd followed by fs-segment stack chaining); handler 0x6a78cd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a7a0e (push 0x6a7a84 followed by fs-segment stack chaining); handler 0x6a7a84 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a7b64 (push 0x6a7bf1 followed by fs-segment stack chaining); handler 0x6a7bf1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a7cd7 (push 0x6a7d61 followed by fs-segment stack chaining); handler 0x6a7d61 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006a7644(undefined4 param_1)

{
  char cVar1;
  int *piVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  int iVar5;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  int extraout_EDX_03;
  undefined1 *extraout_EDX_04;
  int extraout_EDX_05;
  undefined1 *extraout_EDX_06;
  int extraout_EDX_07;
  int *unaff_EBX;
  undefined1 *unaff_ESI;
  int unaff_EDI;
  int *in_FS_OFFSET;
  bool bVar6;
  undefined1 local_a4 [4];
  undefined4 local_a0;
  undefined4 local_9c;
  undefined1 *local_98;
  undefined1 local_94 [4];
  undefined *local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined *local_84;
  undefined *local_80;
  undefined *local_7c;
  undefined1 *local_78;
  undefined1 *local_74;
  undefined1 *local_70;
  undefined *local_6c;
  undefined *local_68;
  undefined *local_64;
  undefined4 local_60;
  undefined1 *local_5c;
  undefined1 *puStack_58;
  undefined4 *local_54;
  undefined1 *local_50;
  undefined4 *puStack_4c;
  int iStack_48;
  undefined4 *puStack_44;
  undefined4 uStack_40;
  int iStack_3c;
  undefined1 *puStack_38;
  int iStack_34;
  int iStack_30;
  undefined1 *local_2c;
  int iStack_28;
  int local_24;
  undefined4 *local_20;
  undefined4 local_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  iVar5 = 0x14;
  do {
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  local_1c = (int *)0x6a7667;
  local_8 = param_1;
  FUN_00405e38(&local_5c,PTR_DAT_006cc510);
  local_20 = (undefined4 *)&LAB_006a7e92;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_24;
  local_2c = &LAB_006a7de7;
  iStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_30;
  iStack_34 = 0x6a7697;
  iStack_28 = (int)register0x00000010 + -4;
  local_1c = (int *)((int)register0x00000010 + -4);
  cVar1 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_MCLoginSign_006a7ea8);
  iVar5 = (int)local_1c;
  if (cVar1 != '\0') {
    *in_FS_OFFSET = iStack_30;
    *in_FS_OFFSET = local_24;
    local_1c = (int *)&LAB_006a7e9c;
    local_20 = (undefined4 *)0x6a7e16;
    FUN_00405300(local_a4,3,iVar5);
    local_20 = (undefined4 *)0x6a7e21;
    FUN_004059e8(&local_98);
    local_20 = (undefined4 *)0x6a7e31;
    FUN_00405300(local_94,3);
    local_20 = (undefined4 *)0x6a7e3c;
    FUN_004059e8(&local_88);
    local_20 = (undefined4 *)0x6a7e49;
    FUN_00405300(&local_84,3);
    local_20 = (undefined4 *)0x6a7e56;
    FUN_00405a00(&local_78,4);
    local_20 = (undefined4 *)0x6a7e5e;
    FUN_004052dc(&local_68);
    local_20 = (undefined4 *)0x6a7e6b;
    FUN_00405a00(&local_64,2);
    local_20 = (undefined4 *)0x6a7e79;
    FUN_00405f08(&local_5c,PTR_DAT_006cc510);
    local_20 = (undefined4 *)0x6a7e81;
    FUN_004052dc(local_94 + 0x80);
    local_20 = (undefined4 *)0x6a7e89;
    FUN_00407300((int)register0x00000010 + -0x10);
    local_20 = (undefined4 *)0x6a7e91;
    FUN_004052dc(&local_c);
    return;
  }
  iStack_34 = 0x6a76b6;
  local_1c = (int *)FUN_0058eef8(PTR_PTR_00588bb0,1,0);
  puStack_38 = &LAB_006a7dd6;
  iStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_3c;
  local_54 = (undefined4 *)0x0;
  local_50 = (undefined1 *)0x0;
  uStack_40 = 0x6a76eb;
  iStack_34 = (int)register0x00000010 + -4;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_MCBeforeSign_006a7f04,
               s_http___mc__s_qq_com_cgi_bin_cgi__006a7ec8);
  uStack_40 = 0x6a7701;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_MCSign_006a7f58,
               s_http___mc__s_qq_com_cgi_bin_cgi__006a7f1c);
  uStack_40 = 1;
  puStack_44 = &local_c;
  iStack_48 = 0x6a7714;
  FUN_0069a0c4(local_8,0x50,&local_5c);
  iStack_48 = 0x6a771f;
  FUN_00405b74(&local_60,local_c);
  iStack_48 = 0x6a772a;
  FUN_005e5b04(local_60,(int)register0x00000010 + -0x10);
  iStack_48 = 0x6a773a;
  (**(code **)(*unaff_EBX + 0x4c))(unaff_EBX,u_singin_data_006a7f64,&local_64);
  bVar6 = true;
  iStack_48 = 0x6a7744;
  FUN_00405cb0(local_64);
  if (!bVar6) {
    puStack_4c = (undefined4 *)&LAB_006a78fb;
    local_50 = (undefined1 *)*in_FS_OFFSET;
    *in_FS_OFFSET = (int)&local_50;
    local_54 = (undefined4 *)0x6a7768;
    iStack_48 = (int)register0x00000010 + -4;
    (**(code **)(*unaff_EBX + 0x4c))(unaff_EBX,u_singin_data_006a7f64,&local_6c);
    local_54 = (undefined4 *)0x6a7773;
    FUN_0059139c(local_6c,&local_68);
    local_54 = (undefined4 *)0x6a777e;
    (**(code **)(*local_1c + 0x60))(local_1c,local_68);
    if (DAT_0078d9fc == 0) {
      local_54 = (undefined4 *)0x6a7793;
      DAT_0078d9fc = FUN_0040437c(PTR_PTR_004260e0,1);
    }
    local_54 = (undefined4 *)0x6a77a0;
    piVar2 = (int *)FUN_0058f038(local_1c);
    local_54 = (undefined4 *)0x6a77a5;
    iVar5 = (**(code **)(*piVar2 + 0x34))();
    if (-1 < iVar5 + -1) {
      unaff_EDI = 0;
      local_24 = iVar5;
      do {
        local_54 = (undefined4 *)0x6a77c1;
        piVar2 = (int *)FUN_0058f038(local_1c);
        local_54 = (undefined4 *)0x6a77c9;
        uVar3 = (**(code **)(*piVar2 + 0x38))(piVar2,unaff_EDI);
        local_54 = (undefined4 *)0x6a77d3;
        piVar2 = (int *)FUN_00589434(uVar3,&DAT_006a7f84);
        local_54 = (undefined4 *)0x6a77db;
        iVar5 = (**(code **)(*piVar2 + 0x100))();
        if (0 < iVar5) {
          local_54 = (undefined4 *)0x6a77f3;
          local_20 = (undefined4 *)FUN_0040637c(0x10,PTR_DAT_00699e08);
          puStack_58 = &LAB_006a78cd;
          local_5c = (undefined1 *)*in_FS_OFFSET;
          *in_FS_OFFSET = (int)&local_5c;
          local_60 = 0x6a780c;
          local_54 = (undefined4 *)((int)register0x00000010 + -4);
          piVar2 = (int *)FUN_0058f038(local_1c);
          local_60 = 0x6a7814;
          uVar3 = (**(code **)(*piVar2 + 0x38))(piVar2,unaff_EDI);
          local_60 = 0x6a781e;
          piVar2 = (int *)FUN_00589434(uVar3,&DAT_006a7f84);
          local_60 = 0x6a7826;
          uVar3 = (**(code **)(*piVar2 + 0x100))();
          *local_20 = uVar3;
          local_60 = 0x6a7833;
          piVar2 = (int *)FUN_0058f038(local_1c);
          local_60 = 0x6a783b;
          uVar3 = (**(code **)(*piVar2 + 0x38))(piVar2,unaff_EDI);
          local_60 = 0x6a7845;
          uVar3 = FUN_00589780(uVar3,&DAT_006a7f90);
          local_60 = 0x6a784f;
          uVar3 = FUN_00589780(uVar3,&DAT_006a7fa0);
          local_60 = 0x6a7859;
          uVar3 = FUN_00589434(uVar3,&DAT_006a7fb0);
          local_60 = 0x6a7861;
          FUN_00589674(uVar3,&local_70);
          local_60 = 0x6a786f;
          FUN_00405564(local_20 + 1,local_70);
          local_60 = 0x6a7877;
          piVar2 = (int *)FUN_0058f038(local_1c);
          local_60 = 0x6a787f;
          uVar3 = (**(code **)(*piVar2 + 0x38))(piVar2,unaff_EDI);
          local_60 = 0x6a7889;
          uVar3 = FUN_00589780(uVar3,&DAT_006a7f90);
          local_60 = 0x6a7893;
          uVar3 = FUN_00589780(uVar3,&DAT_006a7fa0);
          local_60 = 0x6a789d;
          piVar2 = (int *)FUN_00589434(uVar3,&DAT_006a7fc0);
          local_60 = 0x6a78a5;
          uVar3 = (**(code **)(*piVar2 + 0x100))();
          local_20[2] = uVar3;
          local_60 = 0x6a78b6;
          FUN_004052dc(local_20 + 3);
          local_60 = 0x6a78c3;
          FUN_00428b94(DAT_0078d9fc,local_20);
          *in_FS_OFFSET = (int)local_5c;
        }
        unaff_EDI = unaff_EDI + 1;
        local_24 = local_24 + -1;
      } while (local_24 != 0);
    }
    *in_FS_OFFSET = (int)local_50;
  }
  iStack_48 = 0x6a7912;
  iVar5 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_code_006a7fc8);
  if ((extraout_EDX == 0) && (iVar5 == 1)) {
    iStack_48 = 0x6a7934;
    (**(code **)(*unaff_EBX + 0x4c))(unaff_EBX,u_days_006a7fd8,&local_74);
    iStack_48 = 0x6a793f;
    FUN_00405564(local_94 + 0x80,local_74);
    iStack_48 = 0x6a794c;
    iVar5 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_bonus_006a7fe8);
    if (extraout_EDX_00 == 0) {
      if (iVar5 == 0) goto LAB_006a7aba;
    }
    else if (extraout_EDX_00 < 1) goto LAB_006a7aba;
    iStack_48 = 0x6a796c;
    local_2c = (undefined1 *)FUN_0040d250(unaff_ESI,0);
    iStack_48 = 1;
    puStack_4c = &local_c;
    local_50 = (undefined1 *)0x6a7982;
    FUN_0069a0c4(local_8,0x51,&local_5c);
    local_50 = (undefined1 *)0x6a798d;
    FUN_00405b74(&local_78,local_c);
    local_50 = (undefined1 *)0x6a7998;
    FUN_005e5b04(local_78,(int)register0x00000010 + -0x10);
    local_50 = (undefined1 *)0x6a79a5;
    iVar5 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_code_006a7fc8);
    if ((extraout_EDX_01 == 0) && (iVar5 == 1)) {
      if (-1 < *(int *)(DAT_0078d9fc + 8) + -1) {
        unaff_EDI = 0;
        local_24 = *(int *)(DAT_0078d9fc + 8);
        do {
          iStack_48 = 0x6a79dc;
          puStack_4c = (undefined4 *)(**(code **)(*unaff_EBX + 0x34))(unaff_EBX,&DAT_006a7ff8);
          local_50 = (undefined1 *)0x6a79eb;
          iStack_48 = extraout_EDX_02;
          piVar2 = (int *)FUN_00428d5c(DAT_0078d9fc,unaff_EDI);
          if (*piVar2 >> 0x1f == iStack_48 && (undefined4 *)*piVar2 == puStack_4c) break;
          unaff_EDI = unaff_EDI + 1;
          local_24 = local_24 + -1;
        } while (local_24 != 0);
      }
      puStack_4c = (undefined4 *)&LAB_006a7a84;
      local_50 = (undefined1 *)*in_FS_OFFSET;
      *in_FS_OFFSET = (int)&local_50;
      local_54 = (undefined4 *)&DAT_006a8008;
      local_5c = &LAB_006a801c;
      local_60 = 0x6a7a2b;
      puStack_58 = unaff_ESI;
      iStack_48 = (int)register0x00000010 + -4;
      iVar5 = FUN_00428d5c(DAT_0078d9fc,unaff_EDI);
      local_60 = *(undefined4 *)(iVar5 + 4);
      local_64 = &DAT_006a8034;
      local_68 = (undefined *)0x6a7a40;
      iVar5 = FUN_00428d5c(DAT_0078d9fc,unaff_EDI);
      local_68 = (undefined *)0x6a7a4b;
      FUN_0040d0a8(*(undefined4 *)(iVar5 + 8),&local_80);
      local_68 = local_80;
      local_6c = &DAT_006a8040;
      local_74 = &LAB_006a8050;
      local_78 = (undefined1 *)0x6a7a68;
      local_70 = unaff_ESI;
      FUN_0040565c(&local_7c,9);
      local_54 = (undefined4 *)0x6a7a7a;
      FUN_006e23a0(PTR_DAT_006cc7a8,local_7c,0xff);
      *in_FS_OFFSET = (int)local_50;
    }
  }
LAB_006a7aba:
  local_2c = (undefined1 *)0x0;
  iStack_48 = 1;
  puStack_4c = &local_c;
  local_50 = (undefined1 *)0x6a7ad2;
  FUN_0069a0c4(local_8,0x51,&local_5c);
  local_50 = (undefined1 *)0x6a7ae0;
  FUN_00405b74(&local_88,local_c);
  local_50 = (undefined1 *)0x6a7aee;
  FUN_005e5b04(local_88,(int)register0x00000010 + -0x10);
  local_50 = (undefined1 *)0x6a7afb;
  iVar5 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_code_006a7fc8);
  if ((extraout_EDX_03 != 0) || (iVar5 != 1)) {
LAB_006a7dc0:
    puVar4 = puStack_44;
    *in_FS_OFFSET = (int)puStack_4c;
    puStack_44 = (undefined4 *)&DAT_006a7ddd;
    iStack_48 = 0x6a7dd5;
    FUN_004043ac(local_1c,puStack_4c,puVar4);
    return;
  }
  if (-1 < *(int *)(DAT_0078d9fc + 8) + -1) {
    unaff_EDI = 0;
    local_24 = *(int *)(DAT_0078d9fc + 8);
    do {
      local_50 = (undefined1 *)0x6a7b32;
      local_54 = (undefined4 *)(**(code **)(*unaff_EBX + 0x34))(unaff_EBX,&DAT_006a7ff8);
      puStack_58 = (undefined1 *)0x6a7b41;
      local_50 = extraout_EDX_04;
      puVar4 = (undefined4 *)FUN_00428d5c(DAT_0078d9fc,unaff_EDI);
      if ((undefined1 *)((int)*puVar4 >> 0x1f) == local_50 && (undefined4 *)*puVar4 == local_54)
      break;
      unaff_EDI = unaff_EDI + 1;
      local_24 = local_24 + -1;
    } while (local_24 != 0);
  }
  local_54 = (undefined4 *)&LAB_006a7bf1;
  puStack_58 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_58;
  local_5c = &DAT_006a807c;
  local_60 = 0x6a7b79;
  local_50 = (undefined1 *)((int)register0x00000010 + -4);
  iVar5 = FUN_00428d5c(DAT_0078d9fc,unaff_EDI);
  local_60 = *(undefined4 *)(iVar5 + 4);
  local_64 = &DAT_006a8034;
  local_68 = (undefined *)0x6a7b8e;
  iVar5 = FUN_00428d5c(DAT_0078d9fc,unaff_EDI);
  local_68 = (undefined *)0x6a7b9c;
  FUN_0040d0a8(*(undefined4 *)(iVar5 + 8),&local_90);
  local_68 = local_90;
  local_6c = (undefined *)0x6a7baf;
  iVar5 = FUN_00428d5c(DAT_0078d9fc,unaff_EDI);
  local_6c = *(undefined **)(iVar5 + 0xc);
  local_70 = &DAT_006a8040;
  local_78 = &LAB_006a8050;
  local_7c = (undefined *)0x6a7bcf;
  local_74 = unaff_ESI;
  FUN_0040565c(&local_8c,8);
  local_7c = (undefined *)0x6a7be4;
  FUN_006e23a0(PTR_DAT_006cc7a8,local_8c,0xff);
  *in_FS_OFFSET = (int)local_78;
LAB_006a7d9d:
  local_70 = (undefined1 *)0x6a7daa;
  iVar5 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_canNum_006a810c);
  if (extraout_EDX_07 == 0) {
    if (iVar5 == 0) goto LAB_006a7dc0;
  }
  else if (extraout_EDX_07 < 1) goto LAB_006a7dc0;
  local_50 = (undefined1 *)0x1;
  local_54 = &local_c;
  puStack_58 = (undefined1 *)0x6a7c45;
  FUN_0069a0c4(local_8,0x51,&local_5c);
  puStack_58 = (undefined1 *)0x6a7c53;
  FUN_00405b74(&local_98,local_c);
  puStack_58 = (undefined1 *)0x6a7c61;
  FUN_005e5b04(local_98,(int)register0x00000010 + -0x10);
  puStack_58 = (undefined1 *)0x6a7c6e;
  iVar5 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_code_006a7fc8);
  if ((extraout_EDX_05 == 0) && (iVar5 == 1)) {
    if (-1 < *(int *)(DAT_0078d9fc + 8) + -1) {
      unaff_EDI = 0;
      local_24 = *(int *)(DAT_0078d9fc + 8);
      do {
        local_70 = (undefined1 *)0x6a7ca5;
        local_74 = (undefined1 *)(**(code **)(*unaff_EBX + 0x34))(unaff_EBX,&DAT_006a7ff8);
        local_78 = (undefined1 *)0x6a7cb4;
        local_70 = extraout_EDX_06;
        puVar4 = (undefined4 *)FUN_00428d5c(DAT_0078d9fc,unaff_EDI);
        if ((undefined1 *)((int)*puVar4 >> 0x1f) == local_70 && (undefined1 *)*puVar4 == local_74)
        break;
        unaff_EDI = unaff_EDI + 1;
        local_24 = local_24 + -1;
      } while (local_24 != 0);
    }
    local_74 = &LAB_006a7d61;
    local_78 = (undefined1 *)*in_FS_OFFSET;
    *in_FS_OFFSET = (int)&local_78;
    local_7c = &DAT_006a80d0;
    local_80 = (undefined *)0x6a7cec;
    local_70 = (undefined1 *)((int)register0x00000010 + -4);
    iVar5 = FUN_00428d5c(DAT_0078d9fc,unaff_EDI);
    local_80 = *(undefined **)(iVar5 + 4);
    local_84 = &DAT_006a8034;
    local_88 = 0x6a7d01;
    iVar5 = FUN_00428d5c(DAT_0078d9fc,unaff_EDI);
    local_88 = 0x6a7d0f;
    FUN_0040d0a8(*(undefined4 *)(iVar5 + 8),&local_a0);
    local_88 = local_a0;
    local_8c = 0x6a7d22;
    iVar5 = FUN_00428d5c(DAT_0078d9fc,unaff_EDI);
    local_8c = *(undefined4 *)(iVar5 + 0xc);
    local_90 = &DAT_006a8040;
    local_98 = &LAB_006a8050;
    local_9c = 0x6a7d42;
    FUN_0040565c(&local_9c,8);
    local_7c = (undefined *)0x6a7d57;
    FUN_006e23a0(PTR_DAT_006cc7a8,local_9c,0xff);
    *in_FS_OFFSET = (int)local_78;
  }
  goto LAB_006a7d9d;
}

