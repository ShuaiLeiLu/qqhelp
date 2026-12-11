// rea decompile_all
// name: FUN_006c40b8
// address: 0x6c40b8
// body: available
// range: 0x6c40b8-0x6c42b8 inclusive
// range: 0x6c42ca-0x6c44a5 inclusive
// range: 0x6c44ba-0x6c495d inclusive
// range: 0x6c4968-0x6c4bab inclusive
// range: 0x6c4bb3-0x6c4d79 inclusive
// range: 0x6c4d81-0x6c4dfa inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c40da (push 0x6c4dfb followed by fs-segment stack chaining); handler 0x6c4dfb lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c419c (push 0x6c4d7a followed by fs-segment stack chaining); handler 0x6c4d7a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c41c3 (push 0x6c42b9 followed by fs-segment stack chaining); handler 0x6c42b9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c4395 (push 0x6c44a6 followed by fs-segment stack chaining); handler 0x6c44a6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c4914 (push 0x6c495e followed by fs-segment stack chaining); handler 0x6c495e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c4973 (push 0x6c4bac followed by fs-segment stack chaining); handler 0x6c4bac lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006c40b8(int param_1,undefined4 param_2)

{
  char cVar1;
  HWND pHVar2;
  LPCSTR pCVar3;
  int iVar4;
  undefined4 extraout_EDX;
  int unaff_EBX;
  undefined4 uVar5;
  int unaff_ESI;
  int unaff_EDI;
  int *in_FS_OFFSET;
  bool bVar6;
  undefined1 uVar7;
  float10 in_ST0;
  undefined1 local_f4 [4];
  undefined4 local_f0;
  undefined4 local_ec;
  undefined4 local_e8;
  undefined4 local_e4;
  undefined4 local_e0;
  undefined1 local_dc [4];
  undefined4 local_d8;
  undefined4 local_d4 [2];
  undefined4 local_cc;
  undefined4 local_c8;
  undefined4 local_c4;
  undefined4 local_c0;
  undefined4 local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  undefined4 *local_b0;
  undefined4 local_ac;
  undefined4 *local_a8;
  undefined1 local_a4;
  undefined4 local_a0;
  undefined1 local_9c;
  undefined4 local_98;
  undefined1 local_94;
  undefined4 local_90;
  undefined1 local_8c;
  undefined4 *local_88;
  undefined1 local_84;
  char *local_80;
  undefined1 local_7c;
  int local_78;
  undefined1 local_74;
  int local_70;
  undefined1 local_6c;
  undefined4 **local_68;
  undefined1 local_64;
  undefined4 local_60;
  undefined1 local_5c;
  undefined4 local_58;
  undefined4 local_54 [2];
  undefined4 local_4c;
  int local_48;
  undefined4 in_stack_ffffffbc;
  UINT UVar8;
  int iVar9;
  WPARAM WVar10;
  undefined4 in_stack_ffffffc8;
  LPARAM LVar11;
  undefined4 *puVar12;
  undefined4 *puVar13;
  undefined1 *puVar14;
  undefined4 *puVar15;
  undefined4 *puVar16;
  LPCSTR pCVar17;
  undefined4 *puVar18;
  undefined4 local_c;
  int local_8;
  
  puVar18 = local_54 + 0x14;
  puVar15 = local_54 + 0x14;
  puVar12 = local_54 + 0x14;
  puVar13 = local_54 + 0x14;
  puVar16 = local_54 + 0x14;
  iVar4 = 0x1e;
  do {
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  pCVar3 = (LPCSTR)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)(local_54 + 0xc);
  local_8 = param_1;
  iVar4 = FUN_0050a034(*(undefined4 *)(param_1 + 0x2f8));
  if (iVar4 == 1) {
    FUN_006c61ec(local_8,param_2);
    goto LAB_006c4d81;
  }
  cVar1 = (**(code **)(**(int **)(local_8 + 0x324) + 200))();
  if (cVar1 == '\0') {
    cVar1 = (**(code **)(**(int **)(local_8 + 0x328) + 200))();
    if (cVar1 == '\0') {
      FUN_0045a1e0(*(undefined4 *)(local_8 + 0x30c),&DAT_006c4e14);
      FUN_0045a0d0(*(undefined4 *)(local_8 + 0x30c),1);
      FUN_00477644(local_8);
      FUN_00582c80(0x5dc);
      FUN_0045a0d0(*(undefined4 *)(local_8 + 0x30c),0);
      goto LAB_006c4d81;
    }
  }
  cVar1 = FUN_006c88e0(local_8);
  if (cVar1 != '\0') goto LAB_006c4d81;
  (**(code **)(**(int **)(local_8 + 0x334) + 100))(*(int **)(local_8 + 0x334),0);
  bVar6 = true;
  puVar14 = &LAB_006c4d7a;
  iVar4 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)(local_54 + 9);
  FUN_004056e8(*(undefined4 *)(local_8 + 0x370),&DAT_006c4e34);
  if (bVar6) {
    iVar9 = *in_FS_OFFSET;
    *in_FS_OFFSET = (int)(local_54 + 6);
    FUN_004771dc(local_8);
    FUN_0061ceac(*(undefined4 *)PTR_DAT_00786504,&DAT_006c4e40,local_54 + 0xb);
    FUN_00405330(PTR_DAT_00787418,puVar15);
    FUN_004052dc(local_8 + 0x370);
    FUN_006c4028(local_8);
    cVar1 = (**(code **)(**(int **)(local_8 + 0x310) + 200))();
    if (cVar1 != '\0') {
      FUN_0045a1b0(*(undefined4 *)(local_8 + 0x308),local_54 + 10);
      FUN_006c52d8(local_8,*(undefined4 *)PTR_DAT_00786928,puVar14);
    }
    *in_FS_OFFSET = iVar9;
    *(undefined4 *)(*(int *)(local_8 + 0x334) + 0xc) = 0;
    FUN_0045a1b0(*(undefined4 *)(local_8 + 0x308),local_54 + 9,puVar12);
    FUN_00405330(PTR_DAT_00786a90,iVar4);
    FUN_0047703c(local_8);
    if (*PTR_DAT_0078645c == '\0') {
      LVar11 = 0;
      WVar10 = 0;
      UVar8 = 0x803;
      pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)PTR_DAT_00786710);
      local_48 = 0x6c42a3;
      PostMessageA(pHVar2,UVar8,WVar10,LVar11);
    }
    *PTR_DAT_0078645c = 1;
    *(undefined4 *)(local_8 + 0x24c) = 1;
    return;
  }
  if (*(int *)PTR_DAT_0078762c != 0) {
    iVar4 = 0x6c42e5;
    FUN_0045a1b0(*(undefined4 *)(local_8 + 0x308),local_54 + 8);
    if (iVar4 != 0) {
      FUN_0045a1b0(*(undefined4 *)(local_8 + 0x308),local_54 + 7);
      FUN_00405330(local_8 + 0x37c,in_stack_ffffffc8);
      FUN_00405330(PTR_DAT_00786a90,*(undefined4 *)(local_8 + 0x37c));
      uVar5 = 0;
      iVar4 = FUN_0040559c(*(undefined4 *)(local_8 + 0x370));
      if (iVar4 == 4) {
        if (**(char **)(local_8 + 0x370) == '@') {
          uVar5 = 1;
        }
      }
      else {
        bVar6 = *(int *)(local_8 + 0x370) == 0;
        if (!bVar6) {
          FUN_004056e8(*(undefined4 *)(local_8 + 0x370),s_error_006c4e50);
          if (!bVar6) goto LAB_006c450b;
        }
        uVar7 = 1;
        FUN_006c770c(local_8);
        FUN_004056e8(*(undefined4 *)(local_8 + 0x370),&DAT_006c4e34);
        if ((bool)uVar7) {
          iVar4 = *in_FS_OFFSET;
          *in_FS_OFFSET = (int)(local_54 + 6);
          FUN_004771dc(local_8);
          FUN_0061ceac(*(undefined4 *)PTR_DAT_00786504,&DAT_006c4e40,local_54 + 6);
          FUN_00405330(PTR_DAT_00787418,iVar4);
          FUN_004052dc(local_8 + 0x370);
          FUN_006c4028(local_8);
          cVar1 = (**(code **)(**(int **)(local_8 + 0x310) + 200))();
          if (cVar1 != '\0') {
            uVar5 = 0x6c43fc;
            FUN_0045a1b0(*(undefined4 *)(local_8 + 0x308),local_54 + 5);
            FUN_006c52d8(local_8,*(undefined4 *)PTR_DAT_00786928,uVar5);
          }
          *in_FS_OFFSET = iVar4;
          *(undefined4 *)(*(int *)(local_8 + 0x334) + 0xc) = 0;
          FUN_0045a1b0(*(undefined4 *)(local_8 + 0x308),local_54 + 4,puVar13);
          FUN_00405330(PTR_DAT_00786a90,in_stack_ffffffbc);
          FUN_0047703c(local_8);
          if (*PTR_DAT_0078645c == '\0') {
            LVar11 = 0;
            WVar10 = 0;
            UVar8 = 0x803;
            pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)PTR_DAT_00786710);
            local_48 = 0x6c4475;
            PostMessageA(pHVar2,UVar8,WVar10,LVar11);
          }
          *PTR_DAT_0078645c = 1;
          *(undefined4 *)(local_8 + 0x24c) = 1;
          local_48 = 0x6c44a5;
          FUN_00582f0c(*(undefined4 *)PTR_DAT_007874d8,0);
          return;
        }
        if (**(char **)(local_8 + 0x370) == '@') {
          uVar5 = 1;
        }
        else {
          iVar4 = FUN_0040559c(*(undefined4 *)(local_8 + 0x370));
          if (iVar4 != 4) {
            FUN_00404cfc();
            goto LAB_006c4d81;
          }
        }
      }
LAB_006c450b:
      while( true ) {
        FUN_0061ceac(*(undefined4 *)PTR_DAT_007876f0,s_NormalLogin_006c4e60,&local_48);
        if (local_48 != 0) break;
        FUN_00582c80(200);
      }
      FUN_00405374(local_54 + 0xe,*(undefined4 *)PTR_DAT_0078762c);
      iVar4 = FUN_0040559c(*(undefined4 *)(local_8 + 0x368));
      if (iVar4 < 0x65) {
        FUN_0045a1b0(*(undefined4 *)(local_8 + 0x308),local_54 + 0xf);
        FUN_006c8d28(local_8,puVar18,unaff_EDI);
        FUN_00405374(local_54 + 0xf,local_4c);
        if (unaff_EDI == 0) {
          FUN_006c8f98(local_8,puVar18,*(undefined4 *)PTR_DAT_00786a90);
          FUN_00404cfc();
          goto LAB_006c4d81;
        }
      }
      else {
        FUN_00405374(local_54 + 0xf,*(undefined4 *)(local_8 + 0x368));
      }
      local_a8 = local_54;
      FUN_0061ceac(*(undefined4 *)PTR_DAT_007876f0,s_NormalLogin_006c4e60,&local_58);
      local_a4 = 0xb;
      local_a0 = *(undefined4 *)(local_8 + 0x370);
      local_9c = 0xb;
      local_94 = 0;
      local_90 = *(undefined4 *)(local_8 + 0x374);
      local_8c = 0xb;
      local_84 = 0xb;
      local_80 = s_https_3A_2F_2Fqzs_qq_com_2Fqzone_006c4e74;
      local_7c = 0xb;
      local_98 = uVar5;
      local_88 = &local_c;
      local_78 = FUN_00403acc(2);
      local_78 = local_78 + 1;
      local_74 = 0;
      local_70 = FUN_00403acc(0x10);
      local_70 = local_70 + 1;
      local_6c = 0;
      FUN_006e7914(PTR_DAT_006cc700);
      puVar12 = SUB84((double)in_ST0,0);
      local_b0 = (undefined4 *)FUN_006cc9f0(PTR_DAT_006cc700);
      local_68 = &local_b0;
      local_64 = 0x10;
      local_ac = extraout_EDX;
      local_60 = FUN_00403acc(1000);
      local_5c = 0;
      FUN_0040e878(local_58,&local_a8,9);
      FUN_006cccb0(PTR_DAT_006cc700,local_54[0],0);
      FUN_004076ec(local_c,&local_b4);
      bVar6 = true;
      FUN_00405cb0(local_b4);
      if (bVar6) {
        FUN_006cca4c(PTR_DAT_006cc700,local_c,&local_bc);
        bVar6 = true;
        FUN_00405cb0(local_bc);
        if (!bVar6) {
          FUN_006cca4c(PTR_DAT_006cc700,local_c,&local_c0);
          FUN_00405564(&local_c,local_c0);
        }
      }
      else {
        FUN_004076ec(local_c,&local_b8);
        FUN_00405564(&local_c,local_b8);
      }
      iVar4 = FUN_004058e0(s_ui_ptlogin2_qq_com_cgi_bin_mibao_006c4ec4,local_c);
      if (iVar4 < 1) {
        iVar4 = FUN_004058e0(s_aq_qq_com_007_006c4f30,local_c);
        if (iVar4 < 1) {
          iVar4 = FUN_004058e0(s_im_qq_com_mobileqq_2013_006c4fa8,local_c);
          if (iVar4 < 1) {
            iVar4 = FUN_004058e0(&DAT_006c4fc8,local_c);
            if (iVar4 < 1) {
              iVar4 = FUN_004058e0(&DAT_006c4fe0,local_c);
              if (iVar4 < 1) {
                iVar4 = FUN_004058e0(s_ptuiCB__10009__006c4ff8,local_c);
                if (iVar4 < 1) {
                  iVar4 = FUN_004058e0(s_ptuiCB__10005__006c5010,local_c);
                  if (iVar4 < 1) {
                    iVar4 = FUN_004058e0(&LAB_006c5084,local_c);
                    if (0 < iVar4) {
                      FUN_00405330(local_8 + 0x368,s_start_006c5098);
                      iVar4 = *in_FS_OFFSET;
                      *in_FS_OFFSET = (int)(local_54 + 0xc);
                      puVar12 = local_54 + 0x10;
                      FUN_00582b5c(local_c,&DAT_006c50b4,&DAT_006c50a8);
                      bVar6 = unaff_ESI == 0;
                      if (!bVar6) {
                        FUN_004056e8(unaff_ESI,*(undefined4 *)PTR_DAT_00787200);
                        if (!bVar6) {
                          FUN_00405330(PTR_DAT_00787200,unaff_ESI);
                        }
                      }
                      *in_FS_OFFSET = (int)puVar12;
                      *in_FS_OFFSET = (int)(local_54 + 10);
                      FUN_004771dc(local_8,puVar12,iVar4);
                      FUN_004055e8(&local_cc,&DAT_006c50c0,*(undefined4 *)(local_8 + 0x380));
                      local_d4[0] = FUN_0040d2cc(local_cc);
                      local_b0 = local_d4;
                      local_ac = CONCAT31(local_ac._1_3_,0x10);
                      FUN_0040e878(&DAT_006c50cc,&local_b0,0);
                      FUN_00405330(PTR_DAT_0078762c,local_c8);
                      uVar5 = 1;
                      FUN_00582b5c(local_c,s_https____006c50e4,&DAT_006c50d8);
                      FUN_004055e8(local_54 + 0xc,s_https____006c50e4,local_d8);
                      puVar14 = local_dc;
                      FUN_006cccb0(PTR_DAT_006cc700,puVar16,0);
                      FUN_0061ceac(*(undefined4 *)PTR_DAT_00786504,&DAT_006c4e40,&local_e0);
                      FUN_004055e8(&local_e4,*(undefined4 *)PTR_DAT_00786928,&DAT_006c4e40);
                      FUN_0042afa4(*(undefined4 *)(local_8 + 0x394),local_e4,local_e0);
                      FUN_0042a4a4(*(undefined4 *)PTR_DAT_00786504,&local_e8);
                      FUN_004055e8(&local_ec,*(undefined4 *)PTR_DAT_00786928,s_cookie_006c50f8);
                      FUN_0042afa4(*(undefined4 *)(local_8 + 0x394),local_ec,local_e8);
                      FUN_006c6f40(local_8);
                      FUN_006e4e5c(PTR_DAT_006cc700,&local_f0);
                      FUN_004055e8(PTR_DAT_00787348,s_g_tk__006c5108,local_f0);
                      FUN_004052dc(local_8 + 0x370);
                      FUN_006c4028(local_8);
                      cVar1 = (**(code **)(**(int **)(local_8 + 0x310) + 200))();
                      if (cVar1 != '\0') {
                        FUN_006c52d8(local_8,*(undefined4 *)PTR_DAT_00786928,
                                     *(undefined4 *)(local_8 + 0x37c));
                      }
                      *in_FS_OFFSET = (int)puVar14;
                      *(undefined4 *)(*(int *)(local_8 + 0x334) + 0xc) = 0;
                      FUN_0047703c(local_8,0,uVar5);
                      if (*PTR_DAT_0078645c == '\0') {
                        LVar11 = 0;
                        WVar10 = 0;
                        UVar8 = 0x803;
                        pHVar2 = (HWND)FUN_00460b1c(*(undefined4 *)PTR_DAT_00786710);
                        PostMessageA(pHVar2,UVar8,WVar10,LVar11);
                      }
                      *PTR_DAT_0078645c = 1;
                      *(undefined4 *)(local_8 + 0x24c) = 1;
                      FUN_00582f0c(*(undefined4 *)PTR_DAT_007874d8,0);
                      return;
                    }
                    puVar18 = (undefined4 *)0x1;
                    pCVar3 = (LPCSTR)0x6c4bcb;
                    FUN_00582b5c(local_c,&DAT_006c5124,&DAT_006c5118);
                    if (unaff_EBX == 0) {
                      puVar12 = local_54 + 0x11;
                      pCVar3 = (LPCSTR)0x1;
                      FUN_00582b5c(local_c,&DAT_006c5130,&DAT_006c5118);
                    }
                    bVar6 = unaff_EBX == 0;
                    if (bVar6) {
                      FUN_004056e8(*(undefined4 *)(local_8 + 0x368),&DAT_006c513c);
                      if (!bVar6) {
                        iVar4 = FUN_0040559c(*(undefined4 *)(local_8 + 0x368));
                        if (100 < iVar4) {
                          FUN_006c770c(local_8,0);
                        }
                        FUN_00405330(local_8 + 0x368,s_start_006c5098);
                        FUN_006c8f98(local_8,puVar18,*(undefined4 *)PTR_DAT_00786a90);
                        FUN_00404cfc();
                        goto LAB_006c4d81;
                      }
                      FUN_00405330(local_8 + 0x368,s_start_006c5098);
                    }
                    FUN_004052dc(local_8 + 0x370);
                    if (unaff_EBX == 0) {
                      FUN_00405374(local_54 + 0x11,&LAB_006c5194);
                    }
                    else {
                      FUN_0040565c(local_54 + 0x11,4);
                      if (*(int *)(local_8 + 0x36c) == 0) {
                        FUN_0040565c(local_54 + 0x11,3);
                      }
                    }
                    if (*(int *)(local_8 + 0x36c) != 0x32) {
                      UVar8 = 0x40040;
                      pCVar17 = &DAT_006c4eec;
                      pCVar3 = (LPCSTR)FUN_0040579c(unaff_EBX);
                      pHVar2 = (HWND)FUN_00460b1c(local_8);
                      MessageBoxA(pHVar2,pCVar3,pCVar17,UVar8);
                    }
                    if (*PTR_DAT_00787240 == '\0') {
                      bVar6 = &local_c == (undefined4 *)0x0;
                      if (bVar6) {
                        ShellExecuteA((HWND)0x0,&DAT_006c4f98,
                                      s_http___www_qqhelper_net__login0_006c51a0,(LPCSTR)0x0,
                                      (LPCSTR)0x0,1);
                      }
                      else {
                        FUN_004056e8(unaff_EBX,&LAB_006c5194);
                        if (bVar6) {
                          ShellExecuteA((HWND)0x0,&DAT_006c4f98,
                                        s_http___www_qqhelper_net__login1_006c51c0,(LPCSTR)0x0,
                                        (LPCSTR)0x0,1);
                        }
                      }
                    }
                    (**(code **)(**(int **)(local_8 + 0x334) + 100))(*(int **)(local_8 + 0x334),1);
                    *in_FS_OFFSET = (int)puVar12;
                    return;
                  }
                }
              }
            }
          }
          if (*PTR_DAT_0078645c == '\0') {
            FUN_004052dc(local_54 + 0xd);
          }
          else {
            FUN_0040565c(local_54 + 0xd,3);
          }
          UVar8 = 0x40040;
          pCVar17 = &DAT_006c4eec;
          FUN_004055e8(&local_c4,&DAT_006c4eec,&LAB_006c5040);
          pCVar3 = (LPCSTR)FUN_0040579c(local_c4);
          pHVar2 = (HWND)FUN_00460b1c(local_8);
          MessageBoxA(pHVar2,pCVar3,pCVar17,UVar8);
          FUN_0050a03c(*(undefined4 *)(local_8 + 0x2f8),2);
          FUN_006c67d8(local_8,*(undefined4 *)(local_8 + 0x2f8));
          puVar18 = (undefined4 *)0x6c48dd;
          FUN_00404cfc();
        }
        else {
          UVar8 = 0x40040;
          pCVar17 = &DAT_006c4eec;
          pCVar3 = &DAT_006c4f40;
          pHVar2 = (HWND)FUN_00460b1c(local_8);
          MessageBoxA(pHVar2,pCVar3,pCVar17,UVar8);
          pCVar3 = (LPCSTR)0x0;
          ShellExecuteA((HWND)0x0,&DAT_006c4f98,s_http___aq_qq_com_007_006c4f80,(LPCSTR)0x0,
                        (LPCSTR)0x0,0);
          puVar18 = (undefined4 *)0x6c47ed;
          FUN_00404cfc();
        }
      }
      else {
        UVar8 = 0x40040;
        pCVar17 = &DAT_006c4eec;
        pCVar3 = &DAT_006c4ef4;
        pHVar2 = (HWND)FUN_00460b1c(local_8);
        MessageBoxA(pHVar2,pCVar3,pCVar17,UVar8);
        FUN_0050a03c(*(undefined4 *)(local_8 + 0x2f8),1);
        FUN_006c67d8(local_8,local_8);
        puVar18 = (undefined4 *)0x6c479e;
        FUN_00404cfc();
      }
      goto LAB_006c4d81;
    }
  }
  FUN_00404cfc();
LAB_006c4d81:
  *in_FS_OFFSET = (int)pCVar3;
  FUN_00405300(local_f4,8,puVar18);
  FUN_00405300(&local_cc,3);
  FUN_00405a00(&local_c0,4);
  FUN_00405300(&local_58,5);
  FUN_00405300(local_54 + 4,2);
  FUN_004052dc(local_54 + 6);
  FUN_00405300(local_54 + 7,4);
  FUN_00405300(local_54 + 0xb,8);
  return;
}

