// rea decompile_all
// name: FUN_00541cbc
// address: 0x541cbc
// body: available
// range: 0x541cbc-0x541cdf inclusive
// range: 0x541d5f-0x542353 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_00541cbc(int param_1,int param_2)

{
  ushort *puVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  HWND pHVar7;
  undefined4 uVar8;
  UINT UVar9;
  RECT *pRVar10;
  WPARAM WVar11;
  HRGN pHVar12;
  BOOL bErase;
  LPARAM LVar13;
  
  uVar8 = 0;
  switch(*(undefined2 *)(param_2 + 6)) {
  case 1:
    iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
    if (iVar3 == *(int *)(param_2 + 8)) {
      FUN_0051da14(1);
      FUN_0056ee18(*(undefined4 *)(param_1 + 0xc0),1);
      *(undefined4 *)(param_1 + 0x224) = 0xffffffff;
      uVar4 = FUN_0053d384(param_1);
      *(undefined4 *)(param_1 + 0x224) = uVar4;
      uVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
      uVar4 = FUN_00566eac(uVar4,s_CAPTION_0054235c);
      *(undefined4 *)(param_1 + 0x22c) = uVar4;
      iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
      if (iVar3 != 0) {
        FUN_0053b050(param_1);
        FUN_0051da14(1);
        FUN_0053c9b0(param_1,*(undefined1 *)(param_1 + 0x68));
        iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
        FUN_0051f9ec(*(undefined4 *)(iVar3 + 0x44));
        *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x80) = 1;
        *(undefined4 *)(param_1 + 0x268) = 0xffffffff;
        FUN_0053d7b0(param_1,0x85,0,0);
        if (*(char *)(*(int *)(param_1 + 0x264) + 0x22f) == '\x02') {
          FUN_0053b700(param_1,1);
        }
      }
    }
    break;
  case 3:
    iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
    if (iVar3 == *(int *)(param_2 + 8)) {
      if (*(int *)(param_1 + 0x240) == 0) {
        FUN_0053b954(param_1);
      }
      else {
        FUN_0054839c(*(int *)(param_1 + 0x240),0);
      }
      if ((*(char *)(param_1 + 0x68) != '\0') && (*(char *)(param_1 + 0x96) != '\0')) {
        FUN_00531874(param_1,param_1 + 0x23c,0);
      }
      if ((*(int *)(*(int *)(param_1 + 0x264) + 0x30) != 0) &&
         (*(char *)(*(int *)(param_1 + 0x264) + 0x22f) != '\x01')) {
        puVar1 = (ushort *)(*(int *)(param_1 + 0xc0) + 0x56);
        *puVar1 = *puVar1 & 0xfffe;
      }
      *(undefined4 *)(param_1 + 0x268) = 0xffffffff;
      iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
      if ((*(byte *)(iVar3 + 0x1c) & 1) == 0) {
        FUN_0053a628(param_1);
        uVar4 = FUN_0056e41c(*(undefined4 *)(param_1 + 0xc0),0);
        FUN_0053aaac(param_1,uVar4);
      }
      cVar2 = FUN_005314f0(param_1);
      if (cVar2 != '\0') {
        *(undefined1 *)(param_1 + 0x30) = 1;
      }
      FUN_0053f14c(param_1);
      if (*(char *)(*(int *)(param_1 + 0x264) + 0x57) != '\0') {
        iVar3 = *(int *)(param_1 + 0xc0);
        *(undefined1 *)(iVar3 + 0x80) = 1;
        FUN_0056d940(iVar3);
        uVar4 = FUN_00568d64();
        FUN_0053cfe4(param_1,uVar4);
        if (*PTR_PTR_007867a0 == '\0') {
          if (((*(char *)(*(int *)(param_1 + 0x264) + 0x22f) == '\x02') &&
              (iVar3 = FUN_00474718(*(int *)(param_1 + 0x264)), iVar3 != 0)) &&
             (iVar3 = FUN_00474718(*(undefined4 *)(param_1 + 0x264)),
             *(char *)(iVar3 + 0x22b) == '\x02')) {
            FUN_0053d7b0(param_1,0x85,0,0);
            bErase = -1;
            pRVar10 = (RECT *)0x0;
            FUN_00474718(*(undefined4 *)(param_1 + 0x264));
            pHVar7 = (HWND)FUN_00460b1c();
            InvalidateRect(pHVar7,pRVar10,bErase);
          }
          else {
            UVar9 = 0x545;
            pHVar12 = (HRGN)0x0;
            pRVar10 = (RECT *)0x0;
            pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
            RedrawWindow(pHVar7,pRVar10,pHVar12,UVar9);
            if (*(char *)(*(int *)(param_1 + 0x264) + 0x22f) == '\x02') {
              RedrawWindow(*(HWND *)(*(int *)(param_1 + 0x264) + 0x254),(RECT *)0x0,(HRGN)0x0,0x545)
              ;
            }
          }
        }
        if ((*(char *)(param_1 + 0x50) != '\0') &&
           (*(char *)(*(int *)(param_1 + 0xc0) + 0xd) == '\0')) {
          FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
          uVar4 = FUN_0055ecc4();
          FUN_0045a350(*(undefined4 *)(param_1 + 0x264),uVar4);
        }
        if (*(int *)(param_1 + 600) != 0) {
          FUN_004c92f8();
        }
        *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x28) = 0;
        if (*(int *)(param_1 + 0x26c) != 0) {
          FUN_00547734();
        }
        FUN_0053b9ec(param_1,param_2);
        if (*(int *)(param_1 + 0x280) != 0) {
          FUN_0054afdc(*(int *)(param_1 + 0x280),1,0xff);
        }
      }
    }
    break;
  case 4:
    *(int *)(param_2 + 0xc) = param_1;
    uVar8 = 1;
    break;
  case 6:
    if (*(char *)(*(int *)(param_1 + 0xc0) + 0x28) != '\0') {
      *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x28) = 0;
      UVar9 = 0x401;
      pHVar12 = (HRGN)0x0;
      pRVar10 = (RECT *)0x0;
      pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
      RedrawWindow(pHVar7,pRVar10,pHVar12,UVar9);
      uVar8 = 1;
    }
    break;
  case 8:
    iVar3 = *(int *)(param_1 + 0xc0);
    *(bool *)(iVar3 + 0x28) = *(short *)(param_2 + 4) == 1;
    cVar2 = FUN_0056d954(iVar3);
    if (cVar2 != '\0') {
      *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x80) = 1;
    }
    break;
  case 10:
    if (*(int *)(param_1 + 0xc0) != 0) {
      if ((*PTR_PTR_007867a0 == '\0') && (*(char *)(*(int *)(param_1 + 0xc0) + 0x28) != '\0')) {
        uVar8 = 1;
      }
      else {
        uVar8 = 0;
      }
      *(undefined4 *)(param_2 + 0xc) = uVar8;
      uVar8 = 1;
    }
    break;
  case 0x11:
    *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x80) = 1;
    break;
  case 0x13:
    iVar5 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
    iVar3 = *(int *)(param_1 + 0xc0);
    iVar5 = *(int *)(*(int *)(iVar5 + 0x7894) + 0x24 + *(int *)(iVar3 + 0x34) * 300);
    iVar6 = FUN_0056d940(iVar3);
    if (iVar5 + *(int *)(*(int *)(iVar6 + 0x7894) + 0x30 +
                        *(int *)(*(int *)(param_1 + 0xc0) + 0x34) * 300) < 1) {
      iVar3 = *(int *)(param_1 + 0xc0);
      if ((*(int *)(iVar3 + 0x30) < 0) ||
         (iVar5 = FUN_0056d940(iVar3),
         (*(ushort *)
           (*(int *)(iVar5 + 0x788c) + 0x22 + *(int *)(*(int *)(param_1 + 0xc0) + 0x30) * 0x38) & 4)
         != 4)) {
        uVar8 = 0;
      }
      else {
        uVar8 = 1;
      }
      *(undefined4 *)(param_2 + 8) = uVar8;
    }
    else {
      *(undefined4 *)(param_2 + 8) = 1;
    }
    *(undefined4 *)(param_2 + 0xc) = *(undefined4 *)(param_2 + 8);
    uVar8 = CONCAT31((int3)((uint)iVar3 >> 8),1);
    break;
  case 0x15:
    uVar8 = FUN_0056c41c(*(undefined4 *)(param_1 + 0xc0),0,0);
    *(undefined4 *)(param_2 + 0xc) = uVar8;
    uVar8 = 1;
    break;
  case 0x17:
    if ((((*PTR_PTR_00787760 == '\0') && (*(char *)(*(int *)(param_1 + 0xc0) + 0x80) != '\0')) &&
        (FUN_00537b50(param_1), *(char *)(*(int *)(param_1 + 0xc0) + 0x80) != '\0')) &&
       ((((*(byte *)(*(int *)(param_1 + 0x264) + 0x54) & 0x40) != 0 ||
         ((*(uint *)(param_1 + 0x244) & 0x80) == 0x80)) ||
        (((*(uint *)(param_1 + 0x244) & 0x200) == 0x200 ||
         (*(int *)(*(int *)(param_1 + 0xc0) + 0x34) < 0)))))) {
      *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x80) = 0;
    }
    break;
  case 0x19:
    iVar3 = *(int *)(param_1 + 0x264);
    if (((iVar3 != 0) && ((*(byte *)(iVar3 + 0x1c) & 1) == 0)) &&
       (iVar5 = *(int *)(param_1 + 0x240), iVar5 != 0)) {
      if (*(int *)(param_2 + 8) == 0) {
        FUN_0054839c(iVar5,iVar3);
      }
      else {
        FUN_0054839c(iVar5,*(undefined4 *)(param_2 + 8));
      }
    }
    break;
  case 0x1e:
    FUN_0053621c(param_1,0xffffffff,1);
    PTR_LAB_00408cff_1_0077aed0._0_1_ = 0;
    break;
  case 0x33:
    cVar2 = FUN_0056e030(*(undefined4 *)(param_1 + 0xc0));
    if (cVar2 != '\0') {
      LVar13 = 0;
      WVar11 = 0;
      UVar9 = 0xb;
      pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
      SendMessageA(pHVar7,UVar9,WVar11,LVar13);
    }
    break;
  case 0x34:
    cVar2 = FUN_0056e030(*(undefined4 *)(param_1 + 0xc0));
    if (cVar2 != '\0') {
      LVar13 = 0;
      WVar11 = 1;
      UVar9 = 0xb;
      pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
      SendMessageA(pHVar7,UVar9,WVar11,LVar13);
      UVar9 = 0x585;
      pHVar12 = (HRGN)0x0;
      pRVar10 = (RECT *)0x0;
      pHVar7 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
      RedrawWindow(pHVar7,pRVar10,pHVar12,UVar9);
      if (param_1 == *(int *)PTR_DAT_007872e8) {
        RedrawWindow(*(HWND *)(*(int *)(param_1 + 0x264) + 0x254),(RECT *)0x0,(HRGN)0x0,0x581);
      }
    }
    break;
  case 0x3e:
    if (*(int *)(param_2 + 8) == 1) {
      *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x80) = 1;
    }
    FUN_005319fc(param_1);
  }
  return uVar8;
}

