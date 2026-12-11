// rea decompile_all
// name: FUN_004e0c10
// address: 0x4e0c10
// body: available
// range: 0x4e0c10-0x4e10b9 inclusive
// range: 0x4e10d7-0x4e1287 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4e0c43 (push 0x4e1288 followed by fs-segment stack chaining); handler 0x4e1288 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4e1037 (push 0x4e10ba followed by fs-segment stack chaining); handler 0x4e10ba lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004e0c10(int param_1,int param_2,int *param_3,HDC param_4,uint param_5)

{
  char cVar1;
  int iVar2;
  HWND pHVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  HDC hdc;
  HDC pHVar6;
  HGDIOBJ h;
  undefined4 uVar7;
  undefined4 uVar8;
  int iVar9;
  int iVar10;
  uint *in_FS_OFFSET;
  int iVar11;
  int *piVar12;
  undefined1 *puVar13;
  uint uVar14;
  tagRECT *lprc;
  DWORD DVar15;
  undefined4 uStack_a0;
  undefined1 *puStack_9c;
  undefined1 *puStack_98;
  undefined4 local_88;
  undefined1 local_84 [8];
  undefined1 local_7c [16];
  undefined4 local_6c;
  int local_68;
  int local_64;
  undefined4 local_60;
  char local_4c;
  tagRECT local_48;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  undefined4 local_24;
  int local_20;
  undefined4 local_1c;
  uint local_18;
  uint local_14;
  int local_10;
  int *local_c;
  undefined4 local_8;
  
  puStack_98 = local_7c + 0x78;
  local_88 = 0;
  local_24 = 0;
  local_48.left = *param_3;
  local_48.top = param_3[1];
  local_48.right = param_3[2];
  local_48.bottom = param_3[3];
  puStack_9c = &LAB_004e1288;
  uStack_a0 = *in_FS_OFFSET;
  *in_FS_OFFSET = (uint)&uStack_a0;
  local_18 = 0x960;
  iVar2 = *(int *)(param_1 + 0x6c);
  local_28 = *(int *)(iVar2 + 0x44);
  puVar13 = local_7c + 0x78;
  local_38 = local_48.left;
  local_34 = local_48.top;
  local_30 = local_48.right;
  local_2c = local_48.bottom;
  local_8 = param_2;
  if (*(char *)(iVar2 + 0x80) != '\0') {
    FUN_004d6fd8(iVar2,*(undefined4 *)(param_1 + 0x54),0);
    puVar13 = puStack_98;
  }
  puStack_98 = puVar13;
  local_c = (int *)FUN_00515d88(local_30,local_2c);
  iVar2 = FUN_0043b8dc(local_c);
  (**(code **)(**(int **)(iVar2 + 0xc) + 8))
            (*(int **)(iVar2 + 0xc),*(undefined4 *)(local_28 + 0x68));
  if ((param_5 & 0x1000) == 0) {
    local_6c = 0;
    local_4c = '\0';
    local_60 = *(undefined4 *)(param_1 + 0xb4);
    iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
    local_14 = (uint)(1 < *(int *)(*(int *)(iVar2 + 0x7894) + 8 +
                                  *(int *)(*(int *)(param_1 + 0x6c) + 0x34) * 300));
    goto LAB_004e0d44;
  }
  FUN_0055af0c(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c),local_38,local_34);
  cVar1 = FUN_0056d5dc(*(undefined4 *)(param_1 + 0x6c));
  if (cVar1 == '\0') {
    pHVar3 = GetFocus();
    if (pHVar3 != (HWND)0x0) {
      cVar1 = FUN_004045b4(local_28);
      if (cVar1 != '\0') goto LAB_004e0ce3;
    }
    if (*(char *)(*(int *)(param_1 + 0x6c) + 0x54) != '\0') goto LAB_004e0ce3;
  }
  else {
LAB_004e0ce3:
    iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
    if (1 < *(int *)(*(int *)(iVar2 + 0x7894) + 8 + *(int *)(*(int *)(param_1 + 0x6c) + 0x34) * 300)
       ) {
      local_14 = 1;
      goto LAB_004e0d44;
    }
  }
  local_14 = 0;
LAB_004e0d44:
  (**(code **)(**(int **)(local_28 + 0x23c) + 0xc))(*(int **)(local_28 + 0x23c),local_8,&local_24);
  if ((param_5 & 1) == 0) {
    local_10 = -1;
    iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
    uVar4 = *(undefined4 *)
             (*(int *)(iVar2 + 0x7894) + *(int *)(*(int *)(param_1 + 0x6c) + 0x34) * 300 + 0xc +
             local_14 * 0x38);
    iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
    FUN_00435d60(*(undefined4 *)(*(int *)(local_28 + 0x208) + 0xc),
                 *(undefined4 *)
                  (*(int *)(iVar2 + 0x7894) + *(int *)(*(int *)(param_1 + 0x6c) + 0x34) * 300 + 0x10
                  + local_14 * 0x38));
    if (local_4c == '\0') {
      FUN_0043b8dc(local_c);
      uVar5 = FUN_00436ed0();
      FUN_00510860(uVar5,&local_38,uVar4);
    }
    else {
      DVar15 = 0xcc0020;
      FUN_0043b8dc(local_6c);
      pHVar6 = (HDC)FUN_00436ed0();
      iVar9 = (**(code **)(*local_c + 0x20))();
      iVar10 = (**(code **)(*local_c + 0x2c))();
      iVar2 = local_38;
      iVar11 = local_34;
      FUN_0043b8dc(local_c);
      hdc = (HDC)FUN_00436ed0();
      BitBlt(hdc,iVar2,iVar11,iVar10,iVar9,pHVar6,local_68,local_64,DVar15);
    }
    FUN_0043652c(*(undefined4 *)(*(int *)(local_28 + 0x208) + 0x14),uVar4);
  }
  else {
    uVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
    local_10 = FUN_00566eac(uVar4,s_SELECTION_004e12a0);
    uVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
    uVar4 = FUN_00560698(uVar4,1);
    FUN_0043652c(*(undefined4 *)(*(int *)(local_28 + 0x208) + 0x14),uVar4);
    if (local_10 < 0) {
      (**(code **)(*local_c + 0x20))();
      uVar5 = (**(code **)(*local_c + 0x2c))();
      FUN_0042742c(0,0,uVar5);
      puVar13 = local_7c;
      FUN_0043b8dc(local_c);
      uVar5 = FUN_00436ed0();
      FUN_00510860(uVar5,puVar13,uVar4);
    }
    else {
      FUN_00407b80(0,0,local_84);
      puVar13 = local_84;
      piVar12 = local_c;
      uVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
      FUN_0050e9fc(local_10,s_SELECTION_004e12a0,&local_6c,0xffffffff,0xffffffff,uVar4,piVar12,
                   puVar13);
    }
    uVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
    uVar4 = FUN_005606ac(uVar4,1);
    FUN_00435d60(*(undefined4 *)(*(int *)(local_28 + 0x208) + 0xc),uVar4);
  }
  if ((param_5 & 1) == 0) {
    iVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
    uVar4 = *(undefined4 *)
             (*(int *)(iVar2 + 0x7894) + *(int *)(*(int *)(param_1 + 0x6c) + 0x34) * 300 + 0x10 +
             local_14 * 0x38);
    iVar2 = FUN_0043b8dc(local_c);
    FUN_00435d60(*(undefined4 *)(iVar2 + 0xc),uVar4);
  }
  else {
    uVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
    uVar4 = FUN_005606ac(uVar4,1);
    iVar2 = FUN_0043b8dc(local_c);
    FUN_00435d60(*(undefined4 *)(iVar2 + 0xc),uVar4);
  }
  if ((*(short *)(local_28 + 0x282) == 0) || (1 < (byte)(*(char *)(local_28 + 0x276) - 3U))) {
    cVar1 = FUN_004045b4(local_28);
    if (cVar1 != '\0') {
      local_18 = local_18 | 2;
    }
    cVar1 = FUN_0045a80c(local_28);
    if (cVar1 != '\0') {
      local_18 = local_18 | 0x20000;
    }
    if ((*(char *)(local_28 + 0x276) == '\0') && ((param_5 & 0x1000) != 0)) {
      iVar2 = FUN_0043b8dc(local_c);
      FUN_00436648(*(undefined4 *)(iVar2 + 0x14),1);
      FUN_0045a1b0(local_28,&local_88);
      uVar4 = local_88;
      FUN_0043b8dc(local_c);
      uVar5 = FUN_00436ed0();
      FUN_00510dcc(uVar5,uVar4,&local_48);
    }
    else {
      InflateRect(&local_48,-2,0);
      if (local_10 == -1) {
        iVar2 = FUN_0043b8dc(local_c);
        FUN_00436648(*(undefined4 *)(iVar2 + 0x14),1);
        FUN_0043b8dc(local_c);
        uVar4 = FUN_00436ed0();
        FUN_00510dcc(uVar4,local_24,&local_48);
      }
      else {
        if (((param_5 & 1) == 0) && ((int)local_14 < 1)) {
          uVar4 = 0;
        }
        else {
          uVar4 = 1;
        }
        uVar5 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
        uVar7 = FUN_0043b8dc(local_c);
        uVar8 = FUN_0040579c(local_24);
        FUN_00511c24(uVar7,uVar8,1,uVar5,uVar4);
      }
      if (((param_5 & 0x10) != 0) && (local_10 < 0)) {
        iVar2 = FUN_0043b8dc(local_c);
        FUN_00436648(*(undefined4 *)(iVar2 + 0x14),0);
        InflateRect(&local_48,2,0);
        lprc = &local_48;
        FUN_0043b8dc(local_c);
        pHVar6 = (HDC)FUN_00436ed0();
        DrawFocusRect(pHVar6,lprc);
      }
    }
  }
  else if (-1 < local_8) {
    iVar2 = (**(code **)(**(int **)(local_28 + 0x23c) + 0x14))();
    if (local_8 < iVar2) {
      local_1c = FUN_00436ed0(*(undefined4 *)(local_28 + 0x208));
      FUN_0043b8dc(local_c);
      uVar4 = FUN_00436ed0();
      FUN_00436f50(*(undefined4 *)(local_28 + 0x208),uVar4);
      FUN_0043b8dc(local_c);
      FUN_004369bc();
      FUN_004369bc(*(undefined4 *)(local_28 + 0x208));
      pHVar6 = (HDC)FUN_00436ed0(*(undefined4 *)(local_28 + 0x208));
      local_20 = SaveDC(pHVar6);
      uVar14 = *in_FS_OFFSET;
      *in_FS_OFFSET = (uint)(local_84 + -0x28);
      iVar2 = FUN_0043b8dc(local_c);
      h = (HGDIOBJ)FUN_00435d74(*(undefined4 *)(iVar2 + 0xc));
      pHVar6 = (HDC)FUN_00436ed0(*(undefined4 *)(local_28 + 0x208));
      SelectObject(pHVar6,h);
      (**(code **)(local_28 + 0x280))
                (*(undefined4 *)(local_28 + 0x284),local_28,local_8,param_5,&local_38);
      *in_FS_OFFSET = param_5;
      FUN_00436da4(*(undefined4 *)(local_28 + 0x208),param_5,uVar14);
      iVar2 = local_20;
      pHVar6 = (HDC)FUN_00436ed0(*(undefined4 *)(local_28 + 0x208));
      RestoreDC(pHVar6,iVar2);
      FUN_0043b8dc(local_c);
      FUN_00436da4();
      return;
    }
  }
  DVar15 = 0xcc0020;
  iVar2 = local_38;
  iVar11 = local_34;
  FUN_0043b8dc(local_c);
  pHVar6 = (HDC)FUN_00436ed0();
  iVar9 = (**(code **)(*local_c + 0x20))();
  iVar10 = (**(code **)(*local_c + 0x2c))();
  BitBlt(param_4,local_38,local_34,iVar10,iVar9,pHVar6,iVar2,iVar11,DVar15);
  FUN_00414340(&local_c);
  puVar13 = puStack_98;
  *in_FS_OFFSET = uStack_a0;
  puStack_98 = &LAB_004e128f;
  puStack_9c = (undefined1 *)0x4e127f;
  FUN_004052dc(&local_88,uStack_a0,puVar13);
  puStack_9c = (undefined1 *)0x4e1287;
  FUN_004052dc(&local_24);
  return;
}

