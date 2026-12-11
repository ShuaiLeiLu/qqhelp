// rea decompile_all
// name: FUN_00542364
// address: 0x542364
// body: available
// range: 0x542364-0x5429a1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00542364(int param_1,undefined4 param_2)

{
  char cVar1;
  undefined1 uVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  HWND pHVar6;
  uint uVar7;
  undefined2 extraout_var;
  undefined1 uVar8;
  int iVar9;
  undefined4 *puVar10;
  undefined4 *puVar11;
  byte bVar12;
  undefined4 auStackY_17fc [1517];
  HWND hWndInsertAfter;
  RECT *pRVar13;
  int cy;
  HRGN pHVar14;
  WPARAM wParam;
  undefined4 in_stack_ffffffd4;
  undefined4 uVar15;
  UINT UVar16;
  BOOL bRedraw;
  LPARAM lParam;
  undefined4 local_28;
  char local_24;
  undefined4 uStack_20;
  undefined4 auStack_1c [3];
  
  bVar12 = 0;
  uVar8 = 0xff;
  local_28 = param_2;
  if ((*(char *)(param_1 + 0x68) == '\0') || (*(char *)(param_1 + 0x96) == '\0')) {
    (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),param_2);
    cVar1 = FUN_00530a60();
    if ((cVar1 != '\0') && (*(char *)(*(int *)(param_1 + 0x264) + 0x1a6) != '\0')) {
      lParam = 0;
      wParam = 1;
      UVar16 = 0xb;
      pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
      SendMessageA(pHVar6,UVar16,wParam,lParam);
    }
    *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x28) = 0;
    cVar1 = FUN_00530a60();
    if (cVar1 != '\0') {
      UVar16 = 0x181;
      pHVar14 = (HRGN)0x0;
      pRVar13 = (RECT *)0x0;
      pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
      RedrawWindow(pHVar6,pRVar13,pHVar14,UVar16);
    }
  }
  else {
    iVar3 = *(int *)(param_1 + 0x264);
    if (*(char *)(iVar3 + 0x1a6) == '\0') {
      if (*(int *)(param_1 + 0x280) != 0) {
        iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
        if (((*(char *)(*(int *)(*(int *)(iVar3 + 0x6c) + 0x10) + 6) == '\0') ||
            (iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0)),
            *(ushort *)(*(int *)(*(int *)(iVar3 + 0x6c) + 0x10) + 4) / 0xc == 0)) ||
           (*(char *)(param_1 + 0x85) == '\0')) {
          in_stack_ffffffd4 = 0x542833;
          FUN_00414340(param_1 + 0x280);
        }
        else {
          *(uint *)(param_1 + 0x244) = *(uint *)(param_1 + 0x244) | 0x200;
          in_stack_ffffffd4 = 0x54284b;
          uVar4 = FUN_00530580(param_1,1);
          *(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x4c) = uVar4;
          *(uint *)(param_1 + 0x244) = *(uint *)(param_1 + 0x244) & 0xfffffdff;
          *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x80) = 0;
          iVar3 = *(int *)(*(int *)(param_1 + 0x280) + 0x18);
          if (iVar3 != 0) {
            in_stack_ffffffd4 = 0x542883;
            cVar1 = FUN_00460e20(iVar3);
            if (cVar1 != '\0') {
              if (*(char *)(*(int *)(param_1 + 0x264) + 0x2e0) == '\0') {
                uVar8 = 0xff;
              }
              else {
                uVar8 = *(undefined1 *)(*(int *)(param_1 + 0x264) + 0x2e1);
              }
              bRedraw = 0;
              pHVar14 = (HRGN)FUN_0054c080(*(undefined4 *)(param_1 + 0x280),0,0);
              pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)(param_1 + 0x280) + 0x18));
              SetWindowRgn(pHVar6,pHVar14,bRedraw);
              in_stack_ffffffd4 = 0;
              uVar4 = FUN_00460b1c(*(undefined4 *)(*(int *)(param_1 + 0x280) + 0x18));
              FUN_0052f6bc(uVar4,*(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x4c),uVar8);
              UVar16 = 0x65b;
              cy = 0;
              iVar5 = 0;
              iVar3 = *(int *)(*(int *)(param_1 + 0x280) + 0x18);
              iVar9 = *(int *)(iVar3 + 0x44);
              iVar3 = *(int *)(iVar3 + 0x40);
              hWndInsertAfter = (HWND)0x0;
              pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)(param_1 + 0x280) + 0x18));
              SetWindowPos(pHVar6,hWndInsertAfter,iVar3,iVar9,iVar5,cy,UVar16);
            }
          }
        }
      }
      (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),in_stack_ffffffd4);
    }
    else if (*(char *)(iVar3 + 0x22f) == '\x01') {
      if (*(int *)(param_1 + 0x240) != 0) {
        FUN_0054839c(*(int *)(param_1 + 0x240),iVar3);
      }
      (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),local_28);
    }
    else {
      if (*(char *)(*(int *)(param_1 + 0x264) + 0x22f) == '\x02') {
        FUN_0053b700(param_1,1);
      }
      *(uint *)(param_1 + 0x244) = *(uint *)(param_1 + 0x244) & 0xfffffdff;
      if (*(int *)(param_1 + 0x280) != 0) {
        *(undefined1 *)(*(int *)(param_1 + 0x280) + 0x28) = 0;
      }
      if ((*(int *)(param_1 + 0x230) != 0) &&
         (cVar1 = FUN_00404544(*(int *)(param_1 + 0x230),PTR_PTR_0052f0ec), cVar1 != '\0')) {
        FUN_00414340(param_1 + 0x230);
      }
      if (((*PTR_PTR_007865b4 != '\0') &&
          (cVar1 = FUN_00460e20(*(undefined4 *)(param_1 + 0x264)), cVar1 != '\0')) &&
         ((*(int *)(*(int *)PTR_DAT_007870d0 + 0x44) == 0 ||
          (*(int *)(*(int *)PTR_DAT_007870d0 + 0x44) == *(int *)(param_1 + 0x264))))) {
        FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        FUN_00532594();
      }
      FUN_0053b3f8(param_1);
      if (*(int *)(param_1 + 0x240) != 0) {
        FUN_0054839c(*(int *)(param_1 + 0x240),*(undefined4 *)(param_1 + 0x264));
      }
      if ((*(char *)(param_1 + 0x85) == '\0') ||
         ((((*(char *)(*(int *)(param_1 + 0x264) + 0x22f) != '\x01' &&
            (*(int *)(*(int *)(param_1 + 0x264) + 0x30) != 0)) ||
           (iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0)),
           *(char *)(*(int *)(*(int *)(iVar3 + 0x6c) + 0xc) + 6) == '\0')) ||
          (iVar3 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264)), iVar3 == *(int *)PTR_DAT_0078718c
          )))) {
        uVar2 = 0;
      }
      else {
        uVar2 = 1;
      }
      *(undefined1 *)(param_1 + 0x23b) = uVar2;
      local_24 = '\0';
      if (*(char *)(param_1 + 0x23b) == '\0') {
        *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x28) = 0;
      }
      else {
        *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x28) = 1;
        *(undefined1 *)(param_1 + 0x238) = 1;
        uVar4 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        local_24 = FUN_00534810(uVar4,1,1);
        uVar8 = 0xff;
        if (local_24 == '\0') {
          uVar8 = *(undefined1 *)(*(int *)(param_1 + 0x264) + 0x2e1);
          FUN_00477b18(*(int *)(param_1 + 0x264),0);
        }
        else {
          FUN_00531528(param_1,0);
          *(undefined1 *)(param_1 + 0x248) = 0;
        }
        iVar3 = FUN_0045d814(*(undefined4 *)(param_1 + 0x264));
        if (-1 < iVar3 + -1) {
          iVar9 = 0;
          do {
            iVar5 = FUN_0045d7d8(*(undefined4 *)(param_1 + 0x264),iVar9);
            if (*(char *)(iVar5 + 0x57) != '\0') {
              uVar4 = FUN_0045d7d8(*(undefined4 *)(param_1 + 0x264),iVar9);
              cVar1 = FUN_00404544(uVar4,DAT_007750d8);
              if (cVar1 == '\0') {
                uVar15 = 0;
                uVar4 = FUN_0045d7d8(*(undefined4 *)(param_1 + 0x264),iVar9);
                FUN_0045b388(uVar4,0xb,0,uVar15);
              }
            }
            iVar9 = iVar9 + 1;
            iVar3 = iVar3 + -1;
          } while (iVar3 != 0);
        }
      }
      FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
      uVar4 = FUN_00568d64();
      FUN_0053cfe4(param_1,uVar4);
      (**(code **)(param_1 + 0x250))(*(undefined4 *)(param_1 + 0x254),local_28);
      cVar1 = FUN_0056e41c(*(undefined4 *)(param_1 + 0xc0),0);
      if ((cVar1 == '\0') && (*(char *)(param_1 + 0x23b) != '\0')) {
        iVar3 = FUN_0045d814(*(undefined4 *)(param_1 + 0x264));
        if (-1 < iVar3 + -1) {
          iVar9 = 0;
          do {
            iVar5 = FUN_0045d7d8(*(undefined4 *)(param_1 + 0x264),iVar9);
            if (*(char *)(iVar5 + 0x57) != '\0') {
              uVar15 = 0;
              uVar4 = FUN_0045d7d8(*(undefined4 *)(param_1 + 0x264),iVar9);
              FUN_0045b388(uVar4,0xb,1,uVar15);
            }
            iVar9 = iVar9 + 1;
            iVar3 = iVar3 + -1;
          } while (iVar3 != 0);
        }
        iVar3 = -0x14;
        pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        uVar7 = GetWindowLongA(pHVar6,iVar3);
        uVar7 = uVar7 & 0xfff7ffff;
        iVar3 = -0x14;
        pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        SetWindowLongA(pHVar6,iVar3,uVar7);
        UVar16 = 0x81;
        pHVar14 = (HRGN)0x0;
        pRVar13 = (RECT *)0x0;
        pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
        RedrawWindow(pHVar6,pRVar13,pHVar14,UVar16);
        *(undefined1 *)(param_1 + 0x248) = 0;
      }
      else {
        FUN_00531874(param_1,param_1 + 0x23c,0);
        if (*(char *)(param_1 + 0x23b) == '\0') {
          UVar16 = 0x81;
          pHVar14 = (HRGN)0x0;
          pRVar13 = (RECT *)0x0;
          pHVar6 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
          RedrawWindow(pHVar6,pRVar13,pHVar14,UVar16);
        }
        else {
          iVar3 = FUN_0045d814(*(undefined4 *)(param_1 + 0x264));
          if (-1 < iVar3 + -1) {
            iVar9 = 0;
            do {
              iVar5 = FUN_0045d7d8(*(undefined4 *)(param_1 + 0x264),iVar9);
              if (*(char *)(iVar5 + 0x57) != '\0') {
                uVar15 = 0;
                uVar4 = FUN_0045d7d8(*(undefined4 *)(param_1 + 0x264),iVar9);
                FUN_0045b388(uVar4,0xb,1,uVar15);
              }
              iVar9 = iVar9 + 1;
              iVar3 = iVar3 + -1;
            } while (iVar3 != 0);
          }
          if (local_24 != '\0') {
            uVar4 = FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
            FUN_00534810(uVar4,0,1);
          }
          *(undefined1 *)(param_1 + 0x23b) = 0;
          iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
          iVar3 = *(int *)(*(int *)(iVar3 + 0x6c) + 0xc);
          uVar4 = CONCAT31((int3)((uint)iVar3 >> 8),*(undefined1 *)(iVar3 + 7));
          iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
          FUN_005185d8(param_1,CONCAT22(extraout_var,
                                        *(undefined2 *)(*(int *)(*(int *)(iVar3 + 0x6c) + 0xc) + 4))
                       ,uVar8,uVar4);
          *(undefined1 *)(param_1 + 0x248) = 0;
        }
        uVar4 = FUN_00459bf8(*(undefined4 *)(param_1 + 0x264));
        puVar10 = &uStack_20;
        uVar15 = FUN_00459bb4(*(undefined4 *)(param_1 + 0x264));
        FUN_00407b64(0,0,uVar15,puVar10,uVar4);
        puVar10 = (undefined4 *)(param_1 + 0x214 + (uint)bVar12 * -8);
        *(undefined4 *)(param_1 + 0x210) = uStack_20;
        puVar11 = puVar10 + (uint)bVar12 * -2 + 1;
        *puVar10 = auStack_1c[(uint)bVar12 * -2];
        *puVar11 = auStack_1c[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1];
        puVar11[(uint)bVar12 * -2 + 1] =
             (auStack_1c + (uint)bVar12 * -2 + (uint)bVar12 * -2 + 1)[(uint)bVar12 * -2 + 1];
        iVar3 = *(int *)(param_1 + 0x264);
        if ((*(char *)(iVar3 + 0x22f) == '\x01') && (*(char *)(iVar3 + 0x22b) == '\x02')) {
          FUN_00534678(CONCAT31((int3)((uint)iVar3 >> 8),1));
        }
      }
    }
  }
  return;
}

