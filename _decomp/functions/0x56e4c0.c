// rea decompile_all
// name: FUN_0056e4c0
// address: 0x56e4c0
// body: available
// range: 0x56e4c0-0x56e512 inclusive
// range: 0x56e5ca-0x56ee06 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x56e4e0 (push 0x56ee07 followed by fs-segment stack chaining); handler 0x56ee07 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0056e4c0(int *param_1,int param_2)

{
  uint *puVar1;
  int *piVar2;
  uint uVar3;
  uint uVar4;
  undefined1 *puVar5;
  undefined1 **ppuVar6;
  char cVar7;
  HWND pHVar8;
  uint uVar9;
  WPARAM WVar10;
  LRESULT LVar11;
  uint uVar12;
  undefined4 uVar13;
  undefined2 extraout_var;
  undefined4 *puVar14;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar15;
  byte bVar16;
  undefined1 *apuStackY_1808 [1513];
  HWND hWndInsertAfter;
  int iVar17;
  int iVar18;
  int cx;
  RECT *pRVar19;
  int cy;
  HRGN pHVar20;
  UINT UVar21;
  LPARAM LVar22;
  undefined4 uStack_48;
  undefined1 *puStack_44;
  undefined1 **ppuStack_40;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_1c;
  undefined4 local_18;
  int local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 uStack_8;
  
  bVar16 = 0;
  ppuStack_40 = apuStackY_1808 + 0x601;
  local_18 = 0;
  local_1c = 0;
  puStack_44 = &LAB_0056ee07;
  uStack_48 = *in_FS_OFFSET;
  *in_FS_OFFSET = &stack0xffffffb8;
  ppuVar6 = apuStackY_1808 + 0x601;
  if ((param_2 != 0) && (ppuVar6 = apuStackY_1808 + 0x601, *param_1 == 0xa100)) {
    switch(*(undefined2 *)((int)param_1 + 6)) {
    default:
      ppuVar6 = apuStackY_1808 + 0x601;
      break;
    case 1:
      ppuStack_40 = apuStackY_1808 + 0x601;
      iVar17 = FUN_0056d940(param_2);
      ppuVar6 = ppuStack_40;
      if (iVar17 == param_1[2]) {
        FUN_0056cee8(param_2);
        local_30 = *(undefined4 *)(param_2 + 8);
        FUN_0056ce90(param_2,&stack0xffffffd0,0);
        piVar2 = *(int **)(param_2 + 0x4c);
        if (piVar2 != (int *)0x0) {
          (**(code **)(*piVar2 + 0x34))(piVar2,0);
          (**(code **)(**(int **)(param_2 + 0x4c) + 0x40))(*(int **)(param_2 + 0x4c),0);
        }
        FUN_0056d4ac(param_2,0);
        PTR_LAB_00408cff_1_0077afc8._0_1_ = 0;
        ppuVar6 = ppuStack_40;
      }
      break;
    case 2:
      ppuStack_40 = apuStackY_1808 + 0x601;
      iVar17 = FUN_0056d940(param_2);
      ppuVar6 = ppuStack_40;
      if (iVar17 == param_1[2]) {
        iVar17 = FUN_0056d940(param_2);
        if ((iVar17 != 0) && (iVar17 = FUN_0056d940(param_2), (*(byte *)(iVar17 + 0x1c) & 8) != 0))
        {
          *(undefined4 *)(param_2 + 0x2c) = 0;
        }
        *(undefined4 *)(param_2 + 0x30) = 0xffffffff;
        *(undefined4 *)(param_2 + 0x34) = 0xffffffff;
        *(undefined4 *)(param_2 + 0x38) = 0xffffffff;
        *(undefined4 *)(param_2 + 0x3c) = 0xffffffff;
        *(undefined1 *)(param_2 + 0x28) = 1;
        piVar2 = *(int **)(param_2 + 0x4c);
        if (piVar2 != (int *)0x0) {
          (**(code **)(*piVar2 + 0x40))(piVar2,0);
          (**(code **)(**(int **)(param_2 + 0x4c) + 0x34))(*(int **)(param_2 + 0x4c),0);
        }
        iVar17 = *(int *)(param_2 + 0x44);
        ppuVar6 = ppuStack_40;
        if (iVar17 != 0) {
          cVar7 = FUN_00404544(iVar17,PTR_LAB_00444034);
          if (cVar7 == '\0') {
            cVar7 = FUN_00404544(iVar17,PTR_LAB_00455f20);
            ppuVar6 = ppuStack_40;
            if ((cVar7 != '\0') &&
               (iVar17 = FUN_0045d814(iVar17), ppuVar6 = ppuStack_40, -1 < iVar17 + -1)) {
              iVar18 = 0;
              local_14 = iVar17;
              do {
                uVar13 = FUN_0045d7d8(*(undefined4 *)(param_2 + 0x44),iVar18);
                cVar7 = FUN_00404544(uVar13,PTR_PTR_00443954);
                if (cVar7 != '\0') {
                  iVar17 = FUN_0045d7d8(*(undefined4 *)(param_2 + 0x44),iVar18);
                  FUN_00435d60(*(undefined4 *)(iVar17 + 0x68),0xff000008);
                }
                iVar18 = iVar18 + 1;
                local_14 = local_14 + -1;
              } while (local_14 != 0);
              local_14 = 0;
              ppuVar6 = ppuStack_40;
            }
          }
          else {
            if (*(char *)(param_2 + 0xd) == '\0') {
              FUN_0045a350(iVar17,0xff000005);
            }
            if (*(char *)(param_2 + 0xc) == '\0') {
              FUN_00435d60(*(undefined4 *)(*(int *)(param_2 + 0x44) + 0x68),0xff000008);
            }
            UVar21 = 0x401;
            pHVar20 = (HRGN)0x0;
            pRVar19 = (RECT *)0x0;
            pHVar8 = (HWND)FUN_00460b1c(*(undefined4 *)(param_2 + 0x44));
            RedrawWindow(pHVar8,pRVar19,pHVar20,UVar21);
            ppuVar6 = ppuStack_40;
          }
        }
      }
      break;
    case 3:
      ppuStack_40 = apuStackY_1808 + 0x601;
      iVar17 = FUN_0056d940(param_2);
      ppuVar6 = ppuStack_40;
      if (iVar17 == param_1[2]) {
        *(undefined1 *)(param_2 + 0x80) = 1;
        *(undefined1 *)(param_2 + 0x28) = 0;
        FUN_0056b858(param_2,1);
        FUN_0056d4ac(param_2,0);
        ppuVar6 = ppuStack_40;
      }
      break;
    case 6:
      ppuVar6 = apuStackY_1808 + 0x601;
      if (((*(char *)(param_2 + 0x28) != '\0') &&
          (ppuVar6 = apuStackY_1808 + 0x601, *(int *)(param_2 + 0x44) != 0)) &&
         (ppuStack_40 = apuStackY_1808 + 0x601,
         cVar7 = FUN_00404544(*(undefined4 *)(param_2 + 0x44),PTR_LAB_00455f20),
         ppuVar6 = ppuStack_40, cVar7 != '\0')) {
        cVar7 = FUN_0056b834(param_2,1);
        if (cVar7 == '\0') {
          UVar21 = 0x585;
          pHVar20 = (HRGN)0x0;
          pRVar19 = (RECT *)0x0;
          pHVar8 = (HWND)FUN_00460b1c(*(undefined4 *)(param_2 + 0x44));
          RedrawWindow(pHVar8,pRVar19,pHVar20,UVar21);
        }
        FUN_0051bf58(*(undefined4 *)(param_2 + 0x44));
        ppuVar6 = ppuStack_40;
      }
      break;
    case 7:
      param_1[3] = 1;
      ppuVar6 = apuStackY_1808 + 0x601;
      break;
    case 8:
      *(bool *)(param_2 + 0x28) = (short)param_1[1] == 1;
      ppuVar6 = apuStackY_1808 + 0x601;
      break;
    case 10:
      ppuStack_40 = apuStackY_1808 + 0x601;
      cVar7 = FUN_0056b834(param_2,0);
      if (cVar7 == '\0') {
        cVar7 = FUN_0056b7b0(param_2);
        if ((cVar7 == '\0') || (*(char *)(param_2 + 0xd) != '\0')) {
          param_1[3] = 0;
          ppuVar6 = ppuStack_40;
        }
        else {
          cVar7 = FUN_00404544(*(undefined4 *)(param_2 + 0x44),PTR_LAB_00455f20);
          if (cVar7 == '\0') {
            param_1[3] = 0;
            ppuVar6 = ppuStack_40;
          }
          else if ((*(int *)(param_2 + 0x4c) == 0) ||
                  (cVar7 = (**(code **)(**(int **)(param_2 + 0x4c) + 0x1c))(), cVar7 != '\0')) {
            uVar13 = FUN_00460b1c(*(undefined4 *)(param_2 + 0x44));
            FUN_0051c9dc(uVar13,0x17,0);
            uVar9 = (**(code **)(**(int **)(param_2 + 0x4c) + 0x1c))();
            param_1[3] = uVar9 & 0x7f;
            ppuVar6 = ppuStack_40;
          }
          else {
            iVar17 = (**(code **)(**(int **)(param_2 + 0x4c) + 0x2c))();
            if ((iVar17 == *(int *)(*(int *)(param_2 + 0x44) + 0x48)) &&
               (iVar17 = (**(code **)(**(int **)(param_2 + 0x4c) + 0x20))(),
               iVar17 == *(int *)(*(int *)(param_2 + 0x44) + 0x4c))) {
              iVar17 = 0;
            }
            else {
              iVar17 = 1;
            }
            param_1[3] = iVar17;
            ppuVar6 = ppuStack_40;
          }
        }
      }
      else {
        param_1[3] = 1;
        ppuVar6 = ppuStack_40;
      }
      break;
    case 0xb:
      param_1[3] = (uint)*(byte *)(param_2 + 0x40);
      ppuVar6 = apuStackY_1808 + 0x601;
      break;
    case 0xd:
      uVar15 = param_1[2] == 0;
      ppuVar6 = apuStackY_1808 + 0x601;
      if (!(bool)uVar15) {
        ppuStack_40 = apuStackY_1808 + 0x601;
        FUN_0040c810(*(undefined4 *)(param_2 + 8),&stack0xffffffe8);
        uVar13 = local_18;
        FUN_004054c4(&stack0xffffffe4,
                     CONCAT31((int3)((uint)param_1[2] >> 8),*(undefined1 *)param_1[2]));
        FUN_004056e8(uVar13,local_1c);
        ppuVar6 = ppuStack_40;
        if ((bool)uVar15) {
          PTR_LAB_00408cff_1_0077afc8._0_1_ = 0;
          FUN_0056d9ec(param_2,0);
          ppuVar6 = ppuStack_40;
        }
      }
      break;
    case 0xf:
      if (param_1[2] == 0) {
        param_1[3] = 0;
        ppuVar6 = apuStackY_1808 + 0x601;
      }
      else {
        ppuStack_40 = apuStackY_1808 + 0x601;
        FUN_0056e244(param_2,*(undefined4 *)(param_1[2] + 4));
        param_1[3] = 1;
        ppuVar6 = ppuStack_40;
      }
      break;
    case 0x11:
      *(undefined1 *)(param_2 + 0x80) = 1;
      ppuVar6 = apuStackY_1808 + 0x601;
      break;
    case 0x12:
      ppuStack_40 = apuStackY_1808 + 0x601;
      FUN_0056d9ec(param_2,0);
      ppuVar6 = ppuStack_40;
      break;
    case 0x13:
      ppuStack_40 = apuStackY_1808 + 0x601;
      uVar9 = FUN_0056e4bc(param_2);
      param_1[3] = uVar9 & 0x7f;
      ppuVar6 = ppuStack_40;
      break;
    case 0x14:
      ppuStack_40 = apuStackY_1808 + 0x601;
      uStack_8._3_1_ = FUN_0056e030(param_2);
      *(byte *)(param_2 + 0x80) = *(byte *)(param_2 + 0x80) | uStack_8._3_1_;
      ppuVar6 = ppuStack_40;
      if ((*(int *)(param_2 + 0x44) != 0) &&
         (cVar7 = FUN_00404544(*(undefined4 *)(param_2 + 0x44),PTR_LAB_00455f20),
         ppuVar6 = ppuStack_40, cVar7 != '\0')) {
        if ((short)param_1[1] == 1) {
          UVar21 = 0xb1;
          pHVar20 = (HRGN)0x0;
          pRVar19 = (RECT *)0x0;
          pHVar8 = (HWND)FUN_00460b1c(*(undefined4 *)(param_2 + 0x44));
          RedrawWindow(pHVar8,pRVar19,pHVar20,UVar21);
        }
        ppuVar6 = ppuStack_40;
        if (((uStack_8._3_1_ != 0) && (*(int *)(param_2 + 0x44) != 0)) &&
           (iVar17 = FUN_0045d814(*(undefined4 *)(param_2 + 0x44)), ppuVar6 = ppuStack_40,
           -1 < iVar17 + -1)) {
          iVar18 = 0;
          local_14 = iVar17;
          do {
            iVar17 = FUN_0045d814(*(undefined4 *)(param_2 + 0x44));
            if ((iVar18 < iVar17) &&
               (iVar17 = FUN_0045d7d8(*(undefined4 *)(param_2 + 0x44),iVar18),
               (*(byte *)(iVar17 + 0x1c) & 8) == 0)) {
              uVar13 = FUN_0045d7d8(*(undefined4 *)(param_2 + 0x44),iVar18);
              FUN_0051ca00(uVar13,0x14,0);
            }
            iVar18 = iVar18 + 1;
            local_14 = local_14 + -1;
          } while (local_14 != 0);
          local_14 = 0;
          ppuVar6 = ppuStack_40;
        }
      }
      break;
    case 0x15:
      ppuVar6 = apuStackY_1808 + 0x601;
      if (*(int *)(param_2 + 0x44) != 0) {
        ppuStack_40 = apuStackY_1808 + 0x601;
        cVar7 = FUN_0056e41c(param_2,0);
        if (cVar7 == '\0') {
          iVar17 = FUN_004358a0(*(undefined4 *)(*(int *)(param_2 + 0x44) + 0x70));
          param_1[3] = iVar17;
          ppuVar6 = ppuStack_40;
        }
        else {
          iVar17 = FUN_0056d940(param_2);
          iVar17 = *(int *)(*(int *)(iVar17 + 0x7894) + 0x40 + *(int *)(param_2 + 0x34) * 300);
          if (iVar17 == 0) {
            iVar17 = FUN_0056d940(param_2);
            param_1[3] = *(int *)(*(int *)(iVar17 + 0x7894) + 0xc + *(int *)(param_2 + 0x34) * 300);
            ppuVar6 = ppuStack_40;
          }
          else if (iVar17 == 100) {
            if (*(int *)(*(int *)(param_2 + 0x44) + 0x30) == 0) {
              iVar17 = FUN_004358a0(*(undefined4 *)(*(int *)(param_2 + 0x44) + 0x70));
              param_1[3] = iVar17;
              ppuVar6 = ppuStack_40;
            }
            else {
              cVar7 = FUN_0051ca70(*(undefined4 *)(*(int *)(param_2 + 0x44) + 0x30),7);
              if (cVar7 == '\0') {
                param_1[3] = *(int *)(*(int *)(*(int *)(param_2 + 0x44) + 0x30) + 0x70);
                ppuVar6 = ppuStack_40;
              }
              else {
                LVar22 = 0;
                WVar10 = FUN_00408bc8(0,CONCAT22(extraout_var,0x15));
                UVar21 = 0xa100;
                pHVar8 = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)(param_2 + 0x44) + 0x30));
                LVar11 = SendMessageA(pHVar8,UVar21,WVar10,LVar22);
                param_1[3] = LVar11;
                ppuVar6 = ppuStack_40;
              }
            }
          }
          else {
            if (*(int *)(*(int *)(param_2 + 0x44) + 0x30) == 0) {
              iVar17 = FUN_004358a0(*(undefined4 *)(*(int *)(param_2 + 0x44) + 0x70));
              param_1[3] = iVar17;
            }
            else {
              LVar22 = 0;
              WVar10 = FUN_00408bc8(0,CONCAT22((short)((uint)(*(int *)(param_2 + 0x34) * 0x4b) >>
                                                      0x10),0x15));
              UVar21 = 0xa100;
              pHVar8 = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)(param_2 + 0x44) + 0x30));
              LVar11 = SendMessageA(pHVar8,UVar21,WVar10,LVar22);
              param_1[3] = LVar11;
            }
            DAT_0078cdf4 = param_1[3];
            iVar17 = FUN_0056d940(param_2);
            uVar4 = DAT_0078cdf4;
            puVar1 = (uint *)(*(int *)(iVar17 + 0x7894) + 0xc + *(int *)(param_2 + 0x34) * 300);
            _DAT_0078cdf8 = *puVar1;
            uVar12 = DAT_0078cdf4 & 0xff;
            uVar9 = puVar1[0xd];
            uVar3 = DAT_0078cdf4 >> 8;
            DAT_0078cdf4._3_1_ = SUB41(uVar4,3);
            DAT_0078cdf4._0_3_ =
                 CONCAT12((char)(((uVar4 >> 0x10 & 0xff) - (_DAT_0078cdf8 >> 0x10 & 0xff)) * uVar9 +
                                 (_DAT_0078cdf8 >> 0x10 & 0xff) * 0x100 >> 8),
                          CONCAT11((char)(((uVar3 & 0xff) - (_DAT_0078cdf8 >> 8 & 0xff)) * uVar9 +
                                          (_DAT_0078cdf8 >> 8 & 0xff) * 0x100 >> 8),
                                   (char)((uVar12 - (_DAT_0078cdf8 & 0xff)) * uVar9 +
                                          (_DAT_0078cdf8 & 0xff) * 0x100 >> 8)));
            param_1[3] = DAT_0078cdf4;
            ppuVar6 = ppuStack_40;
          }
        }
      }
      break;
    case 0x16:
      *(undefined1 *)(param_2 + 0x40) = 1;
      ppuVar6 = apuStackY_1808 + 0x601;
      break;
    case 0x17:
      *(undefined1 *)(param_2 + 0x80) = 0;
      ppuVar6 = apuStackY_1808 + 0x601;
      break;
    case 0x1a:
      *(undefined4 *)param_1[2] = *(undefined4 *)(param_2 + 0x34);
      ppuVar6 = apuStackY_1808 + 0x601;
      break;
    case 0x21:
      ppuVar6 = apuStackY_1808 + 0x601;
      if (*(int *)(param_2 + 0x4c) != 0) {
        iVar17 = *(int *)(param_2 + 0x44);
        ppuStack_40 = apuStackY_1808 + 0x601;
        if ((iVar17 != 0) &&
           (ppuStack_40 = apuStackY_1808 + 0x601, cVar7 = FUN_00404544(iVar17,PTR_LAB_00455f20),
           cVar7 != '\0')) {
          local_10 = FUN_00404568(iVar17,PTR_LAB_00455f20);
          iVar17 = FUN_0045d814(local_10);
          if (-1 < iVar17 + -1) {
            iVar18 = 0;
            local_14 = iVar17;
            do {
              uVar13 = FUN_0045d7d8(local_10,iVar18);
              cVar7 = FUN_00404544(uVar13,PTR_LAB_00455f20);
              if (cVar7 != '\0') {
                FUN_0045d7d8(local_10,iVar18);
                cVar7 = FUN_00460e20();
                if (cVar7 != '\0') {
                  FUN_0045d7d8(local_10,iVar18);
                  uVar13 = FUN_00460b1c();
                  FUN_0051c9dc(uVar13,0x21,0);
                }
              }
              iVar18 = iVar18 + 1;
              local_14 = local_14 + -1;
            } while (local_14 != 0);
          }
        }
        (**(code **)(**(int **)(param_2 + 0x4c) + 0x40))(*(int **)(param_2 + 0x4c),0);
        (**(code **)(**(int **)(param_2 + 0x4c) + 0x34))(*(int **)(param_2 + 0x4c),0);
        *(undefined1 *)(param_2 + 0x80) = 1;
        ppuVar6 = ppuStack_40;
      }
      break;
    case 0x22:
      if ((*(char *)(param_2 + 0x54) == '\0') && (*(char *)(param_2 + 0x55) == '\0')) {
        uVar13 = 0;
      }
      else {
        uVar13 = 1;
      }
      ppuStack_40 = apuStackY_1808 + 0x601;
      FUN_0056bc84(param_2,param_1[2],uVar13,0);
      ppuVar6 = ppuStack_40;
      break;
    case 0x24:
      if (param_1[2] == 1) {
        ppuStack_40 = apuStackY_1808 + 0x601;
        FUN_0056d4ac(param_2,1);
        ppuVar6 = ppuStack_40;
      }
      else {
        ppuStack_40 = apuStackY_1808 + 0x601;
        if (*(short *)(param_2 + 0x56) == 2) {
          ppuStack_40 = apuStackY_1808 + 0x601;
          FUN_0056d4ac(param_2,0);
        }
        param_1[3] = (uint)*(ushort *)(param_2 + 0x56);
        ppuVar6 = ppuStack_40;
      }
      break;
    case 0x25:
      param_1[3] = param_2;
      ppuVar6 = apuStackY_1808 + 0x601;
      break;
    case 0x26:
      if (param_1[2] == 0) {
        *(ushort *)(param_2 + 0x56) = *(ushort *)(param_2 + 0x56) & 0xfdff;
      }
      else {
        *(ushort *)(param_2 + 0x56) = *(ushort *)(param_2 + 0x56) | 0x200;
      }
      *(int *)(param_2 + 0x5c) = param_1[2];
      ppuVar6 = apuStackY_1808 + 0x601;
      break;
    case 0x28:
      ppuStack_40 = apuStackY_1808 + 0x601;
      FUN_0056dba8(param_2,param_1[2],(short)param_1[1]);
      ppuVar6 = ppuStack_40;
      break;
    case 0x35:
      ppuStack_40 = apuStackY_1808 + 0x601;
      cVar7 = FUN_00404544(*(undefined4 *)(param_2 + 0x44),PTR_LAB_00455f20);
      ppuVar6 = ppuStack_40;
      if (cVar7 != '\0') {
        local_c = *(undefined4 *)(param_2 + 0x44);
        cVar7 = FUN_00460e20(local_c);
        if (cVar7 != '\0') {
          UVar21 = 0x727;
          cy = 0;
          cx = 0;
          iVar18 = 0;
          iVar17 = 0;
          hWndInsertAfter = (HWND)0x0;
          pHVar8 = (HWND)FUN_00460b1c(local_c);
          SetWindowPos(pHVar8,hWndInsertAfter,iVar17,iVar18,cx,cy,UVar21);
        }
        FUN_0051cb88(*(undefined4 *)(param_2 + 0x44),param_1);
        ppuVar6 = ppuStack_40;
      }
      break;
    case 0x3c:
      param_1[3] = *(int *)PTR_DAT_007870d0;
      ppuVar6 = apuStackY_1808 + 0x601;
      break;
    case 0x46:
      if (*(int *)(param_2 + 0x44) == 0) {
        FUN_00407b64(0,0,0,&stack0xffffffd4,0);
        puVar14 = (undefined4 *)param_1[2] + (uint)bVar16 * -2 + 1;
        *(undefined4 *)param_1[2] = local_2c;
        *puVar14 = apuStackY_1808[(uint)bVar16 * -2 + 0x5f8];
        puVar14[(uint)bVar16 * -2 + 1] =
             apuStackY_1808[(uint)bVar16 * -2 + (uint)bVar16 * -2 + 0x5f9];
        (puVar14 + (uint)bVar16 * -2 + 1)[(uint)bVar16 * -2 + 1] =
             (apuStackY_1808 + (uint)bVar16 * -2 + (uint)bVar16 * -2 + 0x5f9)[(uint)bVar16 * -2 + 1]
        ;
        ppuVar6 = ppuStack_40;
      }
      else {
        ppuStack_40 = apuStackY_1808 + 0x601;
        FUN_00459b50(*(undefined4 *)(param_2 + 0x44),&stack0xffffffd4);
        puVar14 = (undefined4 *)param_1[2] + (uint)bVar16 * -2 + 1;
        *(undefined4 *)param_1[2] = local_2c;
        *puVar14 = apuStackY_1808[(uint)bVar16 * -2 + 0x5f8];
        puVar14[(uint)bVar16 * -2 + 1] =
             apuStackY_1808[(uint)bVar16 * -2 + (uint)bVar16 * -2 + 0x5f9];
        (puVar14 + (uint)bVar16 * -2 + 1)[(uint)bVar16 * -2 + 1] =
             (apuStackY_1808 + (uint)bVar16 * -2 + (uint)bVar16 * -2 + 0x5f9)[(uint)bVar16 * -2 + 1]
        ;
        ppuVar6 = ppuStack_40;
      }
    }
  }
  ppuStack_40 = ppuVar6;
  puVar5 = (undefined1 *)ppuStack_40;
  *in_FS_OFFSET = uStack_48;
  ppuStack_40 = (undefined1 **)&LAB_0056ee0e;
  puStack_44 = (undefined1 *)0x56ee06;
  FUN_00405300(&stack0xffffffe4,2,puVar5);
  return;
}

