// rea decompile_all
// name: FUN_00540bec
// address: 0x540bec
// body: available
// range: 0x540bec-0x5414da inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00540bec(int param_1,int param_2)

{
  bool bVar1;
  undefined *puVar2;
  char cVar3;
  HWND pHVar4;
  BOOL BVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  undefined4 uVar11;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 uVar12;
  undefined4 *puVar13;
  undefined4 *puVar14;
  byte bVar15;
  undefined4 auStackY_1804 [1511];
  HWND pHVar16;
  RECT *pRVar17;
  undefined1 *puVar18;
  HRGN pHVar19;
  LONG *pLVar20;
  UINT UVar21;
  undefined4 uVar22;
  undefined1 auStack_42 [10];
  undefined1 local_38 [8];
  RECT local_30;
  undefined4 auStack_20 [4];
  
  bVar15 = 0;
  if (*(char *)(*(int *)(param_1 + 0xc0) + 0x28) != '\0') {
LAB_005414b4:
    *(undefined1 *)(param_1 + 0x30) = 1;
    *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x80) = 1;
    (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
    return;
  }
  pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
  BVar5 = IsWindowVisible(pHVar4);
  if (BVar5 == 0) goto LAB_005414b4;
  iVar6 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
  cVar3 = FUN_00530b60(param_1);
  if ((cVar3 != '\0') &&
     (cVar3 = FUN_005606c0(iVar6,*(undefined4 *)(iVar6 + 0x7a5c)), cVar3 != '\0')) {
    iVar7 = FUN_004b5f40(*(int *)(iVar6 + 0x788c) + *(int *)(iVar6 + 0x7a5c) * 0x38);
    iVar8 = FUN_004b5f78(*(int *)(iVar6 + 0x788c) + *(int *)(iVar6 + 0x7a5c) * 0x38);
    iVar9 = FUN_0055aa54(param_1 + 0x210,0);
    iVar10 = FUN_00459bb4(*(undefined4 *)(param_1 + 0x264));
    if (iVar9 < iVar10) {
LAB_00540cc8:
      cVar3 = FUN_0056b7b0(*(undefined4 *)(param_1 + 0xc0));
      if ((cVar3 == '\0') && (iVar9 = FUN_0055aa54(param_1 + 0x210,0), iVar9 != 0)) {
        FUN_00407b64(*(int *)(param_1 + 0x218) - iVar7,*(int *)(param_1 + 0x21c) - iVar8,
                     *(undefined4 *)(param_1 + 0x218),&local_30);
        cVar3 = FUN_0056b7b0(*(undefined4 *)(param_1 + 0xc0));
        iVar9 = -(uint)(cVar3 != '\x01');
        pRVar17 = &local_30;
        pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        InvalidateRect(pHVar4,pRVar17,iVar9);
      }
    }
    else {
      iVar9 = FUN_0055aa68(param_1 + 0x210,0);
      iVar10 = FUN_00459bf8(*(undefined4 *)(param_1 + 0x264));
      if (iVar9 < iVar10) goto LAB_00540cc8;
    }
    iVar9 = FUN_0055aa54(param_1 + 0x210,0);
    iVar10 = FUN_00459bb4(*(undefined4 *)(param_1 + 0x264));
    if (iVar9 <= iVar10) {
      iVar9 = FUN_0055aa68(param_1 + 0x210,0);
      iVar10 = FUN_00459bf8(*(undefined4 *)(param_1 + 0x264));
      if (iVar9 <= iVar10) goto LAB_00540dde;
    }
    FUN_00459bf8(*(undefined4 *)(param_1 + 0x264));
    pRVar17 = &local_30;
    uVar11 = FUN_00459bb4(*(undefined4 *)(param_1 + 0x264));
    iVar9 = FUN_00459bf8(*(undefined4 *)(param_1 + 0x264));
    iVar9 = iVar9 - iVar8;
    iVar8 = FUN_00459bb4(*(undefined4 *)(param_1 + 0x264));
    FUN_00407b64(iVar8 - iVar7,iVar9,uVar11,pRVar17);
    cVar3 = FUN_0056b7b0(*(undefined4 *)(param_1 + 0xc0));
    iVar7 = -(uint)(cVar3 != '\x01');
    pRVar17 = &local_30;
    pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
    InvalidateRect(pHVar4,pRVar17,iVar7);
  }
LAB_00540dde:
  iVar7 = FUN_0055aa54(param_1 + 0x210,0);
  iVar8 = FUN_00459bb4(*(undefined4 *)(param_1 + 0x264));
  if (iVar8 < iVar7) {
LAB_00540e2f:
    iVar7 = FUN_00566f04(iVar6,*(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x34),
                         *(undefined4 *)(*(int *)(param_1 + 0xc0) + 8));
    if (-1 < iVar7) {
      iVar8 = FUN_004b5f40(*(int *)(iVar6 + 0x788c) + iVar7 * 0x38);
      iVar7 = FUN_004b5f78(*(int *)(iVar6 + 0x788c) + iVar7 * 0x38);
      FUN_00407b64(*(int *)(param_1 + 0x218) - iVar8,*(int *)(param_1 + 0x21c) - iVar7,
                   *(undefined4 *)(param_1 + 0x218),local_38 + 4,*(undefined4 *)(param_1 + 0x21c));
      cVar3 = FUN_0056b7b0(*(undefined4 *)(param_1 + 0xc0));
      iVar7 = -(uint)(cVar3 != '\x01');
      pRVar17 = (RECT *)(local_38 + 4);
      pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
      InvalidateRect(pHVar4,pRVar17,iVar7);
    }
    iVar7 = FUN_00566f04(iVar6,*(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x34),
                         *(undefined4 *)(*(int *)(param_1 + 0xc0) + 8),s_IMGBTMRIGHT_005414f8);
    if (-1 < iVar7) {
      iVar8 = FUN_004b5f40(*(int *)(iVar6 + 0x788c) + iVar7 * 0x38);
      iVar6 = FUN_004b5f78(*(int *)(iVar6 + 0x788c) + iVar7 * 0x38);
      FUN_00407b64(*(int *)(param_1 + 0x218) - iVar8,*(int *)(param_1 + 0x21c) - iVar6,
                   *(int *)(param_1 + 0x218),local_38,*(undefined4 *)(param_1 + 0x21c));
      cVar3 = FUN_0056b7b0(*(undefined4 *)(param_1 + 0xc0));
      iVar6 = -(uint)(cVar3 != '\x01');
      pRVar17 = (RECT *)local_38;
      pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
      InvalidateRect(pHVar4,pRVar17,iVar6);
    }
  }
  else {
    iVar7 = FUN_0055aa68(param_1 + 0x210,0);
    iVar8 = FUN_00459bf8(*(undefined4 *)(param_1 + 0x264));
    if ((iVar8 < iVar7) || (iVar7 = FUN_0055aa54(param_1 + 0x210,0), iVar7 == 0)) goto LAB_00540e2f;
  }
  if (*(int *)(param_1 + 0xd8) != 0) {
    FUN_00414340(param_1 + 0xd8);
  }
  if (*(int *)(param_1 + 0xdc) != 0) {
    FUN_00414340(param_1 + 0xdc);
  }
  *(undefined4 *)(param_1 + 0x268) = 0xffffffff;
  if ((*(uint *)(param_1 + 0x244) & 0x80) == 0x80) {
    FUN_0052fe60(param_1,0);
  }
  if ((*(int *)(*(int *)(param_1 + 0x264) + 0x30) == 0) && (*(char *)(param_1 + 0x96) != '\0')) {
    *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x28) = 1;
    (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
    *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x28) = 0;
  }
  else {
    (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
  }
  if (*PTR_PTR_007867a0 != '\0') goto LAB_0054147d;
  if (*(char *)(*(int *)(param_1 + 0x264) + 0x1a6) == '\0') {
    *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x80) = 1;
    goto LAB_0054147d;
  }
  cVar3 = FUN_0053a16c(param_1);
  if (cVar3 != '\0') {
    pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
    BVar5 = IsIconic(pHVar4);
    if ((BVar5 == 0) || (*(char *)(param_1 + 0x236) == '\0')) {
      *(undefined1 *)(param_1 + 0x30) = 1;
      iVar6 = *(int *)(param_1 + 0xc0);
      *(undefined1 *)(iVar6 + 0x80) = 1;
      if (*(int *)(iVar6 + 0x4c) == 0) {
        bVar1 = false;
      }
      else {
        cVar3 = FUN_0056b7b0(*(undefined4 *)(param_1 + 0xc0));
        if ((cVar3 == '\0') ||
           ((iVar6 = (**(code **)(**(int **)(*(int *)(param_1 + 0xc0) + 0x4c) + 0x2c))(),
            iVar6 <= *(int *)(*(int *)(param_1 + 0x264) + 0x48) &&
            (iVar6 = (**(code **)(**(int **)(*(int *)(param_1 + 0xc0) + 0x4c) + 0x20))(),
            iVar6 <= *(int *)(*(int *)(param_1 + 0x264) + 0x4c))))) {
          bVar1 = false;
        }
        else {
          bVar1 = true;
        }
      }
      if (*(char *)(param_1 + 0x68) == '\0') {
        if (bVar1) {
          BVar5 = 0;
          pRVar17 = (RECT *)0x0;
          pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
          InvalidateRect(pHVar4,pRVar17,BVar5);
        }
        goto LAB_0054139a;
      }
      iVar6 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
      cVar3 = FUN_00569920(*(undefined4 *)(iVar6 + 0xc4),2);
      if (((cVar3 != '\0') && (*(char *)(*(int *)(param_1 + 0x264) + 0x22b) == '\x02')) &&
         (*(int *)(param_1 + 0x280) != 0)) {
        FUN_00414340(param_1 + 0x280);
      }
      if (*(int *)(param_1 + 0x280) == 0) {
        FUN_0053d7b0(param_1,0x85,0,0);
      }
      else {
        if (*(int *)(*(int *)(param_1 + 0x280) + 0x18) == 0) {
          FUN_0054c1e8();
        }
        if (*(int *)(param_1 + 0x23c) == 0) {
LAB_00541140:
          if (*(char *)(param_1 + 0x49) == '\0') {
            *(uint *)(param_1 + 0x244) = *(uint *)(param_1 + 0x244) | 1;
          }
        }
        else if ((*(char *)(*(int *)(*(int *)(param_1 + 0x23c) + 0x80) + 0x24) == '\0') &&
                (*(char *)(*(int *)(*(int *)(param_1 + 0x23c) + 0x7c) + 0x24) == '\0'))
        goto LAB_00541140;
        FUN_0054afdc(*(undefined4 *)(param_1 + 0x280),1,0xff);
        *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x28) = 1;
        *(uint *)(param_1 + 0x244) = *(uint *)(param_1 + 0x244) & 0xfffffffe;
        iVar6 = *(int *)(param_1 + 0x280);
        *(undefined1 *)(iVar6 + 0x28) = 1;
        UVar21 = 0x61b;
        iVar10 = 0;
        iVar9 = 0;
        iVar8 = 0;
        iVar7 = 0;
        pHVar16 = (HWND)0x0;
        pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(iVar6 + 0x18));
        SetWindowPos(pHVar4,pHVar16,iVar7,iVar8,iVar9,iVar10,UVar21);
        *(undefined1 *)(*(int *)(param_1 + 0x280) + 0x28) = 0;
        FUN_00531528(param_1,1);
        *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x28) = 0;
      }
      if (*(char *)(*(int *)(param_1 + 0xc0) + 0x28) != '\0') {
        return;
      }
      if ((*(ushort *)(*(int *)(param_1 + 0xc0) + 0x58) & 2) == 2) {
        iVar6 = FUN_0055aa68(param_1 + 0x210,0);
        iVar7 = FUN_00459bf8(*(undefined4 *)(param_1 + 0x264));
        uVar12 = extraout_var;
        if (iVar6 == iVar7) goto LAB_00541205;
LAB_00541237:
        uVar22 = 0;
        puVar18 = auStack_42 + -6;
        uVar11 = FUN_00408bc8(CONCAT22((short)((uint)puVar18 >> 0x10),1),CONCAT22(uVar12,0x14));
        FUN_0055a8c8(0xa100,uVar11,0,puVar18,uVar22);
        FUN_0051cb88(*(undefined4 *)(param_1 + 0x264),auStack_42 + -6);
      }
      else {
LAB_00541205:
        if ((*(ushort *)(*(int *)(param_1 + 0xc0) + 0x58) & 1) == 1) {
          iVar6 = FUN_0055aa54(param_1 + 0x210,0);
          iVar7 = FUN_00459bb4(*(undefined4 *)(param_1 + 0x264));
          uVar12 = extraout_var_00;
          if (iVar6 != iVar7) goto LAB_00541237;
        }
      }
      if ((*(int *)(param_1 + 0x280) == 0) ||
         (((iVar6 = *(int *)(param_1 + 0x23c), iVar6 != 0 && (*(int *)(iVar6 + 0x80) != 0)) &&
          ((*(int *)(iVar6 + 0x7c) != 0 &&
           ((*(char *)(*(int *)(*(int *)(param_1 + 0x23c) + 0x80) + 0x24) != '\0' ||
            (*(char *)(*(int *)(*(int *)(param_1 + 0x23c) + 0x7c) + 0x24) != '\0')))))))) {
        UVar21 = 0x921;
        pHVar19 = (HRGN)0x0;
        pRVar17 = (RECT *)0x0;
        pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        RedrawWindow(pHVar4,pRVar17,pHVar19,UVar21);
      }
      else {
        if (*(int *)(*(int *)(param_1 + 0x280) + 0x18) == 0) {
          FUN_0054c1e8();
        }
        UVar21 = 0x101;
        pHVar19 = (HRGN)0x0;
        pRVar17 = (RECT *)0x0;
        pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        RedrawWindow(pHVar4,pRVar17,pHVar19,UVar21);
        iVar6 = *(int *)(param_1 + 0x280);
        if ((iVar6 == 0) || (*(int *)(iVar6 + 0x18) == 0)) {
          FUN_00531528(param_1,0);
        }
        else {
          UVar21 = 0x61b;
          iVar10 = 0;
          iVar9 = 0;
          iVar8 = 0;
          iVar7 = 0;
          pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
          pHVar16 = (HWND)FUN_00460b1c(*(undefined4 *)(iVar6 + 0x18));
          SetWindowPos(pHVar16,pHVar4,iVar7,iVar8,iVar9,iVar10,UVar21);
          iVar6 = *(int *)(param_1 + 0x280);
          if ((iVar6 != 0) && (*(int *)(iVar6 + 0x18) != 0)) {
            BVar5 = 0;
            pHVar19 = (HRGN)FUN_0054c080(*(undefined4 *)(param_1 + 0x280),0,0);
            pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(iVar6 + 0x18));
            SetWindowRgn(pHVar4,pHVar19,BVar5);
          }
          *(undefined1 *)(*(int *)(param_1 + 0x280) + 0x28) = 0;
        }
      }
      FUN_0051bf58(*(undefined4 *)(param_1 + 0x264));
LAB_0054139a:
      uVar11 = FUN_00459bf8(*(undefined4 *)(param_1 + 0x264));
      pLVar20 = &local_30.right;
      uVar22 = FUN_00459bb4(*(undefined4 *)(param_1 + 0x264));
      FUN_00407b64(0,0,uVar22,pLVar20,uVar11);
      puVar13 = (undefined4 *)(param_1 + 0x214 + (uint)bVar15 * -8);
      *(LONG *)(param_1 + 0x210) = local_30.right;
      puVar14 = puVar13 + (uint)bVar15 * -2 + 1;
      *puVar13 = auStack_20[(uint)bVar15 * -2 + -1];
      *puVar14 = auStack_20[(uint)bVar15 * -2 + (uint)bVar15 * -2];
      puVar14[(uint)bVar15 * -2 + 1] =
           (auStack_20 + (uint)bVar15 * -2 + (uint)bVar15 * -2)[(uint)bVar15 * -2 + 1];
      return;
    }
  }
  if (((*(char *)(*(int *)(param_1 + 0x264) + 0x22f) == '\x02') &&
      (cVar3 = FUN_0056b7b0(*(undefined4 *)(param_1 + 0xc0)), cVar3 != '\0')) ||
     (*(char *)(*(int *)(param_1 + 0x264) + 0x22f) == '\x01')) {
    FUN_0053d7b0(param_1,0x85,0,0);
  }
  else if (((*(int *)(param_2 + 4) == 2) && (*(char *)(*(int *)(param_1 + 0x264) + 0x22f) == '\x01')
           ) && (*(char *)(*(int *)(param_1 + 0x264) + 0x22b) == '\x02')) {
    iVar6 = *(int *)PTR_DAT_007872e8;
    *(undefined1 *)(*(int *)(iVar6 + 0xc0) + 0x80) = 1;
    puVar2 = PTR_DAT_007872e8;
    *(undefined1 *)(iVar6 + 0x24a) = 1;
    UVar21 = 0x481;
    pHVar19 = (HRGN)0x0;
    pRVar17 = (RECT *)0x0;
    pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264),puVar2);
    RedrawWindow(pHVar4,pRVar17,pHVar19,UVar21);
  }
LAB_0054147d:
  uVar11 = FUN_00459bf8(*(undefined4 *)(param_1 + 0x264));
  pLVar20 = &local_30.right;
  uVar22 = FUN_00459bb4(*(undefined4 *)(param_1 + 0x264));
  FUN_00407b64(0,0,uVar22,pLVar20,uVar11);
  puVar13 = (undefined4 *)(param_1 + 0x214 + (uint)bVar15 * -8);
  *(LONG *)(param_1 + 0x210) = local_30.right;
  puVar14 = puVar13 + (uint)bVar15 * -2 + 1;
  *puVar13 = auStack_20[(uint)bVar15 * -2 + -1];
  *puVar14 = auStack_20[(uint)bVar15 * -2 + (uint)bVar15 * -2];
  puVar14[(uint)bVar15 * -2 + 1] =
       (auStack_20 + (uint)bVar15 * -2 + (uint)bVar15 * -2)[(uint)bVar15 * -2 + 1];
  return;
}

