// rea decompile_all
// name: FUN_0050accc
// address: 0x50accc
// body: available
// range: 0x50accc-0x50ad0a inclusive
// range: 0x50b119-0x50b3f9 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0050accc(int *param_1,int *param_2)

{
  int *piVar1;
  char cVar2;
  WPARAM wParam;
  LRESULT LVar3;
  uint uVar4;
  int iVar5;
  undefined4 uVar6;
  HWND pHVar7;
  undefined2 extraout_var;
  int iVar8;
  undefined4 *puVar9;
  undefined4 *puVar10;
  byte bVar11;
  undefined4 auStackY_17fc [1505];
  RECT *pRVar12;
  HRGN pHVar13;
  LPARAM lParam;
  BOOL bErase;
  tagPAINTSTRUCT *lpPaint;
  tagPAINTSTRUCT *lpPaint_00;
  UINT UVar14;
  tagPAINTSTRUCT tStack_68;
  undefined4 uStack_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 auStack_1c [3];
  
  bVar11 = 0;
  iVar5 = param_1[0x83];
  if (iVar5 != 0) {
    if (*param_2 == 0xa100) {
      switch(*(undefined2 *)((int)param_2 + 6)) {
      case 1:
        FUN_0051cb88(param_1,param_2);
        break;
      case 2:
        iVar5 = FUN_0056d940(*(undefined4 *)(iVar5 + 0x288));
        if (iVar5 == param_2[2]) {
          (**(code **)(*param_1 + 0x80))();
        }
        FUN_0051cb88(param_1,param_2);
        break;
      case 3:
        iVar5 = FUN_0056d940(*(undefined4 *)(param_1[0x83] + 0x288));
        if ((iVar5 == param_2[2]) &&
           ((*(char *)((int)param_1 + 0x57) != '\0' || ((*(byte *)(param_1 + 7) & 0x10) != 0)))) {
          (**(code **)(*param_1 + 0x80))();
        }
        FUN_0051cb88(param_1,param_2);
        break;
      case 6:
        UVar14 = 0x105;
        pHVar13 = (HRGN)0x0;
        pRVar12 = (RECT *)0x0;
        pHVar7 = (HWND)FUN_00460b1c(param_1);
        RedrawWindow(pHVar7,pRVar12,pHVar13,UVar14);
        FUN_0051bf58(param_1);
        return;
      case 7:
        param_2[3] = 1;
        return;
      case 10:
        cVar2 = FUN_0056e41c(*(undefined4 *)(iVar5 + 0x288),0);
        if (cVar2 != '\0') {
          uVar4 = FUN_0056d954(*(undefined4 *)(param_1[0x83] + 0x288));
          param_2[3] = uVar4 & 0x7f;
          return;
        }
        break;
      case 0x13:
        cVar2 = FUN_0056e41c(*(undefined4 *)(iVar5 + 0x288),0);
        if (cVar2 != '\0') {
          iVar5 = FUN_0056d940(*(undefined4 *)(param_1[0x83] + 0x288));
          iVar5 = *(int *)(*(int *)(iVar5 + 0x7894) + 0x24 +
                          *(int *)(*(int *)(param_1[0x83] + 0x288) + 0x34) * 300);
          iVar8 = FUN_0056d940(*(int *)(param_1[0x83] + 0x288));
          if ((iVar5 + *(int *)(*(int *)(iVar8 + 0x7894) + 0x30 +
                               *(int *)(*(int *)(param_1[0x83] + 0x288) + 0x34) * 300) < 1) &&
             (cVar2 = FUN_0056e030(*(int *)(param_1[0x83] + 0x288)), cVar2 == '\0')) {
            iVar5 = 0;
          }
          else {
            iVar5 = 1;
          }
          param_2[3] = iVar5;
          return;
        }
        break;
      case 0x15:
        cVar2 = FUN_0056e41c(*(undefined4 *)(iVar5 + 0x288),0);
        if (cVar2 != '\0') {
          lParam = 0;
          wParam = FUN_00408bc8(0,CONCAT22(extraout_var,0x15));
          UVar14 = 0xa100;
          pHVar7 = (HWND)FUN_00460b1c(param_1[0x83]);
          LVar3 = SendMessageA(pHVar7,UVar14,wParam,lParam);
          param_2[3] = LVar3;
          return;
        }
        break;
      case 0x1a:
        if ((param_1[0x8f] == 0) || (*(int *)(param_1[0x8f] + 8) == 0)) {
          *(undefined4 *)param_2[2] = *(undefined4 *)(*(int *)(param_1[0x83] + 0x288) + 0x34);
          return;
        }
        uVar6 = FUN_0056d940(*(undefined4 *)(param_1[0x83] + 0x288));
        iVar5 = FUN_00566eac(uVar6,*(undefined4 *)(param_1[0x8f] + 8));
        piVar1 = (int *)param_2[2];
        *piVar1 = iVar5;
        if (iVar5 < 0) {
          *piVar1 = *(int *)(*(int *)(param_1[0x83] + 0x288) + 0x34);
          return;
        }
        return;
      case 0x22:
        cVar2 = FUN_0056e41c(*(undefined4 *)(iVar5 + 0x288),0);
        if (cVar2 != '\0') {
          if (((param_1[0x8f] == 0) || (*(int *)(param_1[0x8f] + 8) == 0)) ||
             (cVar2 = (**(code **)(**(int **)(*(int *)(param_1[0x83] + 0x288) + 0x4c) + 0x1c))(),
             cVar2 != '\0')) {
            FUN_0056e4c0(param_2,*(undefined4 *)(param_1[0x83] + 0x288));
            if (*(char *)(param_2[2] + 0x30) == '\x03') {
              *(undefined1 *)(*(int *)(param_1[0x83] + 0x288) + 0x28) = 1;
              return;
            }
            FUN_00407b64(0,0,0,&uStack_20,0);
            puVar9 = (undefined4 *)(param_2[2] + 0x24 + (uint)bVar11 * -8);
            *(undefined4 *)(param_2[2] + 0x20) = uStack_20;
            puVar10 = puVar9 + (uint)bVar11 * -2 + 1;
            *puVar9 = auStack_1c[(uint)bVar11 * -2];
            *puVar10 = auStack_1c[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1];
            puVar10[(uint)bVar11 * -2 + 1] =
                 (auStack_1c + (uint)bVar11 * -2 + (uint)bVar11 * -2 + 1)[(uint)bVar11 * -2 + 1];
          }
          else {
            puVar9 = (undefined4 *)param_2[2];
            *(undefined1 *)(puVar9 + 0xc) = 2;
            *puVar9 = *(undefined4 *)(*(int *)(param_1[0x83] + 0x288) + 0x4c);
            FUN_00407b80(0,0,&uStack_28);
            iVar5 = param_2[2];
            *(undefined4 *)(iVar5 + 8) = uStack_28;
            *(undefined4 *)(iVar5 + 0xc) = uStack_24;
          }
          piVar1 = (int *)param_2[2];
          if (*piVar1 == 0) {
            return;
          }
          if (*(char *)((int)piVar1 + 0x31) != '\0') {
            return;
          }
          piVar1[2] = piVar1[2] + param_1[0x10] + param_1[0x5b];
          piVar1[3] = piVar1[3] + param_1[0x11] + param_1[0x5b];
          if ((char)piVar1[0xc] == '\x01') {
            piVar1[8] = piVar1[2] - piVar1[8];
            piVar1[9] = piVar1[3] - piVar1[9];
            return;
          }
          return;
        }
        break;
      case 0x24:
        if (param_2[2] != 1) {
          if ((*(ushort *)(*(int *)(iVar5 + 0x288) + 0x56) & 2) == 2) {
            FUN_0056d4ac(*(int *)(iVar5 + 0x288),0);
          }
          param_2[3] = (uint)*(ushort *)(*(int *)(param_1[0x83] + 0x288) + 0x56);
          return;
        }
        iVar5 = FUN_0045d814(param_1);
        if (iVar5 + -1 < 0) {
          return;
        }
        iVar8 = 0;
        do {
          uVar6 = FUN_0045d7d8(param_1,iVar8);
          FUN_0051ca00(uVar6,0x24,1);
          iVar8 = iVar8 + 1;
          iVar5 = iVar5 + -1;
        } while (iVar5 != 0);
        return;
      case 0x3c:
        param_2[3] = *(int *)PTR_DAT_007870d0;
        return;
      }
    }
    else {
      cVar2 = FUN_0056e41c(*(undefined4 *)(iVar5 + 0x288),0);
      if (cVar2 != '\0') {
        iVar5 = *param_2;
        if (iVar5 < 0x211) {
          if (iVar5 == 0x210) {
            if ((((*(byte *)(param_1 + 7) & 0x10) == 0) && ((*(byte *)(param_1 + 7) & 1) == 0)) &&
               (((short)param_2[1] == 1 || ((short)param_2[1] == 2)))) {
              FUN_0045e4f8(param_1,param_2);
              if ((short)param_2[1] != 1) {
                return;
              }
              FUN_00517da8(param_1);
              if (param_2[2] == 0) {
                return;
              }
              FUN_0051c9dc(param_2[2],0x24,1);
              return;
            }
          }
          else if (iVar5 == 0xf) {
            if ((*(char *)((int)param_1 + 0x57) != '\0') || ((*(byte *)(param_1 + 7) & 0x10) != 0))
            {
              if (((*(byte *)(param_1 + 7) & 8) == 0) && (param_1[0xc] != 0)) {
                bErase = -1;
                pRVar12 = (RECT *)0x0;
                pHVar7 = (HWND)FUN_00460b1c(param_1);
                InvalidateRect(pHVar7,pRVar12,bErase);
              }
              lpPaint = &tStack_68;
              lpPaint_00 = &tStack_68;
              pHVar7 = (HWND)FUN_00460b1c(param_1);
              BeginPaint(pHVar7,lpPaint);
              pHVar7 = (HWND)FUN_00460b1c(param_1);
              EndPaint(pHVar7,lpPaint_00);
              param_2[3] = 0;
              return;
            }
          }
          else if ((((iVar5 == 0x200) && ((*(byte *)(param_1 + 7) & 0x10) == 0)) &&
                   (*(int *)PTR_DAT_00786e3c != 0)) &&
                  ((*(byte *)(*(int *)PTR_DAT_00786e3c + 0x1c) & 0x10) == 0)) {
            uVar6 = FUN_00460b1c(param_1);
            FUN_005681e0(*(undefined4 *)PTR_DAT_00786e3c,uVar6);
          }
        }
        else {
          if (iVar5 == 0x317) {
            FUN_0050a9d8(param_1,param_2);
            param_2[3] = 0;
            return;
          }
          if (iVar5 == 0xb012) {
            *(undefined1 *)(*(int *)(param_1[0x83] + 0x288) + 0x80) = 1;
          }
        }
      }
    }
  }
  FUN_0045e4f8(param_1,param_2);
  if ((param_1[0x83] != 0) &&
     (cVar2 = FUN_0056e41c(*(undefined4 *)(param_1[0x83] + 0x288),0), cVar2 != '\0')) {
    iVar5 = *param_2;
    if (iVar5 == 5) {
      FUN_0056ef4c(param_2,*(undefined4 *)(param_1[0x83] + 0x288));
    }
    else if (iVar5 == 0xb00b) {
      iVar5 = FUN_0056d940(*(undefined4 *)(param_1[0x83] + 0x288));
      cVar2 = FUN_00569988(*(undefined4 *)(iVar5 + 0xc4));
      if ((cVar2 == '\x01') && ((*(byte *)(param_1 + 7) & 8) == 0)) {
        if (*(char *)((int)param_1 + 0x57) == '\0') {
          iVar5 = FUN_0045d814(param_1);
          if (-1 < iVar5 + -1) {
            iVar8 = 0;
            do {
              uVar6 = FUN_0045d7d8(param_1,iVar8);
              cVar2 = FUN_00404544(uVar6,PTR_LAB_00455f20);
              if (cVar2 != '\0') {
                FUN_0045d7d8(param_1,iVar8);
                cVar2 = FUN_00460e20();
                if (cVar2 != '\0') {
                  FUN_0045d7d8(param_1,iVar8);
                  uVar6 = FUN_00460b1c();
                  FUN_0051c9dc(uVar6,0x21,0);
                }
              }
              iVar8 = iVar8 + 1;
              iVar5 = iVar5 + -1;
            } while (iVar5 != 0);
          }
        }
        else {
          iVar5 = FUN_0056d940(*(undefined4 *)(param_1[0x83] + 0x288));
          if (*(char *)(*(int *)(*(int *)(iVar5 + 0x6c) + 0x18) + 6) == '\0') {
            UVar14 = 0x585;
            pHVar13 = (HRGN)0x0;
            pRVar12 = (RECT *)0x0;
            pHVar7 = (HWND)FUN_00460b1c(param_1[0xc]);
            RedrawWindow(pHVar7,pRVar12,pHVar13,UVar14);
          }
          FUN_00460b1c(param_1);
          FUN_0051c03c();
        }
      }
    }
    else if ((((iVar5 == 0xb00c) && ((*(byte *)(param_1 + 7) & 8) == 0)) &&
             ((*(byte *)(param_1 + 7) & 1) == 0)) && (param_1[0xc] != 0)) {
      iVar5 = param_1[0xc];
      *(undefined1 *)(*(int *)(iVar5 + 0x288) + 0x80) = 1;
      UVar14 = 0x405;
      pHVar13 = (HRGN)0x0;
      pRVar12 = (RECT *)0x0;
      pHVar7 = (HWND)FUN_00460b1c(iVar5);
      RedrawWindow(pHVar7,pRVar12,pHVar13,UVar14);
    }
  }
  return;
}

