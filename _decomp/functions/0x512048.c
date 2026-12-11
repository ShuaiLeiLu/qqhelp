// rea decompile_all
// name: FUN_00512048
// address: 0x512048
// body: available
// range: 0x512048-0x51261f inclusive
// range: 0x512627-0x512634 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x51206a (push 0x512635 followed by fs-segment stack chaining); handler 0x512635 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5120e8 (push 0x512620 followed by fs-segment stack chaining); handler 0x512620 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00512048(int param_1,LPCSTR param_2,char param_3,char param_4,int param_5,uint param_6,
                 int *param_7)

{
  byte bVar1;
  char cVar2;
  HDC pHVar3;
  int iVar4;
  COLORREF CVar5;
  int *piVar6;
  int *piVar7;
  int *in_FS_OFFSET;
  int aiStackY_1814 [1509];
  int left;
  LPCSTR pCVar8;
  int top;
  int iVar9;
  tagRECT *ptVar10;
  undefined4 uVar11;
  uint uVar12;
  int iVar13;
  int *piVar14;
  int iStack_60;
  undefined1 *puStack_5c;
  int *piStack_58;
  tagRECT local_48;
  tagRECT local_38;
  int local_28;
  uint local_24;
  COLORREF local_20;
  undefined4 local_1c;
  int local_18;
  int local_14;
  int local_10;
  char local_9;
  int local_8;
  
  bVar1 = 0;
  piStack_58 = aiStackY_1814 + 0x604;
  piVar14 = aiStackY_1814 + 0x604;
  puStack_5c = &LAB_00512635;
  iStack_60 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&stack0xffffffa0;
  if (param_2 == (LPCSTR)0x0) {
    *in_FS_OFFSET = iStack_60;
    return;
  }
  local_9 = param_3;
  local_8 = param_1;
  local_14 = FUN_0040ddbc(param_2);
  piVar6 = param_7 + (uint)bVar1 * -2 + 1;
  local_38.left = *param_7;
  piVar7 = (int *)((int)&local_38 + (uint)bVar1 * -8 + (uint)bVar1 * -8 + 8);
  *(int *)((int)&local_38 + (uint)bVar1 * -8 + 4) = *piVar6;
  *piVar7 = piVar6[(uint)bVar1 * -2 + 1];
  piVar7[(uint)bVar1 * -2 + 1] = (piVar6 + (uint)bVar1 * -2 + 1)[(uint)bVar1 * -2 + 1];
  local_28 = FUN_0056d940(param_5);
  if (((param_4 != '\0') && (-1 < *(int *)(param_5 + 0x34))) &&
     (*(int *)(param_5 + 0x34) == *(int *)(local_28 + 0x7a7c))) {
    bVar1 = FUN_00436020(*(undefined4 *)(local_8 + 0xc));
    FUN_0043602c(*(undefined4 *)(local_8 + 0xc),bVar1 | DAT_00512648);
  }
  pHVar3 = (HDC)FUN_00436ed0(local_8);
  local_10 = SaveDC(pHVar3);
  iVar13 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)(aiStackY_1814 + 0x5ea);
  iVar4 = param_7[3];
  iVar9 = param_7[2];
  top = param_7[1];
  left = *param_7;
  pHVar3 = (HDC)FUN_00436ed0(local_8);
  IntersectClipRect(pHVar3,left,top,iVar9,iVar4);
  FUN_00436648(*(undefined4 *)(local_8 + 0x14),1);
  cVar2 = FUN_0056e41c(param_5,0);
  if ((cVar2 == '\0') || (*(char *)(param_5 + 0xc) != '\0')) {
    if (local_9 == '\0') {
      FUN_00407c24(&local_38,1,1);
      FUN_00435d60(*(undefined4 *)(local_8 + 0xc),0xff000014);
      ptVar10 = &local_38;
      pCVar8 = param_2;
      iVar4 = local_14;
      uVar12 = param_6;
      pHVar3 = (HDC)FUN_00436ed0(local_8);
      DrawTextA(pHVar3,pCVar8,iVar4,ptVar10,uVar12);
      FUN_00407c24(&local_38,0xffffffff,0xffffffff);
      FUN_00435d60(*(undefined4 *)(local_8 + 0xc),0xff000010);
      ptVar10 = &local_38;
      iVar4 = local_14;
      pHVar3 = (HDC)FUN_00436ed0(local_8);
      DrawTextA(pHVar3,param_2,iVar4,ptVar10,param_6);
    }
    else {
      ptVar10 = &local_38;
      iVar4 = local_14;
      pHVar3 = (HDC)FUN_00436ed0(local_8);
      DrawTextA(pHVar3,param_2,iVar4,ptVar10,param_6);
    }
    goto LAB_00512600;
  }
  local_24 = (uint)(param_4 != '\0');
  if (*(int *)(param_5 + 0x44) == 0) {
LAB_005121a9:
    iVar4 = *(int *)(param_5 + 0x34);
  }
  else {
    uVar11 = 5;
    iVar4 = FUN_0056d940(param_5);
    cVar2 = FUN_00522264(iVar4 + 0x7a68,*(undefined4 *)(param_5 + 0x34),0,uVar11);
    if ((cVar2 == '\0') || (*(int *)(*(int *)(param_5 + 0x44) + 0x30) == 0)) goto LAB_005121a9;
    iVar4 = *(int *)(param_5 + 0x34);
    if (0 < *(int *)(*(int *)(local_28 + 0x7894) + iVar4 * 300 + 0x40 + local_24 * 0x38)) {
      iVar4 = FUN_0056c598(*(undefined4 *)(param_5 + 0x44),iVar4,local_28,0);
    }
  }
  FUN_00436648(*(undefined4 *)(local_8 + 0x14),1);
  cVar2 = FUN_005606e4(local_28,iVar4);
  if (cVar2 == '\0') {
    ptVar10 = &local_38;
    iVar4 = local_14;
    pHVar3 = (HDC)FUN_00436ed0(local_8);
    DrawTextA(pHVar3,param_2,iVar4,ptVar10,param_6);
  }
  else {
    if ((*(int *)(param_5 + 0x4c) != 0) &&
       (local_18 = *(int *)(*(int *)(local_28 + 0x7894) + iVar4 * 300 + 0x3c + local_24 * 0x38),
       local_18 != 0)) {
      local_1c = 0;
      local_20 = FUN_00511fe0(*(undefined4 *)
                               (*(int *)(local_28 + 0x7894) + iVar4 * 300 + 0x38 + local_24 * 0x38),
                              param_5);
      FUN_00510e70(*(undefined4 *)(param_5 + 0x4c),param_2,&local_38,&local_1c,local_20,local_18,0xf
                   ,param_6);
      FUN_00414340(&local_1c);
    }
    if (local_9 == '\0') {
      uVar11 = FUN_00511fe0(*(undefined4 *)
                             (*(int *)(local_28 + 0x7894) + iVar4 * 300 + 0x10 + local_24 * 0x38),
                            param_5);
      FUN_00435d60(*(undefined4 *)(local_8 + 0xc),uVar11);
      ptVar10 = &local_38;
      iVar4 = local_14;
      pHVar3 = (HDC)FUN_00436ed0(local_8);
      DrawTextA(pHVar3,param_2,iVar4,ptVar10,param_6);
    }
    else if (*(char *)(param_5 + 0xc) == '\0') {
      iVar9 = *(int *)(*(int *)(local_28 + 0x7894) + iVar4 * 300 + 0x14 + local_24 * 0x38);
      if (iVar9 != -1) {
        local_20 = FUN_00511fe0(iVar9,param_5);
        FUN_00407b64(local_38.left + -1,local_38.top,local_38.right + -1,&local_48,local_38.bottom);
        CVar5 = local_20;
        pHVar3 = (HDC)FUN_00436ed0(local_8);
        SetTextColor(pHVar3,CVar5);
        ptVar10 = &local_48;
        pCVar8 = param_2;
        iVar9 = local_14;
        uVar12 = param_6;
        pHVar3 = (HDC)FUN_00436ed0(local_8);
        DrawTextA(pHVar3,pCVar8,iVar9,ptVar10,uVar12);
      }
      if (*(int *)(*(int *)(local_28 + 0x7894) + iVar4 * 300 + 0x18 + local_24 * 0x38) != -1) {
        local_20 = FUN_00511fe0(*(undefined4 *)
                                 (*(int *)(local_28 + 0x7894) + iVar4 * 300 + 0x18 + local_24 * 0x38
                                 ),param_5);
        FUN_00407b64(local_38.left,local_38.top + -1,local_38.right,&local_48,local_38.bottom + -1);
        CVar5 = local_20;
        pHVar3 = (HDC)FUN_00436ed0(local_8);
        SetTextColor(pHVar3,CVar5);
        ptVar10 = &local_48;
        pCVar8 = param_2;
        iVar9 = local_14;
        uVar12 = param_6;
        pHVar3 = (HDC)FUN_00436ed0(local_8);
        DrawTextA(pHVar3,pCVar8,iVar9,ptVar10,uVar12);
      }
      if (*(int *)(*(int *)(local_28 + 0x7894) + iVar4 * 300 + 0x1c + local_24 * 0x38) != -1) {
        local_20 = FUN_00511fe0(*(undefined4 *)
                                 (*(int *)(local_28 + 0x7894) + iVar4 * 300 + 0x1c + local_24 * 0x38
                                 ),param_5);
        FUN_00407b64(local_38.left + 1,local_38.top,local_38.right + 1,&local_48,local_38.bottom);
        CVar5 = local_20;
        pHVar3 = (HDC)FUN_00436ed0(local_8);
        SetTextColor(pHVar3,CVar5);
        ptVar10 = &local_48;
        pCVar8 = param_2;
        iVar9 = local_14;
        uVar12 = param_6;
        pHVar3 = (HDC)FUN_00436ed0(local_8);
        DrawTextA(pHVar3,pCVar8,iVar9,ptVar10,uVar12);
      }
      if (*(int *)(*(int *)(local_28 + 0x7894) + iVar4 * 300 + 0x20 + local_24 * 0x38) != -1) {
        local_20 = FUN_00511fe0(*(undefined4 *)
                                 (*(int *)(local_28 + 0x7894) + iVar4 * 300 + 0x20 + local_24 * 0x38
                                 ),param_5);
        FUN_00407b64(local_38.left,local_38.top + 1,local_38.right,&local_48,local_38.bottom + 1);
        CVar5 = FUN_004358a0(local_20);
        pHVar3 = (HDC)FUN_00436ed0(local_8);
        SetTextColor(pHVar3,CVar5);
        ptVar10 = &local_48;
        pCVar8 = param_2;
        iVar9 = local_14;
        uVar12 = param_6;
        pHVar3 = (HDC)FUN_00436ed0(local_8);
        DrawTextA(pHVar3,pCVar8,iVar9,ptVar10,uVar12);
      }
      if (*(char *)(param_5 + 0xc) == '\0') {
        CVar5 = FUN_00511fe0(*(undefined4 *)
                              (*(int *)(local_28 + 0x7894) + iVar4 * 300 + 0x10 + local_24 * 0x38),
                             param_5);
        local_20 = CVar5;
        pHVar3 = (HDC)FUN_00436ed0(local_8);
        SetTextColor(pHVar3,CVar5);
      }
      param_6 = param_6 | 0x100;
      ptVar10 = &local_38;
      iVar4 = -1;
      pHVar3 = (HDC)FUN_00436ed0(local_8);
      DrawTextA(pHVar3,param_2,iVar4,ptVar10,param_6);
    }
    else {
      param_6 = param_6 | 0x100;
      ptVar10 = &local_38;
      iVar4 = local_14;
      pHVar3 = (HDC)FUN_00436ed0(local_8);
      DrawTextA(pHVar3,param_2,iVar4,ptVar10,param_6);
    }
  }
LAB_00512600:
  *in_FS_OFFSET = iVar13;
  iVar4 = local_10;
  pHVar3 = (HDC)FUN_00436ed0(local_8,iVar13,piVar14);
  RestoreDC(pHVar3,iVar4);
  return;
}

