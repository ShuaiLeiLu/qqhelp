// rea decompile_all
// name: FUN_0051c1a0
// address: 0x51c1a0
// body: available
// range: 0x51c1a0-0x51c80a inclusive
// range: 0x51c812-0x51c8a0 inclusive
// range: 0x51c8a8-0x51c9bf inclusive
// range: 0x51c9c7-0x51c9d6 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x51c218 (push 0x51c9c0 followed by fs-segment stack chaining); handler 0x51c9c0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x51c76f (push 0x51c8a1 followed by fs-segment stack chaining); handler 0x51c8a1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x51c7d1 (push 0x51c80b followed by fs-segment stack chaining); handler 0x51c80b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0051c1a0(HDC param_1,int param_2,undefined4 param_3,char param_4,undefined4 param_5,
                 int *param_6)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  HDC pHVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  BOOL BVar12;
  COLORREF CVar13;
  undefined2 extraout_var;
  ushort uVar14;
  ushort uVar15;
  int iVar16;
  undefined4 *in_FS_OFFSET;
  undefined1 auStackY_15c [128];
  undefined1 *puVar17;
  undefined1 *puVar18;
  DWORD DVar19;
  undefined1 *puVar20;
  undefined1 auStack_ae [2];
  RECT local_a0;
  int *local_90;
  undefined4 local_8c;
  int local_88;
  int local_84;
  int local_70;
  int local_6c;
  int local_68;
  int local_64;
  char local_60;
  undefined1 local_5f;
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
  tagRECT local_48;
  int *local_38;
  char local_31;
  HGDIOBJ local_30;
  HBITMAP local_2c;
  HDC local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puVar20 = (undefined1 *)((int)register0x00000010 + -4);
  puVar17 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = *param_6;
  local_10 = param_6[1];
  if ((char)PTR_LAB_00408cff_1_0077ae60 == '\0') {
    PTR_LAB_00408cff_1_0077ae60._0_1_ = 1;
    local_31 = '\0';
    local_28 = (HDC)0x0;
    local_2c = (HBITMAP)0x0;
    local_30 = (HGDIOBJ)0x0;
    if ((((*(char *)(param_2 + 0x57) != '\0') || ((*(byte *)(param_2 + 0x1c) & 0x10) != 0)) ||
        (param_4 == '\0')) &&
       (local_c = param_2, local_8 = param_1, iVar2 = FUN_0045d814(param_2), 0 < iVar2)) {
      uVar3 = *in_FS_OFFSET;
      *in_FS_OFFSET = auStack_ae + -10;
      iVar2 = GetClipBox(local_8,&local_48);
      if (((iVar2 == 1) || (local_48.left == local_48.right)) || (local_48.top == local_48.bottom))
      {
        uVar3 = FUN_00460b1c(local_c);
        FUN_0051c9dc(uVar3,0x16,0);
        PTR_LAB_00408cff_1_0077ae60._0_1_ = 0;
        FUN_00404cfc();
        return;
      }
      local_60 = '\0';
      local_5f = 0;
      FUN_0050c97c(&local_90,local_c,0);
      local_24 = FUN_0045d814(local_c);
      local_1c = 0;
      if (0 < local_24) {
        do {
          puVar18 = (undefined1 *)((int)register0x00000010 + -4);
          FUN_0045d7d8(local_c,local_1c);
          cVar1 = FUN_0051c100();
          if (cVar1 != '\0') {
            cVar1 = FUN_00404544(local_c,PTR_PTR_004701fc,puVar18);
            if (((cVar1 != '\0') && (*(char *)(local_c + 0x22f) == '\x02')) &&
               (iVar2 = FUN_0045d7d8(local_c,local_1c), *(char *)(iVar2 + 0x5b) != '\0')) {
              uVar3 = FUN_0045d7d8(local_c,local_1c);
              cVar1 = FUN_00404544(uVar3,PTR_PTR_004562fc);
              if (cVar1 != '\0') {
                uVar3 = FUN_00408bc8(0,CONCAT22(extraout_var,0x12));
                uVar4 = FUN_0045d7d8(local_c,local_1c);
                FUN_0045b388(uVar4,0xa100,uVar3);
              }
            }
            if (local_31 == '\0') {
              pHVar5 = GetDC((HWND)0x0);
              local_2c = CreateCompatibleBitmap
                                   (pHVar5,*(int *)(local_c + 0x48),*(int *)(local_c + 0x4c));
              ReleaseDC((HWND)0x0,pHVar5);
              local_28 = CreateCompatibleDC((HDC)0x0);
              local_30 = SelectObject(local_28,local_2c);
              local_31 = '\x01';
              if (-1 < local_24 + -1) {
                iVar16 = 0;
                iVar2 = local_24;
                do {
                  puVar18 = (undefined1 *)((int)register0x00000010 + -4);
                  FUN_0045d7d8(local_c,iVar16);
                  cVar1 = FUN_0051c100();
                  if (cVar1 != '\0') {
                    iVar6 = FUN_0045d7d8(local_c,iVar16,puVar18);
                    if ((*(byte *)(iVar6 + 0x50) & 0x40) == 0) {
                      if ((local_60 == '\x02') && (local_90 != (int *)0x0)) {
                        DVar19 = 0xcc0020;
                        iVar6 = FUN_0045d7d8(local_c,iVar16);
                        iVar7 = *(int *)(iVar6 + 0x44) + local_84;
                        iVar6 = FUN_0045d7d8(local_c,iVar16);
                        iVar8 = *(int *)(iVar6 + 0x40) + local_88;
                        FUN_0043b8dc(local_90);
                        pHVar5 = (HDC)FUN_00436ed0();
                        iVar6 = FUN_0045d7d8(local_c,iVar16);
                        iVar6 = *(int *)(iVar6 + 0x4c);
                        iVar9 = FUN_0045d7d8(local_c,iVar16);
                        iVar9 = *(int *)(iVar9 + 0x48);
                        iVar10 = FUN_0045d7d8(local_c,iVar16);
                        iVar10 = *(int *)(iVar10 + 0x44);
                        iVar11 = FUN_0045d7d8(local_c,iVar16);
                        BitBlt(local_28,*(int *)(iVar11 + 0x40),iVar10,iVar9,iVar6,pHVar5,iVar8,
                               iVar7,DVar19);
                      }
                      else if (local_90 == (int *)0x0) {
                        uVar3 = FUN_0045d7d8(local_c,iVar16);
                        FUN_00459b50(uVar3,&local_a0);
                        FUN_00510860(local_28,&local_a0,local_8c);
                      }
                      else {
                        uVar3 = FUN_0045d7d8(local_c,iVar16);
                        FUN_00459b50(uVar3,&local_58);
                        FUN_00510860(local_28,&local_58,local_8c);
                        if (local_54 < local_6c) {
                          DVar19 = 0xcc0020;
                          iVar6 = local_54 + local_84;
                          iVar9 = local_58 + local_88;
                          FUN_0043b8dc(local_90);
                          pHVar5 = (HDC)FUN_00436ed0();
                          iVar10 = local_6c - local_54;
                          iVar7 = FUN_0045d7d8(local_c,iVar16);
                          BitBlt(local_28,local_58,local_54,*(int *)(iVar7 + 0x48),iVar10,pHVar5,
                                 iVar9,iVar6,DVar19);
                        }
                        if (local_58 < local_70) {
                          DVar19 = 0xcc0020;
                          iVar6 = local_54 + local_84;
                          iVar9 = local_58 + local_88;
                          FUN_0043b8dc(local_90);
                          pHVar5 = (HDC)FUN_00436ed0();
                          iVar10 = FUN_0045d7d8(local_c,iVar16);
                          BitBlt(local_28,local_58,local_54,local_70 - local_58,
                                 *(int *)(iVar10 + 0x4c),pHVar5,iVar9,iVar6,DVar19);
                        }
                        iVar6 = (**(code **)(*local_90 + 0x20))();
                        if ((iVar6 - local_64 < local_4c + local_84) && (-1 < local_84)) {
                          iVar6 = (**(code **)(*local_90 + 0x20))();
                          local_20 = local_4c - (iVar6 - local_64);
                          DVar19 = 0xcc0020;
                          iVar9 = (local_4c + local_84) - local_20;
                          iVar10 = local_58 + local_88;
                          FUN_0043b8dc(local_90);
                          pHVar5 = (HDC)FUN_00436ed0();
                          iVar6 = local_20;
                          iVar7 = FUN_0045d7d8(local_c,iVar16);
                          BitBlt(local_28,local_58,local_4c - local_20,*(int *)(iVar7 + 0x48),iVar6,
                                 pHVar5,iVar10,iVar9,DVar19);
                        }
                        iVar6 = (**(code **)(*local_90 + 0x2c))();
                        if ((iVar6 - local_68 < local_50 + local_88) && (-1 < local_88)) {
                          iVar6 = (**(code **)(*local_90 + 0x2c))();
                          local_20 = local_50 - (iVar6 - local_68);
                          DVar19 = 0xcc0020;
                          iVar6 = local_54 + local_84;
                          iVar9 = (local_50 + local_88) - local_20;
                          FUN_0043b8dc(local_90);
                          pHVar5 = (HDC)FUN_00436ed0();
                          iVar10 = FUN_0045d7d8(local_c,iVar16);
                          BitBlt(local_28,local_50 - local_20,local_54,local_20,
                                 *(int *)(iVar10 + 0x4c),pHVar5,iVar9,iVar6,DVar19);
                        }
                      }
                    }
                    else {
                      FUN_0045d7d8(local_c,iVar16);
                      uVar3 = FUN_0051c07c();
                      uVar4 = FUN_0045d7d8(local_c,iVar16);
                      FUN_00459b50(uVar4,&local_a0);
                      FUN_00510860(local_28,&local_a0,uVar3);
                    }
                  }
                  iVar16 = iVar16 + 1;
                  iVar2 = iVar2 + -1;
                } while (iVar2 != 0);
              }
            }
            local_18 = SaveDC(local_28);
            uVar3 = FUN_0045d7d8(local_c,local_1c);
            FUN_00459b50(uVar3,&local_a0);
            BVar12 = RectVisible(local_8,&local_a0);
            if (BVar12 == 0) {
              uVar3 = FUN_0045d7d8(local_c,local_1c);
              FUN_0051ca00(uVar3,0x16,0);
            }
            iVar2 = FUN_0045d7d8(local_c,local_1c);
            uVar3 = *(undefined4 *)(iVar2 + 0x44);
            iVar2 = FUN_0045d7d8(local_c,local_1c);
            FUN_00458aec(local_28,*(undefined4 *)(iVar2 + 0x40),uVar3);
            iVar2 = FUN_0045d7d8(local_c,local_1c);
            iVar2 = *(int *)(iVar2 + 0x4c);
            iVar16 = FUN_0045d7d8(local_c,local_1c);
            IntersectClipRect(local_28,0,0,*(int *)(iVar16 + 0x48),iVar2);
            if ((*(byte *)(local_c + 0x54) & 0x80) != 0) {
              iVar2 = FUN_0045d7d8(local_c,local_1c);
              uVar14 = *(ushort *)(iVar2 + 0x54) | DAT_0051c9d8;
              iVar2 = FUN_0045d7d8(local_c,local_1c);
              *(ushort *)(iVar2 + 0x54) = uVar14;
            }
            uVar3 = *in_FS_OFFSET;
            *in_FS_OFFSET = auStack_ae + -0x16;
            uVar4 = FUN_0045d7d8(local_c,local_1c);
            cVar1 = FUN_00404544(uVar4,PTR_PTR_0048344c);
            if ((cVar1 != '\0') && ((*(byte *)(local_c + 0x1c) & 0x10) != 0)) {
              local_38 = (int *)FUN_0045d7d8(local_c,local_1c);
              FUN_004369bc(local_38[0x58]);
              FUN_00436f50(local_38[0x58],local_28);
              uVar3 = *in_FS_OFFSET;
              *in_FS_OFFSET = auStackY_15c + 0x8c;
              (**(code **)(*local_38 + 0x8c))();
              *in_FS_OFFSET = uVar3;
              FUN_00436f50(local_38[0x58],0,puVar17);
              FUN_00436da4(local_38[0x58]);
              return;
            }
            uVar4 = FUN_0045d7d8(local_c,local_1c);
            FUN_0045b388(uVar4,0xf,local_28);
            *in_FS_OFFSET = uVar3;
            if ((*(byte *)(local_c + 0x54) & 0x80) != 0) {
              iVar2 = FUN_0045d7d8(local_c,local_1c,puVar20);
              uVar15 = ~DAT_0051c9d8;
              uVar14 = *(ushort *)(iVar2 + 0x54);
              iVar2 = FUN_0045d7d8(local_c,local_1c);
              *(ushort *)(iVar2 + 0x54) = uVar15 & uVar14;
            }
            iVar2 = FUN_0045d7d8(local_c,local_1c);
            iVar2 = -*(int *)(iVar2 + 0x44);
            iVar16 = FUN_0045d7d8(local_c,local_1c);
            FUN_00458aec(local_28,-*(int *)(iVar16 + 0x40),iVar2);
            RestoreDC(local_28,local_18);
            return;
          }
          local_1c = local_1c + 1;
        } while (local_1c < local_24);
      }
      if ((local_31 != '\0') && (iVar2 = 0, 0 < local_24)) {
        do {
          puVar17 = (undefined1 *)((int)register0x00000010 + -4);
          FUN_0045d7d8(local_c,iVar2);
          cVar1 = FUN_0051c100();
          if (cVar1 != '\0') {
            iVar16 = FUN_0045d7d8(local_c,iVar2,puVar17);
            iVar16 = *(int *)(iVar16 + 0x44) + local_10;
            iVar6 = FUN_0045d7d8(local_c,iVar2);
            CVar13 = GetPixel(local_28,*(int *)(iVar6 + 0x40) + local_14,iVar16);
            if (CVar13 != 0xff00ff) {
              DVar19 = 0xcc0020;
              iVar16 = FUN_0045d7d8(local_c,iVar2);
              iVar16 = *(int *)(iVar16 + 0x44);
              iVar6 = FUN_0045d7d8(local_c,iVar2);
              iVar6 = *(int *)(iVar6 + 0x40);
              pHVar5 = local_28;
              iVar9 = FUN_0045d7d8(local_c,iVar2);
              iVar9 = *(int *)(iVar9 + 0x4c);
              iVar10 = FUN_0045d7d8(local_c,iVar2);
              iVar10 = *(int *)(iVar10 + 0x48);
              iVar7 = FUN_0045d7d8(local_c,iVar2);
              iVar7 = *(int *)(iVar7 + 0x44) + local_10;
              iVar8 = FUN_0045d7d8(local_c,iVar2);
              BitBlt(local_8,*(int *)(iVar8 + 0x40) + local_14,iVar7,iVar10,iVar9,pHVar5,iVar6,
                     iVar16,DVar19);
            }
          }
          iVar2 = iVar2 + 1;
        } while (iVar2 < local_24);
      }
      *in_FS_OFFSET = uVar3;
      if (local_31 != '\0') {
        SelectObject(local_28,local_30);
        DeleteDC(local_28);
        DeleteObject(local_2c);
      }
      return;
    }
    PTR_LAB_00408cff_1_0077ae60._0_1_ = '\0';
  }
  return;
}

