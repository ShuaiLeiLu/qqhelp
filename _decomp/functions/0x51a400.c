// rea decompile_all
// name: FUN_0051a400
// address: 0x51a400
// body: available
// range: 0x51a400-0x51a851 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0051a400(int param_1,char param_2)

{
  char *pcVar1;
  char *pcVar2;
  undefined4 *puVar3;
  char cVar4;
  HWND pHVar5;
  HDC hDC;
  HDC hdc;
  int iVar6;
  undefined4 uVar7;
  int iVar8;
  HDC pHVar9;
  HWND hWnd;
  undefined4 *puVar10;
  byte bVar11;
  int aiStackY_182c [1502];
  int iVar12;
  int iVar13;
  UINT uCmd;
  tagRECT *lpRect;
  DWORD rop;
  UINT uFlags;
  int local_90;
  int local_8c;
  int iStack_88;
  int local_84;
  int iStack_80;
  int local_7c;
  int local_78;
  int local_74;
  tagRECT local_70;
  undefined1 local_60 [8];
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 auStack_4c [7];
  undefined1 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 auStack_24 [4];
  undefined4 local_14;
  
  bVar11 = 0;
  lpRect = &local_70;
  pHVar5 = (HWND)FUN_00460b1c(param_1);
  GetWindowRect(pHVar5,lpRect);
  if (DAT_0077ae6c == 0) {
    DAT_0077ae6c = FUN_00515d88(*(undefined4 *)(param_1 + 0x48),*(undefined4 *)(param_1 + 0x4c));
  }
  hDC = GetDC((HWND)0x0);
  rop = 0xcc0020;
  iVar8 = *(int *)(param_1 + 0x4c);
  iVar6 = *(int *)(param_1 + 0x48);
  iVar13 = 0;
  iVar12 = 0;
  pHVar9 = hDC;
  FUN_0043b8dc(DAT_0077ae6c);
  hdc = (HDC)FUN_00436ed0();
  BitBlt(hdc,iVar12,iVar13,iVar6,iVar8,pHVar9,local_70.left,local_70.top,rop);
  ReleaseDC((HWND)0x0,hDC);
  if (param_2 == '\x02') {
    iVar6 = FUN_0045d814(param_1);
    iVar8 = param_1;
    if (-1 < iVar6 + -1) {
      iVar12 = 0;
      local_74 = iVar6;
      do {
        uVar7 = FUN_0045d7d8(param_1,iVar12);
        cVar4 = FUN_00404544(uVar7,PTR_LAB_00455f20);
        if (((cVar4 != '\0') &&
            (iVar6 = FUN_0045d7d8(param_1,iVar12), *(char *)(iVar6 + 0x57) != '\0')) &&
           (iVar6 = FUN_0045d7d8(param_1,iVar12), *(char *)(iVar6 + 0x5b) == '\x05')) {
          iVar8 = FUN_0045d7d8(param_1,iVar12);
          break;
        }
        iVar12 = iVar12 + 1;
        local_74 = local_74 + -1;
      } while (local_74 != 0);
    }
    local_90 = 0;
    FUN_00406a34(&DAT_0078cbf4,PTR_DAT_004ae2d4,1,0);
    iVar6 = FUN_0045d814(iVar8);
    if (-1 < iVar6 + -1) {
      iVar12 = 0;
      local_74 = iVar6;
      do {
        iVar6 = FUN_0045d7d8(iVar8,iVar12);
        if (*(char *)(iVar6 + 0x57) != '\0') {
          local_90 = local_90 + 1;
          FUN_00406a34(&DAT_0078cbf4,PTR_DAT_004ae2d4,1,local_90);
          uVar7 = FUN_0045d7d8(iVar8,local_90 + -1);
          FUN_00459b50(uVar7,&local_28);
          iVar6 = local_90;
          puVar3 = (undefined4 *)(DAT_0078cbf4 + -0x10 + local_90 * 0x10);
          puVar10 = puVar3 + (uint)bVar11 * -2 + 1;
          *puVar3 = local_28;
          *puVar10 = auStack_24[(uint)bVar11 * -2];
          puVar10[(uint)bVar11 * -2 + 1] = auStack_24[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1];
          (puVar10 + (uint)bVar11 * -2 + 1)[(uint)bVar11 * -2 + 1] =
               (auStack_24 + (uint)bVar11 * -2 + (uint)bVar11 * -2 + 1)[(uint)bVar11 * -2 + 1];
          InflateRect((LPRECT)(DAT_0078cbf4 + -0x10 + local_90 * 0x10),4,4);
          if (*(int *)(DAT_0078cbf4 + -0x10 + iVar6 * 0x10) < 0) {
            *(undefined4 *)(DAT_0078cbf4 + -0x10 + iVar6 * 0x10) = 0;
          }
          if (*(int *)(DAT_0078cbf4 + -0xc + iVar6 * 0x10) < 0) {
            *(undefined4 *)(DAT_0078cbf4 + -0xc + iVar6 * 0x10) = 0;
          }
          if (*(int *)(iVar8 + 0x48) < *(int *)(DAT_0078cbf4 + -8 + iVar6 * 0x10)) {
            *(int *)(DAT_0078cbf4 + -8 + iVar6 * 0x10) = *(int *)(iVar8 + 0x48);
          }
          if (*(int *)(iVar8 + 0x4c) < *(int *)(DAT_0078cbf4 + -4 + iVar6 * 0x10)) {
            *(int *)(DAT_0078cbf4 + -4 + iVar6 * 0x10) = *(int *)(iVar8 + 0x4c);
          }
        }
        iVar12 = iVar12 + 1;
        local_74 = local_74 + -1;
      } while (local_74 != 0);
    }
    if (DAT_0077ae70 == (int *)0x0) {
      DAT_0077ae70 = (int *)FUN_00515c24(DAT_0077ae6c);
    }
    FUN_0043b8dc(DAT_0077ae70);
    pHVar9 = (HDC)FUN_00436ed0();
    iVar8 = SaveDC(pHVar9);
    FUN_0043b8dc(DAT_0077ae70);
    FUN_004369bc();
    FUN_0043b8dc(DAT_0077ae70);
    local_2c = FUN_00436ed0();
    FUN_00407b64(0,0,*(undefined4 *)(param_1 + 0x48),&local_28,*(undefined4 *)(param_1 + 0x4c));
    local_50 = local_28;
    auStack_4c[(uint)bVar11 * -2] = auStack_24[(uint)bVar11 * -2];
    auStack_4c[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1] =
         auStack_24[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1];
    (auStack_4c + (uint)bVar11 * -2 + (uint)bVar11 * -2 + 1)[(uint)bVar11 * -2 + 1] =
         (auStack_24 + (uint)bVar11 * -2 + (uint)bVar11 * -2 + 1)[(uint)bVar11 * -2 + 1];
    FUN_00407b80(0,0,auStack_24 + 3);
    local_58 = auStack_24[3];
    local_54 = local_14;
    local_30 = 0;
    uVar7 = FUN_00460b1c(param_1);
    FUN_0050c810(local_60,uVar7,1);
    FUN_0043b8dc(DAT_0077ae70);
    FUN_00436da4();
    FUN_0043b8dc(DAT_0077ae70);
    pHVar9 = (HDC)FUN_00436ed0();
    RestoreDC(pHVar9,iVar8);
    cVar4 = FUN_0050b4d0(DAT_0077ae70,&local_8c,&local_7c);
    if (((cVar4 != '\0') && (cVar4 = FUN_0050b4d0(DAT_0077ae6c,&local_84,&local_78), cVar4 != '\0'))
       && (iVar8 = (**(code **)(*DAT_0077ae70 + 0x20))(), -1 < iVar8 + -1)) {
      local_90 = 0;
      local_74 = iVar8;
      do {
        iStack_80 = local_78 * local_90 + local_84;
        iStack_88 = local_7c * local_90 + local_8c;
        iVar8 = (**(code **)(*DAT_0077ae70 + 0x2c))();
        if (-1 < iVar8 + -1) {
          iVar6 = 0;
          do {
            pcVar1 = (char *)(iStack_88 + iVar6 * 4);
            pcVar2 = (char *)(iStack_80 + iVar6 * 4);
            if (((pcVar1[2] == pcVar2[2]) && (pcVar1[1] == pcVar2[1])) && (*pcVar1 == *pcVar2)) {
              pcVar2[0] = '\0';
              pcVar2[1] = '\0';
              pcVar2[2] = '\0';
              pcVar2[3] = '\0';
            }
            else {
              pcVar2[3] = -1;
            }
            iVar6 = iVar6 + 1;
            iVar8 = iVar8 + -1;
          } while (iVar8 != 0);
        }
        local_90 = local_90 + 1;
        local_74 = local_74 + -1;
      } while (local_74 != 0);
    }
  }
  if (DAT_0077ae58 == (int *)0x0) {
    DAT_0077ae58 = (int *)FUN_0051cd80(PTR_LAB_00517b84,1,*(undefined4 *)PTR_DAT_007870d0);
  }
  if (*(int *)(param_1 + 0x30) == 0) {
    FUN_00459b70(DAT_0077ae58,&local_70);
  }
  else {
    (**(code **)(*DAT_0077ae58 + 0x68))(DAT_0077ae58,*(int *)(param_1 + 0x30));
    if (DAT_0077ae58 == (int *)0x0) {
      return;
    }
    FUN_0051822c(DAT_0077ae58,param_1);
    FUN_00459b50(param_1,&local_28);
    FUN_00459b70(DAT_0077ae58,&local_28);
  }
  if (DAT_0077ae58[0xc] == 0) {
    uFlags = 0x57;
    iVar13 = 0;
    iVar12 = 0;
    iVar6 = 0;
    iVar8 = 0;
    uCmd = 3;
    pHVar5 = (HWND)FUN_00460b1c(param_1);
    pHVar5 = GetWindow(pHVar5,uCmd);
    hWnd = (HWND)FUN_00460b1c(DAT_0077ae58);
    SetWindowPos(hWnd,pHVar5,iVar8,iVar6,iVar12,iVar13,uFlags);
  }
  else {
    iVar8 = 8;
    pHVar5 = (HWND)FUN_00460b1c(DAT_0077ae58);
    ShowWindow(pHVar5,iVar8);
  }
  return;
}

