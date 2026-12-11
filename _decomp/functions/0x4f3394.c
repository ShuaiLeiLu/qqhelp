// rea decompile_all
// name: FUN_004f3394
// address: 0x4f3394
// body: available
// range: 0x4f3394-0x4f3b0f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004f3394(int param_1,int *param_2)

{
  ushort uVar1;
  uint uVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  HWND pHVar6;
  UINT UVar7;
  RECT *pRVar8;
  HRGN pHVar9;
  WPARAM WVar10;
  BOOL BVar11;
  LPARAM LVar12;
  undefined4 local_20;
  undefined4 local_1c;
  undefined1 local_18 [8];
  
  if ((*param_2 == 0xa100) && ((*(byte *)(*(int *)(param_1 + 0xac) + 0x1c) & 8) == 0)) {
    uVar1 = *(ushort *)((int)param_2 + 6);
    if (uVar1 < 7) {
      if (uVar1 == 6) {
        iVar5 = *(int *)(param_1 + 0x6c);
        if (*(char *)(iVar5 + 0x28) == '\0') {
          if ((*(ushort *)(iVar5 + 0x56) & 1) != 1) {
            return;
          }
          iVar5 = *(int *)(*(int *)(param_1 + 0x6c) + 0x44);
          if (iVar5 == 0) {
            return;
          }
          cVar3 = FUN_00404544(iVar5,PTR_LAB_00455f20);
          if (cVar3 == '\0') {
            return;
          }
          FUN_0051bf58(iVar5);
          return;
        }
        cVar3 = FUN_0056b834(iVar5,1);
        if (cVar3 != '\0') {
          return;
        }
        RedrawWindow(*(HWND *)(param_1 + 0x54),(RECT *)0x0,(HRGN)0x0,0x105);
        iVar5 = *(int *)(*(int *)(param_1 + 0x6c) + 0x44);
        if (iVar5 == 0) {
          return;
        }
        cVar3 = FUN_00404544(iVar5,PTR_LAB_00455f20);
        if (cVar3 == '\0') {
          return;
        }
        FUN_0051bf58(iVar5);
        return;
      }
      if (uVar1 == 1) {
        iVar5 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
        if (iVar5 == param_2[2]) {
          FUN_0056e4c0(param_2,*(undefined4 *)(param_1 + 0x6c));
          return;
        }
      }
      else if (uVar1 == 2) {
        iVar5 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
        if (iVar5 == param_2[2]) {
          FUN_0056e4c0(param_2,*(undefined4 *)(param_1 + 0x6c));
          return;
        }
      }
      else if ((uVar1 == 3) &&
              (iVar5 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c)), iVar5 == param_2[2])) {
        FUN_0056e4c0(param_2,*(undefined4 *)(param_1 + 0x6c));
        *(undefined1 *)(*(int *)(param_1 + 0x6c) + 0x80) = 1;
        return;
      }
    }
    else {
      if (uVar1 == 7) {
        param_2[3] = 1;
        return;
      }
      if (uVar1 == 0x12) {
        (**(code **)(**(int **)(param_1 + 0xac) + 0x80))();
      }
      else if (uVar1 == 0x3c) {
        param_2[3] = *(int *)PTR_DAT_007870d0;
        return;
      }
    }
  }
  if (*(int *)(param_1 + 0x6c) == 0) goto LAB_004f3aff;
  iVar5 = *param_2;
  if (iVar5 < 0x202) {
    if (iVar5 == 0x201) {
LAB_004f39e2:
      FUN_004f4208(param_1,(int)(short)param_2[2],(int)*(short *)((int)param_2 + 10));
      if (*(char *)(*(int *)(param_1 + 0xac) + 0x57) == '\0') {
        FUN_004e54ec(param_1,param_2);
        return;
      }
      while (0 < *(int *)(param_1 + 0x130)) {
        LVar12 = 0;
        WVar10 = 1;
        UVar7 = 0xb;
        pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0xac));
        SendMessageA(pHVar6,UVar7,WVar10,LVar12);
      }
      LVar12 = 0;
      WVar10 = 0;
      UVar7 = 0xb;
      pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0xac));
      SendMessageA(pHVar6,UVar7,WVar10,LVar12);
      FUN_004e54ec(param_1,param_2);
      LVar12 = 0;
      WVar10 = 1;
      UVar7 = 0xb;
      pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0xac));
      SendMessageA(pHVar6,UVar7,WVar10,LVar12);
      return;
    }
    if (iVar5 < 0xa2) {
      if (iVar5 == 0xa1) goto LAB_004f39e2;
      if (iVar5 == 0xb) {
        if (*(char *)(param_1 + 300) == '\0') {
          if (param_2[1] == 0) {
            *(int *)(param_1 + 0x130) = *(int *)(param_1 + 0x130) + 1;
          }
          else {
            *(int *)(param_1 + 0x130) = *(int *)(param_1 + 0x130) + -1;
          }
        }
      }
      else {
        if (iVar5 == 0xf) {
          FUN_004f4cbc(param_1,param_2);
          return;
        }
        if (iVar5 == 0x84) {
          FUN_004f4acc(param_1,param_2);
        }
        else if (iVar5 == 0x85) {
          return;
        }
      }
    }
    else {
      if (iVar5 == 0xa2) goto LAB_004f3a93;
      if (iVar5 == 0xa3) goto LAB_004f395c;
      if (iVar5 == 0xe9) {
        iVar5 = param_2[2];
        if (((*(uint *)(iVar5 + 4) & 2) != 0) &&
           (*(int *)(iVar5 + 0x10) != *(int *)(param_1 + 0x9c))) {
          *(undefined4 *)(param_1 + 0x9c) = *(undefined4 *)(param_2[2] + 0x10);
        }
        if (((*(uint *)(iVar5 + 4) & 4) != 0) &&
           (*(int *)(iVar5 + 0x14) != *(int *)(param_1 + 0xa0))) {
          *(undefined4 *)(param_1 + 0xa0) = *(undefined4 *)(param_2[2] + 0x14);
        }
        if (((*(uint *)(iVar5 + 4) & 1) != 0) &&
           ((*(int *)(iVar5 + 8) != *(int *)(param_1 + 0x94) ||
            (*(int *)(iVar5 + 0xc) != *(int *)(param_1 + 0x98))))) {
          if (*(int *)(iVar5 + 0xc) - *(int *)(iVar5 + 8) < 0) {
            *(undefined4 *)(param_1 + 0x94) = 0;
            *(undefined4 *)(param_1 + 0x98) = 0;
          }
          else {
            *(int *)(param_1 + 0x94) = *(int *)(iVar5 + 8);
            *(undefined4 *)(param_1 + 0x98) = *(undefined4 *)(iVar5 + 0xc);
          }
          if ((*(uint *)(iVar5 + 4) & 4) != 0) {
            if (*(int *)(*(int *)(param_1 + 0xac) + 0x210) != *(int *)(param_1 + 0x94)) {
              FUN_0044f79c();
            }
            iVar5 = *(int *)(param_1 + 0xac);
            uVar2 = *(uint *)(param_1 + 0x9c);
            if ((*(uint *)(iVar5 + 0x218) != uVar2) && (uVar2 < *(uint *)(iVar5 + 0x214))) {
              FUN_0044f744(iVar5,uVar2);
            }
            if (*(int *)(param_1 + 0x98) < *(int *)(*(int *)(param_1 + 0xac) + 0x218)) {
              FUN_0044f744();
            }
            if (*(int *)(*(int *)(param_1 + 0xac) + 0x214) != *(int *)(param_1 + 0x98)) {
              FUN_0044f7b4();
            }
          }
        }
        if (*(int *)(param_1 + 0x9c) < 0) {
          *(undefined4 *)(param_1 + 0x9c) = 0;
        }
        else {
          iVar5 = (*(int *)(param_1 + 0x98) - *(int *)(param_1 + 0x94)) + 1;
          if (iVar5 < *(int *)(param_1 + 0x9c)) {
            *(int *)(param_1 + 0x9c) = iVar5;
          }
        }
        iVar5 = *(int *)(param_1 + 0xa0);
        if (iVar5 < *(int *)(param_1 + 0x94)) {
          *(int *)(param_1 + 0xa0) = *(int *)(param_1 + 0x94);
        }
        else {
          iVar4 = FUN_0043db50(*(int *)(param_1 + 0x9c) + -1,0);
          if (*(int *)(param_1 + 0x98) - iVar4 < iVar5) {
            iVar5 = FUN_0043db50(*(int *)(param_1 + 0x9c) + -1,0);
            *(int *)(param_1 + 0xa0) = *(int *)(param_1 + 0x98) - iVar5;
          }
        }
        if (*(int *)(param_1 + 0x138) != 5) {
          *(undefined4 *)(param_1 + 0xa8) = *(undefined4 *)(param_1 + 0xa0);
        }
        if (*(char *)(*(int *)(param_1 + 0xac) + 0x57) == '\0') {
          FUN_004e54ec(param_1,param_2);
          return;
        }
        iVar5 = *(int *)(param_1 + 0x130);
        LVar12 = 0;
        WVar10 = 0;
        UVar7 = 0xb;
        pHVar6 = (HWND)FUN_00460b1c(*(int *)(param_1 + 0xac));
        SendMessageA(pHVar6,UVar7,WVar10,LVar12);
        FUN_004e54ec(param_1,param_2);
        while (0 < *(int *)(param_1 + 0x130)) {
          LVar12 = 0;
          WVar10 = 1;
          UVar7 = 0xb;
          pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0xac));
          SendMessageA(pHVar6,UVar7,WVar10,LVar12);
        }
        BVar11 = -1;
        pRVar8 = (RECT *)0x0;
        pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0xac));
        InvalidateRect(pHVar6,pRVar8,BVar11);
        UVar7 = 0x505;
        pHVar9 = (HRGN)0x0;
        pRVar8 = (RECT *)0x0;
        pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0xac));
        RedrawWindow(pHVar6,pRVar8,pHVar9,UVar7);
        while (*(int *)(param_1 + 0x130) < iVar5) {
          LVar12 = 0;
          WVar10 = 0;
          UVar7 = 0xb;
          pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0xac));
          SendMessageA(pHVar6,UVar7,WVar10,LVar12);
        }
        return;
      }
    }
  }
  else if (iVar5 < 0xb00d) {
    if (iVar5 == 0xb00c) {
      FUN_004e54ec(param_1,param_2);
      FUN_0056d9ec(*(undefined4 *)(param_1 + 0x6c),0);
      return;
    }
    if (iVar5 == 0x202) {
LAB_004f3a93:
      FUN_004f4458(param_1,(int)(short)param_2[2],(int)*(short *)((int)param_2 + 10));
    }
    else {
      if (iVar5 == 0x203) {
LAB_004f395c:
        if (*(char *)(*(int *)(param_1 + 0xac) + 0x57) == '\0') {
          FUN_004e54ec(param_1,param_2);
        }
        else {
          LVar12 = 0;
          WVar10 = 0;
          UVar7 = 0xb;
          pHVar6 = (HWND)FUN_00460b1c(*(int *)(param_1 + 0xac));
          SendMessageA(pHVar6,UVar7,WVar10,LVar12);
          FUN_004e54ec(param_1,param_2);
          LVar12 = 0;
          WVar10 = 1;
          UVar7 = 0xb;
          pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0xac));
          SendMessageA(pHVar6,UVar7,WVar10,LVar12);
        }
        FUN_00517da0(local_18);
        FUN_00459cf4(*(undefined4 *)(param_1 + 0xac),local_18,&local_20);
        FUN_004f4208(param_1,local_20,local_1c);
        FUN_004f4458(param_1,local_20,local_1c);
        return;
      }
      if (iVar5 == 0x215) {
        FUN_00517da0(local_18);
        FUN_00459cf4(*(undefined4 *)(param_1 + 0xac),local_18,&local_20);
        FUN_004f4458(param_1,local_20,local_1c);
      }
      else if (((iVar5 == 0x317) && (*(int *)PTR_DAT_00786e3c != 0)) &&
              (*(char *)(*(int *)PTR_DAT_00786e3c + 0x3c) != '\0')) {
        iVar5 = param_2[2];
        WVar10 = param_2[1];
        UVar7 = 0xf;
        pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0xac));
        SendMessageA(pHVar6,UVar7,WVar10,iVar5);
        FUN_0045b388(*(undefined4 *)(param_1 + 0xac),0x85,param_2[1],param_2[2]);
        return;
      }
    }
  }
  else {
    if (iVar5 == 0xb013) {
      FUN_004f3ec4(param_1);
      return;
    }
    if (iVar5 == 0xb014) {
      FUN_004f3ef4(param_1);
      return;
    }
    if (iVar5 == 0xb037) {
      iVar5 = *(int *)(param_1 + 0x130);
      if (*(char *)(*(int *)(param_1 + 0xac) + 0x57) == '\0') {
        FUN_004e54ec(param_1,param_2);
        return;
      }
      LVar12 = 0;
      WVar10 = 0;
      UVar7 = 0xb;
      pHVar6 = (HWND)FUN_00460b1c(*(int *)(param_1 + 0xac));
      SendMessageA(pHVar6,UVar7,WVar10,LVar12);
      FUN_004e54ec(param_1,param_2);
      while (0 < *(int *)(param_1 + 0x130)) {
        LVar12 = 0;
        WVar10 = 1;
        UVar7 = 0xb;
        pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0xac));
        SendMessageA(pHVar6,UVar7,WVar10,LVar12);
      }
      BVar11 = -1;
      pRVar8 = (RECT *)0x0;
      pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0xac));
      InvalidateRect(pHVar6,pRVar8,BVar11);
      UVar7 = 0x505;
      pHVar9 = (HRGN)0x0;
      pRVar8 = (RECT *)0x0;
      pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0xac));
      RedrawWindow(pHVar6,pRVar8,pHVar9,UVar7);
      while (*(int *)(param_1 + 0x130) < iVar5) {
        LVar12 = 0;
        WVar10 = 0;
        UVar7 = 0xb;
        pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0xac));
        SendMessageA(pHVar6,UVar7,WVar10,LVar12);
      }
      return;
    }
  }
  FUN_0056ef4c(param_2,*(undefined4 *)(param_1 + 0x6c));
LAB_004f3aff:
  FUN_004e54ec(param_1,param_2);
  return;
}

