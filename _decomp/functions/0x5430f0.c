// rea decompile_all
// name: FUN_005430f0
// address: 0x5430f0
// body: available
// range: 0x5430f0-0x543ad3 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005430f0(int param_1,int param_2)

{
  short sVar1;
  int *piVar2;
  bool bVar3;
  undefined *puVar4;
  char cVar5;
  uint uVar6;
  HWND pHVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  undefined4 uVar11;
  RECT *pRVar12;
  WPARAM wParam;
  HRGN pHVar13;
  LPARAM lParam;
  BOOL BVar14;
  UINT UVar15;
  undefined1 auStack_20 [4];
  int iStack_1c;
  int aiStack_18 [2];
  
  piVar2 = *(int **)(param_1 + 0x264);
  if (*(char *)((int)piVar2 + 0x22f) != '\x01') {
    sVar1 = *(short *)(param_2 + 4);
    if (sVar1 == -0xfee) {
      (**(code **)(*piVar2 + 0x80))();
    }
    else if (sVar1 == -0xfe0) {
      if ((*(int *)(*(int *)PTR_DAT_007870d0 + 0x44) != *(int *)(param_1 + 0x264)) &&
         (iVar9 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0)),
         *(char *)(*(int *)(*(int *)(iVar9 + 0x6c) + 0x20) + 6) != '\0')) {
        uVar11 = FUN_0055a96c();
        FUN_0055a99c(0);
        FUN_0052f9ec(param_1);
        (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
        FUN_0055a99c(uVar11);
        return;
      }
    }
    else if (sVar1 == -0xfd0) {
      if (((*(int *)(*(int *)(param_1 + 0x264) + 0x30) == 0) && (*(int *)(param_1 + 0x230) != 0)) &&
         (*(char *)(*(int *)(param_1 + 0x230) + 0xf4) != '\0')) {
        uVar11 = FUN_0055a96c();
        FUN_0055a99c(0);
        FUN_0052fc44(param_1);
        (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
        FUN_0055a99c(uVar11);
        return;
      }
    }
    else if (sVar1 == -0xee0) {
      if ((*(uint *)(param_1 + 0x244) & 0x200) == 0x200) {
        *(uint *)(param_1 + 0x244) = *(uint *)(param_1 + 0x244) & 0xfffffdff;
        if (*(int *)(param_1 + 0x280) != 0) {
          *(undefined1 *)(*(int *)(param_1 + 0x280) + 0x28) = 0;
        }
        uVar11 = FUN_0055a96c();
        FUN_0055a99c(0);
        (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
        FUN_0055a99c(uVar11);
        return;
      }
      if (piVar2 != *(int **)(*(int *)PTR_DAT_007870d0 + 0x44)) {
        pHVar7 = (HWND)FUN_00460b1c(piVar2);
        BVar14 = IsIconic(pHVar7);
        if (BVar14 != 0) {
          uVar11 = FUN_0055a96c();
          FUN_0055a99c(0);
          FUN_0052fc44(param_1);
          if ((*(int *)(param_1 + 0x280) == 0) || (*(int *)(*(int *)(param_1 + 0x280) + 0x18) != 0))
          {
            (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
          }
          else {
            (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
            *(undefined1 *)(param_1 + 0x238) = 0;
            FUN_0054afdc(*(undefined4 *)(param_1 + 0x280),1,0xff);
          }
          FUN_0055a99c(uVar11);
          return;
        }
        if (((*(int *)(param_1 + 0x280) != 0) && (*(int *)(*(int *)(param_1 + 0x280) + 0x18) == 0))
           || ((*(int *)(param_1 + 0x280) == 0 && (cVar5 = FUN_005348a4(param_1), cVar5 != '\0'))))
        {
          if (*(int *)(param_1 + 0x280) != 0) {
            FUN_00414340(param_1 + 0x280);
          }
          FUN_0053cfe4(param_1,1);
          FUN_00531528(param_1,0);
        }
      }
    }
  }
  if (((*(char *)(param_1 + 0x49) == '\x01') &&
      (cVar5 = (**(code **)(**(int **)(param_1 + 0x264) + 0x50))(), cVar5 != '\0')) &&
     ((char)PTR_LAB_00408cff_1_0077aebc == '\0')) {
    uVar6 = *(uint *)(param_2 + 4) & 0xfff0;
    if (uVar6 == 0xf010) {
      pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
      SetCapture(pHVar7);
      PTR_LAB_00408cff_1_0077aec0._0_1_ = 1;
      DAT_0078cc44 = 1;
    }
    else if (uVar6 == 0xf000) {
      pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
      SetCapture(pHVar7);
      DAT_0078cc68 = 0;
      PTR_LAB_00408cff_1_0077aec0._0_1_ = 1;
      DAT_0078cc44 = 0;
    }
  }
  cVar5 = *(char *)(*(int *)(param_1 + 0x264) + 0x22f);
  if (cVar5 != '\x01') {
    if (cVar5 == '\x02') {
      (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
      iVar9 = *(int *)(param_2 + 4);
      if (((iVar9 == 0xf020) || (iVar9 == 0xf030)) || (iVar9 == 0xf120)) {
        iVar9 = *(int *)PTR_DAT_007872e8;
        *(undefined1 *)(*(int *)(iVar9 + 0xc0) + 0x80) = 1;
        puVar4 = PTR_DAT_007872e8;
        *(undefined4 *)(iVar9 + 0x268) = 0xffffffff;
        lParam = 0;
        wParam = 0;
        UVar15 = 0x85;
        pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264),puVar4);
        SendMessageA(pHVar7,UVar15,wParam,lParam);
        if ((*(int *)(param_2 + 4) == 0xf030) && (*(int *)(param_1 + 0x280) != 0)) {
          FUN_0054afdc(*(undefined4 *)(param_1 + 0x280),1,0xff);
        }
      }
      goto LAB_00543a6a;
    }
    if ((*(int *)(param_2 + 4) == 0xf030) && (*(int *)(param_1 + 0x280) != 0)) {
      iVar9 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
      cVar5 = FUN_00569920(*(undefined4 *)(iVar9 + 0xc4),2);
      if ((cVar5 != '\0') || (*(int *)(param_2 + 4) == 0xf120)) {
        FUN_00414340(param_1 + 0x280);
      }
    }
    (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
    iVar9 = *(int *)(param_2 + 4);
    if (iVar9 != 0xf030) {
      if (iVar9 == 0xf100) {
        if (((*(short *)(param_2 + 8) == 0x20) && (cVar5 = FUN_0053a434(param_1), cVar5 != '\0')) &&
           (cVar5 = FUN_005314f0(param_1), cVar5 != '\0')) {
          pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
          BVar14 = IsIconic(pHVar7);
          if (BVar14 == 0) {
            FUN_00539800(param_1,auStack_20);
            iVar9 = FUN_005322d8(param_1,1);
            iVar10 = FUN_0055aa68(param_1 + 0x86,0);
            iVar10 = iStack_1c + iVar9 + iVar10;
            uVar11 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
            iVar9 = FUN_00530800(uVar11,*(undefined4 *)(param_1 + 0x280),1);
            FUN_00539800(param_1,aiStack_18);
            FUN_0053990c(param_1,iVar9 + aiStack_18[0],iVar10);
          }
          else {
            FUN_00539800(param_1,auStack_20);
            iVar9 = FUN_005322d8(param_1,1);
            iVar10 = FUN_0055aa68(param_1 + 0x86,0);
            iVar10 = iStack_1c + iVar9 + iVar10 + -0x10;
            uVar11 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
            iVar9 = FUN_00530800(uVar11,*(undefined4 *)(param_1 + 0x280),1);
            FUN_00539800(param_1,aiStack_18);
            FUN_0053990c(param_1,iVar9 + aiStack_18[0],iVar10);
          }
        }
        goto LAB_00543a6a;
      }
      if (iVar9 != 0xf120) goto LAB_00543a6a;
    }
    cVar5 = (**(code **)(**(int **)(param_1 + 0x26c) + 0x48))();
    if (cVar5 != '\0') {
      *(undefined4 *)(param_1 + 0x34) = 9;
    }
    FUN_0053621c(param_1,0,1);
    if (*(int *)(param_2 + 4) == 0xf120) {
      *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x80) = 1;
      cVar5 = FUN_005314f0(param_1);
      if (cVar5 == '\0') {
        BVar14 = -1;
        pHVar13 = (HRGN)0x0;
        pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        SetWindowRgn(pHVar7,pHVar13,BVar14);
      }
      else {
        iVar9 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
        if (iVar9 != 0) {
          FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
          cVar5 = FUN_00568d64();
          if ((((cVar5 != '\0') && (*(char *)(param_1 + 0x69) != '\0')) &&
              ((*(char *)(param_1 + 0x68) != '\0' &&
               ((*(int *)(*(int *)(param_1 + 0x264) + 0x30) == 0 &&
                (*(char *)(*(int *)(param_1 + 0x264) + 0x22f) != '\x01')))))) &&
             (FUN_0053cfe4(param_1,1), *(int *)(param_1 + 0x280) != 0)) {
            *(undefined1 *)(param_1 + 0x238) = 0;
            FUN_0054afdc(*(undefined4 *)(param_1 + 0x280),1,0xff);
          }
        }
        UVar15 = 0x481;
        pHVar13 = (HRGN)0x0;
        pRVar12 = (RECT *)0x0;
        pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        RedrawWindow(pHVar7,pRVar12,pHVar13,UVar15);
      }
    }
    goto LAB_00543a6a;
  }
  if ((*(char *)(*(int *)(param_1 + 0x264) + 0x22b) == '\x02') && (*(int *)(param_2 + 4) != 0xf030))
  {
    bVar3 = true;
  }
  else {
    bVar3 = false;
  }
  if ((bVar3) && (*(int *)PTR_DAT_007872e8 != 0)) {
    FUN_0056d6bc(*(undefined4 *)(*(int *)PTR_DAT_007872e8 + 0xc0));
  }
  uVar6 = *(uint *)(param_2 + 4) & 0xfff0;
  if (uVar6 < 0xf061) {
    if (uVar6 == 0xf060) {
      if (*(int *)PTR_DAT_007872e8 != 0) {
        if (((*(int *)PTR_DAT_007872e8 != 0) && (*(int *)(*(int *)PTR_DAT_007872e8 + 600) != 0)) &&
           (bVar3)) {
          FUN_00534678(CONCAT31((int3)((uint)*(int *)PTR_DAT_007872e8 >> 8),1));
        }
        *(undefined1 *)(*(int *)PTR_DAT_007872e8 + 0x237) = 1;
        (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
        if (((*(byte *)(*(int *)(param_1 + 0x264) + 0x1c) & 8) == 0) &&
           ((*(byte *)(param_1 + 0x1c) & 8) == 0)) {
          FUN_0053621c(param_1,0,0);
        }
        *(undefined1 *)(*(int *)PTR_DAT_007872e8 + 0x237) = 0;
        if (*(int *)PTR_DAT_007872e8 == 0) {
          return;
        }
        if (*(int *)(*(int *)PTR_DAT_007872e8 + 600) == 0) {
          return;
        }
        if (bVar3) {
          FUN_00534678(CONCAT31((int3)((uint)*(int *)PTR_DAT_007872e8 >> 8),1));
          return;
        }
        return;
      }
    }
    else {
      if (uVar6 == 0xf020) {
        (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
        if (bVar3) {
          FUN_00534678(1);
        }
        FUN_00547738(*(undefined4 *)(param_1 + 0x26c),1);
        iVar9 = *(int *)(param_1 + 0xc0);
        *(undefined1 *)(iVar9 + 0x80) = 1;
        FUN_00534678(CONCAT31((int3)((uint)iVar9 >> 8),1));
        return;
      }
      if (uVar6 == 0xf030) {
        iVar9 = -0x10;
        DAT_0077aed8 = param_1;
        pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        uVar6 = GetWindowLongA(pHVar7,iVar9);
        uVar6 = uVar6 & 0xefffffff;
        iVar9 = -0x10;
        pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        SetWindowLongA(pHVar7,iVar9,uVar6);
        (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
        iVar9 = -0x10;
        pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        uVar6 = GetWindowLongA(pHVar7,iVar9);
        uVar6 = uVar6 | 0x10000000;
        iVar9 = -0x10;
        pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        SetWindowLongA(pHVar7,iVar9,uVar6);
        UVar15 = 0x506;
        pHVar13 = (HRGN)0x0;
        pRVar12 = (RECT *)0x0;
        pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        RedrawWindow(pHVar7,pRVar12,pHVar13,UVar15);
        if ((*(int *)PTR_DAT_007872e8 != 0) && (*(int *)(*(int *)PTR_DAT_007872e8 + 600) != 0)) {
          FUN_00534678(CONCAT31((int3)((uint)*(int *)PTR_DAT_007872e8 >> 8),1));
        }
        FUN_00547738(*(undefined4 *)(param_1 + 0x26c),1);
        return;
      }
LAB_0054373d:
      (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
    }
  }
  else if (uVar6 != 0xf100) {
    if (uVar6 == 0xf120) {
      if (*(char *)(*(int *)(param_1 + 0x264) + 0x22b) == '\x01') {
        bVar3 = true;
      }
      if ((char)PTR_LAB_00408cff_1_0077aed4 != '\0') {
        return;
      }
      (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
      *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x80) = 1;
      if (*(char *)(param_1 + 0x68) != '\0') {
        iVar9 = -0x10;
        pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        uVar6 = GetWindowLongA(pHVar7,iVar9);
        uVar6 = uVar6 & 0xfff7ffff;
        iVar9 = -0x10;
        pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        SetWindowLongA(pHVar7,iVar9,uVar6);
      }
      UVar15 = 0x505;
      pHVar13 = (HRGN)0x0;
      pRVar12 = (RECT *)0x0;
      pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
      RedrawWindow(pHVar7,pRVar12,pHVar13,UVar15);
      if ((*(int *)PTR_DAT_007872e8 != 0) &&
         (iVar9 = FUN_0047474c(*(undefined4 *)(*(int *)PTR_DAT_007872e8 + 0x264)), -1 < iVar9 + -1))
      {
        iVar10 = 0;
        do {
          iVar8 = FUN_00474798(*(undefined4 *)(*(int *)PTR_DAT_007872e8 + 0x264),iVar10);
          if (iVar8 != *(int *)(param_1 + 0x264)) {
            iVar8 = FUN_00474798(*(undefined4 *)(*(int *)PTR_DAT_007872e8 + 0x264),iVar10);
            if (*(char *)(iVar8 + 0x22b) == '\x02') {
              uVar11 = FUN_00474798(*(undefined4 *)(*(int *)PTR_DAT_007872e8 + 0x264),iVar10);
              FUN_00474dc0(uVar11,0);
            }
            UVar15 = 0x506;
            pHVar13 = (HRGN)0x0;
            pRVar12 = (RECT *)0x0;
            FUN_00474798(*(undefined4 *)(*(int *)PTR_DAT_007872e8 + 0x264),iVar10);
            pHVar7 = (HWND)FUN_00460b1c();
            RedrawWindow(pHVar7,pRVar12,pHVar13,UVar15);
          }
          iVar10 = iVar10 + 1;
          iVar9 = iVar9 + -1;
        } while (iVar9 != 0);
      }
      if (bVar3) {
        FUN_00534678(1);
      }
      FUN_00547738(*(undefined4 *)(param_1 + 0x26c),1);
      return;
    }
    goto LAB_0054373d;
  }
  if (*(int *)PTR_DAT_007872e8 != 0) {
    FUN_0056d8b8(*(undefined4 *)(*(int *)PTR_DAT_007872e8 + 0xc0),0);
  }
LAB_00543a6a:
  if (*(short *)(param_2 + 4) == -0xfe0) {
    iVar9 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
    if (*(char *)(*(int *)(*(int *)(iVar9 + 0x6c) + 0x20) + 6) != '\0') {
      *(undefined1 *)(param_1 + 0x23b) = 0;
    }
    iVar9 = *(int *)(param_1 + 0x280);
    if (((iVar9 != 0) && (*(int *)(iVar9 + 0x18) != 0)) &&
       ((*(uint *)(param_1 + 0x244) & 0x100) != 0x100)) {
      *(undefined1 *)(iVar9 + 0x28) = 1;
      FUN_00414340(iVar9 + 0x18);
      *(undefined1 *)(*(int *)(param_1 + 0x280) + 0x28) = 0;
    }
  }
  return;
}

