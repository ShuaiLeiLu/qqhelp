// rea decompile_all
// name: FUN_0054c630
// address: 0x54c630
// body: available
// range: 0x54c630-0x54cb5d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x54c64e (push 0x54cb5e followed by fs-segment stack chaining); handler 0x54cb5e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0054c630(int param_1)

{
  int *piVar1;
  bool bVar2;
  char cVar3;
  int iVar4;
  HWND hWnd;
  BOOL BVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  HDC hdcSrc;
  int iVar8;
  HDC hdc;
  undefined4 uVar9;
  undefined4 *in_FS_OFFSET;
  bool bVar10;
  int iVar11;
  int iVar12;
  undefined1 *puVar13;
  undefined1 *puVar14;
  int iVar15;
  undefined4 uVar16;
  int y1;
  undefined *puVar17;
  DWORD rop;
  undefined4 uStack_b8;
  undefined1 *puStack_b4;
  undefined1 *puStack_b0;
  undefined1 local_9c [16];
  undefined1 local_8c [8];
  undefined1 local_84 [36];
  undefined1 local_60 [16];
  undefined4 local_50;
  undefined4 local_4c;
  int local_48;
  undefined4 local_44;
  undefined1 local_2c;
  undefined1 local_28 [16];
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_b0 = local_28 + 0x24;
  local_50 = 0;
  puStack_b4 = &LAB_0054cb5e;
  uStack_b8 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_b8;
  local_8 = -1;
  if ((*(int *)(param_1 + 0x5c) == 0) && (puVar14 = local_28 + 0x24, *(int *)(param_1 + 0x6c) != 0))
  goto LAB_0054cb48;
  FUN_0054c3fc(param_1,local_28);
  iVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x4c));
  if (((*(char *)(*(int *)(iVar4 + 0x80) + 4) == '\0') || (*(int *)(param_1 + 0x5c) != 1)) ||
     ((iVar4 = *(int *)(*(int *)(param_1 + 0x54) + 0x24), 1 < iVar4 - 8U && (iVar4 != 0x14)))) {
    bVar2 = false;
  }
  else {
    bVar2 = true;
  }
  iVar4 = *(int *)(*(int *)(param_1 + 0x4c) + 0x48);
  cVar3 = FUN_00404544(iVar4,PTR_PTR_0052e690);
  if ((cVar3 == '\0') || (*(int *)(*(int *)(param_1 + 0x54) + 0x24) != 8)) {
LAB_0054c6ea:
    iVar4 = *(int *)(*(int *)(param_1 + 0x54) + 4);
  }
  else {
    hWnd = (HWND)FUN_00460b1c(*(undefined4 *)(iVar4 + 0x264));
    BVar5 = IsIconic(hWnd);
    if (BVar5 == 0) goto LAB_0054c6ea;
    iVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x4c));
    iVar4 = *(int *)(iVar4 + 0x7a18);
  }
  if (iVar4 < 0) {
    bVar2 = false;
  }
  bVar10 = false;
  if (bVar2) {
    FUN_0056d940(*(undefined4 *)(param_1 + 0x4c));
    FUN_0040565c(&local_50,3);
    uVar7 = local_50;
    uVar6 = FUN_0056d940(*(undefined4 *)(param_1 + 0x4c));
    local_8 = FUN_0056725c(uVar6,s_GLOBALINFO_0054cb90,uVar7);
    bVar10 = local_8 != -1;
  }
  if (*(int *)(param_1 + 0x6c) == 0) {
    uVar7 = FUN_0055aa68(local_28,1);
    uVar6 = FUN_0055aa54(local_28,1);
    uVar7 = FUN_00515d88(uVar6,uVar7);
    *(undefined4 *)(param_1 + 0x6c) = uVar7;
  }
  if (bVar10) {
    iVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x4c));
    cVar3 = FUN_005606c0(iVar4,local_8);
    if (cVar3 != '\0') {
      rop = 0xcc0020;
      y1 = 0;
      iVar15 = 0;
      FUN_0043b8dc(*(undefined4 *)(*(int *)(iVar4 + 0x788c) + local_8 * 0x38));
      hdcSrc = (HDC)FUN_00436ed0();
      iVar4 = (**(code **)(**(int **)(param_1 + 0x6c) + 0x20))();
      iVar8 = (**(code **)(**(int **)(param_1 + 0x6c) + 0x2c))();
      iVar12 = 0;
      iVar11 = 0;
      FUN_0043b8dc(*(undefined4 *)(param_1 + 0x6c));
      hdc = (HDC)FUN_00436ed0();
      BitBlt(hdc,iVar11,iVar12,iVar8,iVar4,hdcSrc,iVar15,y1,rop);
    }
  }
  else {
    local_48 = *(int *)(*(int *)(param_1 + 0x54) + 8);
    local_44 = *(undefined4 *)(*(int *)(param_1 + 0x54) + 0xc);
    iVar8 = *(int *)(*(int *)(param_1 + 0x4c) + 0x48);
    cVar3 = FUN_00404544(iVar8,PTR_PTR_0052e690);
    if ((cVar3 == '\0') || (*(int *)(iVar8 + 0x38) == 0)) {
      local_4c = *(undefined4 *)(*(int *)(param_1 + 0x4c) + 0x4c);
    }
    else {
      iVar11 = (**(code **)(**(int **)(*(int *)(*(int *)(param_1 + 0x4c) + 0x48) + 0x38) + 0x2c))();
      iVar8 = FUN_0053afd0(iVar8);
      local_48 = local_48 - ((iVar8 - iVar11) + -1);
      local_4c = *(undefined4 *)(*(int *)(*(int *)(param_1 + 0x4c) + 0x48) + 0x38);
    }
    local_2c = 1;
    uVar9 = 0xff;
    uVar7 = (**(code **)(**(int **)(param_1 + 0x6c) + 0x20))();
    puVar14 = local_60;
    piVar1 = *(int **)(param_1 + 0x6c);
    uVar6 = (**(code **)(*piVar1 + 0x2c))();
    FUN_00407b64(0,0,uVar6,puVar14,uVar7);
    FUN_005239c8(piVar1,local_60,0,uVar9);
    uVar9 = 0x1fffffff;
    uVar7 = (**(code **)(**(int **)(param_1 + 0x6c) + 0x20))();
    puVar14 = local_60;
    piVar1 = *(int **)(param_1 + 0x6c);
    uVar6 = (**(code **)(*piVar1 + 0x2c))();
    FUN_00407b64(0,0,uVar6,puVar14,uVar7);
    FUN_00523bc4(piVar1,local_60,0,uVar9);
    if (-1 < iVar4) {
      uVar7 = 1;
      iVar8 = FUN_0056d940(*(undefined4 *)(param_1 + 0x4c));
      iVar8 = *(int *)(iVar8 + 0x788c) + iVar4 * 0x38;
      FUN_0055af0c(*(undefined4 *)(param_1 + 0x6c),0,0,local_84);
      puVar14 = local_84;
      FUN_00407b80(0,0,local_8c,puVar14,iVar8,uVar7);
      FUN_00525ecc(*(undefined4 *)(param_1 + 0x6c),local_8c,**(undefined4 **)(param_1 + 0x54),
                   puVar14,iVar8,uVar7);
    }
    if (*(int *)(param_1 + 0x48) == 0) {
      if (-1 < iVar4) {
        iVar8 = FUN_0056d940(*(undefined4 *)(param_1 + 0x4c));
        if (*(short *)(*(int *)(iVar8 + 0x788c) + 0x1e + iVar4 * 0x38) != 0) goto LAB_0054c990;
      }
      cVar3 = FUN_0050b4d0(*(undefined4 *)(param_1 + 0x6c),&local_10,&local_18);
      if (cVar3 != '\0') {
        iVar4 = (**(code **)(**(int **)(param_1 + 0x6c) + 0x20))();
        if (-1 < iVar4 + -1) {
          local_c = 0;
          do {
            local_14 = local_18 * local_c + local_10;
            iVar8 = (**(code **)(**(int **)(param_1 + 0x6c) + 0x2c))();
            if (-1 < iVar8 + -1) {
              iVar11 = 0;
              do {
                piVar1 = (int *)(local_14 + iVar11 * 4);
                if (*piVar1 == 0xff00ff) {
                  *(undefined1 *)((int)piVar1 + 3) = 0xff;
                }
                iVar11 = iVar11 + 1;
                iVar8 = iVar8 + -1;
              } while (iVar8 != 0);
            }
            local_c = local_c + 1;
            iVar4 = iVar4 + -1;
          } while (iVar4 != 0);
        }
      }
    }
  }
LAB_0054c990:
  iVar4 = *(int *)(*(int *)(param_1 + 0x4c) + 0x48);
  cVar3 = FUN_00404544(iVar4,PTR_PTR_0052e690);
  puVar14 = puStack_b0;
  if (cVar3 != '\0') {
    iVar8 = FUN_00429bc8(*(undefined4 *)(iVar4 + 0x44));
    cVar3 = FUN_0055a91c(*(undefined4 *)(*(int *)(param_1 + 0x54) + 0x24),1000,iVar8 + 999);
    puVar14 = puStack_b0;
    if (cVar3 != '\0') {
      iVar4 = FUN_00547c0c(*(undefined4 *)(iVar4 + 0x44),
                           *(int *)(*(int *)(param_1 + 0x54) + 0x24) + -1000);
      cVar3 = (**(code **)(**(int **)(iVar4 + 0x14) + 0x1c))();
      puVar14 = puStack_b0;
      if (cVar3 == '\0') {
        cVar3 = FUN_0043b9c8(*(undefined4 *)(iVar4 + 0x14));
        if (cVar3 == '\a') {
          iVar8 = (**(code **)(**(int **)(param_1 + 0x6c) + 0x2c))();
          iVar11 = (**(code **)(**(int **)(iVar4 + 0x14) + 0x2c))();
          iVar12 = iVar8 - iVar11 >> 1;
          if (iVar12 < 0) {
            iVar12 = iVar12 + (uint)((iVar8 - iVar11 & 1U) != 0);
          }
          iVar8 = (**(code **)(**(int **)(param_1 + 0x6c) + 0x20))();
          iVar11 = (**(code **)(**(int **)(iVar4 + 0x14) + 0x20))();
          local_c = iVar8 - iVar11 >> 1;
          if (local_c < 0) {
            local_c = local_c + (uint)((iVar8 - iVar11 & 1U) != 0);
          }
          if (**(int **)(param_1 + 0x54) == 2) {
            iVar12 = iVar12 + 1;
            local_c = local_c + 1;
          }
          uVar7 = *(undefined4 *)(iVar4 + 0x14);
          uVar16 = 1;
          puVar17 = PTR_DAT_00786d20;
          uVar6 = (**(code **)(**(int **)(iVar4 + 0x14) + 0x20))();
          puVar14 = local_60;
          uVar9 = (**(code **)(**(int **)(iVar4 + 0x14) + 0x2c))();
          FUN_00407b64(0,0,uVar9,puVar14,uVar6);
          puVar14 = local_60;
          iVar8 = (**(code **)(**(int **)(iVar4 + 0x14) + 0x20))();
          iVar8 = iVar8 + local_c;
          puVar13 = local_9c;
          iVar4 = (**(code **)(**(int **)(iVar4 + 0x14) + 0x2c))();
          FUN_00407b64(iVar12,local_c,iVar4 + iVar12,puVar13,iVar8);
          FUN_00513174(local_9c,puVar14,*(undefined4 *)(param_1 + 0x6c),uVar16,puVar17,uVar7);
          puVar14 = puStack_b0;
        }
        else {
          iVar8 = FUN_0055aa68(*(int *)(param_1 + 0x54) + 8,0);
          iVar11 = (**(code **)(**(int **)(iVar4 + 0x14) + 0x20))();
          iVar12 = iVar8 - iVar11 >> 1;
          if (iVar12 < 0) {
            iVar12 = iVar12 + (uint)((iVar8 - iVar11 & 1U) != 0);
          }
          iVar12 = iVar12 + (uint)(**(int **)(param_1 + 0x54) == 2);
          iVar8 = (**(code **)(**(int **)(iVar4 + 0x14) + 0x20))();
          iVar8 = iVar8 + -1;
          uVar7 = FUN_0043b8dc(*(undefined4 *)(iVar4 + 0x14));
          uVar7 = FUN_00436e38(uVar7,0,iVar8,iVar12);
          piVar1 = *(int **)(param_1 + 0x54);
          iVar8 = FUN_0055aa54(piVar1 + 2,0);
          iVar11 = (**(code **)(**(int **)(iVar4 + 0x14) + 0x2c))();
          iVar15 = iVar8 - iVar11 >> 1;
          if (iVar15 < 0) {
            iVar15 = iVar15 + (uint)((iVar8 - iVar11 & 1U) != 0);
          }
          FUN_00515364(*(undefined4 *)(param_1 + 0x6c),*(undefined4 *)(iVar4 + 0x14),
                       iVar15 + (uint)(*piVar1 == 2),uVar7,iVar12);
          puVar14 = puStack_b0;
        }
      }
    }
  }
LAB_0054cb48:
  puStack_b0 = puVar14;
  puVar14 = puStack_b0;
  *in_FS_OFFSET = uStack_b8;
  puStack_b0 = &LAB_0054cb65;
  puStack_b4 = (undefined1 *)0x54cb5d;
  FUN_004052dc(&local_50,uStack_b8,puVar14);
  return;
}

