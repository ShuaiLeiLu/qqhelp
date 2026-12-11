// rea decompile_all
// name: FUN_00533e54
// address: 0x533e54
// body: available
// range: 0x533e54-0x534676 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_00533e54(int param_1,int param_2)

{
  char cVar1;
  int iVar2;
  HWND pHVar3;
  BOOL BVar4;
  undefined4 uVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  undefined4 uVar9;
  int iVar10;
  int iVar11;
  tagRECT *lpRect;
  int local_74 [2];
  int local_6c [4];
  undefined1 local_5c [4];
  int local_58;
  undefined1 local_4c [4];
  int local_48;
  undefined1 local_44 [8];
  int local_3c;
  undefined1 local_34 [4];
  int local_30;
  int local_2c;
  int local_28;
  tagRECT local_24;
  int local_14;
  int local_10;
  int local_c;
  int local_8;
  
  local_8 = param_1;
  FUN_00539c5c(param_1,(int)*(short *)(param_2 + 8),(int)*(short *)(param_2 + 10),&local_10);
  iVar10 = 1;
  iVar2 = FUN_00533c08();
  if (iVar2 < 1) goto LAB_00534179;
  local_14 = 0;
  cVar1 = FUN_0053a434(local_8);
  if (cVar1 != '\0') {
    local_14 = local_14 + 1;
    cVar1 = (**(code **)(**(int **)(local_8 + 0x26c) + 0x48))();
    if (cVar1 != '\0') {
      local_14 = local_14 + 1;
    }
    cVar1 = (**(code **)(**(int **)(local_8 + 0x26c) + 0x4c))();
    if (cVar1 == '\0') {
      pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x264));
      BVar4 = IsIconic(pHVar3);
      if (BVar4 != 0) goto LAB_00533edd;
    }
    else {
LAB_00533edd:
      local_14 = local_14 + 1;
    }
    if ((*(byte *)(*(int *)(local_8 + 0x264) + 0x228) & 8) != 0) {
      local_14 = local_14 + 1;
    }
  }
  if (local_14 < iVar2) {
    iVar11 = FUN_00429bc8(*(undefined4 *)(local_8 + 0x44));
    if (iVar11 + local_14 < iVar2) {
      if (*(int *)(local_8 + 0xc4) != 0) {
        iVar11 = FUN_00429bc8(*(undefined4 *)(local_8 + 0x44));
        iVar11 = (iVar2 - local_14) - iVar11;
        iVar7 = iVar11 + -1;
        iVar2 = FUN_0052d4a8(*(undefined4 *)(*(int *)(local_8 + 0xc4) + 0x38),iVar7);
        if ((*(char *)(iVar2 + 0x14) != '\0') &&
           ((iVar2 = FUN_0052d4a8(*(undefined4 *)(*(int *)(local_8 + 0xc4) + 0x38),iVar7),
            *(char *)(iVar2 + 0x30) != '\x02' ||
            (iVar2 = FUN_0052d4a8(*(undefined4 *)(*(int *)(local_8 + 0xc4) + 0x38),iVar7),
            *(char *)(iVar2 + 0xb0) == '\0')))) {
          iVar10 = iVar11 + 1999;
        }
      }
    }
    else {
      iVar2 = iVar2 - local_14;
      iVar11 = FUN_00547c0c(*(undefined4 *)(local_8 + 0x44),iVar2 + -1);
      if (*(char *)(iVar11 + 0x28) != '\0') {
        iVar10 = iVar2 + 999;
      }
    }
  }
  else if (iVar2 == 1) {
    cVar1 = FUN_0053a434(local_8);
    if (cVar1 != '\0') {
      cVar1 = FUN_00546a30(*(undefined4 *)(local_8 + 0x26c));
      if (cVar1 == '\0') {
        iVar10 = 2;
      }
      else {
        iVar10 = 0x14;
      }
    }
  }
  else if (iVar2 == 2) {
    cVar1 = (**(code **)(**(int **)(local_8 + 0x26c) + 0x48))();
    if (cVar1 == '\0') {
      cVar1 = (**(code **)(**(int **)(local_8 + 0x26c) + 0x4c))();
      if (cVar1 == '\0') {
        pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x264));
        BVar4 = IsIconic(pHVar3);
        if (BVar4 == 0) {
          if ((*(byte *)(*(int *)(local_8 + 0x264) + 0x228) & 8) != 0) {
            iVar10 = 0x15;
          }
          goto LAB_00534170;
        }
      }
      cVar1 = (**(code **)(**(int **)(local_8 + 0x26c) + 0x54))();
      if (cVar1 == '\0') {
        iVar10 = 2;
      }
      else {
        iVar10 = 8;
      }
    }
    else {
      cVar1 = (**(code **)(**(int **)(local_8 + 0x26c) + 0x50))();
      if (cVar1 == '\0') {
        cVar1 = (**(code **)(**(int **)(local_8 + 0x26c) + 0x58))();
        if (cVar1 != '\0') {
          pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x264));
          BVar4 = IsIconic(pHVar3);
          if (BVar4 == 0) goto LAB_00533f94;
        }
        iVar10 = 2;
      }
      else {
LAB_00533f94:
        iVar10 = 9;
      }
    }
  }
  else if (iVar2 == 3) {
    cVar1 = (**(code **)(**(int **)(local_8 + 0x26c) + 0x4c))();
    if (cVar1 == '\0') {
      pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x264));
      BVar4 = IsIconic(pHVar3);
      if (BVar4 == 0) {
        if ((*(byte *)(*(int *)(local_8 + 0x264) + 0x228) & 8) != 0) {
          iVar10 = 0x15;
        }
        goto LAB_00534170;
      }
    }
    pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x264));
    BVar4 = IsIconic(pHVar3);
    if (BVar4 == 0) {
      cVar1 = (**(code **)(**(int **)(local_8 + 0x26c) + 0x54))();
      if (cVar1 == '\0') {
        iVar10 = 2;
      }
      else {
        iVar10 = 8;
      }
    }
    else {
      iVar10 = 8;
    }
  }
  else if (((iVar2 == 4) && ((*(byte *)(*(int *)(local_8 + 0x264) + 0x228) & 8) != 0)) &&
          (cVar1 = (**(code **)(**(int **)(local_8 + 0x26c) + 0x48))(), cVar1 != '\0')) {
    iVar10 = 0x15;
  }
LAB_00534170:
  if (iVar10 != 1) {
    return iVar10;
  }
LAB_00534179:
  iVar2 = 1;
  uVar5 = FUN_00460b1c(*(undefined4 *)(local_8 + 0x264));
  iVar10 = FUN_00530800(uVar5,*(undefined4 *)(local_8 + 0x280),1);
  if (*(char *)(*(int *)(local_8 + 0x264) + 0x22b) != '\x02') {
    iVar11 = -0x10;
    pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x264));
    uVar6 = GetWindowLongA(pHVar3,iVar11);
    if (((uVar6 & 0x40000) == 0x40000) && (*(int *)(local_8 + 0x280) == 0)) {
      uVar5 = FUN_00460b1c(*(undefined4 *)(local_8 + 0x264));
      iVar11 = FUN_00530854(uVar5,*(undefined4 *)(local_8 + 0x280),0);
      if (local_c < iVar11) {
        iVar2 = 0xc;
      }
      if (*(int *)(*(int *)(local_8 + 0x264) + 0x4c) - iVar10 < local_c) {
        iVar2 = 0xf;
      }
      if (local_10 < iVar10) {
        if (iVar2 == 0xc) {
          iVar2 = 0xd;
        }
        else if (iVar2 == 0xf) {
          iVar2 = 0x10;
        }
        else {
          iVar2 = 10;
        }
      }
      if (*(int *)(*(int *)(local_8 + 0x264) + 0x48) - iVar10 < local_10) {
        if (iVar2 == 0xc) {
          iVar2 = 0xe;
        }
        else if (iVar2 == 0xf) {
          iVar2 = 0x11;
        }
        else {
          iVar2 = 0xb;
        }
      }
      if (iVar2 != 1) {
        return iVar2;
      }
    }
  }
  iVar11 = 1;
  iVar10 = FUN_00530868(*(undefined4 *)(local_8 + 0x264));
  uVar5 = FUN_00460b1c(*(undefined4 *)(local_8 + 0x264));
  iVar2 = FUN_00530854(uVar5,*(undefined4 *)(local_8 + 0x280),1);
  cVar1 = FUN_0055a91c(local_c,0,iVar10 + iVar2);
  if (cVar1 == '\0') {
    iVar7 = FUN_00539f1c(local_8);
    iVar8 = FUN_0053a60c(local_8);
    if (iVar10 + iVar2 + iVar7 * iVar8 < local_c) {
      cVar1 = FUN_00530b60(local_8);
      if (cVar1 == '\0') {
        iVar10 = *(int *)(local_8 + 0x23c);
        if (((iVar10 == 0) || (*(int *)(iVar10 + 0x80) == 0)) ||
           ((*(char *)(*(int *)(iVar10 + 0x80) + 0x24) == '\0' ||
            (*(char *)(*(int *)(iVar10 + 0x7c) + 0x24) == '\0')))) {
          cVar1 = '\0';
        }
        else {
          uVar5 = FUN_00460b1c(*(undefined4 *)(local_8 + 0x264));
          FUN_004d7c10(iVar10,uVar5,local_34);
          uVar5 = FUN_00460b1c(*(undefined4 *)(local_8 + 0x264));
          FUN_004d7cb0(*(undefined4 *)(local_8 + 0x23c),uVar5,local_44);
          lpRect = &local_24;
          pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x264));
          GetWindowRect(pHVar3,lpRect);
          FUN_00407b64(local_2c - local_24.left,local_30 - local_24.top,local_3c - local_24.left,
                       local_5c,local_28 - local_24.top);
          cVar1 = FUN_00407b88(local_5c,&local_10);
        }
      }
      else {
        cVar1 = '\x01';
      }
      if (cVar1 != '\0') {
        iVar10 = FUN_0056d940(*(undefined4 *)(local_8 + 0xc0));
        uVar5 = *(undefined4 *)(iVar10 + 0x7a5c);
        uVar9 = FUN_0056d940(*(undefined4 *)(local_8 + 0xc0));
        cVar1 = FUN_005606c0(uVar9,uVar5);
        if (cVar1 != '\0') {
          if (*(int *)(local_8 + 0x280) == 0) {
            FUN_0053a7b4(local_8,uVar5,local_4c);
            if ((local_48 < local_c) &&
               (FUN_0053a7b4(local_8,uVar5,local_74), local_74[0] < local_10)) {
              iVar11 = 0x11;
            }
          }
          else {
            FUN_0053a7b4(local_8,uVar5,local_4c);
            iVar10 = FUN_0053092c(*(undefined4 *)(local_8 + 0x280));
            iVar10 = local_48 - iVar10;
            FUN_0053d1fc(local_8,local_5c);
            if (iVar10 - local_58 < local_c) {
              FUN_0053a7b4(local_8,uVar5,local_74);
              iVar10 = FUN_00530968(*(undefined4 *)(local_8 + 0x280));
              iVar10 = local_74[0] - iVar10;
              FUN_0053d1fc(local_8,local_6c);
              if (iVar10 - local_6c[0] < local_10) {
                iVar11 = 0x11;
              }
            }
          }
        }
      }
    }
    else {
      cVar1 = FUN_0053a5a0(local_8);
      if (cVar1 == '\0') {
        iVar11 = 5;
      }
      else {
        FUN_0053d1fc(local_8,local_5c);
        iVar2 = local_58 + local_c;
        iVar10 = FUN_0053092c(*(undefined4 *)(local_8 + 0x280));
        iVar2 = iVar2 + iVar10;
        FUN_0053d1fc(local_8,local_6c);
        iVar11 = local_6c[0] + local_10;
        iVar10 = FUN_00530968(*(undefined4 *)(local_8 + 0x280));
        FUN_00407b80(iVar11 + iVar10,iVar2,local_4c);
        cVar1 = FUN_00407b88(local_8 + 0x1f0,local_4c);
        if (cVar1 == '\0') {
          FUN_0053d1fc(local_8,local_5c);
          iVar2 = local_58 + local_c;
          iVar10 = FUN_0053092c(*(undefined4 *)(local_8 + 0x280));
          iVar2 = iVar2 + iVar10;
          FUN_0053d1fc(local_8,local_6c);
          iVar11 = local_6c[0] + local_10;
          iVar10 = FUN_00530968(*(undefined4 *)(local_8 + 0x280));
          FUN_00407b80(iVar11 + iVar10,iVar2,local_4c);
          cVar1 = FUN_00407b88(local_8 + 0x1c8,local_4c);
          if (cVar1 == '\0') {
            FUN_0053d1fc(local_8,local_5c);
            iVar10 = FUN_0053092c(*(undefined4 *)(local_8 + 0x280));
            iVar10 = local_58 + local_c + iVar10;
            FUN_0053d1fc(local_8,local_6c);
            iVar2 = FUN_00530968(*(undefined4 *)(local_8 + 0x280));
            FUN_00407b80(local_6c[0] + local_10 + iVar2,iVar10,local_4c);
            cVar1 = FUN_00407b88(local_8 + 0x1a0,local_4c);
            if (cVar1 == '\0') {
              iVar11 = 5;
            }
            else {
              iVar11 = 0x67;
            }
          }
          else {
            iVar11 = 0x66;
          }
        }
        else {
          iVar11 = 0x65;
        }
      }
    }
  }
  else {
    uVar5 = FUN_00460b1c(*(undefined4 *)(local_8 + 0x264));
    iVar10 = FUN_00530854(uVar5,*(undefined4 *)(local_8 + 0x280),0);
    iVar2 = FUN_00532494(local_8,0);
    iVar11 = FUN_0053a60c(local_8);
    iVar11 = iVar10 + iVar2 + iVar11;
    uVar5 = FUN_00460b1c(*(undefined4 *)(local_8 + 0x264));
    iVar10 = FUN_00530854(uVar5,*(undefined4 *)(local_8 + 0x280),0);
    iVar2 = FUN_00530868(*(undefined4 *)(local_8 + 0x264));
    cVar1 = FUN_0055a91c(local_c,iVar10 + iVar2,iVar11);
    if (cVar1 == '\0') {
      cVar1 = FUN_00407b88(local_8 + 0x86,&local_10);
      if (cVar1 == '\0') {
        iVar11 = 2;
      }
      else {
        iVar11 = 3;
      }
    }
    else {
      iVar11 = 5;
    }
  }
  return iVar11;
}

