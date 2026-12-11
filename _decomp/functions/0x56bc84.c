// rea decompile_all
// name: FUN_0056bc84
// address: 0x56bc84
// body: available
// range: 0x56bc84-0x56c3ce inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0056bc84(int param_1,int *param_2,int param_3,HWND param_4)

{
  char cVar1;
  undefined4 uVar2;
  HDC pHVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  HWND pHVar8;
  undefined2 extraout_var;
  int *piVar9;
  byte bVar10;
  int aiStackY_1820 [1515];
  undefined4 uVar11;
  DWORD DVar12;
  tagPOINT *lpPoint;
  int local_44;
  int local_34;
  int local_30;
  tagRECT local_2c;
  int local_1c;
  tagPOINT local_18;
  int local_10;
  int local_c;
  int local_8;
  
  bVar10 = 0;
  local_8 = param_3;
  if (*(char *)((int)param_2 + 0x31) != '\0') {
    FUN_0056d4ac(param_1,0);
    cVar1 = FUN_0056b7b0(param_1);
    if (cVar1 == '\0') {
      uVar2 = FUN_0056c41c(param_1,local_8,0);
      FUN_00510860(param_2[0xd],param_2 + 4,uVar2);
      *(undefined1 *)(param_2 + 0xc) = 1;
      return;
    }
    if ((*(char *)(param_1 + 0x80) != '\0') && (*(int *)(param_1 + 0x44) != 0)) {
      uVar11 = 0;
      uVar2 = FUN_00408bc8(0,CONCAT22(extraout_var,0x17));
      FUN_0045b388(*(undefined4 *)(param_1 + 0x44),0xa100,uVar2,uVar11);
    }
    if (*(char *)(param_1 + 0x80) == '\0') {
      DVar12 = 0xcc0020;
      iVar6 = param_2[3];
      iVar7 = param_2[2];
      FUN_0043b8dc(*(undefined4 *)(param_1 + 0x4c));
      pHVar3 = (HDC)FUN_00436ed0();
      iVar4 = FUN_0055aa68(param_2 + 4,0);
      iVar5 = FUN_0055aa54(param_2 + 4,0);
      BitBlt((HDC)param_2[0xd],param_2[4],param_2[5],iVar5,iVar4,pHVar3,iVar7,iVar6,DVar12);
    }
    *(undefined1 *)(param_2 + 0xc) = 2;
    return;
  }
  local_1c = 0;
  *param_2 = 0;
  cVar1 = FUN_0056e41c(param_1,0);
  if ((cVar1 == '\0') || (*(char *)(param_1 + 0xd) != '\0')) {
    *(undefined1 *)(param_2 + 0xc) = 1;
    if (*(int *)(param_1 + 0x44) != 0) {
      param_2[1] = *(int *)(*(int *)(param_1 + 0x44) + 0x70);
      return;
    }
    iVar6 = *(int *)(param_1 + 0x48);
    if (iVar6 == 0) {
      return;
    }
    cVar1 = FUN_00404544(iVar6,PTR_PTR_0052e690);
    if (cVar1 == '\0') {
      return;
    }
    param_2[1] = *(int *)(*(int *)(iVar6 + 0x264) + 0x70);
    return;
  }
  iVar6 = FUN_0056d940(param_1);
  if (local_8 < *(int *)(*(int *)(iVar6 + 0x7894) + 8 + *(int *)(param_1 + 0x34) * 300)) {
    iVar6 = local_8;
  }
  else {
    iVar6 = FUN_0056d940(param_1);
    iVar6 = *(int *)(*(int *)(iVar6 + 0x7894) + 8 + *(int *)(param_1 + 0x34) * 300) + -1;
  }
  if (1 < iVar6) {
    iVar6 = 1;
  }
  iVar7 = FUN_0056d940(param_1);
  local_c = *(int *)(*(int *)(iVar7 + 0x7894) + *(int *)(param_1 + 0x34) * 300 + 0x40 + iVar6 * 0x38
                    );
  iVar7 = FUN_0056d940(param_1);
  local_10 = *(int *)(*(int *)(iVar7 + 0x7894) + *(int *)(param_1 + 0x34) * 300 + 0x24 +
                     iVar6 * 0x38);
  iVar7 = FUN_0056d940(param_1);
  if (local_c == 0) {
    if (((((0 < local_10) ||
          (0 < *(int *)(*(int *)(iVar7 + 0x7894) + *(int *)(param_1 + 0x34) * 300 + 0x30 +
                       iVar6 * 0x38))) ||
         (iVar6 = FUN_0056d940(param_1),
         -1 < *(int *)(*(int *)(iVar6 + 0x7894) + 0x8c + *(int *)(param_1 + 0x34) * 300))) ||
        ((iVar6 = FUN_0056d940(param_1),
         -1 < *(int *)(*(int *)(iVar6 + 0x7894) + 0x94 + *(int *)(param_1 + 0x34) * 300) ||
         (iVar6 = FUN_0056d940(param_1),
         -1 < *(int *)(*(int *)(iVar6 + 0x7894) + 0x98 + *(int *)(param_1 + 0x34) * 300))))) ||
       ((iVar6 = FUN_0056d940(param_1),
        -1 < *(int *)(*(int *)(iVar6 + 0x7894) + 0x90 + *(int *)(param_1 + 0x34) * 300) ||
        (cVar1 = FUN_0056b7f4(param_1), cVar1 != '\0')))) {
      FUN_0056d940(param_1);
      iVar6 = FUN_0055ecc4();
      param_2[1] = iVar6;
      if (((*(int **)(param_1 + 0x4c) == (int *)0x0) ||
          (cVar1 = (**(code **)(**(int **)(param_1 + 0x4c) + 0x1c))(), cVar1 != '\0')) ||
         ((*(int *)(param_1 + 0x44) != 0 &&
          ((iVar6 = (**(code **)(**(int **)(param_1 + 0x4c) + 0x2c))(),
           iVar6 != *(int *)(*(int *)(param_1 + 0x44) + 0x48) ||
           (iVar6 = (**(code **)(**(int **)(param_1 + 0x4c) + 0x20))(),
           iVar6 != *(int *)(*(int *)(param_1 + 0x44) + 0x4c))))))) {
        *(undefined1 *)(param_1 + 0x80) = 1;
        piVar9 = *(int **)(param_1 + 0x4c);
        if (piVar9 != (int *)0x0) {
          (**(code **)(*piVar9 + 0x40))(piVar9,0);
        }
        if (*(int *)(param_1 + 0x44) != 0) {
          FUN_0051ca00(*(int *)(param_1 + 0x44),0x17,0);
        }
        if ((*(int **)(param_1 + 0x4c) == (int *)0x0) ||
           (cVar1 = (**(code **)(**(int **)(param_1 + 0x4c) + 0x1c))(), cVar1 != '\0')) {
          *(undefined1 *)(param_2 + 0xc) = 3;
          return;
        }
        *(undefined1 *)(param_2 + 0xc) = 2;
        if (*(char *)((int)param_2 + 0x31) == '\0') {
          *param_2 = *(int *)(param_1 + 0x4c);
          FUN_00407b80(0,0,&stack0xffffffcc);
          param_2[2] = local_34;
          param_2[3] = local_30;
        }
        else {
          DVar12 = 0xcc0020;
          iVar6 = param_2[3];
          iVar7 = param_2[2];
          FUN_0043b8dc(*(undefined4 *)(param_1 + 0x4c));
          pHVar3 = (HDC)FUN_00436ed0();
          iVar4 = FUN_0055aa68(param_2 + 4,0);
          iVar5 = FUN_0055aa54(param_2 + 4,0);
          BitBlt((HDC)param_2[0xd],param_2[4],param_2[5],iVar5,iVar4,pHVar3,iVar7,iVar6,DVar12);
        }
      }
      *(undefined1 *)(param_2 + 0xc) = 2;
      if (*(char *)((int)param_2 + 0x31) == '\0') {
        *param_2 = *(int *)(param_1 + 0x4c);
        FUN_00407b80(0,0,&stack0xffffffcc);
        param_2[2] = local_34;
        param_2[3] = local_30;
      }
      else {
        DVar12 = 0xcc0020;
        iVar6 = param_2[3];
        iVar7 = param_2[2];
        FUN_0043b8dc(*(undefined4 *)(param_1 + 0x4c));
        pHVar3 = (HDC)FUN_00436ed0();
        iVar4 = FUN_0055aa68(param_2 + 4,0);
        iVar5 = FUN_0055aa54(param_2 + 4,0);
        BitBlt((HDC)param_2[0xd],param_2[4],param_2[5],iVar5,iVar4,pHVar3,iVar7,iVar6,DVar12);
      }
      return;
    }
    *(undefined1 *)(param_2 + 0xc) = 1;
    *param_2 = 0;
    iVar6 = FUN_0056c41c(param_1,local_8,0);
    param_2[1] = iVar6;
    uVar2 = FUN_0056d940(param_1);
    cVar1 = FUN_005606c0(uVar2,*(undefined4 *)(param_1 + 0x30));
    if ((cVar1 != '\0') &&
       (iVar6 = FUN_0056d940(param_1),
       (*(ushort *)(*(int *)(iVar6 + 0x788c) + 0x22 + *(int *)(param_1 + 0x30) * 0x38) & 2) != 2)) {
      iVar6 = FUN_0056d940(param_1);
      iVar6 = *(int *)(iVar6 + 0x788c) + *(int *)(param_1 + 0x30) * 0x38;
      FUN_00407b64((int)*(short *)(iVar6 + 0x2c),(int)*(short *)(iVar6 + 0x2e),
                   (int)*(short *)(iVar6 + 0x30),&stack0xffffffbc,(int)*(short *)(iVar6 + 0x32));
      piVar9 = param_2 + (uint)bVar10 * -2 + 9;
      param_2[8] = local_44;
      *piVar9 = aiStackY_1820[(uint)bVar10 * -2 + 0x5f8];
      piVar9[(uint)bVar10 * -2 + 1] = aiStackY_1820[(uint)bVar10 * -2 + (uint)bVar10 * -2 + 0x5f9];
      (piVar9 + (uint)bVar10 * -2 + 1)[(uint)bVar10 * -2 + 1] =
           (aiStackY_1820 + (uint)bVar10 * -2 + (uint)bVar10 * -2 + 0x5f9)[(uint)bVar10 * -2 + 1];
      *param_2 = *(int *)(param_1 + 0x4c);
      FUN_00407b80(0,0,&stack0xffffffcc);
      param_2[2] = local_34;
      param_2[3] = local_30;
    }
    if (*(char *)((int)param_2 + 0x31) == '\0') {
      return;
    }
    FUN_00510860(param_2[0xd],param_2 + 4,param_2[1]);
    return;
  }
  if (local_c != 100) {
    if (*(int *)(param_1 + 0x4c) == 0) {
      param_2[1] = 0xff00ff;
      *(undefined1 *)(param_2 + 0xc) = 1;
      return;
    }
    cVar1 = (**(code **)(**(int **)(param_1 + 0x4c) + 0x1c))();
    if (cVar1 != '\0') {
      *(undefined1 *)(param_1 + 0x28) = 1;
      *(undefined1 *)(param_2 + 0xc) = 3;
      return;
    }
    *(undefined1 *)(param_2 + 0xc) = 2;
    if (*(char *)((int)param_2 + 0x31) == '\0') {
      *param_2 = *(int *)(param_1 + 0x4c);
      FUN_00407b80(0,0,&stack0xffffffcc);
      param_2[2] = local_34;
      param_2[3] = local_30;
      return;
    }
    DVar12 = 0xcc0020;
    iVar6 = param_2[3];
    iVar7 = param_2[2];
    FUN_0043b8dc(*(undefined4 *)(param_1 + 0x4c));
    pHVar3 = (HDC)FUN_00436ed0();
    iVar4 = FUN_0055aa68(param_2 + 4,0);
    iVar5 = FUN_0055aa54(param_2 + 4,0);
    BitBlt((HDC)param_2[0xd],param_2[4],param_2[5],iVar5,iVar4,pHVar3,iVar7,iVar6,DVar12);
    return;
  }
  if (((*(ushort *)(param_1 + 0x56) & 1) != 1) && (*(int *)(param_1 + 0x4c) != 0)) {
    if ((*(char *)(param_1 + 0x80) != '\0') && (*(int *)(param_1 + 0x44) != 0)) {
      uVar11 = 0;
      uVar2 = FUN_00408bc8(0,CONCAT22((short)((uint)(iVar6 * 7) >> 0x10),0x17));
      FUN_0045b388(*(undefined4 *)(param_1 + 0x44),0xa100,uVar2,uVar11);
    }
    if (*(char *)(param_1 + 0x80) != '\0') {
      *(undefined1 *)(param_2 + 0xc) = 1;
      *param_2 = 0;
      FUN_00407b80(0,0,&stack0xffffffcc);
      param_2[2] = local_34;
      param_2[3] = local_30;
      iVar6 = FUN_0056c41c(param_1,0,0);
      param_2[1] = iVar6;
      return;
    }
    *(undefined1 *)(param_2 + 0xc) = 2;
    if (*(char *)((int)param_2 + 0x31) == '\0') {
      *param_2 = *(int *)(param_1 + 0x4c);
      FUN_00407b80(0,0,&stack0xffffffcc);
      param_2[2] = local_34;
      param_2[3] = local_30;
      return;
    }
    DVar12 = 0xcc0020;
    iVar6 = param_2[3];
    iVar7 = param_2[2];
    FUN_0043b8dc(*(undefined4 *)(param_1 + 0x4c));
    pHVar3 = (HDC)FUN_00436ed0();
    iVar4 = FUN_0055aa68(param_2 + 4,0);
    iVar5 = FUN_0055aa54(param_2 + 4,0);
    BitBlt((HDC)param_2[0xd],param_2[4],param_2[5],iVar5,iVar4,pHVar3,iVar7,iVar6,DVar12);
    return;
  }
  iVar6 = *(int *)(param_1 + 0x44);
  if (iVar6 == 0) {
    cVar1 = FUN_00404544(*(undefined4 *)(param_1 + 0x48),PTR_PTR_0052e690);
    if (cVar1 == '\0') {
      local_1c = 0;
    }
    else {
      iVar6 = *(int *)(*(int *)(param_1 + 0x48) + 0x264);
      if (iVar6 != 0) {
        local_1c = *(int *)(iVar6 + 0x30);
        FUN_00407b80(*(undefined4 *)(iVar6 + 0x40),*(undefined4 *)(iVar6 + 0x44),&local_18);
      }
    }
  }
  else {
    local_1c = *(int *)(iVar6 + 0x30);
    FUN_00407b80(*(undefined4 *)(iVar6 + 0x40),*(undefined4 *)(iVar6 + 0x44),&local_18);
  }
  if (local_1c != 0) {
    FUN_0050c97c(param_2,local_1c,*(undefined1 *)((int)param_2 + 0x31));
    if (*param_2 == 0) {
      return;
    }
    param_2[2] = param_2[2] + local_18.x;
    param_2[3] = param_2[3] + local_18.y;
    param_2[8] = param_2[8] - local_18.x;
    param_2[9] = param_2[9] - local_18.y;
    return;
  }
  if (param_4 == (HWND)0x0) {
    *(undefined1 *)(param_2 + 0xc) = 1;
    iVar6 = FUN_0055ecc4(*(undefined4 *)PTR_DAT_00786e3c);
    param_2[1] = iVar6;
    return;
  }
  pHVar8 = GetParent(param_4);
  FUN_0050c810(param_2,pHVar8,0);
  if ((char)param_2[0xc] == '\x02') {
    GetWindowRect(param_4,&local_2c);
    FUN_00407b80(local_2c.left,local_2c.top,&local_18);
    lpPoint = &local_18;
    pHVar8 = GetParent(param_4);
    ScreenToClient(pHVar8,lpPoint);
    param_2[2] = param_2[2] + local_18.x;
    param_2[3] = param_2[3] + local_18.y;
    return;
  }
  return;
}

