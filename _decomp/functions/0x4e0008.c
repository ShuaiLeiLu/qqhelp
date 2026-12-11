// rea decompile_all
// name: FUN_004e0008
// address: 0x4e0008
// body: available
// range: 0x4e0008-0x4e0a0f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4e002e (push 0x4e0a10 followed by fs-segment stack chaining); handler 0x4e0a10 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004e0008(int *param_1,int *param_2)

{
  char cVar1;
  HDC hdcSrc;
  uint uVar2;
  int iVar3;
  HDC pHVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  WPARAM WVar8;
  HWND pHVar9;
  LRESULT LVar10;
  int iVar11;
  HBRUSH pHVar12;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 uVar13;
  undefined2 extraout_var_01;
  undefined2 extraout_var_02;
  undefined4 *in_FS_OFFSET;
  undefined1 *puVar14;
  int x1;
  int y1;
  DWORD rop;
  LPARAM lParam;
  int *piVar15;
  undefined4 uStack_54;
  undefined1 *puStack_50;
  undefined1 *puStack_4c;
  undefined1 local_3c [8];
  undefined1 local_34 [16];
  int local_24 [3];
  undefined1 local_16 [16];
  char local_6;
  bool local_5;
  
  puStack_4c = (undefined1 *)0x4e0023;
  FUN_00405e38(local_24,PTR_LAB_004b2f50);
  puStack_50 = &LAB_004e0a10;
  uStack_54 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_54;
  iVar3 = *param_2;
  if (iVar3 < 0x203) {
    if (iVar3 == 0x202) {
LAB_004e068e:
      *(undefined1 *)(param_1[0x1b] + 0x54) = 1;
      puStack_4c = (undefined1 *)(local_24 + 8);
      cVar1 = FUN_004d604c(param_1[0x1b],0);
      if ((((cVar1 != '\0') && (*(int *)(param_1[0x1b] + 0x44) != 0)) &&
          (cVar1 = FUN_004045b4(*(undefined4 *)(param_1[0x1b] + 0x44)), cVar1 != '\0')) &&
         (*(char *)(*(int *)(param_1[0x1b] + 0x44) + 0x1a4) != '\0')) {
        (**(code **)(*param_1 + 0x10))();
        RedrawWindow((HWND)param_1[0x15],(RECT *)0x0,(HRGN)0x0,0x505);
      }
      iVar3 = FUN_004e5c34(param_1,param_1[0x15],*param_2,param_2 + 2,param_2[1]);
      param_2[3] = iVar3;
      if (param_1[0x1b] != 0) {
        FUN_004e19a0(param_1);
      }
      goto LAB_004e09f4;
    }
    if (iVar3 < 0x2c) {
      if (iVar3 == 0x2b) {
        puStack_4c = (undefined1 *)(local_24 + 8);
        iVar3 = FUN_004e5c34(param_1,param_1[0x15],0x2b,param_2 + 2,param_2[1]);
        param_2[3] = iVar3;
        FUN_004e12d8(param_1);
        goto LAB_004e09f4;
      }
      if (iVar3 == 7) goto LAB_004e068e;
      if (iVar3 == 8) goto LAB_004e0714;
      if (iVar3 == 0xf) {
        puStack_4c = (undefined1 *)(local_24 + 8);
        if (*(char *)((int)param_1 + 0x5d) == '\0') {
          puStack_4c = (undefined1 *)(local_24 + 8);
          (**(code **)(*param_1 + 0x10))();
        }
        FUN_004d615c(param_1[0x15],param_1 + 0xf,param_1 + 3,param_1 + 9,param_1 + 7,param_1 + 0xb);
        uVar2 = GetWindowLongA((HWND)param_1[0x15],-0x10);
        local_6 = (uVar2 & 3) == 1;
        iVar3 = FUN_004e5c34(param_1,param_1[0x15],*param_2,param_2 + 2,param_2[1]);
        param_2[3] = iVar3;
        pHVar4 = (HDC)param_2[1];
        local_5 = pHVar4 != (HDC)0x0;
        if (local_5) {
          uVar13 = extraout_var;
        }
        else {
          pHVar4 = GetWindowDC((HWND)param_1[0x15]);
          param_2[1] = (int)pHVar4;
          uVar13 = extraout_var_00;
        }
        local_5 = !local_5;
        if (local_6 == '\0') {
          *(undefined1 *)(param_1[0x1b] + 0x80) = 1;
          lParam = 0;
          WVar8 = FUN_00408bc8(0,CONCAT22(uVar13,0x17));
          SendMessageA((HWND)param_1[0x15],0xa100,WVar8,lParam);
          uVar5 = (**(code **)(**(int **)(param_1[0x1b] + 0x4c) + 0x2c))();
          uVar6 = (**(code **)(**(int **)(param_1[0x1b] + 0x4c) + 0x20))();
          FUN_0043b8dc(*(undefined4 *)(param_1[0x1b] + 0x4c));
          uVar7 = FUN_00436ed0();
          FUN_00510a34(pHVar4,0,0,3,0,0,uVar7,uVar6,uVar5);
          FUN_004e1300(param_1,pHVar4);
        }
        else {
          FUN_004e1830(param_1);
          uVar5 = (**(code **)(**(int **)(param_1[0x1b] + 0x4c) + 0x2c))();
          uVar6 = (**(code **)(**(int **)(param_1[0x1b] + 0x4c) + 0x20))();
          FUN_0043b8dc(*(undefined4 *)(param_1[0x1b] + 0x4c));
          uVar7 = FUN_00436ed0();
          FUN_00510a34(pHVar4,0,0,3,0,0,uVar7,uVar6,uVar5);
        }
        if (local_5 != false) {
          ReleaseDC((HWND)param_1[0x15],pHVar4);
        }
        goto LAB_004e09f4;
      }
      if (iVar3 == 0x14) {
        param_2[3] = 1;
        puStack_4c = (undefined1 *)(local_24 + 8);
        goto LAB_004e09f4;
      }
    }
    else {
      if (iVar3 == 0x83) {
        puStack_4c = (undefined1 *)(local_24 + 8);
        FUN_004dc100(param_1,param_2);
        param_1[0x22] = 3;
        goto LAB_004e09f4;
      }
      if (iVar3 == 0x111) {
        puStack_4c = (undefined1 *)(local_24 + 8);
        uVar2 = GetWindowLongA((HWND)param_1[0x15],-0x10);
        if ((uVar2 & 1) != 1) {
          if (*(short *)((int)param_2 + 6) == 8) {
            *(undefined1 *)(param_1[0x1b] + 0x80) = 1;
            PTR_LAB_00408cff_1_0077ade0._0_1_ = 0;
            FUN_004e19a0(param_1);
          }
          else if (*(short *)((int)param_2 + 6) == 7) {
            PTR_LAB_00408cff_1_0077ade0._0_1_ = 1;
          }
        }
        FUN_004dc100(param_1,param_2);
        goto LAB_004e09f4;
      }
      if (iVar3 == 0x134) {
        puStack_4c = (undefined1 *)(local_24 + 8);
        if ((char)param_1[0x35] == '\0') {
          *(undefined1 *)(param_1 + 0x35) = 1;
          puStack_4c = (undefined1 *)(local_24 + 8);
          FUN_004dc100(param_1,param_2);
          if (param_1[0x32] == 0) {
            param_1[0x32] = param_2[2];
            uVar13 = extraout_var_01;
            if (param_1[0x34] == 0) {
              uVar2 = GetWindowLongA((HWND)param_1[0x15],-0x10);
              local_6 = (uVar2 & 3) == 1;
              if (*(int *)(param_1[0x1b] + 0x44) == 0) {
                DAT_0078cb74 = (undefined1)param_1[1];
              }
              LVar10 = SendMessageA((HWND)param_1[0x15],0x146,0,0);
              local_5 = 0 < LVar10;
              uVar6 = 0;
              uVar5 = FUN_0056d940(param_1[0x1b]);
              iVar3 = FUN_004e2ca8(PTR_PTR_004d5874,1,param_1[0x32],local_6,local_5,&LAB_004e0a2c,
                                   uVar5,uVar6);
              param_1[0x34] = iVar3;
              uVar13 = extraout_var_02;
              if (*(int *)(param_1[0x1b] + 0x44) == 0) {
                DAT_0078cb74 = 0;
              }
            }
            local_24[0] = -1;
            piVar15 = local_24;
            WVar8 = FUN_00408bc8(0,CONCAT22(uVar13,0x1a));
            SendMessageA((HWND)param_1[0x32],0xa100,WVar8,(LPARAM)piVar15);
            iVar3 = local_24[0];
            if ((-1 < local_24[0]) && ((char)param_1[1] == '\0')) {
              iVar11 = FUN_0056d940(param_1[0x1b]);
              if (-1 < *(int *)(*(int *)(iVar11 + 0x7894) + 0x10 + iVar3 * 300)) {
                iVar11 = FUN_0056d940(param_1[0x1b]);
                SetTextColor((HDC)param_2[1],
                             *(COLORREF *)(*(int *)(iVar11 + 0x7894) + 0x10 + iVar3 * 300));
              }
              iVar11 = FUN_0056d940(param_1[0x1b]);
              SetBkColor((HDC)param_2[1],
                         *(COLORREF *)(*(int *)(iVar11 + 0x7894) + 0xc + iVar3 * 300));
              iVar11 = FUN_0056d940(param_1[0x1b]);
              pHVar12 = CreateSolidBrush(*(COLORREF *)
                                          (*(int *)(iVar11 + 0x7894) + 0xc + iVar3 * 300));
              param_2[3] = (int)pHVar12;
            }
          }
          *(undefined1 *)(param_1 + 0x35) = 0;
        }
        goto LAB_004e09f4;
      }
      if (iVar3 == 0x14e) goto LAB_004e01fc;
    }
  }
  else if (iVar3 < 0xb015) {
    if (iVar3 == 0xb014) {
      puStack_4c = (undefined1 *)(local_24 + 8);
      if (*(char *)(param_1[0x1b] + 0x55) != '\0') {
        puStack_4c = (undefined1 *)(local_24 + 8);
        GetWindowRect((HWND)param_1[0x15],(LPRECT)local_16);
        if (((*(char *)(param_1[0x1b] + 0x54) == '\0') && (*(int *)(param_1[0x1b] + 0x44) != 0)) &&
           (pHVar9 = GetFocus(), pHVar9 == *(HWND *)(*(int *)(param_1[0x1b] + 0x44) + 0x240))) {
          *(undefined1 *)(param_1[0x1b] + 0x54) = 1;
        }
        FUN_00517da0(local_3c);
        cVar1 = FUN_00407b88(local_16,local_3c);
        if (cVar1 == '\0') {
          iVar3 = param_1[0x1b];
          *(undefined1 *)(iVar3 + 0x55) = 0;
          *(undefined1 *)(iVar3 + 0x80) = 1;
          FUN_004dc100(param_1,param_2);
          iVar3 = param_1[0x1b];
          if (((iVar3 != 0) && (*(int *)(iVar3 + 0x44) != 0)) &&
             ((cVar1 = FUN_00404544(*(undefined4 *)(iVar3 + 0x44),PTR_PTR_00445c2c), cVar1 != '\0'
              && ((*(char *)(*(int *)(iVar3 + 0x44) + 0x276) == '\0' &&
                  (*(char *)(iVar3 + 0x54) == '\0')))))) {
            SendMessageA(*(HWND *)(*(int *)(iVar3 + 0x44) + 0x240),0xb1,0xffffffff,0);
          }
          FUN_004e12d8(param_1);
        }
      }
      goto LAB_004e09f4;
    }
    if (iVar3 == 0x317) {
      puStack_4c = (undefined1 *)(local_24 + 8);
      FUN_004d615c(param_1[0x15],param_1 + 0xf,param_1 + 3,param_1 + 9,param_1 + 7,param_1 + 0xb);
      *(undefined1 *)(param_1[0x1b] + 0x28) = 1;
      if (*(char *)((int)param_1 + 0x5d) == '\0') {
        (**(code **)(*param_1 + 0x10))();
      }
      if ((char)param_1[0x1a] == '\0') {
        iVar3 = param_1[0x1b];
        *(undefined1 *)(iVar3 + 0x28) = 0;
        *(undefined1 *)(iVar3 + 0x80) = 1;
        uVar2 = GetWindowLongA((HWND)param_1[0x15],-0x10);
        if ((uVar2 & 3) == 1) {
          FUN_004e1830(param_1);
        }
        else {
          FUN_004d6fd8(param_1[0x1b],param_1[0x15],(char)param_1[1]);
        }
        if (param_1[0x1b] != 0) {
          piVar15 = *(int **)(param_1[0x1b] + 0x44);
          if (((piVar15 == (int *)0x0) ||
              (cVar1 = FUN_00404544(piVar15,PTR_PTR_00445c2c), cVar1 == '\0')) ||
             (iVar3 = (**(code **)(*piVar15 + 0xcc))(), iVar3 < 0)) {
            FUN_004e15bc(param_1);
          }
          else {
            uVar2 = (uint)DAT_004e0a20;
            FUN_0043b8dc(*(undefined4 *)(param_1[0x1b] + 0x4c));
            uVar5 = FUN_00436ed0();
            iVar3 = *(int *)(*(int *)(param_1[0x1b] + 0x44) + 0x4c) + -3;
            puVar14 = local_34;
            (**(code **)(*param_1 + 0x1c))(param_1,local_34,*param_1,puVar14,iVar3,uVar5);
            iVar11 = FUN_0055aa54(local_34,0);
            FUN_00407b64(3,3,*(int *)(*(int *)(param_1[0x1b] + 0x44) + 0x48) - iVar11,puVar14,iVar3)
            ;
            uVar5 = (**(code **)(**(int **)(param_1[0x1b] + 0x44) + 0xcc))();
            FUN_004e0c10(param_1,uVar5,uVar2);
          }
          FUN_004d68c0(param_1[0x1b],0,param_1);
          pHVar4 = (HDC)param_2[1];
          rop = 0xcc0020;
          y1 = 0;
          x1 = 0;
          FUN_0043b8dc(*(undefined4 *)(param_1[0x1b] + 0x4c));
          hdcSrc = (HDC)FUN_00436ed0();
          iVar3 = (**(code **)(**(int **)(param_1[0x1b] + 0x4c) + 0x20))();
          iVar11 = (**(code **)(**(int **)(param_1[0x1b] + 0x4c) + 0x2c))();
          BitBlt(pHVar4,0,0,iVar11,iVar3,hdcSrc,x1,y1,rop);
          FUN_004e1300(param_1,pHVar4);
        }
      }
      goto LAB_004e09f4;
    }
    if (iVar3 == 0xa100) {
      if (*(short *)((int)param_2 + 6) == 2) {
        puStack_4c = (undefined1 *)(local_24 + 8);
        iVar3 = FUN_0056d940(param_1[0x1b]);
        if (iVar3 == param_2[2]) {
          FUN_004dc100(param_1,param_2);
          pHVar9 = (HWND)param_1[0x32];
          if (pHVar9 != (HWND)0x0) {
            uVar2 = GetWindowLongA(pHVar9,-0x10);
            SetWindowLongA(pHVar9,-0x10,uVar2 & 0xfffbffff | 0x800000);
            FUN_004d753c(param_1[0x32],1,0,param_1 + 0x34);
            param_1[0x32] = 0;
          }
        }
      }
      else if ((ushort)(*(short *)((int)param_2 + 6) - 0x1dU) < 2) {
        puStack_4c = (undefined1 *)(local_24 + 8);
        FUN_004dc100(param_1,param_2);
        FUN_004e19a0(param_1);
      }
      else {
        puStack_4c = (undefined1 *)(local_24 + 8);
        FUN_004dc100(param_1,param_2);
      }
      goto LAB_004e09f4;
    }
    if (iVar3 == 0xb012) goto LAB_004e01fc;
    if (iVar3 == 0xb013) {
      iVar3 = param_1[0x1b];
      puStack_4c = (undefined1 *)(local_24 + 8);
      if (*(char *)(iVar3 + 0x55) == '\0') {
        *(undefined1 *)(iVar3 + 0x55) = 1;
        *(undefined1 *)(iVar3 + 0x80) = 1;
        puStack_4c = (undefined1 *)(local_24 + 8);
        FUN_004dc100(param_1,param_2);
        iVar3 = param_1[0x1b];
        iVar11 = *(int *)(iVar3 + 0x44);
        if ((((iVar11 != 0) && (cVar1 = FUN_00404544(iVar11,PTR_PTR_00445c2c), cVar1 != '\0')) &&
            (*(char *)(iVar11 + 0x276) == '\0')) && (*(char *)(iVar3 + 0x54) == '\0')) {
          SendMessageA(*(HWND *)(iVar11 + 0x240),0xb1,0xffffffff,0);
        }
        FUN_004e12d8(param_1);
      }
      goto LAB_004e09f4;
    }
  }
  else {
    if (iVar3 == 0xb01b) {
LAB_004e0714:
      if (*(int *)(param_1[0x1b] + 0x44) == 0) {
        *(undefined1 *)(param_1[0x1b] + 0x54) = 0;
        puStack_4c = (undefined1 *)(local_24 + 8);
      }
      else {
        puStack_4c = (undefined1 *)(local_24 + 8);
        pHVar9 = GetFocus();
        *(bool *)(param_1[0x1b] + 0x54) =
             pHVar9 == *(HWND *)(*(int *)(param_1[0x1b] + 0x44) + 0x240);
      }
      *(undefined1 *)(param_1[0x1b] + 0x80) = 1;
      iVar3 = FUN_004e5c34(param_1,param_1[0x15],*param_2,param_2 + 2,param_2[1]);
      param_2[3] = iVar3;
      cVar1 = FUN_004d604c(param_1[0x1b],0);
      if (((cVar1 != '\0') && (*(int *)(param_1[0x1b] + 0x44) != 0)) &&
         ((cVar1 = FUN_004045b4(*(undefined4 *)(param_1[0x1b] + 0x44)), cVar1 != '\0' &&
          (*(char *)(*(int *)(param_1[0x1b] + 0x44) + 0x1a4) != '\0')))) {
        (**(code **)(*param_1 + 0x10))();
        iVar3 = *(int *)(param_1[0x1b] + 0x44);
        if (((iVar3 != 0) && (cVar1 = FUN_00404544(iVar3,PTR_PTR_00445c2c), cVar1 != '\0')) &&
           (*(char *)(iVar3 + 0x276) == '\0')) {
          SendMessageA(*(HWND *)(iVar3 + 0x240),0xb1,0xffffffff,0);
        }
        RedrawWindow((HWND)param_1[0x15],(RECT *)0x0,(HRGN)0x0,0x505);
      }
      FUN_004e19a0(param_1);
      goto LAB_004e09f4;
    }
    if (iVar3 == 0xb037) {
LAB_004e01fc:
      puStack_4c = (undefined1 *)(local_24 + 8);
      cVar1 = FUN_004e12ac(param_1);
      if (cVar1 == '\0') {
        iVar3 = FUN_004e5c34(param_1,param_1[0x15],*param_2,param_2 + 2,param_2[1]);
        param_2[3] = iVar3;
      }
      else {
        SendMessageA((HWND)param_1[0x15],0xb,0,0);
        *(undefined1 *)(param_1[0x1b] + 0x80) = 1;
        iVar3 = FUN_004e5c34(param_1,param_1[0x15],*param_2,param_2 + 2,param_2[1]);
        param_2[3] = iVar3;
        SendMessageA((HWND)param_1[0x15],0xb,1,0);
        RedrawWindow((HWND)param_1[0x15],(RECT *)0x0,(HRGN)0x0,0x101);
      }
      goto LAB_004e09f4;
    }
    if (iVar3 == 0xbc2b) {
      puStack_4c = (undefined1 *)(local_24 + 8);
      cVar1 = FUN_004e12ac(param_1);
      if (cVar1 == '\0') {
        iVar3 = FUN_004e5c34(param_1,param_1[0x15],*param_2,param_2 + 2,param_2[1]);
        param_2[3] = iVar3;
      }
      else {
        FUN_004e0b78(param_1,param_2);
      }
      goto LAB_004e09f4;
    }
    if (iVar3 == 0xbd11) {
      if (*(short *)((int)param_2 + 6) == 7) {
        PTR_LAB_00408cff_1_0077ade0._0_1_ = 1;
        puStack_4c = (undefined1 *)(local_24 + 8);
      }
      else {
        puStack_4c = (undefined1 *)(local_24 + 8);
        if (*(short *)((int)param_2 + 6) == 8) {
          PTR_LAB_00408cff_1_0077ade0._0_1_ = 0;
          *(undefined1 *)(param_1[0x1b] + 0x80) = 1;
          puStack_4c = (undefined1 *)(local_24 + 8);
          FUN_004e19a0(param_1);
        }
      }
      FUN_004dc100(param_1,param_2);
      goto LAB_004e09f4;
    }
  }
  puStack_4c = (undefined1 *)(local_24 + 8);
  FUN_004dc100(param_1,param_2);
LAB_004e09f4:
  puVar14 = puStack_4c;
  *in_FS_OFFSET = uStack_54;
  puStack_4c = &LAB_004e0a17;
  puStack_50 = (undefined1 *)0x4e0a0f;
  FUN_00405f08(local_24,PTR_LAB_004b2f50,puVar14);
  return;
}

