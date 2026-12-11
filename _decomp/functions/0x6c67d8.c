// rea decompile_all
// name: FUN_006c67d8
// address: 0x6c67d8
// body: available
// range: 0x6c67d8-0x6c6a02 inclusive
// range: 0x6c6a0d-0x6c6af2 inclusive
// range: 0x6c6afd-0x6c6c26 inclusive
// range: 0x6c6c2e-0x6c6cbb inclusive
// range: 0x6c6cd5-0x6c6d71 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c67f9 (push 0x6c6d72 followed by fs-segment stack chaining); handler 0x6c6d72 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c6807 (push 0x6c6cbc followed by fs-segment stack chaining); handler 0x6c6cbc lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c6993 (push 0x6c6a03 followed by fs-segment stack chaining); handler 0x6c6a03 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c6a18 (push 0x6c6af3 followed by fs-segment stack chaining); handler 0x6c6af3 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c6b1c (push 0x6c6c27 followed by fs-segment stack chaining); handler 0x6c6c27 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006c67d8(int param_1)

{
  undefined4 *puVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  HWND pHVar7;
  uint uVar8;
  int unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined *puStackY_7c;
  undefined1 *puStackY_78;
  undefined4 *puStackY_74;
  undefined4 uStackY_70;
  undefined *puStackY_6c;
  undefined4 local_68;
  int *local_64;
  undefined4 local_60;
  int *local_5c;
  int local_58;
  undefined *local_54;
  undefined4 local_50;
  undefined1 *puVar9;
  undefined4 uVar10;
  undefined *puVar11;
  LPCSTR lpText;
  UINT UVar12;
  LPCSTR lpCaption;
  undefined1 *puVar13;
  WPARAM wParam;
  undefined1 *puVar14;
  LPARAM lParam;
  undefined4 local_34;
  undefined1 *local_30;
  undefined1 *local_2c;
  undefined4 local_28;
  int *local_24;
  undefined4 local_20;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_20 = (int *)((int)register0x00000010 + -4);
  local_2c = (undefined1 *)((int)register0x00000010 + -4);
  puVar14 = (undefined1 *)((int)register0x00000010 + -4);
  puVar9 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 0xc;
  do {
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_24 = (int *)&LAB_006c6d72;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_30 = &LAB_006c6cbc;
  local_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_34;
  local_8 = param_1;
  FUN_005828e4();
  iVar3 = FUN_0050a034(*(undefined4 *)(local_8 + 0x2f8));
  if (iVar3 == 0) {
    FUN_0045a0d0(*(undefined4 *)(local_8 + 0x334),1);
    FUN_004052dc(local_8 + 0x370);
    FUN_006c770c(local_8,0);
  }
  else {
    if (iVar3 == 1) {
      FUN_0045a0d0(*(undefined4 *)(local_8 + 0x334),1);
      FUN_00405374((int)register0x00000010 + -0x1c,s_https___xui_ptlogin2_qq_com__006c6d8c);
      FUN_0061ceac(*(undefined4 *)PTR_DAT_007876f0,s_NewSpeedLogin_006c6db4,&local_2c);
      FUN_006cccb0(PTR_DAT_006cc700,local_2c,0);
      FUN_0061ceac(*(undefined4 *)PTR_DAT_00786504,s_pt_local_token_006c6dcc,
                   (int)register0x00000010 + -0x14);
      uVar8 = 0x10cd;
      do {
        iVar3 = FUN_0050a034(*(undefined4 *)(local_8 + 0x2f8));
        if (iVar3 != 1) break;
        *(uint *)(local_8 + 0x35c) = uVar8;
        if ((uVar8 & 1) != 0) {
          FUN_0040d0a8(uVar8,&local_34);
          FUN_0040565c(&local_30,4);
          FUN_006cccb0(PTR_DAT_006cc700,local_30,unaff_EDI);
          if (unaff_ESI != 0) break;
        }
        uVar8 = uVar8 + 1;
      } while (uVar8 != 0x10d6);
      if (unaff_ESI != 0) {
        puVar13 = &LAB_006c6a03;
        uVar5 = *in_FS_OFFSET;
        *in_FS_OFFSET = (int)register0x00000010 + -0x40;
        FUN_006cca4c(PTR_DAT_006cc700,unaff_ESI,(int)register0x00000010 + -0x38);
        FUN_00405564((int)register0x00000010 + -0x18,puVar14);
        puVar11 = &DAT_006c6ed4;
        uVar10 = 1;
        iVar3 = (int)register0x00000010 + -0x3c;
        local_50 = (undefined1 *)0x6c69ce;
        FUN_00582b5c(unaff_ESI,&DAT_006c6ed4,&DAT_006c6ee0);
        local_50 = puVar13;
        local_54 = &DAT_006c6ee0;
        local_58 = 0x6c69e3;
        FUN_0040565c((int)register0x00000010 + -0x18,3);
        local_58 = 0x6c69ee;
        FUN_00405b74((int)register0x00000010 + -0x40,unaff_ESI);
        local_58 = 0x6c69f9;
        FUN_005e5b04(uVar5,&local_20);
        *in_FS_OFFSET = local_54;
        local_50 = &LAB_006c6af3;
        local_54 = (undefined *)*in_FS_OFFSET;
        *in_FS_OFFSET = &local_54;
        local_58 = (int)register0x00000010 + -0x18;
        local_5c = (int *)s_https___localhost_ptlogin2_qq_co_006c6de4;
        local_60 = 0x6c6a35;
        FUN_0040d0a8(*(undefined4 *)(local_8 + 0x35c),(int)register0x00000010 + -0x48,iVar3);
        local_60 = uVar10;
        local_64 = (int *)s__pt_get_uins_callback_ptui_getui_006c6e10;
        puStackY_6c = (undefined *)0x6c6a4d;
        FUN_0040565c((int)register0x00000010 + -0x44,4);
        puStackY_6c = (undefined *)0x6c6a5d;
        FUN_006cccb0(PTR_DAT_006cc700,puVar11,unaff_EDI);
        puStackY_6c = (undefined *)0x6c6a6d;
        FUN_006cca4c(PTR_DAT_006cc700,unaff_ESI,(int)register0x00000010 + -0x4c);
        puStackY_6c = (undefined *)0x6c6a78;
        FUN_00405564((int)register0x00000010 + -0x18,puVar9);
        puStackY_6c = &DAT_006c6ed4;
        uStackY_70 = 1;
        puStackY_74 = &local_50;
        puStackY_78 = (undefined1 *)0x6c6a95;
        FUN_00582b5c(unaff_ESI,&DAT_006c6ed4,&DAT_006c6ee0);
        puStackY_78 = local_50;
        puStackY_7c = &DAT_006c6ee0;
        FUN_0040565c((int)register0x00000010 + -0x18,3);
        FUN_00405b74(&local_54,unaff_ESI);
        FUN_005e5b04(local_54,&local_24);
        iVar3 = (**(code **)(*local_20 + 0x90))();
        iVar3 = *(int *)(iVar3 + 8);
        iVar4 = (**(code **)(*local_24 + 0x90))();
        if (iVar3 < *(int *)(iVar4 + 8)) {
          FUN_00407318(&local_20,local_24);
        }
        puVar1 = puStackY_74;
        *in_FS_OFFSET = puStackY_7c;
        puStackY_74 = (undefined4 *)0x6c6b11;
        FUN_00496674(*(undefined4 *)(*(int *)(local_8 + 0x354) + 0x22c),puStackY_7c,puVar1);
        puStackY_78 = &LAB_006c6c27;
        puStackY_7c = (undefined *)*in_FS_OFFSET;
        *in_FS_OFFSET = &puStackY_7c;
        puStackY_74 = (undefined4 *)((int)register0x00000010 + -4);
        (**(code **)(**(int **)(local_8 + 0x354) + 0xd8))();
        iVar3 = (**(code **)(*local_20 + 0x90))();
        iVar3 = *(int *)(iVar3 + 8);
        if (-1 < iVar3 + -1) {
          iVar4 = 0;
          do {
            uVar5 = (**(code **)(*local_20 + 0x90))();
            FUN_005ecadc(uVar5,iVar4,&local_5c);
            (**(code **)(*local_5c + 0x4c))(local_5c,&PTR_DAT_006c6ee8,&local_58);
            FUN_00405564(&local_c,local_58);
            uVar5 = (**(code **)(*local_20 + 0x90))();
            FUN_005ecadc(uVar5,iVar4,&local_64);
            (**(code **)(*local_64 + 0x4c))(local_64,u_nickname_006c6ef4,&local_60);
            FUN_00405564(&local_10,local_60);
            FUN_004964f8(*(undefined4 *)(*(int *)(local_8 + 0x354) + 0x22c));
            uVar5 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x354) + 0x22c),iVar4);
            FUN_00495f98(uVar5,local_c);
            iVar6 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x354) + 0x22c),iVar4);
            (**(code **)(**(int **)(iVar6 + 8) + 0x38))(*(int **)(iVar6 + 8),local_10);
            iVar4 = iVar4 + 1;
            iVar3 = iVar3 + -1;
          } while (iVar3 != 0);
        }
        puVar1 = puStackY_74;
        *in_FS_OFFSET = puStackY_7c;
        puStackY_74 = (undefined4 *)0x6c6cb2;
        puStackY_78 = (undefined1 *)0x6c6c26;
        FUN_00496850(*(undefined4 *)(*(int *)(local_8 + 0x354) + 0x22c),puStackY_7c,puVar1);
        return;
      }
      iVar3 = FUN_0050a034(*(undefined4 *)(local_8 + 0x2f8));
      if (iVar3 == 1) {
        UVar12 = 0x40040;
        lpCaption = &DAT_006c6e5c;
        lpText = &DAT_006c6e64;
        pHVar7 = (HWND)FUN_00460b1c(local_8);
        MessageBoxA(pHVar7,lpText,lpCaption,UVar12);
        local_50 = (undefined1 *)0x6c697b;
        ShellExecuteA((HWND)0x0,&DAT_006c6ec4,s_http___www_qqhelper_net__noqq_006c6ea4,(LPCSTR)0x0,
                      (LPCSTR)0x0,1);
      }
      *in_FS_OFFSET = local_34;
      goto LAB_006c6cd5;
    }
    if (iVar3 == 2) {
      FUN_0045a0d0(*(undefined4 *)(local_8 + 0x334),0);
      if (*PTR_DAT_0078645c != '\0') {
        FUN_0040565c(&local_68,3);
        FUN_0045a1e0(*(undefined4 *)(local_8 + 0x350),local_68);
        uVar8 = *(int *)(*(int *)(local_8 + 0x344) + 0x48) -
                *(int *)(*(int *)(local_8 + 0x350) + 0x48);
        iVar3 = (int)uVar8 >> 1;
        if (iVar3 < 0) {
          iVar3 = iVar3 + (uint)((uVar8 & 1) != 0);
        }
        FUN_00459920(*(int *)(local_8 + 0x350),iVar3);
      }
      lParam = 0;
      wParam = 5;
      UVar12 = 0x805;
      pHVar7 = (HWND)FUN_00460b1c(local_8);
      PostMessageA(pHVar7,UVar12,wParam,lParam);
    }
  }
  *in_FS_OFFSET = local_34;
LAB_006c6cd5:
  piVar2 = local_20;
  *in_FS_OFFSET = local_28;
  local_20 = (int *)&LAB_006c6d7c;
  local_24 = (int *)0x6c6cea;
  FUN_004052dc(&local_68,local_28,piVar2);
  local_24 = (int *)0x6c6cf2;
  FUN_00407300(&local_64);
  local_24 = (int *)0x6c6cfa;
  FUN_004059e8(&local_60);
  local_24 = (int *)0x6c6d02;
  FUN_00407300(&local_5c);
  local_24 = (int *)0x6c6d0f;
  FUN_00405a00(&local_58,2);
  local_24 = (int *)0x6c6d17;
  FUN_004052dc(&local_50);
  local_24 = (int *)0x6c6d1f;
  FUN_004059e8((int)register0x00000010 + -0x4c);
  local_24 = (int *)0x6c6d2c;
  FUN_00405300((int)register0x00000010 + -0x48,2);
  local_24 = (int *)0x6c6d34;
  FUN_004059e8((int)register0x00000010 + -0x40);
  local_24 = (int *)0x6c6d3c;
  FUN_004052dc((int)register0x00000010 + -0x3c);
  local_24 = (int *)0x6c6d44;
  FUN_004059e8((int)register0x00000010 + -0x38);
  local_24 = (int *)0x6c6d51;
  FUN_00405300(&local_34,4);
  local_24 = (int *)0x6c6d64;
  FUN_00405f54(&local_24,PTR_DAT_005e53f8,2);
  local_24 = (int *)0x6c6d71;
  FUN_00405300((int)register0x00000010 + -0x1c,5);
  return;
}

