// rea decompile_all
// name: FUN_0054a2c8
// address: 0x54a2c8
// body: available
// range: 0x54a2c8-0x54ab4d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_0054a2c8(int param_1,int param_2)

{
  char cVar1;
  char cVar2;
  HWND pHVar3;
  BOOL BVar4;
  uint uVar5;
  int iVar6;
  HWND hWnd;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  int *piVar13;
  undefined1 *puVar14;
  tagRECT *lpRect;
  int local_b0 [2];
  undefined1 local_a8 [4];
  int local_a4;
  int local_a0 [4];
  undefined1 local_90 [4];
  int local_8c;
  undefined1 local_80 [8];
  int local_78;
  int local_70;
  int local_6c;
  int local_68;
  int local_64;
  int local_60;
  int local_5c;
  int local_58;
  int local_54;
  undefined1 local_4e [8];
  int local_46;
  undefined1 local_3e [4];
  int local_3a;
  int local_36;
  int local_32;
  tagRECT local_2e;
  char local_1e;
  char local_1d;
  int local_1c;
  int *local_18;
  int local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puVar14 = local_3e + 0x3a;
  local_8 = param_1;
  cVar1 = FUN_00404544(*(undefined4 *)(param_1 + 4),PTR_PTR_0052e690);
  if (cVar1 != '\0') {
    *(undefined4 *)(param_2 + 0xc) = 0;
    iVar6 = *(int *)(local_8 + 4);
    if (*(short *)(iVar6 + 0x72) != 0) {
      (**(code **)(iVar6 + 0x70))(*(undefined4 *)(iVar6 + 0x74),param_2);
    }
    if (*(int *)(param_2 + 0xc) != 0) {
      return *(int *)(param_2 + 0xc);
    }
  }
  local_14 = -1;
  pHVar3 = (HWND)FUN_0054bb18(local_8);
  BVar4 = IsWindowEnabled(pHVar3);
  if (BVar4 == 0) {
    return local_14;
  }
  FUN_00407b80((int)*(short *)(param_2 + 8) - *(int *)(*(int *)(local_8 + 0x18) + 0x40),
               (int)*(short *)(param_2 + 10) - *(int *)(*(int *)(local_8 + 0x18) + 0x44),&local_10);
  iVar6 = *(int *)(local_8 + 4);
  cVar1 = FUN_00404544(iVar6,PTR_PTR_0052e690);
  if (cVar1 == '\0') {
    local_18 = *(int **)(iVar6 + 0x1b0);
    pHVar3 = *(HWND *)(iVar6 + 0x54);
    local_1e = (**(code **)(*local_18 + 0x44))();
  }
  else {
    local_18 = *(int **)(iVar6 + 0x26c);
    pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(iVar6 + 0x264));
    local_1e = FUN_0053a434(*(undefined4 *)(local_8 + 4));
  }
  uVar5 = GetWindowLongA(pHVar3,-0x14);
  local_1d = (uVar5 & 0x400) == 0x400;
  iVar6 = FUN_00549fb8();
  if (iVar6 < 1) goto LAB_0054a6b7;
  local_1c = 0;
  if (local_1e != '\0') {
    local_1c = 1;
    cVar1 = (**(code **)(*local_18 + 0x48))(local_18,*local_18,puVar14);
    if (cVar1 != '\0') {
      local_1c = local_1c + 1;
    }
    cVar1 = (**(code **)(*local_18 + 0x4c))();
    if (cVar1 == '\0') {
      hWnd = (HWND)FUN_0054bb18(local_8);
      BVar4 = IsIconic(hWnd);
      if (BVar4 != 0) goto LAB_0054a401;
    }
    else {
LAB_0054a401:
      local_1c = local_1c + 1;
    }
    if (local_1d != '\0') {
      local_1c = local_1c + 1;
    }
  }
  if (local_1c < iVar6) {
    cVar1 = FUN_00404544(*(undefined4 *)(local_8 + 4),PTR_PTR_0052e690);
    if (cVar1 != '\0') {
      iVar10 = FUN_00429bc8(*(undefined4 *)(*(int *)(local_8 + 4) + 0x44));
      if (iVar10 + local_1c < iVar6) {
        if (*(int *)(*(int *)(local_8 + 4) + 0xc4) != 0) {
          iVar10 = FUN_00429bc8(*(undefined4 *)(*(int *)(local_8 + 4) + 0x44));
          iVar10 = (iVar6 - local_1c) - iVar10;
          iVar7 = iVar10 + -1;
          iVar6 = FUN_0052d4a8(*(undefined4 *)(*(int *)(*(int *)(local_8 + 4) + 0xc4) + 0x38),iVar7)
          ;
          if ((*(char *)(iVar6 + 0x14) != '\0') &&
             ((iVar6 = FUN_0052d4a8(*(undefined4 *)(*(int *)(*(int *)(local_8 + 4) + 0xc4) + 0x38),
                                    iVar7), *(char *)(iVar6 + 0x30) != '\x02' ||
              (iVar6 = FUN_0052d4a8(*(undefined4 *)(*(int *)(*(int *)(local_8 + 4) + 0xc4) + 0x38),
                                    iVar7), *(char *)(iVar6 + 0xb0) == '\0')))) {
            local_14 = iVar10 + 1999;
          }
        }
      }
      else {
        iVar6 = iVar6 - local_1c;
        iVar10 = FUN_00547c0c(*(undefined4 *)(*(int *)(local_8 + 4) + 0x44),iVar6 + -1);
        if (*(char *)(iVar10 + 0x28) != '\0') {
          local_14 = iVar6 + 999;
        }
      }
    }
  }
  else if (iVar6 == 1) {
    if (local_1e != '\0') {
      iVar6 = *(int *)(local_8 + 4);
      cVar1 = FUN_00404544(iVar6,PTR_PTR_0052e690);
      if (cVar1 == '\0') {
        cVar1 = FUN_004fafcc(iVar6);
        if (cVar1 == '\0') {
          local_14 = 0;
        }
        else {
          local_14 = 0x14;
        }
      }
      else {
        cVar1 = (**(code **)(**(int **)(iVar6 + 0x26c) + 0x44))();
        if (cVar1 == '\0') {
          local_14 = 0;
        }
        else {
          cVar1 = FUN_00546a30(*(undefined4 *)(*(int *)(local_8 + 4) + 0x26c));
          if (cVar1 == '\0') {
            local_14 = 2;
          }
          else {
            local_14 = 0x14;
          }
        }
      }
    }
  }
  else if (iVar6 == 2) {
    cVar1 = (**(code **)(*local_18 + 0x48))();
    if (cVar1 == '\0') {
      cVar1 = (**(code **)(*local_18 + 0x4c))();
      if ((cVar1 == '\0') && (BVar4 = IsIconic(pHVar3), BVar4 == 0)) {
        if (local_1d != '\0') {
          local_14 = 0x15;
        }
      }
      else {
        cVar1 = (**(code **)(*local_18 + 0x54))();
        if (cVar1 == '\0') {
          local_14 = 2;
        }
        else {
          local_14 = 8;
        }
      }
    }
    else {
      cVar1 = (**(code **)(*local_18 + 0x50))();
      if ((cVar1 == '\0') &&
         ((cVar1 = (**(code **)(*local_18 + 0x58))(), cVar1 == '\0' ||
          (BVar4 = IsIconic(pHVar3), BVar4 != 0)))) {
        local_14 = 2;
      }
      else {
        local_14 = 9;
      }
    }
  }
  else if (iVar6 == 3) {
    cVar1 = (**(code **)(*local_18 + 0x4c))();
    if ((cVar1 == '\0') && (BVar4 = IsIconic(pHVar3), BVar4 == 0)) {
      if (local_1d != '\0') {
        local_14 = 0x15;
      }
    }
    else {
      BVar4 = IsIconic(pHVar3);
      if (BVar4 == 0) {
        cVar1 = (**(code **)(*local_18 + 0x54))();
        if (cVar1 == '\0') {
          local_14 = 2;
        }
        else {
          local_14 = 8;
        }
      }
      else {
        local_14 = 8;
      }
    }
  }
  else if (((iVar6 == 4) && (local_1d != '\0')) &&
          (cVar1 = (**(code **)(*local_18 + 0x48))(), cVar1 != '\0')) {
    local_14 = 0x15;
  }
  if (local_14 != -1) {
    return local_14;
  }
LAB_0054a6b7:
  iVar6 = FUN_0056d940(*(undefined4 *)(local_8 + 0x34));
  iVar6 = *(int *)(iVar6 + 0x7888);
  BVar4 = IsZoomed(pHVar3);
  if ((BVar4 == 0) && (uVar5 = GetWindowLongA(pHVar3,-0x10), (uVar5 & 0x40000) == 0x40000)) {
    FUN_0054bb70(local_8,&local_70);
    iVar7 = (*(int *)(*(int *)(local_8 + 0x18) + 0x4c) - local_64) + *(int *)(iVar6 + 0x54);
    piVar13 = &local_60;
    FUN_0054bb70(local_8,local_80);
    iVar8 = *(int *)(*(int *)(local_8 + 0x18) + 0x48) - local_78;
    iVar10 = *(int *)(iVar6 + 0x4c);
    FUN_0054bb70(local_8,local_90);
    iVar9 = local_8c - *(int *)(iVar6 + 0x50);
    FUN_0054bb70(local_8,local_a0);
    FUN_00407b64(local_a0[0] - *(int *)(iVar6 + 0x48),iVar9,iVar8 + iVar10,piVar13,iVar7);
    cVar1 = FUN_00407b88(&local_60,&local_10);
    if (cVar1 != '\0') {
      FUN_0054bb70(local_8,&local_60);
      iVar10 = (local_5c + 4) - *(int *)(iVar6 + 0x50);
      FUN_0054bb70(local_8,&local_70);
      cVar1 = FUN_0055a91c(local_c,local_6c - *(int *)(iVar6 + 0x50),iVar10);
      if (cVar1 != '\0') {
        local_14 = 0xc;
      }
      iVar10 = FUN_00530800(pHVar3,local_8,0);
      iVar10 = *(int *)(*(int *)(local_8 + 0x18) + 0x4c) - iVar10;
      FUN_0054bb70(local_8,&local_60);
      iVar10 = (iVar10 - local_54) + *(int *)(iVar6 + 0x54);
      FUN_0054bb70(local_8,&local_70);
      cVar1 = FUN_0055a91c(local_c,iVar10,
                           (*(int *)(*(int *)(local_8 + 0x18) + 0x4c) - local_64) +
                           *(int *)(iVar6 + 0x54));
      if (cVar1 != '\0') {
        local_14 = 0xf;
      }
      iVar10 = FUN_00530800(pHVar3,local_8,0);
      FUN_0054bb70(local_8,&local_60);
      iVar10 = (iVar10 + local_60) - *(int *)(iVar6 + 0x48);
      FUN_0054bb70(local_8,&local_70);
      cVar1 = FUN_0055a91c(local_10,local_70 - *(int *)(iVar6 + 0x48),iVar10);
      if (cVar1 != '\0') {
        if (local_14 == 0xc) {
          local_14 = 0xd;
        }
        else if (local_14 == 0xf) {
          local_14 = 0x10;
        }
        else {
          local_14 = 10;
        }
      }
      iVar10 = FUN_00530800(pHVar3,local_8,0);
      iVar10 = *(int *)(*(int *)(local_8 + 0x18) + 0x48) - iVar10;
      FUN_0054bb70(local_8,&local_60);
      iVar10 = (iVar10 - local_58) + *(int *)(iVar6 + 0x4c);
      FUN_0054bb70(local_8,&local_70);
      cVar1 = FUN_0055a91c(local_10,iVar10,
                           (*(int *)(*(int *)(local_8 + 0x18) + 0x48) - local_68) +
                           *(int *)(iVar6 + 0x4c));
      if (cVar1 != '\0') {
        if (local_14 == 0xc) {
          local_14 = 0xe;
        }
        else if (local_14 == 0xf) {
          local_14 = 0x11;
        }
        else {
          local_14 = 0xb;
        }
      }
      if (local_14 != -1) {
        return local_14;
      }
    }
  }
  uVar11 = FUN_0054bb18(local_8);
  iVar6 = FUN_00530854(uVar11,local_8,1);
  iVar10 = FUN_0054bbc8(local_8,1);
  FUN_0054bb70(local_8,&local_60);
  cVar1 = FUN_0055a91c(local_c,0,iVar6 + iVar10 + local_5c);
  if (cVar1 == '\0') {
    uVar11 = FUN_0054bb18(local_8);
    iVar6 = FUN_00530854(uVar11,local_8,1);
    iVar10 = FUN_0054bbc8(local_8,1);
    iVar7 = FUN_0054bbfc(local_8);
    if (iVar6 + iVar10 + iVar7 < local_c) {
      FUN_0054bb70(local_8,&local_70);
      iVar10 = *(int *)(*(int *)(local_8 + 0x18) + 0x4c) - local_64;
      piVar13 = &local_60;
      FUN_0054bb70(local_8,local_80);
      iVar6 = *(int *)(*(int *)(local_8 + 0x18) + 0x48);
      FUN_0054bb70(local_8,local_90);
      FUN_0054bb70(local_8,local_a0);
      FUN_00407b64(local_a0[0],local_8c,iVar6 - local_78,piVar13,iVar10);
      cVar1 = FUN_00407b88(&local_60,&local_10);
      if (cVar1 != '\0') {
        cVar2 = '\0';
        cVar1 = FUN_00404544(*(undefined4 *)(local_8 + 4),PTR_PTR_0052e690);
        if (cVar1 != '\0') {
          iVar6 = *(int *)(local_8 + 4);
          cVar1 = FUN_00530b60(*(undefined4 *)(local_8 + 4));
          if (cVar1 == '\0') {
            if (((*(int *)(iVar6 + 0x23c) != 0) && (*(int *)(*(int *)(iVar6 + 0x23c) + 0x80) != 0))
               && ((*(char *)(*(int *)(*(int *)(iVar6 + 0x23c) + 0x80) + 0x24) != '\0' &&
                   (*(char *)(*(int *)(*(int *)(iVar6 + 0x23c) + 0x7c) + 0x24) != '\0')))) {
              uVar11 = FUN_00460b1c(*(undefined4 *)(iVar6 + 0x264));
              FUN_004d7c10(*(undefined4 *)(iVar6 + 0x23c),uVar11,local_3e);
              uVar11 = FUN_00460b1c(*(undefined4 *)(iVar6 + 0x264));
              FUN_004d7cb0(*(undefined4 *)(iVar6 + 0x23c),uVar11,local_4e);
              lpRect = &local_2e;
              pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(iVar6 + 0x264));
              GetWindowRect(pHVar3,lpRect);
              FUN_00407b64(local_36 - local_2e.left,local_3a - local_2e.top,local_46 - local_2e.left
                           ,&local_60,local_32 - local_2e.top);
              cVar2 = FUN_00407b88(&local_60,&local_10);
            }
          }
          else {
            cVar2 = '\x01';
          }
        }
        if (cVar2 != '\0') {
          iVar6 = FUN_0056d940(*(undefined4 *)(local_8 + 0x34));
          uVar11 = *(undefined4 *)(iVar6 + 0x7a5c);
          uVar12 = FUN_0056d940(*(undefined4 *)(local_8 + 0x34));
          cVar1 = FUN_005606c0(uVar12,uVar11);
          if (((cVar1 != '\0') &&
              (FUN_0053a7b4(*(undefined4 *)(local_8 + 4),uVar11,local_a8), local_a4 < local_c)) &&
             (FUN_0053a7b4(*(undefined4 *)(local_8 + 4),uVar11,local_b0), local_b0[0] < local_10)) {
            local_14 = 0x11;
          }
        }
      }
    }
    else {
      local_14 = 5;
    }
  }
  else {
    FUN_0054bc24(local_8,&local_60);
    cVar1 = FUN_00407b88(&local_60,&local_10);
    if (cVar1 == '\0') {
      local_14 = 2;
    }
    else {
      local_14 = 3;
    }
  }
  return local_14;
}

