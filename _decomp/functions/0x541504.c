// rea decompile_all
// name: FUN_00541504
// address: 0x541504
// body: available
// range: 0x541504-0x5419ef inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_00541504(int param_1,int param_2)

{
  ushort *puVar1;
  int *piVar2;
  ushort uVar3;
  char cVar4;
  int iVar5;
  undefined4 uVar6;
  HWND pHVar7;
  undefined4 uVar8;
  int iVar9;
  UINT Msg;
  HRGN hRgn;
  WPARAM wParam;
  BOOL bRedraw;
  LPARAM lParam;
  undefined4 local_18;
  undefined4 local_14;
  
  uVar3 = *(ushort *)(param_2 + 6);
  if (uVar3 < 0x23) {
    if (uVar3 == 0x22) {
      if (*(int *)(param_1 + 0xc0) != 0) {
        cVar4 = FUN_0056e41c(*(int *)(param_1 + 0xc0),0);
        if (cVar4 != '\0') {
          FUN_00407b80(0,0,&local_18);
          iVar5 = *(int *)(param_2 + 8);
          *(undefined4 *)(iVar5 + 8) = local_18;
          *(undefined4 *)(iVar5 + 0xc) = local_14;
          if ((*(char *)(*(int *)(param_1 + 0xc0) + 0x80) != '\0') &&
             (((*(char *)(*(int *)(param_1 + 0xc0) + 0x28) == '\0' ||
               (*(char *)(param_1 + 0x238) != '\0')) &&
              (cVar4 = FUN_0056b7b0(*(undefined4 *)(param_1 + 0xc0)), cVar4 != '\0')))) {
            FUN_00537b50(param_1);
          }
          if (*(char *)(*(int *)(param_2 + 8) + 0x31) != '\0') {
            iVar5 = FUN_00539d90(param_1);
            piVar2 = (int *)(*(int *)(param_2 + 8) + 8);
            *piVar2 = *piVar2 + iVar5;
            iVar5 = FUN_00539e28(param_1);
            piVar2 = (int *)(*(int *)(param_2 + 8) + 0xc);
            *piVar2 = *piVar2 + iVar5;
          }
          if (*(short *)(*(int *)(param_1 + 0x264) + 0x2ba) != 0) {
            **(undefined4 **)(param_2 + 8) = *(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x4c);
            uVar6 = FUN_00539e28(param_1);
            uVar8 = FUN_00539d90(param_1);
            FUN_00407b80(uVar8,uVar6,&local_18);
            iVar5 = *(int *)(param_2 + 8);
            *(undefined4 *)(iVar5 + 8) = local_18;
            *(undefined4 *)(iVar5 + 0xc) = local_14;
            *(undefined1 *)(iVar5 + 0x30) = 2;
            return 1;
          }
          iVar5 = *(int *)(param_1 + 0xc0);
          if (*(int *)(iVar5 + 0x34) < 0) {
            uVar8 = 0;
            uVar6 = FUN_0043da8c(*(undefined1 *)(param_1 + 0x25c),0);
            FUN_0056bc84(iVar5,*(undefined4 *)(param_2 + 8),uVar6,uVar8);
          }
          else {
            uVar8 = 0;
            iVar9 = FUN_0056d940(iVar5);
            uVar6 = FUN_0043da8c(*(undefined1 *)(param_1 + 0x25c),
                                 *(int *)(*(int *)(iVar9 + 0x7894) + 8 +
                                         *(int *)(*(int *)(param_1 + 0xc0) + 0x34) * 300) + -1);
            FUN_0056bc84(iVar5,*(undefined4 *)(param_2 + 8),uVar6,uVar8);
          }
          piVar2 = *(int **)(param_2 + 8);
          if ((((char)piVar2[0xc] == '\x02') && (*(char *)((int)piVar2 + 0x31) == '\0')) &&
             (*piVar2 == 0)) {
            FUN_00537b50(param_1);
            **(undefined4 **)(param_2 + 8) = *(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x4c);
          }
          iVar5 = *(int *)(param_2 + 8);
          piVar2 = (int *)(iVar5 + 8);
          iVar9 = FUN_00539d90(param_1);
          *piVar2 = *piVar2 + iVar9;
          if (*piVar2 != 0) {
            uVar6 = FUN_0043db50(0,*(int *)(*(int *)(param_2 + 8) + 0x20) - *piVar2);
            *(undefined4 *)(*(int *)(param_2 + 8) + 0x20) = uVar6;
          }
          iVar9 = FUN_00539e28(param_1);
          *(int *)(iVar5 + 0xc) = *(int *)(iVar5 + 0xc) + iVar9;
          if (*(int *)(iVar5 + 0xc) == 0) {
            return 1;
          }
          uVar6 = FUN_0043db50(0,*(int *)(*(int *)(param_2 + 8) + 0x24) - *(int *)(iVar5 + 0xc));
          *(undefined4 *)(*(int *)(param_2 + 8) + 0x24) = uVar6;
          return 1;
        }
      }
      return 0;
    }
    if (uVar3 == 1) {
      if ((((*(byte *)(*(int *)(param_1 + 0x264) + 0x1c) & 8) == 0) &&
          (*(int *)(param_1 + 0xc0) != 0)) &&
         ((iVar5 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0)), iVar5 == *(int *)(param_2 + 8) &&
          (*(int *)(param_1 + 0x26c) == 0)))) {
        FUN_0053b478(param_1);
      }
      return 0;
    }
    if (uVar3 == 2) {
      iVar5 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
      if (iVar5 != *(int *)(param_2 + 8)) {
        FUN_0051cb88(*(undefined4 *)(param_1 + 0x264),param_2);
        return 1;
      }
      if (*(int *)(param_1 + 0x23c) != 0) {
        FUN_00414340(param_1 + 0x23c);
      }
      uVar6 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
      FUN_00530af4(uVar6,0,0);
      FUN_0056e4c0(param_2,*(undefined4 *)(param_1 + 0xc0));
      *(undefined4 *)(param_1 + 0x268) = 0xffffffff;
      *(undefined4 *)(param_1 + 0x224) = 0xffffffff;
      *(undefined4 *)(param_1 + 0x22c) = 0xffffffff;
      FUN_0051cb88(*(undefined4 *)(param_1 + 0x264),param_2);
      FUN_0053b99c(param_1);
      iVar5 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
      if (iVar5 != 0) {
        FUN_0051da14(1);
      }
      if (*(int *)(param_1 + 0x264) == 0) {
        return 1;
      }
      if ((*(byte *)(*(int *)(param_1 + 0x264) + 0x1c) & 8) != 0) {
        return 1;
      }
      iVar5 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
      if (iVar5 != 0) {
        FUN_0053aaac(param_1,0);
        FUN_0053c9b0(param_1,0);
        if ((*(char *)(*(int *)(param_1 + 0x264) + 0x22f) == '\x02') &&
           (*(int *)(param_1 + 600) != 0)) {
          FUN_0053b700(param_1,0);
        }
        cVar4 = FUN_005314f0(param_1);
        if ((cVar4 != '\0') && (*(char *)(param_1 + 0x237) == '\0')) {
          bRedraw = -1;
          hRgn = (HRGN)0x0;
          pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
          SetWindowRgn(pHVar7,hRgn,bRedraw);
        }
        FUN_0053a628(param_1);
        if ((*(char *)(param_1 + 0x50) != '\0') &&
           (*(char *)(*(int *)(param_1 + 0xc0) + 0xd) == '\0')) {
          FUN_0045a350(*(undefined4 *)(param_1 + 0x264),0xff00000f);
        }
        FUN_0053cfe4(param_1,0);
        RedrawWindow(*(HWND *)(*(int *)(param_1 + 0x264) + 0x254),(RECT *)0x0,(HRGN)0x0,0x585);
      }
      iVar5 = FUN_0045d814(*(undefined4 *)(param_1 + 0x264));
      if (-1 < iVar5 + -1) {
        iVar9 = 0;
        do {
          uVar6 = FUN_0045d7d8(*(undefined4 *)(param_1 + 0x264),iVar9);
          cVar4 = FUN_00404544(uVar6,PTR_PTR_00443954);
          if (cVar4 != '\0') {
            uVar6 = FUN_0045d7d8(*(undefined4 *)(param_1 + 0x264),iVar9);
            FUN_0053f2e4(param_1,uVar6,0);
          }
          iVar9 = iVar9 + 1;
          iVar5 = iVar5 + -1;
        } while (iVar5 != 0);
      }
      if (*(int *)(*(int *)(param_1 + 0xc0) + 0x4c) == 0) {
        return 1;
      }
      FUN_00414340(*(int *)(param_1 + 0xc0) + 0x4c);
      return 1;
    }
    if (uVar3 == 7) {
      *(undefined4 *)(param_2 + 0xc) = 1;
      return 1;
    }
    if (uVar3 == 0x20) {
      if ((*(ushort *)(*(int *)(param_1 + 0xc0) + 0x56) & 0x400) == 0x400) {
        puVar1 = (ushort *)(*(int *)(param_1 + 0xc0) + 0x56);
        *puVar1 = *puVar1 & 0xfbff;
        lParam = 0;
        wParam = 0;
        Msg = 0xb015;
        pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        SendMessageA(pHVar7,Msg,wParam,lParam);
      }
      return 0;
    }
  }
  else {
    if (uVar3 == 0x24) {
      if ((*(ushort *)(*(int *)(param_1 + 0xc0) + 0x56) & 2) == 2) {
        FUN_0056d4ac(*(int *)(param_1 + 0xc0),0);
      }
      *(uint *)(param_2 + 0xc) = (uint)*(ushort *)(*(int *)(param_1 + 0xc0) + 0x56);
      return 1;
    }
    if (uVar3 == 0x3c) {
      *(undefined4 *)(param_2 + 0xc) = *(undefined4 *)PTR_DAT_007870d0;
      return 1;
    }
    if (uVar3 == 0x3d) {
      uVar6 = FUN_00539e28(param_1);
      uVar8 = FUN_00539d90(param_1);
      uVar6 = FUN_00408af4(uVar8,uVar6);
      *(undefined4 *)(param_2 + 0xc) = uVar6;
      return 1;
    }
  }
  return 0;
}

