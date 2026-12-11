// rea decompile_all
// name: FUN_0054ef50
// address: 0x54ef50
// body: available
// range: 0x54ef50-0x54f523 inclusive
// range: 0x54f52b-0x54f551 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x54ef75 (push 0x54f552 followed by fs-segment stack chaining); handler 0x54f552 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x54f055 (push 0x54f524 followed by fs-segment stack chaining); handler 0x54f524 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0054ef50(int param_1,HDC param_2)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  HDC pHVar4;
  int iVar5;
  HDC pHVar6;
  undefined4 *in_FS_OFFSET;
  char cVar7;
  byte bVar8;
  int aiStackY_1850 [1440];
  int iVar9;
  int yDest;
  int iVar10;
  int iVar11;
  undefined4 uVar12;
  LONG LVar13;
  undefined4 uVar14;
  LONG LVar15;
  int *piVar16;
  undefined1 *puVar17;
  undefined4 uVar18;
  undefined4 uVar19;
  tagRECT *ptVar20;
  DWORD DVar21;
  undefined4 uStack_1a4;
  undefined1 *puStack_1a0;
  undefined1 *puStack_19c;
  undefined4 uStack_198;
  undefined1 *puStack_194;
  undefined1 *puStack_190;
  undefined1 local_17c [8];
  byte local_174 [256];
  int local_74;
  int local_70 [3];
  tagRECT local_64;
  undefined1 local_54 [36];
  int local_30;
  char local_29;
  undefined4 local_28;
  undefined4 local_24;
  int *local_20;
  double local_1c;
  int local_14;
  int local_10;
  HDC local_c;
  undefined4 local_8;
  
  bVar8 = 0;
  puStack_190 = local_54 + 0x50;
  local_24 = 0;
  local_28 = 0;
  puStack_194 = &LAB_0054f552;
  uStack_198 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_198;
  puVar17 = local_54 + 0x50;
  local_c = param_2;
  local_8 = param_1;
  if (*(int *)(param_1 + 0x17c) != 0) {
    puStack_19c = (undefined1 *)0x54ef90;
    iVar1 = FUN_0045f614(param_1);
    puVar17 = puStack_190;
    if (0 < iVar1) {
      puStack_19c = (undefined1 *)0x54efaa;
      FUN_004042fc(*(undefined4 *)PTR_PTR_00786794,local_174);
      cVar7 = local_174[0] == 0xffffffff;
      puStack_19c = (undefined1 *)0x54efbf;
      FUN_00403a3c(local_174,&DAT_0054f560);
      if (cVar7 == '\0') {
        local_10 = 0xc;
      }
      else {
        local_10 = 0x17;
      }
      puStack_19c = (undefined1 *)0x54efe1;
      local_29 = cVar7;
      iVar1 = FUN_0045f580(local_8);
      puVar17 = puStack_190;
      if (-1 < iVar1 + -1) {
        local_14 = 0;
        local_30 = iVar1;
        do {
          puStack_19c = (undefined1 *)0x54f000;
          iVar1 = FUN_0045f594(local_8,local_14);
          if (*(char *)(iVar1 + 0x57) != '\0') {
            puStack_19c = (undefined1 *)0x54f015;
            uVar2 = FUN_0045f594(local_8,local_14);
            puStack_19c = (undefined1 *)0x54f01d;
            FUN_00459b50(uVar2,&local_74);
            puStack_19c = (undefined1 *)0x54f02c;
            FUN_00407c24(&local_74,0,-local_10);
            local_70[2] = local_70[0] + local_10;
            puStack_19c = (undefined1 *)0x54f03f;
            uVar2 = FUN_0055aa54(&local_74,0);
            puStack_19c = (undefined1 *)0x54f047;
            local_20 = (int *)FUN_00515d88(uVar2,local_10);
            puStack_1a0 = &LAB_0054f524;
            uStack_1a4 = *in_FS_OFFSET;
            *in_FS_OFFSET = &uStack_1a4;
            if (local_29 == '\0') {
              puStack_19c = local_54 + 0x50;
              uVar2 = FUN_0056d940(*(undefined4 *)(local_8 + 0x228));
              iVar1 = FUN_00566eac(uVar2,s_GRIPV_0054f59c);
              if (iVar1 < 0) {
                uVar2 = FUN_0056d940(*(undefined4 *)(local_8 + 0x228));
                iVar1 = FUN_00566eac(uVar2,s_GRIPH_0054f5ac);
                FUN_00405374(&local_28,s_GRIPH_0054f5ac);
              }
              else {
                FUN_00405374(&local_28,s_GRIPV_0054f59c);
              }
            }
            else {
              puStack_19c = local_54 + 0x50;
              uVar2 = FUN_0056d940(*(undefined4 *)(local_8 + 0x228));
              iVar1 = FUN_00566eac(uVar2,s_DRAGBAR_0054f57c);
              if (iVar1 < 0) {
                uVar2 = FUN_0056d940(*(undefined4 *)(local_8 + 0x228));
                iVar1 = FUN_00566eac(uVar2,s_PANEL_0054f58c);
                FUN_00405374(&local_28,s_PANEL_0054f58c);
              }
              else {
                FUN_00405374(&local_28,s_DRAGBAR_0054f57c);
              }
            }
            if (-1 < iVar1) {
              FUN_0055af0c(*(undefined4 *)(*(int *)(local_8 + 0x228) + 0x4c),0,0,local_54);
              uVar19 = 1;
              uVar2 = 0;
              piVar16 = &local_74;
              FUN_00407b80(0,0,local_17c,piVar16,0,1);
              FUN_0050e9fc(iVar1,local_28,local_54,0xffffffff,0xffffffff,0,
                           *(undefined4 *)(*(int *)(local_8 + 0x228) + 0x4c),local_17c,piVar16,uVar2
                           ,uVar19);
              if (local_29 != '\0') {
                uVar2 = FUN_0045f594(local_8,local_14);
                cVar7 = FUN_0055afe0(uVar2,s_Caption_0054f5bc);
                if (cVar7 != '\0') {
                  uVar2 = FUN_0045f594(local_8,local_14);
                  FUN_00423e70(uVar2,s_Caption_0054f5bc,&local_24);
                  local_64.left = local_74;
                  local_70[(uint)bVar8 * -2 + 4] = local_70[(uint)bVar8 * -2];
                  *(int *)(local_54 + (uint)bVar8 * -8 + (uint)bVar8 * -8 + -8) =
                       local_70[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 1];
                  *(int *)((int)(local_54 + (uint)bVar8 * -8 + (uint)bVar8 * -8 + -8) +
                          ((uint)bVar8 * -2 + 1) * 4) =
                       (local_70 + (uint)bVar8 * -2 + (uint)bVar8 * -2 + 1)[(uint)bVar8 * -2 + 1];
                  InflateRect(&local_64,-5,-5);
                  local_64.right = local_64.right + -0x12;
                  ptVar20 = &local_64;
                  uVar18 = 0x8004;
                  uVar14 = 0;
                  uVar12 = 0;
                  uVar2 = FUN_0043b8dc(*(undefined4 *)(*(int *)(local_8 + 0x228) + 0x4c));
                  uVar19 = FUN_0040579c(local_24);
                  FUN_00511c24(uVar2,uVar19,1,uVar12,uVar14,iVar1,uVar18,ptVar20);
                }
              }
            }
            iVar1 = FUN_0056d940(*(undefined4 *)(local_8 + 0x228));
            if (*(int *)(iVar1 + 0x7a24) < 0) {
              iVar1 = FUN_0056d940(*(undefined4 *)(local_8 + 0x228));
              iVar1 = *(int *)(iVar1 + 0x7a0c);
            }
            else {
              iVar1 = FUN_0056d940(*(undefined4 *)(local_8 + 0x228));
              iVar1 = *(int *)(iVar1 + 0x7a24);
            }
            if (-1 < iVar1) {
              iVar3 = FUN_0056d940(*(undefined4 *)(local_8 + 0x228));
              uVar2 = FUN_004b5f40(*(int *)(iVar3 + 0x788c) + iVar1 * 0x38);
              (**(code **)(*local_20 + 0x40))(local_20,uVar2);
              iVar3 = FUN_0056d940(*(undefined4 *)(local_8 + 0x228));
              uVar2 = FUN_004b5f78(*(int *)(iVar3 + 0x788c) + iVar1 * 0x38);
              (**(code **)(*local_20 + 0x34))(local_20,uVar2);
              iVar3 = (**(code **)(*local_20 + 0x20))();
              if (local_10 < iVar3) {
                iVar3 = (**(code **)(*local_20 + 0x20))();
                local_1c = (double)local_10 / (double)iVar3;
              }
              else {
                local_1c = 1.0;
              }
              (**(code **)(*local_20 + 0x2c))();
              iVar3 = FUN_004034f4();
              (**(code **)(*local_20 + 0x20))();
              local_64.bottom = FUN_004034f4();
              local_64.top = local_10 - local_64.bottom >> 1;
              if (local_64.top < 0) {
                local_64.top = local_64.top + (uint)((local_10 - local_64.bottom & 1U) != 0);
              }
              local_64.top = local_64.top + local_70[0];
              local_64.bottom = local_64.bottom + local_64.top;
              local_64.right = local_70[1] - (local_64.top - local_70[0]);
              local_64.left = local_64.right - iVar3;
              FUN_0055af0c(*(undefined4 *)(*(int *)(local_8 + 0x228) + 0x4c),local_64.left,
                           local_64.top,local_54);
              if (local_1c == (double)_DAT_0054f5c4) {
                DVar21 = 0xcc0020;
                LVar13 = local_64.left;
                LVar15 = local_64.top;
                FUN_0043b8dc(*(undefined4 *)(*(int *)(local_8 + 0x228) + 0x4c));
                pHVar4 = (HDC)FUN_00436ed0();
                iVar3 = (**(code **)(*local_20 + 0x20))();
                iVar5 = (**(code **)(*local_20 + 0x2c))();
                iVar11 = 0;
                iVar10 = 0;
                FUN_0043b8dc(local_20);
                pHVar6 = (HDC)FUN_00436ed0();
                BitBlt(pHVar6,iVar10,iVar11,iVar5,iVar3,pHVar4,LVar13,LVar15,DVar21);
                uVar2 = 1;
                iVar3 = FUN_0056d940(*(undefined4 *)(local_8 + 0x228));
                iVar1 = *(int *)(iVar3 + 0x788c) + iVar1 * 0x38;
                puVar17 = local_54;
                FUN_00407b80(0,0,local_17c,puVar17,iVar1,uVar2);
                FUN_00525ecc(local_20,local_17c,0,puVar17,iVar1,uVar2);
                DVar21 = 0xcc0020;
                iVar10 = 0;
                iVar5 = 0;
                FUN_0043b8dc(local_20);
                pHVar4 = (HDC)FUN_00436ed0();
                iVar1 = (**(code **)(*local_20 + 0x20))();
                iVar3 = (**(code **)(*local_20 + 0x2c))();
                BitBlt(local_c,local_64.left,local_64.top,iVar3,iVar1,pHVar4,iVar5,iVar10,DVar21);
              }
              else {
                DVar21 = 0xcc0020;
                iVar3 = FUN_0055aa68(&local_64,0);
                iVar5 = FUN_0055aa54(&local_64,0);
                LVar13 = local_64.left;
                LVar15 = local_64.top;
                FUN_0043b8dc(*(undefined4 *)(*(int *)(local_8 + 0x228) + 0x4c));
                pHVar4 = (HDC)FUN_00436ed0();
                iVar10 = (**(code **)(*local_20 + 0x20))();
                iVar11 = (**(code **)(*local_20 + 0x2c))();
                yDest = 0;
                iVar9 = 0;
                FUN_0043b8dc(local_20);
                pHVar6 = (HDC)FUN_00436ed0();
                StretchBlt(pHVar6,iVar9,yDest,iVar11,iVar10,pHVar4,LVar13,LVar15,iVar5,iVar3,DVar21)
                ;
                uVar2 = 1;
                iVar3 = FUN_0056d940(*(undefined4 *)(local_8 + 0x228));
                iVar1 = *(int *)(iVar3 + 0x788c) + iVar1 * 0x38;
                puVar17 = local_54;
                FUN_00407b80(0,0,local_17c,puVar17,iVar1,uVar2);
                FUN_00525ecc(local_20,local_17c,0,puVar17,iVar1,uVar2);
                DVar21 = 0xcc0020;
                iVar1 = (**(code **)(*local_20 + 0x20))();
                iVar3 = (**(code **)(*local_20 + 0x2c))();
                iVar9 = 0;
                iVar11 = 0;
                FUN_0043b8dc(local_20);
                pHVar4 = (HDC)FUN_00436ed0();
                iVar5 = FUN_0055aa68(&local_64,0);
                iVar10 = FUN_0055aa54(&local_64,0);
                StretchBlt(local_c,local_64.left,local_64.top,iVar10,iVar5,pHVar4,iVar11,iVar9,iVar3
                           ,iVar1,DVar21);
              }
            }
            puVar17 = puStack_19c;
            *in_FS_OFFSET = uStack_1a4;
            puStack_19c = (undefined1 *)0x54f52b;
            puStack_1a0 = (undefined1 *)0x54f523;
            FUN_004043ac(local_20,uStack_1a4,puVar17);
            return;
          }
          local_14 = local_14 + 1;
          local_30 = local_30 + -1;
          puVar17 = puStack_190;
        } while (local_30 != 0);
      }
    }
  }
  puStack_190 = puVar17;
  puVar17 = puStack_190;
  *in_FS_OFFSET = uStack_198;
  puStack_190 = &LAB_0054f559;
  puStack_194 = (undefined1 *)0x54f551;
  FUN_00405300(&local_28,2,puVar17);
  return;
}

