// rea decompile_all
// name: FUN_004dc100
// address: 0x4dc100
// body: available
// range: 0x4dc100-0x4dc175 inclusive
// range: 0x4dc1ae-0x4dc752 inclusive
// range: 0x4dc76f-0x4dc9cc inclusive
// range: 0x4dc9d4-0x4dccdc inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4dc6ed (push 0x4dc753 followed by fs-segment stack chaining); handler 0x4dc753 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4dc927 (push 0x4dc9cd followed by fs-segment stack chaining); handler 0x4dc9cd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int * FUN_004dc100(int *param_1,int *param_2)

{
  char cVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  HDC pHVar5;
  int iVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  BOOL BVar10;
  HWND pHVar11;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar12;
  undefined4 uVar13;
  undefined4 uVar14;
  int y1;
  DWORD DVar15;
  undefined1 local_70 [2];
  undefined1 auStack_6e [2];
  undefined4 local_6c;
  tagRECT local_60;
  tagPAINTSTRUCT local_50;
  int local_10;
  HDC local_c;
  int *local_8;
  
  if ((*param_2 == 0xa100) && (*(short *)((int)param_2 + 6) == 7)) {
    param_2[3] = 1;
    return (int *)0x0;
  }
  local_8 = param_1;
  if ((param_1[0x1b] == 0) || (cVar1 = FUN_0056e41c(param_1[0x1b],0), cVar1 == '\0')) {
    piVar2 = (int *)FUN_004e2eec(local_8,param_2);
    return piVar2;
  }
  iVar6 = *param_2;
  if (iVar6 < 0x86) {
    if (iVar6 == 0x85) {
      BVar10 = IsWindowVisible((HWND)local_8[0x15]);
      if ((BVar10 != 0) && ((char)local_8[0x26] == '\0')) {
        if (*PTR_PTR_007867a0 != '\0') {
          return (int *)PTR_PTR_007867a0;
        }
        FUN_004d615c(local_8[0x15],local_8 + 0xf,local_8 + 3);
        piVar2 = (int *)FUN_0056b834(local_8[0x1b],0);
        if ((char)piVar2 != '\0') {
          return piVar2;
        }
        local_c = GetWindowDC((HWND)local_8[0x15]);
        if ((*(HDC *)(local_8[0x1b] + 0x5c) != local_c) &&
           (iVar6 = GetClipBox(local_c,&local_60), iVar6 == 1)) {
          piVar2 = (int *)ReleaseDC((HWND)local_8[0x15],local_c);
          return piVar2;
        }
        if (*(char *)(local_8[0x1b] + 0x80) != '\0') {
          if (*(char *)((int)local_8 + 0x5d) == '\0') {
            (**(code **)(*local_8 + 0x10))();
          }
          FUN_004d6fd8(local_8[0x1b],local_8[0x15],(char)local_8[1]);
        }
        local_10 = SaveDC(local_c);
        uVar14 = *in_FS_OFFSET;
        *in_FS_OFFSET = local_70 + -0x18;
        iVar6 = FUN_004d9580(local_8,local_8[0x15],0xffffffff,local_c);
        param_2[3] = iVar6;
        if ((local_c != (HDC)0x0) && (local_8[0x1b] != 0)) {
          uVar7 = (**(code **)(**(int **)(local_8[0x1b] + 0x4c) + 0x2c))();
          uVar8 = (**(code **)(**(int **)(local_8[0x1b] + 0x4c) + 0x20))();
          FUN_0043b8dc(*(undefined4 *)(local_8[0x1b] + 0x4c));
          uVar9 = FUN_00436ed0();
          uVar13 = 0;
          uVar12 = 0;
          FUN_004dcce0(local_8,local_70);
          FUN_00510a34(local_c,0,0,local_6c,uVar12,uVar13,uVar9,uVar8,uVar7);
        }
        *in_FS_OFFSET = uVar14;
        RestoreDC(local_c,local_10);
        piVar2 = (int *)ReleaseDC((HWND)local_8[0x15],local_c);
        return piVar2;
      }
    }
    else {
      switch(iVar6) {
      case 7:
      case 8:
        cVar1 = FUN_004d604c(local_8[0x1b],0);
        if ((((cVar1 == '\0') || (*(int *)(local_8[0x1b] + 0x44) == 0)) ||
            (cVar1 = FUN_00404544(*(undefined4 *)(local_8[0x1b] + 0x44),PTR_LAB_00455f20),
            cVar1 == '\0')) ||
           ((cVar1 = FUN_004045b4(*(undefined4 *)(local_8[0x1b] + 0x44)), cVar1 == '\0' ||
            (*(char *)(*(int *)(local_8[0x1b] + 0x44) + 0x1a4) == '\0')))) {
          piVar2 = (int *)FUN_004e2eec(local_8,param_2);
          return piVar2;
        }
        iVar6 = local_8[0x1b];
        *(undefined1 *)(iVar6 + 0x80) = 1;
        *(bool *)(iVar6 + 0x54) = *param_2 == 7;
        FUN_004e2eec(local_8,param_2);
        (**(code **)(*local_8 + 0x10))();
        piVar2 = (int *)RedrawWindow((HWND)local_8[0x15],(RECT *)0x0,(HRGN)0x0,0x501);
        return piVar2;
      case 0xb:
        if ((param_2[1] == 1) && ((char)local_8[0x30] != '\0')) {
          FUN_00517da8(*(undefined4 *)(local_8[0x1b] + 0x44));
          *(undefined1 *)(local_8 + 0x30) = 0;
        }
        break;
      case 0xc:
switchD_004dc16f_caseD_c:
        iVar6 = local_8[0x1b];
        *(undefined1 *)(iVar6 + 0x80) = 1;
        if (*(char *)(iVar6 + 0x28) == '\0') {
          RedrawWindow((HWND)local_8[0x15],(RECT *)0x0,(HRGN)0x0,0x405);
        }
        break;
      case 0xf:
        BVar10 = IsWindowVisible((HWND)local_8[0x15]);
        if ((BVar10 != 0) && ((char)local_8[0x26] == '\0')) {
          if (((HDC)param_2[1] != *(HDC *)(local_8[0x1b] + 0x5c)) &&
             (iVar6 = GetClipBox((HDC)param_2[1],&local_60), iVar6 == 1)) {
            return (int *)0x0;
          }
          if (((char)local_8[0x2c] != '\0') &&
             (BVar10 = IsWindowEnabled((HWND)local_8[0x15]), BVar10 == 0)) {
            BeginPaint((HWND)local_8[0x15],&local_50);
            local_c = GetWindowDC((HWND)local_8[0x15]);
            local_10 = SaveDC(local_c);
            uVar14 = *in_FS_OFFSET;
            *in_FS_OFFSET = local_70 + -0x18;
            DVar15 = 0xcc0020;
            iVar3 = 0;
            iVar6 = 0;
            FUN_0043b8dc(*(undefined4 *)(local_8[0x1b] + 0x4c));
            pHVar5 = (HDC)FUN_00436ed0();
            BitBlt(local_c,0,0,local_8[7],local_8[8],pHVar5,iVar6,iVar3,DVar15);
            *in_FS_OFFSET = uVar14;
            RestoreDC(local_c,local_10);
            piVar2 = (int *)ReleaseDC((HWND)local_8[0x15],local_c);
            return piVar2;
          }
          cVar1 = FUN_0056b834(local_8[0x1b],0);
          if ((cVar1 != '\0') ||
             ((*PTR_PTR_007867a0 != '\0' && (*(int *)(local_8[0x1b] + 0x5c) == 0)))) {
            BeginPaint((HWND)local_8[0x15],&local_50);
            piVar2 = (int *)EndPaint((HWND)local_8[0x15],&local_50);
            return piVar2;
          }
          iVar6 = FUN_004d9580(local_8,local_8[0x15],0xffffffff);
          param_2[3] = iVar6;
          if (*(char *)((int)local_8 + 0x5d) == '\0') {
            (**(code **)(*local_8 + 0x10))();
          }
        }
        break;
      case 0x14:
        BVar10 = IsWindowVisible((HWND)local_8[0x15]);
        if ((BVar10 != 0) && ((char)local_8[0x26] == '\0')) {
          if (((HDC)param_2[1] != *(HDC *)(local_8[0x1b] + 0x5c)) &&
             (iVar6 = GetClipBox((HDC)param_2[1],&local_60), iVar6 == 1)) {
            param_2[3] = 1;
            return (int *)0x0;
          }
          piVar2 = (int *)FUN_0056b834(local_8[0x1b],0);
          if ((char)piVar2 != '\0') {
            return piVar2;
          }
          if (*(char *)((int)local_8 + 0x5d) == '\0') {
            (**(code **)(*local_8 + 0x10))();
          }
          if (((char)local_8[0x2c] != '\0') &&
             (BVar10 = IsWindowEnabled((HWND)local_8[0x15]), BVar10 == 0)) {
            param_2[3] = 1;
            return (int *)0x0;
          }
          if (((5 < *(int *)PTR_DAT_00786a64) && (*PTR_PTR_007867a0 != '\0')) &&
             ((int *)param_2[1] != *(int **)(local_8[0x1b] + 0x5c))) {
            param_2[3] = 1;
            return (int *)param_2[1];
          }
        }
      }
    }
  }
  else if (iVar6 == 0x317) {
    iVar6 = FUN_004e5c34(local_8,local_8[0x15],0x317);
    param_2[3] = iVar6;
    if (iVar6 == 2) {
      return (int *)0x2;
    }
    FUN_004d615c(local_8[0x15],local_8 + 0xf,local_8 + 3);
    iVar6 = local_8[0x1b];
    *(undefined1 *)(iVar6 + 0x28) = 0;
    *(undefined1 *)(iVar6 + 0x80) = 1;
    local_c = (HDC)param_2[1];
    if (*(char *)((int)local_8 + 0x5d) == '\0') {
      (**(code **)(*local_8 + 0x10))();
    }
    if (local_8[0x1b] == 0) {
      return (int *)0x0;
    }
    FUN_004d6fd8(local_8[0x1b],local_8[0x15],(char)local_8[1]);
    if ((char)local_8[1] == '\0') {
      FUN_004d68c0(local_8[0x1b],0,local_8);
    }
    if ((param_2[2] & 4U) == 4) {
      FUN_00458aec(local_c,-local_8[0x22],-local_8[0x22]);
      iVar6 = (**(code **)(**(int **)(local_8[0x1b] + 0x4c) + 0x20))();
      iVar6 = iVar6 - local_8[0x22];
      iVar3 = (**(code **)(**(int **)(local_8[0x1b] + 0x4c) + 0x2c))();
      IntersectClipRect(local_c,0,0,iVar3 - local_8[0x22],iVar6);
    }
    else {
      (**(code **)(**(int **)(local_8[0x1b] + 0x4c) + 0x2c))();
      (**(code **)(**(int **)(local_8[0x1b] + 0x4c) + 0x20))();
      FUN_0043b8dc(*(undefined4 *)(local_8[0x1b] + 0x4c));
      FUN_00436ed0();
      uVar7 = 0;
      uVar14 = 0;
      FUN_004dcce0(local_8,local_70);
      FUN_00510a34(local_c,0,0,local_6c,uVar14,uVar7);
      iVar6 = FUN_004d9580(local_8,local_8[0x15],0xffffffff);
      param_2[3] = iVar6;
    }
    local_10 = SaveDC(local_c);
    FUN_00458aec(local_c,local_8[0x22],local_8[0x22]);
    if ((local_8[0x20] != 0) && (local_8[0x1f] != 0)) {
      iVar6 = local_8[0x1f];
      iVar3 = FUN_004d7ad8(iVar6,1,0);
      iVar3 = iVar3 * (uint)*(byte *)(iVar6 + 0x24);
      iVar6 = (**(code **)(**(int **)(local_8[0x1b] + 0x4c) + 0x20))();
      iVar3 = (iVar6 + local_8[0x22] * -2) - iVar3;
      iVar6 = local_8[0x20];
      iVar4 = FUN_004d7ad8(iVar6,1,0);
      iVar4 = iVar4 * (uint)*(byte *)(iVar6 + 0x24);
      iVar6 = (**(code **)(**(int **)(local_8[0x1b] + 0x4c) + 0x2c))();
      IntersectClipRect(local_c,0,0,(iVar6 + local_8[0x22] * -2) - iVar4,iVar3);
    }
    cVar1 = FUN_0056b7b0(local_8[0x1b]);
    if (cVar1 == '\0') {
      FUN_00407b64(0,0,local_8[7]);
      FUN_00510860(local_c,local_70,local_8[0x2d]);
    }
    else {
      DVar15 = 0xcc0020;
      y1 = 0;
      iVar4 = 0;
      FUN_0043b8dc(*(undefined4 *)(local_8[0x1b] + 0x4c));
      pHVar5 = (HDC)FUN_00436ed0();
      iVar6 = (**(code **)(**(int **)(local_8[0x1b] + 0x4c) + 0x20))();
      iVar3 = (**(code **)(**(int **)(local_8[0x1b] + 0x4c) + 0x2c))();
      BitBlt(local_c,0,0,iVar3,iVar6,pHVar5,iVar4,y1,DVar15);
    }
    iVar6 = *(int *)(local_8[0x1b] + 0x44);
    cVar1 = FUN_00404544(iVar6,PTR_LAB_00448124);
    if (cVar1 == '\0') {
      SendMessageA((HWND)local_8[0x15],0xf,(WPARAM)local_c,0);
    }
    else {
      iVar6 = (**(code **)(**(int **)(iVar6 + 0x218) + 0x14))();
      if (iVar6 != 0) {
        SendMessageA((HWND)local_8[0x15],0xf,(WPARAM)local_c,0);
      }
    }
    SendMessageA((HWND)local_8[0x15],0x318,(WPARAM)local_c,0x24);
    RestoreDC(local_c,local_10);
    piVar2 = (int *)(*(int *)(local_8[0x1b] + 0x50) + -10);
    if (piVar2 != (int *)0x0) {
      return piVar2;
    }
  }
  else if (iVar6 == 0xa100) {
    piVar2 = (int *)FUN_004dd0a8(local_8,param_2);
    if ((char)piVar2 != '\0') {
      return piVar2;
    }
  }
  else if ((iVar6 == 0xb00c) || (iVar6 == 0xb00e)) goto switchD_004dc16f_caseD_c;
  FUN_004e2eec(local_8,param_2);
  iVar6 = *param_2;
  if (0x197 < iVar6) {
    if (iVar6 < 0xb013) {
      if (iVar6 == 0x200) {
        if (*(int *)PTR_DAT_00786e3c == 0) {
          return (int *)PTR_DAT_00786e3c;
        }
        if ((*(byte *)(*(int **)PTR_DAT_00786e3c + 7) & 0x10) != 0) {
          return *(int **)PTR_DAT_00786e3c;
        }
        BVar10 = IsWindowEnabled((HWND)local_8[0x15]);
        if (BVar10 == 0) {
          return (int *)0x0;
        }
        if (local_8[0x15] != *(int *)(*(int *)PTR_DAT_00786e3c + 0x70)) {
          FUN_005681e0(*(undefined4 *)PTR_DAT_00786e3c,local_8[0x15]);
        }
        piVar2 = (int *)FUN_0056d954(local_8[0x1b]);
        if ((char)piVar2 != '\0') {
          return piVar2;
        }
        pHVar11 = GetCapture();
        if (pHVar11 == (HWND)0x0) {
          return (int *)0x0;
        }
        piVar2 = (int *)FUN_004d6f10(local_8,1);
        return piVar2;
      }
      if (iVar6 != 0x201) {
        if ((int *)(iVar6 + -0x210) != (int *)0x0) {
          return (int *)(iVar6 + -0x210);
        }
        piVar2 = (int *)(uint)(ushort)((short)param_2[1] - 3);
        if (1 < (ushort)((short)param_2[1] - 1U)) {
          return piVar2;
        }
        if ((short)param_2[1] != 1) {
          return piVar2;
        }
        piVar2 = (int *)FUN_0056d940(local_8[0x1b]);
        if ((*(byte *)((int)piVar2 + 0x75) & 4) == 0) {
          return piVar2;
        }
        *(undefined1 *)(local_8 + 0x30) = 1;
        return local_8;
      }
    }
    else {
      if (iVar6 - 0xb013U < 2) {
        if (local_8[0x1b] == 0) {
          return (int *)0x0;
        }
        piVar2 = (int *)FUN_0056ef4c(param_2,local_8[0x1b]);
        return piVar2;
      }
      if (iVar6 == 0xb02c) {
        *(undefined1 *)(local_8 + 0x30) = 1;
        return local_8;
      }
      if (1 < iVar6 - 0xbd00U) {
        return (int *)(iVar6 + -0xbd02);
      }
    }
    goto LAB_004dcc09;
  }
  if (iVar6 != 0x197) {
    if (iVar6 < 0x100) {
      if (iVar6 == 5) {
        BVar10 = IsWindowVisible((HWND)local_8[0x15]);
        if (BVar10 == 0) {
          return (int *)0x0;
        }
        piVar2 = (int *)SendMessageA((HWND)local_8[0x15],0x85,0,0);
        return piVar2;
      }
      if (iVar6 == 0x30) {
LAB_004dcc09:
        if ((char)local_8[0x17] == '\0') {
          piVar2 = (int *)FUN_004d6f10(local_8,1);
          return piVar2;
        }
        return local_8;
      }
      if ((int *)(iVar6 + -0xc2) != (int *)0x0) {
        return (int *)(iVar6 + -0xc2);
      }
    }
    else {
      if (iVar6 - 0x100U < 2) goto LAB_004dcc09;
      if (1 < iVar6 - 0x180U) {
        if (iVar6 == 0x186) {
          piVar2 = (int *)FUN_004d6f10(local_8,1);
          return piVar2;
        }
        if ((int *)(iVar6 + -0x18e) != (int *)0x0) {
          return (int *)(iVar6 + -0x18e);
        }
        iVar6 = ((int *)local_8[0x1b])[0x11];
        if (iVar6 == 0) {
          return (int *)local_8[0x1b];
        }
        piVar2 = (int *)FUN_00404544(iVar6,PTR_LAB_00448124);
        if ((char)piVar2 == '\0') {
          return piVar2;
        }
        if (param_2[3] != 0) {
          return piVar2;
        }
        piVar2 = (int *)(**(code **)(**(int **)(*(int *)(local_8[0x1b] + 0x44) + 0x218) + 0x14))();
        if (piVar2 == (int *)0x0) {
          param_2[3] = -1;
          return (int *)0x0;
        }
        return piVar2;
      }
    }
  }
  piVar2 = (int *)FUN_004d6f10(local_8,1);
  return piVar2;
}

