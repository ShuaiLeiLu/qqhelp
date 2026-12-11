// rea decompile_all
// name: FUN_00532d40
// address: 0x532d40
// body: available
// range: 0x532d40-0x533a4f inclusive
// range: 0x533a57-0x533bd3 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x532d67 (push 0x533bd4 followed by fs-segment stack chaining); handler 0x533bd4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x533573 (push 0x533a50 followed by fs-segment stack chaining); handler 0x533a50 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00532d40(int param_1,int param_2)

{
  bool bVar1;
  undefined1 *puVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  HDC pHVar7;
  int iVar8;
  int iVar9;
  HDC hdc;
  undefined4 uVar10;
  undefined4 uVar11;
  HWND pHVar12;
  BOOL BVar13;
  int iVar14;
  int iVar15;
  int *in_FS_OFFSET;
  int *piVar16;
  undefined4 uVar17;
  int *piVar18;
  tagRECT *ptVar19;
  DWORD DVar20;
  int iStack_a0;
  undefined1 *puStack_9c;
  undefined1 *puStack_98;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  int local_7c [4];
  int local_6c;
  int local_68;
  undefined1 local_5c [47];
  tagRECT local_2d;
  byte local_1d;
  int local_1c;
  int local_18;
  int *local_14;
  int local_10;
  HDC local_c;
  undefined4 local_8;
  
  puStack_98 = local_5c + 0x58;
  local_88 = 0;
  local_84 = 0;
  puStack_9c = &LAB_00533bd4;
  iStack_a0 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_a0;
  local_18 = 0;
  local_1c = 0;
  local_14 = (int *)0x0;
  iVar15 = 0;
  local_8 = param_1;
  if (param_2 < 0x16) {
    if (param_2 == 0x15) {
      local_14 = (int *)(param_1 + 0x170);
      puStack_98 = local_5c + 0x58;
    }
    else if (param_2 == 8) {
      local_14 = (int *)(param_1 + 0xf8);
      puStack_98 = local_5c + 0x58;
    }
    else if (param_2 == 9) {
      local_14 = (int *)(param_1 + 0x120);
      puStack_98 = local_5c + 0x58;
    }
    else {
      if (param_2 != 0x14) goto LAB_00532e10;
      local_14 = (int *)(param_1 + 0x148);
      puStack_98 = local_5c + 0x58;
    }
  }
  else if (param_2 == 0x65) {
    local_14 = (int *)(param_1 + 0x1e8);
    puStack_98 = local_5c + 0x58;
  }
  else if (param_2 == 0x66) {
    local_14 = (int *)(param_1 + 0x1c0);
    puStack_98 = local_5c + 0x58;
  }
  else if (param_2 == 0x67) {
    local_14 = (int *)(param_1 + 0x198);
    puStack_98 = local_5c + 0x58;
  }
  else {
LAB_00532e10:
    iVar4 = FUN_00429bc8(*(undefined4 *)(param_1 + 0x44));
    cVar3 = FUN_0055a91c(param_2,1000,iVar4 + 999);
    if (cVar3 == '\0') {
      if (*(int *)(local_8 + 0xc4) != 0) {
        iVar4 = FUN_00429bc8(*(undefined4 *)(*(int *)(local_8 + 0xc4) + 0x38));
        cVar3 = FUN_0055a91c(param_2,2000,iVar4 + 1999);
        if (cVar3 != '\0') {
          iVar4 = FUN_0052d4a8(*(undefined4 *)(*(int *)(local_8 + 0xc4) + 0x38),param_2 + -2000);
          if (*(char *)(iVar4 + 0x1c) != '\0') {
            iVar15 = FUN_0052d4a8(*(undefined4 *)(*(int *)(local_8 + 0xc4) + 0x38),param_2 + -2000);
          }
        }
      }
    }
    else {
      iVar4 = FUN_00547c0c(*(undefined4 *)(local_8 + 0x44),param_2 + -1000);
      if (*(char *)(iVar4 + 0x30) != '\0') {
        iVar4 = FUN_00547c0c(*(undefined4 *)(local_8 + 0x44),param_2 + -1000);
        local_14 = (int *)(iVar4 + 0x38);
      }
    }
  }
  if ((param_2 != 0x65) || (cVar3 = FUN_0053a5a0(local_8), cVar3 != '\0')) {
    if (param_2 < 2000) {
      if (((param_2 - 0x65U < 3) ||
          (((iVar4 = FUN_0056d940(*(undefined4 *)(local_8 + 0xc0)),
            *(char *)(*(int *)(iVar4 + 0x80) + 4) == '\0' && (*(int *)(local_8 + 0x280) == 0)) ||
           (*(int *)(local_8 + 0x244) != 0)))) ||
         ((*(int *)(*(int *)(local_8 + 0x264) + 0x30) != 0 ||
          (*(char *)(*(int *)(local_8 + 0x264) + 0x22f) == '\x01')))) {
        bVar1 = false;
      }
      else {
        bVar1 = true;
      }
    }
    else {
      bVar1 = true;
    }
    if (bVar1) {
      if ((local_14 == (int *)0x0) || (*local_14 == -1)) {
        if (iVar15 != 0) {
          if (*(int *)(local_8 + 0x280) == 0) {
            iVar4 = FUN_0052ceb0(iVar15);
            if (iVar4 == 1) {
              FUN_0052bce4(iVar15,10,1);
            }
            else if (iVar4 == 2) {
              FUN_0052bce4(iVar15,10,1);
            }
            else {
              FUN_0052bce4(iVar15,10,0);
            }
          }
          else {
            iVar4 = FUN_0052ceb0(iVar15);
            if (iVar4 == 1) {
              FUN_0052bce4(iVar15,10,1);
            }
            else if (iVar4 == 2) {
              FUN_0052bce4(iVar15,10,1);
            }
            else {
              FUN_0052bce4(iVar15,10,0);
            }
          }
        }
      }
      else {
        iVar15 = *local_14;
        if (iVar15 == 1) {
          FUN_00530680(local_14,1,10);
        }
        else if (iVar15 == 2) {
          FUN_00530680(local_14,2,1);
        }
        else {
          FUN_00530680(local_14,iVar15,10);
        }
      }
    }
    else if ((local_14 == (int *)0x0) || (*local_14 == -1)) {
      if ((local_14 != (int *)0x0) && (local_14[7] != -1)) {
        FUN_004c1df8(local_14 + 7);
        local_14[7] = -1;
      }
    }
    else {
      local_1d = 0;
      if (*(int *)(local_8 + 0x8e) < local_14[2]) {
        iVar5 = FUN_0053afd0(local_8);
        iVar15 = local_14[2];
        DVar20 = 0xcc0020;
        iVar4 = local_14[3];
        iVar6 = (**(code **)(**(int **)(local_8 + 0x38) + 0x2c))();
        iVar6 = iVar6 - (iVar5 - iVar15);
        FUN_0043b8dc(*(undefined4 *)(local_8 + 0x38));
        pHVar7 = (HDC)FUN_00436ed0();
        iVar8 = FUN_00532338(local_8);
        iVar9 = FUN_005323d4(local_8,local_14);
        iVar15 = local_14[3];
        iVar5 = local_14[2];
        FUN_0043b8dc(*(undefined4 *)(*(int *)(local_8 + 0xc0) + 0x4c));
        hdc = (HDC)FUN_00436ed0();
        BitBlt(hdc,iVar5,iVar15,iVar9,iVar8,pHVar7,iVar6,iVar4,DVar20);
        if ((param_2 == 9) && (*(char *)(*(int *)(local_8 + 0x264) + 0x22b) == '\x02')) {
          iVar15 = FUN_0056d940(*(undefined4 *)(local_8 + 0xc0));
          iVar15 = *(int *)(iVar15 + 0x7a18);
        }
        else if (param_2 == 0x66) {
          iVar15 = FUN_00474718(*(undefined4 *)(local_8 + 0x264));
          if ((iVar15 == 0) ||
             (iVar15 = FUN_00474718(*(undefined4 *)(local_8 + 0x264)),
             *(char *)(iVar15 + 0x22b) != '\x02')) {
            iVar15 = local_14[1];
          }
          else {
            iVar15 = FUN_0056d940(*(undefined4 *)(local_8 + 0xc0));
            iVar15 = *(int *)(iVar15 + 0x7a2c);
            if (iVar15 < 0) {
              iVar15 = FUN_0056d940(*(undefined4 *)(local_8 + 0xc0));
              iVar15 = *(int *)(iVar15 + 0x7a18);
            }
          }
          if (DAT_0077aed8 != 0) {
            local_1d = (**(code **)(**(int **)(DAT_0077aed8 + 0x26c) + 0x58))();
            local_1d = local_1d ^ 1;
          }
        }
        else if (param_2 == 0x67) {
          iVar15 = local_14[1];
          if (DAT_0077aed8 != 0) {
            local_1d = (**(code **)(**(int **)(DAT_0077aed8 + 0x26c) + 0x54))();
            local_1d = local_1d ^ 1;
          }
          if (local_1d != 0) goto LAB_00533bb6;
        }
        else {
          pHVar12 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x264));
          BVar13 = IsIconic(pHVar12);
          if (BVar13 == 0) {
            iVar15 = local_14[1];
          }
          else if (param_2 == 8) {
            iVar15 = FUN_0056d940(*(undefined4 *)(local_8 + 0xc0));
            iVar15 = *(int *)(iVar15 + 0x7a18);
          }
          else if (param_2 == 9) {
            iVar15 = FUN_0056d940(*(undefined4 *)(local_8 + 0xc0));
            iVar15 = *(int *)(iVar15 + 0x7a14);
            cVar3 = (**(code **)(**(int **)(local_8 + 0x26c) + 0x50))();
            if (cVar3 == '\0') {
              local_1d = 1;
            }
          }
          else {
            iVar15 = local_14[1];
          }
        }
        uVar10 = FUN_0056d940(*(undefined4 *)(local_8 + 0xc0));
        cVar3 = FUN_005606c0(uVar10,iVar15);
        if (cVar3 != '\0') {
          if (param_2 < 1000) {
            iVar15 = *local_14;
            FUN_0056d940(*(undefined4 *)(local_8 + 0xc0),0);
            FUN_0055af0c(*(undefined4 *)(*(int *)(local_8 + 0xc0) + 0x4c),0,0);
            FUN_00407b80(local_14[2],local_14[3],local_5c);
            FUN_00525ecc(*(undefined4 *)(*(int *)(local_8 + 0xc0) + 0x4c),local_5c,iVar15);
          }
          else {
            iVar15 = FUN_00547c0c(*(undefined4 *)(local_8 + 0x44),param_2 + -1000);
            if (*(char *)(iVar15 + 0xc) != '\0') {
              iVar15 = *local_14;
              FUN_0056d940(*(undefined4 *)(local_8 + 0xc0),0);
              FUN_0055af0c(*(undefined4 *)(*(int *)(local_8 + 0xc0) + 0x4c),0,0);
              FUN_00407b80(local_14[2],local_14[3],local_5c);
              FUN_00525ecc(*(undefined4 *)(*(int *)(local_8 + 0xc0) + 0x4c),local_5c,iVar15);
            }
          }
        }
        if ((999 < param_2) &&
           (iVar15 = FUN_00547c0c(*(undefined4 *)(local_8 + 0x44),param_2 + -1000),
           *(int *)(iVar15 + 0x14) != 0)) {
          iVar4 = param_2 + -1000;
          iVar15 = FUN_00547c0c(*(undefined4 *)(local_8 + 0x44),iVar4);
          cVar3 = FUN_0043b9c8(*(undefined4 *)(iVar15 + 0x14));
          if (cVar3 == '\a') {
            iVar15 = FUN_00547c0c(*(undefined4 *)(local_8 + 0x44),iVar4);
            iVar15 = (**(code **)(**(int **)(iVar15 + 0x14) + 0x2c))();
            iVar5 = FUN_0055aa54(local_14 + 2,0);
            local_18 = iVar5 - iVar15 >> 1;
            if (local_18 < 0) {
              local_18 = local_18 + (uint)((iVar5 - iVar15 & 1U) != 0);
            }
            local_18 = local_18 + (uint)(*local_14 == 2) + local_14[2];
            iVar15 = FUN_00547c0c(*(undefined4 *)(local_8 + 0x44),iVar4);
            iVar15 = (**(code **)(**(int **)(iVar15 + 0x14) + 0x20))();
            iVar5 = FUN_0055aa68(local_14 + 2,0);
            local_1c = iVar5 - iVar15 >> 1;
            if (local_1c < 0) {
              local_1c = local_1c + (uint)((iVar5 - iVar15 & 1U) != 0);
            }
            local_1c = local_1c + (uint)(*local_14 == 2) + local_14[3];
            FUN_00547c0c(*(undefined4 *)(local_8 + 0x44),iVar4);
            FUN_0055af0c(*(undefined4 *)(*(int *)(local_8 + 0xc0) + 0x4c),local_18,local_1c);
            iVar15 = FUN_00547c0c(*(undefined4 *)(local_8 + 0x44),iVar4);
            uVar10 = (**(code **)(**(int **)(iVar15 + 0x14) + 0x20))();
            piVar18 = &local_6c;
            iVar15 = FUN_00547c0c(*(undefined4 *)(local_8 + 0x44),iVar4);
            uVar11 = (**(code **)(**(int **)(iVar15 + 0x14) + 0x2c))();
            FUN_00407b64(0,0,uVar11,piVar18,uVar10);
            piVar18 = &local_6c;
            iVar15 = FUN_00547c0c(*(undefined4 *)(local_8 + 0x44),iVar4);
            iVar15 = (**(code **)(**(int **)(iVar15 + 0x14) + 0x20))();
            iVar15 = iVar15 + local_1c;
            piVar16 = local_7c;
            iVar4 = FUN_00547c0c(*(undefined4 *)(local_8 + 0x44),iVar4);
            iVar4 = (**(code **)(**(int **)(iVar4 + 0x14) + 0x2c))();
            FUN_00407b64(local_18,local_1c,iVar4 + local_18,piVar16,iVar15);
            FUN_00513174(local_7c,piVar18,*(undefined4 *)(*(int *)(local_8 + 0xc0) + 0x4c));
          }
          else {
            iVar15 = FUN_00547c0c(*(undefined4 *)(local_8 + 0x44),iVar4);
            (**(code **)(**(int **)(iVar15 + 0x14) + 0x20))();
            FUN_0055aa68(local_14 + 2,0);
            iVar15 = FUN_00547c0c(*(undefined4 *)(local_8 + 0x44),iVar4);
            iVar15 = (**(code **)(**(int **)(iVar15 + 0x14) + 0x20))();
            iVar15 = iVar15 + -1;
            iVar5 = FUN_00547c0c(*(undefined4 *)(local_8 + 0x44),iVar4);
            uVar10 = FUN_0043b8dc(*(undefined4 *)(iVar5 + 0x14));
            local_80 = FUN_00436e38(uVar10,0,iVar15);
            iVar15 = FUN_00547c0c(*(undefined4 *)(local_8 + 0x44),iVar4);
            iVar15 = (**(code **)(**(int **)(iVar15 + 0x14) + 0x2c))();
            iVar5 = FUN_0055aa54(local_14 + 2,0);
            iVar6 = iVar5 - iVar15 >> 1;
            if (iVar6 < 0) {
              iVar6 = iVar6 + (uint)((iVar5 - iVar15 & 1U) != 0);
            }
            iVar6 = iVar6 + (uint)(*local_14 == 2) + local_14[2];
            iVar15 = FUN_00547c0c(*(undefined4 *)(local_8 + 0x44),iVar4);
            FUN_00515364(*(undefined4 *)(*(int *)(local_8 + 0xc0) + 0x4c),
                         *(undefined4 *)(iVar15 + 0x14),iVar6);
          }
        }
        pHVar12 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x264));
        local_c = GetWindowDC(pHVar12);
        local_10 = SaveDC(local_c);
        *in_FS_OFFSET = (int)(local_7c + -0xc);
        if (*(int *)(local_8 + 0x280) == 0) {
          DVar20 = 0xcc0020;
          iVar15 = local_14[3];
          iVar4 = local_14[2];
          FUN_0043b8dc(*(undefined4 *)(*(int *)(local_8 + 0xc0) + 0x4c));
          pHVar7 = (HDC)FUN_00436ed0();
          iVar5 = FUN_0055aa68(local_14 + 2,0);
          iVar6 = FUN_0055aa54(local_14 + 2,0);
          BitBlt(local_c,local_14[2],local_14[3],iVar6,iVar5,pHVar7,iVar4,iVar15,DVar20);
        }
        else {
          pHVar12 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x264));
          BVar13 = IsZoomed(pHVar12);
          if (BVar13 == 0) {
            DVar20 = 0xcc0020;
            iVar15 = local_14[3];
            iVar4 = local_14[2];
            FUN_0043b8dc(*(undefined4 *)(*(int *)(local_8 + 0xc0) + 0x4c));
            pHVar7 = (HDC)FUN_00436ed0();
            iVar5 = FUN_0055aa68(local_14 + 2,0);
            iVar8 = FUN_0055aa54(local_14 + 2,0);
            iVar9 = FUN_0053092c(*(undefined4 *)(local_8 + 0x280));
            iVar6 = local_14[3];
            FUN_0053d1fc(local_8,&local_6c);
            iVar14 = (iVar6 - iVar9) - local_68;
            iVar9 = FUN_00530968(*(undefined4 *)(local_8 + 0x280));
            iVar6 = local_14[2];
            FUN_0053d1fc(local_8,local_7c);
            BitBlt(local_c,(iVar6 - iVar9) - local_7c[0],iVar14,iVar8,iVar5,pHVar7,iVar4,iVar15,
                   DVar20);
          }
          else {
            if (*(char *)(local_8 + 0x220) == '\0') {
              iVar15 = FUN_0054bac4(*(undefined4 *)(local_8 + 0x280));
            }
            else {
              FUN_0053d1fc(local_8,&local_6c);
              iVar15 = FUN_0053092c(*(undefined4 *)(local_8 + 0x280));
              iVar15 = local_68 + iVar15 + 4;
            }
            DVar20 = 0xcc0020;
            iVar4 = local_14[3];
            iVar6 = local_14[2];
            FUN_0043b8dc(*(undefined4 *)(*(int *)(local_8 + 0xc0) + 0x4c));
            pHVar7 = (HDC)FUN_00436ed0();
            iVar5 = FUN_0055aa68(local_14 + 2,0);
            iVar9 = FUN_0055aa54(local_14 + 2,0);
            iVar15 = local_14[3] - iVar15;
            iVar14 = FUN_00530968(*(undefined4 *)(local_8 + 0x280));
            iVar8 = local_14[2];
            FUN_0053d1fc(local_8,&local_6c);
            BitBlt(local_c,(iVar8 - iVar14) - local_6c,iVar15,iVar9,iVar5,pHVar7,iVar6,iVar4,DVar20)
            ;
          }
        }
        if ((*local_14 == 1) && ((param_2 - 8U < 2 || (param_2 == 0x14)))) {
          if (param_2 == 8) {
            iVar15 = FUN_0056d940(*(undefined4 *)(local_8 + 0xc0));
            local_18 = *(int *)(*(int *)(iVar15 + 0x7888) + 0x84);
          }
          else if (param_2 == 9) {
            iVar15 = FUN_0056d940(*(undefined4 *)(local_8 + 0xc0));
            local_18 = *(int *)(*(int *)(iVar15 + 0x7888) + 0x7c);
          }
          else if (param_2 == 0x14) {
            iVar15 = FUN_0056d940(*(undefined4 *)(local_8 + 0xc0));
            local_18 = *(int *)(*(int *)(iVar15 + 0x7888) + 0x74);
          }
          if (0 < local_18) {
            if (param_2 == 8) {
              iVar15 = FUN_0056d940(*(undefined4 *)(local_8 + 0xc0));
              local_1c = *(int *)(*(int *)(iVar15 + 0x7888) + 0x88);
            }
            else if (param_2 == 9) {
              iVar15 = FUN_0056d940(*(undefined4 *)(local_8 + 0xc0));
              local_1c = *(int *)(*(int *)(iVar15 + 0x7888) + 0x80);
            }
            else if (param_2 == 0x14) {
              iVar15 = FUN_0056d940(*(undefined4 *)(local_8 + 0xc0));
              local_1c = *(int *)(*(int *)(iVar15 + 0x7888) + 0x78);
            }
            if (*(int *)(local_8 + 0x280) == 0) {
              ptVar19 = &local_2d;
              pHVar12 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x264));
              GetWindowRect(pHVar12,ptVar19);
            }
            else {
              ptVar19 = &local_2d;
              pHVar12 = (HWND)FUN_00460b1c(*(undefined4 *)(*(int *)(local_8 + 0x280) + 0x18));
              GetWindowRect(pHVar12,ptVar19);
            }
            FUN_00407c24(&local_2d,local_14[2],local_14[3]);
            local_2d.right = FUN_0055aa54(local_14 + 2,0);
            local_2d.right = local_2d.right + local_2d.left;
            local_2d.bottom = FUN_0055aa68(local_14 + 2,0);
            local_2d.bottom = local_2d.bottom + local_2d.top;
            iVar15 = FUN_0056d940(*(undefined4 *)(local_8 + 0xc0));
            if (((*(char *)(*(int *)(iVar15 + 0x80) + 4) != '\0') &&
                (*(int *)(*(int *)(local_8 + 0x264) + 0x30) == 0)) &&
               (*(char *)(*(int *)(local_8 + 0x264) + 0x22f) != '\x01')) {
              if (*(int *)(local_8 + 0x280) == 0) {
                iVar15 = FUN_0056d940(*(undefined4 *)(local_8 + 0xc0));
                FUN_004055e8(&local_88,
                             *(undefined4 *)(*(int *)(iVar15 + 0x788c) + 8 + local_14[1] * 0x38),
                             &DAT_00533bec);
                uVar17 = 0xff;
                iVar15 = local_1c;
                uVar10 = local_88;
                uVar11 = FUN_00460b1c(*(undefined4 *)(local_8 + 0x264));
                iVar5 = *(int *)(local_8 + 0xc0);
                iVar15 = FUN_004c1cd8(&local_2d,&local_2d,s_GLOBALINFO_00533bfc,iVar5,uVar11,uVar17,
                                      iVar15,uVar10);
                local_14[7] = iVar15;
              }
              else {
                iVar15 = FUN_0056d940(*(undefined4 *)(local_8 + 0xc0));
                FUN_004055e8(&local_84,
                             *(undefined4 *)(*(int *)(iVar15 + 0x788c) + 8 + local_14[1] * 0x38),
                             &DAT_00533bec);
                uVar17 = 0xff;
                iVar15 = local_1c;
                uVar10 = local_84;
                uVar11 = FUN_00460b1c(*(undefined4 *)(*(int *)(local_8 + 0x280) + 0x18));
                iVar5 = *(int *)(local_8 + 0xc0);
                iVar15 = FUN_004c1cd8(&local_2d,&local_2d,s_GLOBALINFO_00533bfc,iVar5,uVar11,uVar17,
                                      iVar15,uVar10);
                local_14[7] = iVar15;
              }
            }
          }
        }
        else if (local_14[7] != -1) {
          FUN_004c1df8(local_14 + 7);
          local_14[7] = -1;
        }
        *in_FS_OFFSET = iVar5;
        RestoreDC(local_c,local_10);
        pHVar7 = local_c;
        pHVar12 = (HWND)FUN_00460b1c(*(undefined4 *)(local_8 + 0x264));
        ReleaseDC(pHVar12,pHVar7);
        return;
      }
    }
  }
LAB_00533bb6:
  puVar2 = puStack_98;
  *in_FS_OFFSET = iStack_a0;
  puStack_98 = &LAB_00533bdb;
  puStack_9c = (undefined1 *)0x533bd3;
  FUN_00405300(&local_88,2,puVar2);
  return;
}

