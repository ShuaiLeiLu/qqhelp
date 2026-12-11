// rea decompile_all
// name: FUN_0056ef4c
// address: 0x56ef4c
// body: available
// range: 0x56ef4c-0x56fc5e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0056ef4c(int *param_1,int param_2)

{
  char cVar1;
  uint uVar2;
  int iVar3;
  HWND pHVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 uVar8;
  undefined2 extraout_var_01;
  undefined2 extraout_var_02;
  undefined2 extraout_var_03;
  bool bVar9;
  bool bVar10;
  UINT UVar11;
  RECT *pRVar12;
  WPARAM WVar13;
  undefined4 uVar14;
  BOOL BVar15;
  LPARAM LVar16;
  undefined4 uVar17;
  int local_14;
  
  if (param_2 == 0) {
    return 0;
  }
  iVar3 = *param_1;
  if (iVar3 < 0x211) {
    if (iVar3 == 0x210) {
      uVar6 = *(undefined4 *)(param_2 + 0x44);
      cVar1 = FUN_00404544(uVar6,PTR_LAB_00455f20);
      if (cVar1 == '\0') {
        return 0;
      }
      if (1 < (param_1[1] & 0xffffU) - 1) {
        return 0;
      }
      if ((short)param_1[1] == 1) {
        FUN_00517da8(uVar6);
        return 0;
      }
      return 0;
    }
    if (iVar3 < 9) {
      if (iVar3 == 8) {
        if (*(int *)(param_2 + 0x44) == 0) {
          return 0;
        }
        cVar1 = FUN_0056e41c(param_2,0);
        if (cVar1 == '\0') {
          return 0;
        }
        cVar1 = FUN_00404544(*(undefined4 *)(param_2 + 0x44),PTR_LAB_00455f20);
        if (cVar1 == '\0') {
          return 0;
        }
        cVar1 = FUN_004045b4(*(undefined4 *)(param_2 + 0x44));
        if (cVar1 == '\0') {
          return 0;
        }
        if (*(char *)(*(int *)(param_2 + 0x44) + 0x1a4) == '\0') {
          return 0;
        }
        iVar3 = FUN_0056d940(param_2);
        if ((*(int *)(*(int *)(iVar3 + 0x7894) + 0x40 + *(int *)(param_2 + 0x34) * 300) == 100) &&
           (iVar3 = FUN_0056d940(param_2),
           *(int *)(*(int *)(iVar3 + 0x7894) + 0x78 + *(int *)(param_2 + 0x34) * 300) == 100)) {
          return 0;
        }
        *(undefined1 *)(param_2 + 0x80) = 1;
        *(undefined1 *)(param_2 + 0x54) = 0;
        bVar9 = false;
        uVar2 = *(uint *)(param_2 + 0x50);
        bVar10 = uVar2 < 0xff;
        if (uVar2 < 0x100) {
          bVar10 = ((byte)PTR_DAT_00786eec[(int)uVar2 >> 3] >> (uVar2 & 7) & 1) != 0;
        }
        if ((bVar10) && (cVar1 = FUN_0056d5dc(param_2), cVar1 == '\0')) {
          iVar3 = FUN_0056d940(param_2);
          if ((*(int *)(*(int *)(iVar3 + 0x7894) + 0xc + *(int *)(param_2 + 0x34) * 300) !=
               *(int *)(*(int *)(param_2 + 0x44) + 0x70)) && (*(char *)(param_2 + 0xd) == '\0')) {
            iVar3 = FUN_0056d940(param_2);
            FUN_0045a350(*(undefined4 *)(param_2 + 0x44),
                         *(undefined4 *)
                          (*(int *)(iVar3 + 0x7894) + 0xc + *(int *)(param_2 + 0x34) * 300));
            bVar9 = true;
          }
          iVar3 = FUN_0056d940(param_2);
          if ((*(int *)(*(int *)(iVar3 + 0x7894) + 0x10 + *(int *)(param_2 + 0x34) * 300) !=
               *(int *)(*(int *)(*(int *)(param_2 + 0x44) + 0x68) + 0x18)) &&
             (*(char *)(param_2 + 0xc) == '\0')) {
            iVar3 = FUN_0056d940(param_2);
            FUN_00435d60(*(undefined4 *)(*(int *)(param_2 + 0x44) + 0x68),
                         *(undefined4 *)
                          (*(int *)(iVar3 + 0x7894) + 0x10 + *(int *)(param_2 + 0x34) * 300));
            bVar9 = true;
          }
        }
        if (*(char *)(*(int *)(param_2 + 0x44) + 0x57) == '\0') {
          return 0;
        }
        uVar2 = *(uint *)(param_2 + 0x50);
        bVar10 = uVar2 < 0xff;
        if (uVar2 < 0x100) {
          bVar10 = ((byte)PTR_DAT_00786eec[(int)uVar2 >> 3] >> (uVar2 & 7) & 1) != 0;
        }
        if (!bVar10) {
          return 0;
        }
        *(undefined1 *)(param_2 + 0x80) = 1;
        if (bVar9) {
          BVar15 = -1;
          pRVar12 = (RECT *)0x0;
          pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_2 + 0x44));
          InvalidateRect(pHVar4,pRVar12,BVar15);
        }
        LVar16 = 0;
        WVar13 = 0;
        UVar11 = 0x85;
        pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_2 + 0x44));
        SendMessageA(pHVar4,UVar11,WVar13,LVar16);
        return 0;
      }
      if (iVar3 == 3) {
        if (*(char *)(*(int *)(param_2 + 0x14) + 8) == '\x01') {
          FUN_0056ce24(param_2);
        }
        cVar1 = FUN_0056e030(param_2);
        if (cVar1 != '\0') {
          *(undefined1 *)(param_2 + 0x80) = 1;
          iVar3 = *(int *)(param_2 + 0x44);
          if (iVar3 != 0) {
            uVar7 = 0;
            uVar6 = FUN_00408bc8(1,CONCAT22(extraout_var_03,0x14));
            FUN_0045b388(iVar3,0xa100,uVar6,uVar7);
          }
        }
        if (*(int *)(param_2 + 0x24) == -1) {
          return 0;
        }
        FUN_004c1df8(param_2 + 0x24);
        *(undefined4 *)(param_2 + 0x24) = 0xffffffff;
        return 0;
      }
      if (iVar3 == 5) {
        cVar1 = FUN_0056e41c(param_2,0);
        if (cVar1 == '\0') {
          return 0;
        }
        *(undefined1 *)(param_2 + 0x80) = 1;
        if (*(char *)(*(int *)(param_2 + 0x14) + 8) == '\x01') {
          FUN_0056ce24(param_2);
        }
        uVar6 = *(undefined4 *)(param_2 + 0x44);
        cVar1 = FUN_00404544(uVar6,PTR_LAB_00503e18);
        if (cVar1 == '\0') {
          cVar1 = FUN_00404544(uVar6,PTR_LAB_00455f20);
          if ((cVar1 != '\0') && (cVar1 = FUN_0056e41c(param_2,0), cVar1 != '\0')) {
            iVar3 = FUN_0056d940(param_2);
            iVar3 = FUN_00406858(*(undefined4 *)(iVar3 + 0x7894));
            if ((*(int *)(param_2 + 0x34) < iVar3) &&
               ((iVar3 = FUN_0056d940(param_2),
                0 < *(int *)(*(int *)(iVar3 + 0x7894) + 0x24 + *(int *)(param_2 + 0x34) * 300) &&
                (local_14 = FUN_0045d814(*(undefined4 *)(param_2 + 0x44)), -1 < local_14 + -1)))) {
              iVar3 = 0;
              do {
                iVar5 = FUN_0045d814(*(undefined4 *)(param_2 + 0x44));
                if ((iVar3 < iVar5) &&
                   (iVar5 = FUN_0045d7d8(*(undefined4 *)(param_2 + 0x44),iVar3),
                   (*(byte *)(iVar5 + 0x1c) & 8) == 0)) {
                  uVar17 = 0;
                  uVar6 = FUN_00408bc8(1,CONCAT22(extraout_var_02,0x14));
                  uVar7 = FUN_0045d7d8(*(undefined4 *)(param_2 + 0x44),iVar3);
                  FUN_0045b388(uVar7,0xa100,uVar6,uVar17);
                }
                iVar3 = iVar3 + 1;
                local_14 = local_14 + -1;
              } while (local_14 != 0);
            }
          }
        }
        else {
          cVar1 = FUN_0056e41c(param_2,0);
          if (cVar1 != '\0') {
            iVar3 = FUN_0056d940(param_2);
            iVar3 = FUN_00406858(*(undefined4 *)(iVar3 + 0x7894));
            if (((*(int *)(param_2 + 0x34) < iVar3) &&
                (iVar3 = FUN_0056d940(param_2),
                0 < *(int *)(*(int *)(iVar3 + 0x7894) + 0x24 + *(int *)(param_2 + 0x34) * 300))) &&
               (iVar3 = FUN_00505448(*(undefined4 *)(param_2 + 0x44)), iVar3 != 0)) {
              FUN_00505448(*(undefined4 *)(param_2 + 0x44));
              local_14 = FUN_0045d814();
              if (-1 < local_14 + -1) {
                iVar3 = 0;
                do {
                  FUN_00505448(*(undefined4 *)(param_2 + 0x44));
                  iVar5 = FUN_0045d814();
                  if (iVar3 < iVar5) {
                    uVar6 = FUN_00505448(*(undefined4 *)(param_2 + 0x44));
                    iVar5 = FUN_0045d7d8(uVar6,iVar3);
                    if ((*(byte *)(iVar5 + 0x1c) & 8) == 0) {
                      uVar17 = 0;
                      uVar6 = FUN_00408bc8(1,CONCAT22(extraout_var_01,0x14));
                      uVar7 = FUN_00505448(*(undefined4 *)(param_2 + 0x44));
                      uVar7 = FUN_0045d7d8(uVar7,iVar3);
                      FUN_0045b388(uVar7,0xa100,uVar6,uVar17);
                    }
                  }
                  iVar3 = iVar3 + 1;
                  local_14 = local_14 + -1;
                } while (local_14 != 0);
              }
            }
          }
        }
        if (*(int *)(param_2 + 0x24) == -1) {
          return 0;
        }
        FUN_004c1df8(param_2 + 0x24);
        *(undefined4 *)(param_2 + 0x24) = 0xffffffff;
        return 0;
      }
      if (iVar3 != 7) {
        return 0;
      }
      cVar1 = FUN_00404544(*(undefined4 *)(param_2 + 0x44),PTR_LAB_00455f20);
      if (cVar1 == '\0') {
        return 0;
      }
      cVar1 = FUN_0056e41c(param_2,0);
      if (cVar1 == '\0') {
        return 0;
      }
      cVar1 = FUN_004045b4(*(undefined4 *)(param_2 + 0x44));
      if (cVar1 == '\0') {
        return 0;
      }
      if (*(char *)(*(int *)(param_2 + 0x44) + 0x1a4) == '\0') {
        return 0;
      }
      iVar3 = FUN_0056d940(param_2);
      if ((*(int *)(*(int *)(iVar3 + 0x7894) + 0x40 + *(int *)(param_2 + 0x34) * 300) == 100) &&
         (iVar3 = FUN_0056d940(param_2),
         *(int *)(*(int *)(iVar3 + 0x7894) + 0x78 + *(int *)(param_2 + 0x34) * 300) == 100)) {
        return 0;
      }
      *(undefined1 *)(param_2 + 0x80) = 1;
      *(undefined1 *)(param_2 + 0x54) = 1;
      uVar2 = *(uint *)(param_2 + 0x50);
      bVar9 = uVar2 < 0xff;
      if (uVar2 < 0x100) {
        bVar9 = ((byte)PTR_DAT_00786eec[(int)uVar2 >> 3] >> (uVar2 & 7) & 1) != 0;
      }
      if (!bVar9) {
        return 0;
      }
      iVar3 = FUN_0056d940(param_2);
      if (*(int *)(*(int *)(iVar3 + 0x7894) + 8 + *(int *)(param_2 + 0x34) * 300) < 2) {
        return 0;
      }
      *(undefined1 *)(param_2 + 0x80) = 1;
      bVar9 = false;
      iVar3 = FUN_0056d940(param_2);
      if ((*(int *)(*(int *)(iVar3 + 0x7894) + 0x44 + *(int *)(param_2 + 0x34) * 300) !=
           *(int *)(*(int *)(param_2 + 0x44) + 0x70)) && (*(char *)(param_2 + 0xd) == '\0')) {
        iVar3 = FUN_0056d940(param_2);
        FUN_0045a350(*(undefined4 *)(param_2 + 0x44),
                     *(undefined4 *)
                      (*(int *)(iVar3 + 0x7894) + 0x44 + *(int *)(param_2 + 0x34) * 300));
        bVar9 = true;
      }
      iVar3 = FUN_0056d940(param_2);
      if ((*(int *)(*(int *)(iVar3 + 0x7894) + 0x48 + *(int *)(param_2 + 0x34) * 300) !=
           *(int *)(*(int *)(*(int *)(param_2 + 0x44) + 0x68) + 0x18)) &&
         (*(char *)(param_2 + 0xc) == '\0')) {
        iVar3 = FUN_0056d940(param_2);
        FUN_00435d60(*(undefined4 *)(*(int *)(param_2 + 0x44) + 0x68),
                     *(undefined4 *)
                      (*(int *)(iVar3 + 0x7894) + 0x48 + *(int *)(param_2 + 0x34) * 300));
        bVar9 = true;
      }
      if (bVar9) {
        BVar15 = -1;
        pRVar12 = (RECT *)0x0;
        pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_2 + 0x44));
        InvalidateRect(pHVar4,pRVar12,BVar15);
      }
      LVar16 = 0;
      WVar13 = 0;
      UVar11 = 0x85;
      pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_2 + 0x44));
      SendMessageA(pHVar4,UVar11,WVar13,LVar16);
      return 0;
    }
    if (iVar3 != 0x1d) {
      if (iVar3 == 0x7b) {
        if (*(int *)(param_2 + 0x44) == 0) {
          return 0;
        }
        if (*(int *)(*(int *)(param_2 + 0x44) + 0x7c) == 0) {
          return 0;
        }
        iVar3 = FUN_0056d940(param_2);
        if (iVar3 == 0) {
          return 0;
        }
        iVar3 = FUN_0056d940(param_2);
        uVar2 = (uint)*(byte *)(iVar3 + 0x3c);
        iVar3 = FUN_0056d940(param_2);
        FUN_00520fcc(*(undefined4 *)(iVar3 + 0x44),*(undefined4 *)(*(int *)(param_2 + 0x44) + 0x7c),
                     uVar2);
        return 0;
      }
      if (iVar3 != 0x128) {
        return 0;
      }
      cVar1 = FUN_0056e41c(param_2,0);
      if (cVar1 != '\0') {
        return 1;
      }
      cVar1 = FUN_004420cc();
      if (cVar1 == '\0') {
        return 0;
      }
      cVar1 = FUN_00404544(*(undefined4 *)(param_2 + 0x44),PTR_LAB_00455f20);
      if (cVar1 == '\0') {
        return 0;
      }
      FUN_00460b1c(*(undefined4 *)(param_2 + 0x44));
      (**(code **)PTR_DAT_0078775c)();
      return 0;
    }
  }
  else {
    if (0xb013 < iVar3) {
      if (iVar3 != 0xb014) {
        if (iVar3 != 0xb019) {
          return 0;
        }
        if (*(int *)(param_2 + 0x44) == 0) {
          return 0;
        }
        if (*(char *)(*(int *)(param_2 + 0x44) + 0x57) == '\0') {
          return 0;
        }
        FUN_0056dae8(param_2);
        return 0;
      }
      if ((*(byte *)(*(int *)(param_2 + 0x44) + 0x1c) & 0x10) != 0) {
        return 0;
      }
      cVar1 = FUN_0056e41c(param_2,0);
      if (cVar1 == '\0') {
        return 0;
      }
      iVar3 = FUN_0056d940(param_2);
      cVar1 = FUN_00569920(*(undefined4 *)(iVar3 + 0xc4),1);
      if (cVar1 != '\0') {
        return 0;
      }
      uVar2 = *(uint *)(param_2 + 0x50);
      bVar9 = uVar2 < 0xff;
      if (uVar2 < 0x100) {
        bVar9 = ((byte)PTR_DAT_007869f8[(int)uVar2 >> 3] >> (uVar2 & 7) & 1) != 0;
      }
      if (!bVar9) {
        *(undefined1 *)(param_2 + 0x55) = 0;
      }
      uVar2 = *(uint *)(param_2 + 0x50);
      bVar9 = uVar2 < 0xff;
      if (uVar2 < 0x100) {
        bVar9 = ((byte)PTR_DAT_00786b18[(int)uVar2 >> 3] >> (uVar2 & 7) & 1) != 0;
      }
      if (((!bVar9) && (2 < uVar2 - 0x5c)) && (*(int *)(param_2 + 0x24) != -1)) {
        FUN_004c1df8(param_2 + 0x24);
        *(undefined4 *)(param_2 + 0x24) = 0xffffffff;
      }
      bVar9 = false;
      uVar2 = *(uint *)(param_2 + 0x50);
      bVar10 = uVar2 < 0xff;
      if (uVar2 < 0x100) {
        bVar10 = ((byte)PTR_DAT_00786eec[(int)uVar2 >> 3] >> (uVar2 & 7) & 1) != 0;
      }
      if (((bVar10) && (cVar1 = FUN_0056d5dc(param_2), cVar1 == '\0')) &&
         ((iVar3 = FUN_0056d940(param_2),
          *(int *)(*(int *)(iVar3 + 0x7894) + 0x40 + *(int *)(param_2 + 0x34) * 300) != 100 ||
          (iVar3 = FUN_0056d940(param_2),
          *(int *)(*(int *)(iVar3 + 0x7894) + 0x78 + *(int *)(param_2 + 0x34) * 300) != 100)))) {
        iVar3 = FUN_0056d940(param_2);
        if ((*(int *)(*(int *)(iVar3 + 0x7894) + 0xc + *(int *)(param_2 + 0x34) * 300) !=
             *(int *)(*(int *)(param_2 + 0x44) + 0x70)) && (*(char *)(param_2 + 0xd) == '\0')) {
          iVar3 = FUN_0056d940(param_2);
          FUN_0045a350(*(undefined4 *)(param_2 + 0x44),
                       *(undefined4 *)
                        (*(int *)(iVar3 + 0x7894) + 0xc + *(int *)(param_2 + 0x34) * 300));
          bVar9 = true;
        }
        iVar3 = FUN_0056d940(param_2);
        if ((*(int *)(*(int *)(iVar3 + 0x7894) + 0x10 + *(int *)(param_2 + 0x34) * 300) !=
             *(int *)(*(int *)(*(int *)(param_2 + 0x44) + 0x68) + 0x18)) &&
           (*(char *)(param_2 + 0xc) == '\0')) {
          iVar3 = FUN_0056d940(param_2);
          FUN_00435d60(*(undefined4 *)(*(int *)(param_2 + 0x44) + 0x68),
                       *(undefined4 *)
                        (*(int *)(iVar3 + 0x7894) + 0x10 + *(int *)(param_2 + 0x34) * 300));
          bVar9 = true;
        }
      }
      if (*(char *)(*(int *)(param_2 + 0x44) + 0x57) == '\0') {
        return 0;
      }
      uVar2 = *(uint *)(param_2 + 0x50);
      bVar10 = uVar2 < 0xff;
      if (uVar2 < 0x100) {
        bVar10 = ((byte)PTR_DAT_00786eec[(int)uVar2 >> 3] >> (uVar2 & 7) & 1) != 0;
      }
      if (!bVar10) {
        return 0;
      }
      *(undefined1 *)(param_2 + 0x80) = 1;
      if (bVar9) {
        BVar15 = -1;
        pRVar12 = (RECT *)0x0;
        pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_2 + 0x44));
        InvalidateRect(pHVar4,pRVar12,BVar15);
      }
      LVar16 = 0;
      WVar13 = 0;
      UVar11 = 0x85;
      pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_2 + 0x44));
      SendMessageA(pHVar4,UVar11,WVar13,LVar16);
      return 0;
    }
    if (iVar3 == 0xb013) {
      if ((*(byte *)(*(int *)(param_2 + 0x44) + 0x1c) & 0x10) != 0) {
        return 0;
      }
      cVar1 = FUN_0056e41c(param_2,0);
      if (cVar1 == '\0') {
        return 0;
      }
      iVar3 = FUN_0056d940(param_2);
      cVar1 = FUN_00569920(*(undefined4 *)(iVar3 + 0xc4),1);
      if (cVar1 != '\0') {
        return 0;
      }
      iVar3 = FUN_0056d940(param_2);
      if ((*(int *)(*(int *)(iVar3 + 0x7894) + 0x40 + *(int *)(param_2 + 0x34) * 300) == 100) &&
         (iVar3 = FUN_0056d940(param_2),
         *(int *)(*(int *)(iVar3 + 0x7894) + 0x78 + *(int *)(param_2 + 0x34) * 300) == 100)) {
        return 0;
      }
      iVar3 = *(int *)(param_2 + 0x44);
      if ((iVar3 == 0) ||
         ((cVar1 = FUN_00404544(iVar3,PTR_LAB_00455f20), cVar1 == '\0' ||
          (*(int *)PTR_DAT_00786e3c == 0)))) {
        uVar2 = *(uint *)(param_2 + 0x50);
        bVar9 = uVar2 < 0xff;
        if (uVar2 < 0x100) {
          bVar9 = ((byte)PTR_DAT_007869f8[(int)uVar2 >> 3] >> (uVar2 & 7) & 1) != 0;
        }
        if (bVar9) {
          return 0;
        }
        *(undefined1 *)(param_2 + 0x55) = 1;
        return 0;
      }
      local_14 = FUN_0045d814(iVar3);
      if (-1 < local_14 + -1) {
        iVar3 = 0;
        do {
          uVar6 = FUN_0045d7d8(*(undefined4 *)(param_2 + 0x44),iVar3);
          cVar1 = FUN_00404544(uVar6,PTR_PTR_004ff9ec);
          if ((((cVar1 != '\0') &&
               (iVar5 = FUN_0045d7d8(*(undefined4 *)(param_2 + 0x44),iVar3),
               iVar5 != *(int *)(param_2 + 0x44))) &&
              (iVar5 = FUN_0045d7d8(*(undefined4 *)(param_2 + 0x44),iVar3), iVar5 != param_1[2])) &&
             (iVar5 = FUN_0045d7d8(*(undefined4 *)(param_2 + 0x44),iVar3),
             *(char *)(*(int *)(iVar5 + 0x198) + 0x55) != '\0')) {
            uVar7 = 0;
            uVar6 = FUN_0045d7d8(*(undefined4 *)(param_2 + 0x44),iVar3);
            FUN_0045b388(uVar6,0xb014,0,uVar7);
          }
          iVar3 = iVar3 + 1;
          local_14 = local_14 + -1;
        } while (local_14 != 0);
      }
      uVar2 = *(uint *)(param_2 + 0x50);
      bVar9 = uVar2 < 0xff;
      if (uVar2 < 0x100) {
        bVar9 = ((byte)PTR_DAT_007869f8[(int)uVar2 >> 3] >> (uVar2 & 7) & 1) != 0;
      }
      if (!bVar9) {
        *(undefined1 *)(param_2 + 0x55) = 1;
      }
      uVar6 = FUN_00460b1c(*(undefined4 *)(param_2 + 0x44));
      FUN_005681e0(*(undefined4 *)PTR_DAT_00786e3c,uVar6);
      uVar2 = *(uint *)(param_2 + 0x50);
      bVar9 = uVar2 < 0xff;
      if (uVar2 < 0x100) {
        bVar9 = ((byte)PTR_DAT_00786b18[(int)uVar2 >> 3] >> (uVar2 & 7) & 1) != 0;
      }
      if ((!bVar9) && (2 < uVar2 - 0x5c)) {
        FUN_0056c7dc(param_2,0,0);
      }
      uVar2 = *(uint *)(param_2 + 0x50);
      bVar9 = uVar2 < 0xff;
      if (uVar2 < 0x100) {
        bVar9 = ((byte)PTR_DAT_00786eec[(int)uVar2 >> 3] >> (uVar2 & 7) & 1) != 0;
      }
      if (!bVar9) {
        return 0;
      }
      iVar3 = FUN_0056d940(param_2);
      if (*(int *)(*(int *)(iVar3 + 0x7894) + 8 + *(int *)(param_2 + 0x34) * 300) < 2) {
        return 0;
      }
      *(undefined1 *)(param_2 + 0x80) = 1;
      bVar9 = false;
      iVar3 = FUN_0056d940(param_2);
      if ((*(int *)(*(int *)(iVar3 + 0x7894) + 0x44 + *(int *)(param_2 + 0x34) * 300) !=
           *(int *)(*(int *)(param_2 + 0x44) + 0x70)) && (*(char *)(param_2 + 0xd) == '\0')) {
        iVar3 = FUN_0056d940(param_2);
        FUN_0045a350(*(undefined4 *)(param_2 + 0x44),
                     *(undefined4 *)
                      (*(int *)(iVar3 + 0x7894) + 0x44 + *(int *)(param_2 + 0x34) * 300));
        bVar9 = true;
      }
      iVar3 = FUN_0056d940(param_2);
      if ((*(int *)(*(int *)(iVar3 + 0x7894) + 0x48 + *(int *)(param_2 + 0x34) * 300) !=
           *(int *)(*(int *)(*(int *)(param_2 + 0x44) + 0x68) + 0x18)) &&
         (*(char *)(param_2 + 0xc) == '\0')) {
        iVar3 = FUN_0056d940(param_2);
        FUN_00435d60(*(undefined4 *)(*(int *)(param_2 + 0x44) + 0x68),
                     *(undefined4 *)
                      (*(int *)(iVar3 + 0x7894) + 0x48 + *(int *)(param_2 + 0x34) * 300));
        bVar9 = true;
      }
      if (bVar9) {
        BVar15 = -1;
        pRVar12 = (RECT *)0x0;
        pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_2 + 0x44));
        InvalidateRect(pHVar4,pRVar12,BVar15);
      }
      LVar16 = 0;
      WVar13 = 0;
      UVar11 = 0x85;
      pHVar4 = (HWND)FUN_00460b1c(*(undefined4 *)(param_2 + 0x44));
      SendMessageA(pHVar4,UVar11,WVar13,LVar16);
      return 0;
    }
    if (iVar3 == 0xa100) {
      uVar6 = FUN_0056e4c0(param_1,param_2);
      return uVar6;
    }
    if (iVar3 == 0xb00b) {
      iVar3 = FUN_0056d940(param_2);
      if (iVar3 == 0) {
        return 0;
      }
      iVar3 = FUN_0056d940(param_2);
      cVar1 = FUN_00569988(*(undefined4 *)(iVar3 + 0xc4));
      if (cVar1 != '\x01') {
        return 0;
      }
      if (*(int *)(param_2 + 0x44) == 0) {
        return 0;
      }
      if ((*(byte *)(*(int *)(param_2 + 0x44) + 0x1c) & 8) != 0) {
        return 0;
      }
      if (*(int *)(param_2 + 0x4c) == 0) {
        return 0;
      }
      if (param_1[1] == 0) {
        (**(code **)(**(int **)(param_2 + 0x4c) + 0x40))(*(int **)(param_2 + 0x4c),0);
        (**(code **)(**(int **)(param_2 + 0x4c) + 0x34))(*(int **)(param_2 + 0x4c),0);
        uVar6 = *(undefined4 *)(param_2 + 0x44);
        cVar1 = FUN_00404544(uVar6,PTR_LAB_00455f20);
        if (cVar1 != '\0') {
          uVar6 = FUN_00404568(uVar6,PTR_LAB_00455f20);
          local_14 = FUN_0045d814(uVar6);
          if (-1 < local_14 + -1) {
            iVar3 = 0;
            do {
              uVar7 = FUN_0045d7d8(uVar6,iVar3);
              cVar1 = FUN_00404544(uVar7,PTR_LAB_00455f20);
              uVar8 = extraout_var;
              if (cVar1 == '\0') {
LAB_0056f192:
                uVar14 = 0;
                uVar7 = FUN_00408bc8(0,CONCAT22(uVar8,0x21));
                uVar17 = FUN_0045d7d8(uVar6,iVar3);
                FUN_0045b388(uVar17,0xa100,uVar7,uVar14);
              }
              else {
                FUN_0045d7d8(uVar6,iVar3);
                cVar1 = FUN_00460e20();
                uVar8 = extraout_var_00;
                if (cVar1 == '\0') goto LAB_0056f192;
                FUN_0045d7d8(uVar6,iVar3);
                uVar7 = FUN_00460b1c();
                FUN_0051c9dc(uVar7,0x21,0);
              }
              iVar3 = iVar3 + 1;
              local_14 = local_14 + -1;
            } while (local_14 != 0);
          }
        }
      }
      else {
        *(undefined1 *)(param_2 + 0x28) = 0;
      }
      *(undefined1 *)(param_2 + 0x80) = 1;
      return 0;
    }
    if (iVar3 != 0xb00c) {
      return 0;
    }
  }
  *(undefined1 *)(param_2 + 0x55) = 0;
  *(undefined1 *)(param_2 + 0x54) = 0;
  if (((*(int **)(param_2 + 0x44) != (int *)0x0) &&
      (cVar1 = (**(code **)(**(int **)(param_2 + 0x44) + 0x50))(), cVar1 == '\0')) &&
     (*(int *)(param_2 + 0x24) != -1)) {
    FUN_004c1df8(param_2 + 0x24);
    *(undefined4 *)(param_2 + 0x24) = 0xffffffff;
  }
  return 0;
}

