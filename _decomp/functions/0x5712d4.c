// rea decompile_all
// name: FUN_005712d4
// address: 0x5712d4
// body: available
// range: 0x5712d4-0x571304 inclusive
// range: 0x571409-0x571745 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005712d4(int *param_1,int *param_2)

{
  HDC hdc;
  char cVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  HWND pHVar7;
  int iVar8;
  RECT *lprcUpdate;
  UINT UVar9;
  HRGN hrgnUpdate;
  WPARAM WVar10;
  tagPAINTSTRUCT *lpPaint;
  tagPAINTSTRUCT *lpPaint_00;
  LPARAM LVar11;
  tagPAINTSTRUCT tStack_50;
  
  if (*param_2 == 0xa100) {
    switch(*(undefined2 *)((int)param_2 + 6)) {
    default:
      cVar1 = FUN_0056e4c0(param_2,param_1[0x88]);
      if (cVar1 != '\0') {
        return;
      }
      break;
    case 1:
      iVar8 = FUN_0056d940(param_1[0x88]);
      if (iVar8 == param_2[2]) {
        FUN_0056ef4c(param_2,param_1[0x88]);
        return;
      }
      break;
    case 2:
      iVar8 = FUN_0056d940(param_1[0x88]);
      if (iVar8 == param_2[2]) {
        FUN_0056ef4c(param_2,param_1[0x88]);
        return;
      }
      break;
    case 3:
      iVar8 = FUN_0056d940(param_1[0x88]);
      if (iVar8 == param_2[2]) {
        FUN_0056ef4c(param_2,param_1[0x88]);
        if (*PTR_PTR_007867a0 != '\0') {
          return;
        }
        cVar1 = FUN_00460e20(param_1);
        if (cVar1 == '\0') {
          return;
        }
        if (*(char *)((int)param_1 + 0x57) == '\0') {
          return;
        }
        UVar9 = 0x405;
        hrgnUpdate = (HRGN)0x0;
        lprcUpdate = (RECT *)0x0;
        pHVar7 = (HWND)FUN_00460b1c(param_1);
        RedrawWindow(pHVar7,lprcUpdate,hrgnUpdate,UVar9);
        return;
      }
      break;
    case 0x13:
      param_2[2] = 0;
      return;
    case 0x15:
      cVar1 = FUN_0056e41c(param_1[0x88],0);
      if (cVar1 == '\0') {
        iVar8 = FUN_004358a0(param_1[0x1c]);
        param_2[3] = iVar8;
        return;
      }
    }
  }
  cVar1 = FUN_0051cab4(param_1);
  if ((cVar1 == '\0') || (cVar1 = FUN_0056e41c(param_1[0x88],0), cVar1 == '\0')) {
    FUN_0045e4f8(param_1,param_2);
    goto LAB_0057172b;
  }
  iVar8 = *param_2;
  if (iVar8 < 0x318) {
    if (iVar8 == 0x317) {
      *(undefined1 *)(param_1[0x88] + 0x28) = 0;
      hdc = (HDC)param_2[1];
      (**(code **)(*param_1 + 0xe8))();
      FUN_00527f4c(param_1[0x88],0,DAT_00571748);
      iVar8 = (uint)((char)param_1[0x83] != '\0') * (*(byte *)((int)param_1 + 0x1a5) + 1);
      if ((param_2[2] & 4U) == 4) {
        FUN_00458aec(hdc,-iVar8,-iVar8);
        iVar2 = (**(code **)(**(int **)(param_1[0x88] + 0x4c) + 0x20))();
        iVar2 = iVar2 - iVar8;
        iVar3 = (**(code **)(**(int **)(param_1[0x88] + 0x4c) + 0x2c))();
        IntersectClipRect(hdc,0,0,iVar3 - iVar8,iVar2);
      }
      else {
        uVar4 = (**(code **)(**(int **)(param_1[0x88] + 0x4c) + 0x2c))();
        uVar5 = (**(code **)(**(int **)(param_1[0x88] + 0x4c) + 0x20))();
        FUN_0043b8dc(*(undefined4 *)(param_1[0x88] + 0x4c));
        uVar6 = FUN_00436ed0();
        FUN_00510a34(hdc,0,0,iVar8,0,0,uVar6,uVar5,uVar4);
      }
      FUN_00570bf0(param_1,hdc);
      return;
    }
    if (iVar8 == 0xf) {
      if ((*PTR_PTR_007867a0 != '\0') || (cVar1 = FUN_0056b834(param_1[0x88],0), cVar1 != '\0')) {
        lpPaint = &tStack_50;
        lpPaint_00 = &tStack_50;
        pHVar7 = (HWND)FUN_00460b1c(param_1);
        BeginPaint(pHVar7,lpPaint);
        pHVar7 = (HWND)FUN_00460b1c(param_1);
        EndPaint(pHVar7,lpPaint_00);
        return;
      }
      cVar1 = (**(code **)(*param_1 + 0x50))();
      if ((cVar1 == '\0') || (cVar1 = FUN_0056d5dc(param_1[0x88]), cVar1 == '\0')) {
        FUN_00570bf0(param_1,param_2[1]);
        return;
      }
      FUN_0045e4f8(param_1,param_2);
      return;
    }
    if (iVar8 == 0x14) {
LAB_00571481:
      if (*PTR_PTR_007867a0 != '\0') {
        return;
      }
      cVar1 = FUN_0056b834(param_1[0x88],0);
      if (cVar1 != '\0') {
        return;
      }
      cVar1 = (**(code **)(*param_1 + 0x50))();
      if (cVar1 == '\0') {
        return;
      }
      FUN_0045e4f8(param_1,param_2);
      return;
    }
    if (iVar8 == 0x85) {
      FUN_00570f9c(param_1);
      return;
    }
  }
  else if (iVar8 == 0xb00d) {
    if (*(char *)(param_1[0x88] + 0xd) != '\0') {
      *(undefined1 *)(param_1[0x88] + 0x80) = 1;
    }
  }
  else if (iVar8 == 0xbc2b) goto LAB_00571481;
  cVar1 = FUN_0056ef4c(param_2,param_1[0x88]);
  if (cVar1 != '\0') {
    return;
  }
  FUN_0045e4f8(param_1,param_2);
  iVar8 = *param_2;
  if (iVar8 < 0xa101) {
    if (iVar8 == 0xa100) {
      if (((*(short *)((int)param_2 + 6) == 6) && (*(char *)(param_1[0x88] + 0x28) != '\0')) &&
         (cVar1 = FUN_0056b834(param_1[0x88],1), cVar1 == '\0')) {
        (**(code **)(*param_1 + 0x80))();
        LVar11 = 0;
        WVar10 = 0;
        UVar9 = 0x85;
        pHVar7 = (HWND)FUN_00460b1c(param_1);
        SendMessageA(pHVar7,UVar9,WVar10,LVar11);
      }
      goto LAB_0057172b;
    }
    if (iVar8 == 5) {
      LVar11 = 0;
      WVar10 = 0;
      UVar9 = 0x85;
      pHVar7 = (HWND)FUN_00460b1c(param_1);
      SendMessageA(pHVar7,UVar9,WVar10,LVar11);
      goto LAB_0057172b;
    }
    if ((iVar8 != 0xc) && (iVar8 != 0x30)) goto LAB_0057172b;
  }
  else if ((1 < iVar8 - 0xb00bU) && (iVar8 != 0xb012)) goto LAB_0057172b;
  if (((*(byte *)(param_1 + 7) & 1) == 0) && (*PTR_PTR_007867a0 == '\0')) {
    *(undefined1 *)(param_1[0x88] + 0x80) = 1;
    (**(code **)(*param_1 + 0x80))();
    LVar11 = 0;
    WVar10 = 0;
    UVar9 = 0x85;
    pHVar7 = (HWND)FUN_00460b1c(param_1);
    SendMessageA(pHVar7,UVar9,WVar10,LVar11);
  }
LAB_0057172b:
  if (param_1[0x8a] != 0) {
    FUN_005703f0(param_1[0x8a],param_2,param_1);
  }
  return;
}

