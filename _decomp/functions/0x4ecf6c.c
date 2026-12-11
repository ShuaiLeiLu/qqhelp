// rea decompile_all
// name: FUN_004ecf6c
// address: 0x4ecf6c
// body: available
// range: 0x4ecf6c-0x4ed520 inclusive
// range: 0x4ed528-0x4ee09b inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4ecfaf (push 0x4ee09c followed by fs-segment stack chaining); handler 0x4ee09c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4ed1d7 (push 0x4ed521 followed by fs-segment stack chaining); handler 0x4ed521 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004ecf6c(int *param_1,WPARAM param_2,int param_3,int *param_4,undefined4 param_5)

{
  bool bVar1;
  char cVar2;
  char cVar3;
  byte bVar4;
  HGDIOBJ pvVar5;
  HDC pHVar6;
  WPARAM WVar7;
  int iVar8;
  undefined4 uVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int x;
  HDC pHVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  HIMAGELIST himl;
  undefined4 uVar17;
  int iVar18;
  uint uVar19;
  int *in_FS_OFFSET;
  undefined1 uVar20;
  byte bVar21;
  int *apiStackY_189c [4];
  int aiStackY_188c [453];
  int *piVar22;
  undefined1 *puVar23;
  undefined1 *puVar24;
  undefined4 uVar25;
  undefined4 uVar26;
  DWORD DVar27;
  undefined4 uVar28;
  undefined1 *puVar29;
  undefined1 *puVar30;
  undefined1 *puVar31;
  UINT UVar32;
  int iStack_1148;
  int *piStack_1144;
  undefined1 *puStack_1140;
  undefined4 local_1130;
  undefined4 local_112c;
  undefined1 local_1128 [8];
  int local_1120 [4];
  undefined1 local_1110 [4];
  int local_110c;
  undefined1 local_1100 [4];
  undefined4 local_10fc;
  undefined4 local_10dc [2];
  undefined4 local_10d4;
  undefined1 *local_10d0;
  undefined4 local_10cc;
  int local_10c8;
  undefined1 local_10c0 [24];
  int *apiStack_10a8 [4];
  int aiStack_1098 [37];
  int *piStack_1004;
  tagRECT local_c0;
  int local_b0;
  int local_ac [3];
  tagRECT local_a0;
  int local_90;
  int local_8c;
  int local_88;
  int local_84;
  undefined4 local_80;
  int *local_7c;
  undefined4 local_78;
  int local_74;
  int local_70;
  int local_6c;
  int local_68;
  HGDIOBJ local_64;
  int local_60;
  int local_5c;
  WPARAM local_58;
  int *local_10;
  int local_c;
  undefined4 local_8;
  
  bVar21 = 0;
  puStack_1140 = (undefined1 *)((int)register0x00000010 + -4);
  puVar31 = (undefined1 *)((int)register0x00000010 + -4);
  puVar24 = (undefined1 *)((int)register0x00000010 + -4);
  puVar29 = (undefined1 *)((int)register0x00000010 + -4);
  puVar30 = (undefined1 *)((int)register0x00000010 + -4);
  local_112c = 0;
  local_1130 = 0;
  local_78 = 0;
  local_80 = 0;
  local_60 = *param_4;
  local_5c = param_4[1];
  piStack_1144 = (int *)&LAB_004ee09c;
  iStack_1148 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&stack0xffffeeb8;
  puVar23 = (undefined1 *)((int)register0x00000010 + -4);
  piStack_1004 = param_1;
  local_58 = param_2;
  local_10 = param_1;
  local_8 = param_3;
  if (param_2 == 0xffffffff) goto LAB_004ee06e;
  pvVar5 = (HGDIOBJ)SendMessageA((HWND)param_1[0x15],0x31,0,0);
  FUN_0043b8dc(param_5);
  pHVar6 = (HDC)FUN_00436ed0();
  local_64 = SelectObject(pHVar6,pvVar5);
  WVar7 = FUN_004ecb88(local_10);
  FUN_004ecb9c(local_10,local_58,WVar7 == local_58);
  if ((local_8 == 1) && (puVar23 = puStack_1140, local_c0.left < 0)) goto LAB_004ee06e;
  if ((local_8 == 2) && (WVar7 = FUN_004ecb88(local_10), WVar7 == local_58)) {
    uVar17 = 1;
  }
  else {
    uVar17 = 0;
  }
  FUN_004ecb9c(local_10,local_58,uVar17);
  local_b0 = local_a0.left;
  local_ac[(uint)bVar21 * -2] = local_ac[(uint)bVar21 * -2 + 4];
  local_ac[(uint)bVar21 * -2 + (uint)bVar21 * -2 + 1] =
       local_ac[(uint)bVar21 * -2 + (uint)bVar21 * -2 + 5];
  (local_ac + (uint)bVar21 * -2 + (uint)bVar21 * -2 + 1)[(uint)bVar21 * -2 + 1] =
       (local_ac + (uint)bVar21 * -2 + (uint)bVar21 * -2 + 5)[(uint)bVar21 * -2 + 1];
  local_10dc[0] = 0x13;
  local_10d4 = 0x10;
  local_10d0 = local_10c0;
  local_10cc = 0x1000;
  SendMessageA((HWND)local_10[0x15],0x1305,local_58,(LPARAM)local_10dc);
  FUN_0040554c(&local_80,local_10c0,0x1000);
  iVar8 = FUN_0056d940(local_10[0x1b]);
  iVar16 = local_8;
  if (0 < *(int *)(iVar8 + 0x78bc)) {
    cVar2 = FUN_004ee454(local_10);
    if (cVar2 == '\0') {
      uVar19 = FUN_004ee418(local_10);
      local_c = *(int *)(iVar8 + 0x78a4 + (uint)(byte)(&DAT_0077adac)[uVar19 & 0x7f] * 0x18);
      uVar19 = FUN_004ee418(local_10);
      uVar17 = *(undefined4 *)(iVar8 + 0x78a8 + (uint)(byte)(&DAT_0077adac)[uVar19 & 0x7f] * 0x18);
      uVar19 = FUN_004ee418(local_10);
      FUN_00405374(&local_78,
                   *(undefined4 *)
                    (iVar8 + 0x78b8 + (uint)(byte)(&DAT_0077adac)[uVar19 & 0x7f] * 0x18));
    }
    else if (cVar2 == '\x01') {
      FUN_00405374(&local_78,s_BUTTON_004ee0b4);
      local_c = FUN_00566eac(iVar8,local_78);
      uVar17 = FUN_0056725c(iVar8,local_78,s_BORDERSMASK_004ee0c4);
    }
    else {
      FUN_00405374(&local_78,s_TOOLBUTTON_004ee0d8);
      local_c = FUN_00566eac(iVar8,local_78);
      uVar17 = FUN_0056725c(iVar8,local_78,s_BORDERSMASK_004ee0c4);
    }
    cVar2 = FUN_005606c0(iVar8,uVar17);
    if (cVar2 != '\0') {
      uVar17 = FUN_0055aa68(&local_b0,1);
      uVar9 = FUN_0055aa54(&local_b0,1);
      local_7c = (int *)FUN_00515d88(uVar9,uVar17);
      iVar8 = *in_FS_OFFSET;
      *in_FS_OFFSET = (int)(apiStackY_189c + 0x1d2);
      puVar23 = (undefined1 *)((int)register0x00000010 + -4);
      if (local_8 == 2) {
        WVar7 = FUN_004ecb88(local_10);
        iVar18 = local_b0;
        puVar23 = puVar31;
        if (WVar7 == local_58) {
          DVar27 = 0xcc0020;
          iVar14 = local_b0;
          iVar15 = local_ac[0];
          FUN_0043b8dc(*(undefined4 *)(local_10[0x1b] + 0x4c));
          pHVar6 = (HDC)FUN_00436ed0();
          iVar10 = (**(code **)(*local_7c + 0x20))();
          iVar11 = (**(code **)(*local_7c + 0x2c))();
          iVar12 = local_ac[0] + local_5c;
          x = iVar18 + local_60;
          FUN_0043b8dc(local_7c);
          pHVar13 = (HDC)FUN_00436ed0();
          BitBlt(pHVar13,x,iVar12,iVar11,iVar10,pHVar6,iVar14,iVar15,DVar27);
          FUN_00407c24(&local_c0,local_60,local_5c);
          DVar27 = 0xcc0020;
          puVar23 = local_1110;
          WVar7 = FUN_004ecb88(local_10);
          FUN_004ecb9c(local_10,local_58,WVar7 == local_58,puVar23);
          piVar22 = local_1120;
          WVar7 = FUN_004ecb88(local_10);
          FUN_004ecb9c(local_10,local_58,WVar7 == local_58,piVar22);
          FUN_0043b8dc(*(undefined4 *)(local_10[0x1b] + 0x4c));
          pHVar6 = (HDC)FUN_00436ed0();
          iVar14 = (**(code **)(*local_7c + 0x20))();
          iVar15 = (**(code **)(*local_7c + 0x2c))();
          iVar11 = 0;
          iVar10 = 0;
          FUN_0043b8dc(local_7c);
          pHVar13 = (HDC)FUN_00436ed0();
          BitBlt(pHVar13,iVar10,iVar11,iVar15,iVar14,pHVar6,local_1120[0],local_110c,DVar27);
          DVar27 = 0xcc0020;
          iVar12 = 0;
          iVar11 = 0;
          FUN_0043b8dc(local_7c);
          pHVar6 = (HDC)FUN_00436ed0();
          iVar14 = (**(code **)(*local_7c + 0x20))();
          iVar15 = (**(code **)(*local_7c + 0x2c))();
          iVar10 = local_ac[0] + local_5c;
          iVar18 = iVar18 + local_60;
          FUN_0043b8dc(param_5);
          pHVar13 = (HDC)FUN_00436ed0();
          BitBlt(pHVar13,iVar18,iVar10,iVar15,iVar14,pHVar6,iVar11,iVar12,DVar27);
          FUN_0055af0c(local_7c,0,0,local_1100);
          uVar28 = 1;
          uVar17 = (**(code **)(*local_7c + 0x20))();
          puVar23 = local_1110;
          uVar9 = (**(code **)(*local_7c + 0x2c))();
          FUN_00407b64(0,0,uVar9,puVar23,uVar17);
          puVar23 = local_1110;
          FUN_00407b80(0,0,local_1128,puVar23,iVar16,uVar28);
          puVar24 = local_1128;
          uVar17 = FUN_0056d940(local_10[0x1b]);
          FUN_0050e9fc(local_c,local_78,local_1100,0xffffffff,0xffffffff,uVar17,param_5,puVar24,
                       puVar23,iVar16,uVar28);
          goto LAB_004ed50b;
        }
      }
      puVar31 = puVar23;
      FUN_0055af0c(*(undefined4 *)(local_10[0x1b] + 0x4c),0,0,local_1100);
      if (local_8 == 1) {
        local_10fc = 0;
      }
      uVar28 = 1;
      uVar17 = (**(code **)(*local_7c + 0x20))();
      puVar23 = local_1110;
      uVar9 = (**(code **)(*local_7c + 0x2c))();
      FUN_00407b64(0,0,uVar9,puVar23,uVar17);
      iVar18 = local_b0;
      puVar23 = local_1110;
      FUN_00407b80(local_b0,local_ac[0],local_1128,puVar23,iVar16,uVar28);
      puVar24 = local_1128;
      piVar22 = local_7c;
      uVar17 = FUN_0056d940(local_10[0x1b]);
      FUN_0050e9fc(local_c,local_78,local_1100,0xffffffff,0xffffffff,uVar17,piVar22,puVar24,puVar23,
                   iVar16,uVar28);
      FUN_0043b8dc(param_5);
      pHVar6 = (HDC)FUN_00436ed0();
      iVar16 = SaveDC(pHVar6);
      (**(code **)(*local_10 + 0x20))(local_10,&local_c0);
      cVar2 = FUN_004ee418(local_10);
      if ((cVar2 == '\0') || (cVar2 == '\x02')) {
        FUN_0043b8dc(param_5);
        pHVar6 = (HDC)FUN_00436ed0();
        ExcludeClipRect(pHVar6,local_c0.left,local_c0.top,local_c0.right,local_c0.bottom);
      }
      DVar27 = 0xcc0020;
      iVar12 = 0;
      iVar11 = 0;
      FUN_0043b8dc(local_7c);
      pHVar6 = (HDC)FUN_00436ed0();
      iVar14 = (**(code **)(*local_7c + 0x20))();
      iVar15 = (**(code **)(*local_7c + 0x2c))();
      iVar10 = local_ac[0] + local_5c;
      iVar18 = iVar18 + local_60;
      FUN_0043b8dc(param_5);
      pHVar13 = (HDC)FUN_00436ed0();
      BitBlt(pHVar13,iVar18,iVar10,iVar15,iVar14,pHVar6,iVar11,iVar12,DVar27);
      FUN_0043b8dc(param_5);
      pHVar6 = (HDC)FUN_00436ed0();
      RestoreDC(pHVar6,iVar16);
LAB_004ed50b:
      *in_FS_OFFSET = iVar8;
      FUN_00414340(&local_7c,iVar8,puVar31);
      return;
    }
  }
  FUN_00407c24(&local_a0,local_60,local_5c);
  local_c0.left = local_a0.left;
  apiStack_10a8[(uint)bVar21 * -2 + 0x3fb] = (int *)local_ac[(uint)bVar21 * -2 + 4];
  apiStack_10a8[(uint)bVar21 * -2 + (uint)bVar21 * -2 + 0x3fc] =
       (int *)local_ac[(uint)bVar21 * -2 + (uint)bVar21 * -2 + 5];
  (apiStack_10a8 + (uint)bVar21 * -2 + (uint)bVar21 * -2 + 0x3fc)[(uint)bVar21 * -2 + 1] =
       (int *)(local_ac + (uint)bVar21 * -2 + (uint)bVar21 * -2 + 5)[(uint)bVar21 * -2 + 1];
  iVar16 = *(int *)(local_10[0x1b] + 0x44);
  if ((iVar16 == 0) || (cVar2 = FUN_00404544(iVar16,PTR_LAB_00489138), cVar2 == '\0')) {
    iVar16 = 0;
  }
  if (((iVar16 == 0) || (*(char *)(*(int *)(local_10[0x1b] + 0x44) + 0x21a) == '\0')) ||
     (*(short *)(*(int *)(local_10[0x1b] + 0x44) + 0x25a) == 0)) {
    bVar1 = false;
  }
  else {
    FUN_0043b8dc(param_5);
    uVar17 = FUN_00436ed0();
    FUN_00436f50(*(undefined4 *)(iVar16 + 0x208),uVar17);
    piVar22 = *(int **)(*(int *)(iVar16 + 0x208) + 0xc);
    (**(code **)(*piVar22 + 8))(piVar22,*(undefined4 *)(*(int *)(local_10[0x1b] + 0x44) + 0x68));
    iVar8 = FUN_0043b8dc(param_5);
    (**(code **)(**(int **)(iVar8 + 0xc) + 8))
              (*(int **)(iVar8 + 0xc),*(undefined4 *)(*(int *)(iVar16 + 0x208) + 0xc));
    if (local_c < 0) {
      iVar8 = FUN_0043b8dc(param_5);
      FUN_00435d60(*(undefined4 *)(iVar8 + 0xc),
                   *(undefined4 *)(*(int *)(*(int *)(iVar16 + 0x208) + 0xc) + 0x18));
    }
    else {
      iVar8 = FUN_0056d940(local_10[0x1b]);
      iVar8 = FUN_0043da8c(local_8,*(undefined4 *)(*(int *)(iVar8 + 0x7894) + 8 + local_c * 300));
      iVar18 = FUN_0056d940(local_10[0x1b]);
      uVar17 = *(undefined4 *)(*(int *)(iVar18 + 0x7894) + local_c * 300 + 0x10 + iVar8 * 0x38);
      iVar8 = FUN_0043b8dc(param_5);
      FUN_00435d60(*(undefined4 *)(iVar8 + 0xc),uVar17);
      iVar8 = FUN_0043b8dc(param_5);
      FUN_00435d60(*(undefined4 *)(*(int *)(iVar16 + 0x208) + 0xc),
                   *(undefined4 *)(*(int *)(iVar8 + 0xc) + 0x18));
    }
    (**(code **)(iVar16 + 600))
              (*(undefined4 *)(iVar16 + 0x25c),*(undefined4 *)(local_10[0x1b] + 0x44),local_58);
    iVar8 = FUN_0043b8dc(param_5);
    if (*(int *)(*(int *)(iVar8 + 0xc) + 0x18) ==
        *(int *)(*(int *)(*(int *)(iVar16 + 0x208) + 0xc) + 0x18)) {
      cVar2 = FUN_00436020(*(undefined4 *)(*(int *)(iVar16 + 0x208) + 0xc));
      iVar8 = FUN_0043b8dc(param_5);
      cVar3 = FUN_00436020(*(undefined4 *)(iVar8 + 0xc));
      uVar20 = cVar2 == cVar3;
      if (!(bool)uVar20) goto LAB_004ed72f;
      iVar8 = FUN_0043b8dc(param_5);
      FUN_00435f70(*(undefined4 *)(iVar8 + 0xc),&local_112c);
      uVar17 = local_112c;
      FUN_00435f70(*(undefined4 *)(*(int *)(iVar16 + 0x208) + 0xc),&local_1130);
      FUN_004056e8(uVar17,local_1130);
      if (!(bool)uVar20) goto LAB_004ed72f;
      bVar1 = false;
    }
    else {
LAB_004ed72f:
      bVar1 = true;
    }
    if (bVar1) {
      iVar8 = FUN_0043b8dc(param_5);
      (**(code **)(**(int **)(iVar8 + 0xc) + 8))
                (*(int **)(iVar8 + 0xc),*(undefined4 *)(*(int *)(iVar16 + 0x208) + 0xc));
    }
    FUN_00436f50(*(undefined4 *)(iVar16 + 0x208),0);
  }
  InflateRect(&local_c0,-3,-3);
  himl = (HIMAGELIST)SendMessageA((HWND)local_10[0x15],0x1302,0,0);
  if (*(int *)(local_10[0x1b] + 0x44) == 0) {
    iVar16 = 0;
  }
  else {
    iVar16 = *(int *)(*(int *)(local_10[0x1b] + 0x44) + 0x214);
  }
  if ((*(int *)(local_10[0x1b] + 0x44) != 0) && (!bVar1)) {
    iVar8 = FUN_0043b8dc(param_5);
    (**(code **)(**(int **)(iVar8 + 0xc) + 8))
              (*(int **)(iVar8 + 0xc),*(undefined4 *)(*(int *)(local_10[0x1b] + 0x44) + 0x68));
  }
  bVar4 = FUN_004ee418(local_10);
  if (bVar4 < 2) {
    if ((himl != (HIMAGELIST)0x0) && (-1 < local_10c8)) {
      ImageList_GetIconSize(himl,&local_6c,&local_68);
      if (iVar16 == 0) {
        UVar32 = 0;
        iVar16 = FUN_0055aa68(&local_a0,0);
        iVar8 = iVar16 - local_6c >> 1;
        if (iVar8 < 0) {
          iVar8 = iVar8 + (uint)((iVar16 - local_6c & 1U) != 0);
        }
        iVar8 = iVar8 + local_a0.top;
        iVar16 = FUN_0055aa54(&local_a0,0);
        uVar17 = FUN_0043b8dc(param_5);
        iVar18 = FUN_00510dfc(uVar17,local_80);
        uVar19 = iVar16 - (iVar18 + local_6c + 8);
        iVar16 = (int)uVar19 >> 1;
        if (iVar16 < 0) {
          iVar16 = iVar16 + (uint)((uVar19 & 1) != 0);
        }
        iVar16 = iVar16 + local_a0.left;
        FUN_0043b8dc(param_5);
        pHVar6 = (HDC)FUN_00436ed0();
        ImageList_Draw(himl,local_10c8,pHVar6,iVar16,iVar8,UVar32);
      }
      else {
        cVar2 = FUN_00404544(iVar16,PTR_PTR_004d274c);
        if ((cVar2 == '\0') ||
           (iVar8 = FUN_0056d940(local_10[0x1b]), *(char *)(*(int *)(iVar8 + 0x80) + 6) == '\0')) {
          FUN_0055aa68(&local_a0,0);
          iVar8 = FUN_0055aa54(&local_a0,0);
          uVar17 = FUN_0043b8dc(param_5);
          iVar18 = FUN_00510dfc(uVar17,local_80);
          uVar19 = iVar8 - (iVar18 + local_6c + 8);
          iVar8 = (int)uVar19 >> 1;
          if (iVar8 < 0) {
            iVar8 = iVar8 + (uint)((uVar19 & 1) != 0);
          }
          iVar8 = iVar8 + local_a0.left;
          uVar17 = FUN_0043b8dc(param_5);
          FUN_00467e90(iVar16,uVar17,iVar8);
        }
        else {
          FUN_0055aa68(&local_a0,0);
          uVar17 = FUN_004eccd0();
          uVar25 = 0;
          uVar26 = 1;
          uVar28 = 0;
          puVar23 = local_1128;
          iVar8 = FUN_0055aa54(&local_a0,0,puVar24,puVar23,0,1,0,uVar17);
          uVar9 = FUN_0043b8dc(param_5);
          iVar18 = FUN_00510dfc(uVar9,local_80);
          uVar19 = iVar8 - (iVar18 + local_6c + 8);
          iVar8 = (int)uVar19 >> 1;
          if (iVar8 < 0) {
            iVar8 = iVar8 + (uint)((uVar19 & 1) != 0);
          }
          FUN_004d2928(iVar16,param_5,iVar8 + local_a0.left,puVar23,uVar28,uVar26,uVar25,uVar17);
        }
      }
      local_a0.left = local_a0.left + local_6c;
    }
    local_c0.left = local_a0.left;
    apiStack_10a8[(uint)bVar21 * -2 + 0x3fb] = (int *)local_ac[(uint)bVar21 * -2 + 4];
    apiStack_10a8[(uint)bVar21 * -2 + (uint)bVar21 * -2 + 0x3fc] =
         (int *)local_ac[(uint)bVar21 * -2 + (uint)bVar21 * -2 + 5];
    (apiStack_10a8 + (uint)bVar21 * -2 + (uint)bVar21 * -2 + 0x3fc)[(uint)bVar21 * -2 + 1] =
         (int *)(local_ac + (uint)bVar21 * -2 + (uint)bVar21 * -2 + 5)[(uint)bVar21 * -2 + 1];
    if (bVar1) {
      iVar16 = FUN_0043b8dc(param_5);
      FUN_00436648(*(undefined4 *)(iVar16 + 0x14),1);
      uVar17 = FUN_0043b8dc(param_5);
      uVar9 = FUN_0040579c(local_80);
      FUN_00511c48(uVar17,uVar9,1);
    }
    else {
      uVar17 = CONCAT31((int3)((uint)local_c >> 8),local_8 != 0);
      uVar9 = FUN_0056d940(local_10[0x1b]);
      uVar28 = FUN_0043b8dc(param_5);
      uVar26 = FUN_0040579c(local_80);
      FUN_00511c24(uVar28,uVar26,1,uVar9,uVar17);
    }
  }
  else if (bVar4 == 2) {
    iVar8 = FUN_0043b8dc(param_5);
    FUN_00436648(*(undefined4 *)(iVar8 + 0x14),1);
    FUN_004ecd14(0xfffff574);
    uVar17 = FUN_0043b8dc(param_5);
    FUN_00510e18(uVar17,local_80,&local_88);
    local_68 = local_88;
    local_6c = local_84;
    if ((himl == (HIMAGELIST)0x0) || (local_10c8 < 0)) {
      iVar16 = FUN_0043b8dc(param_5);
      FUN_00436648(*(undefined4 *)(iVar16 + 0x14),1);
      FUN_0055aa68(&local_a0,0);
      iVar16 = FUN_0055aa54(&local_a0,0);
      iVar8 = iVar16 - local_6c >> 1;
      if (iVar8 < 0) {
        iVar8 = iVar8 + (uint)((iVar16 - local_6c & 1U) != 0);
      }
      iVar8 = iVar8 + local_a0.left;
      uVar17 = FUN_0043b8dc(param_5);
      FUN_00510e30(uVar17,&local_a0,iVar8);
      iVar16 = FUN_0055aa68(&local_a0,0);
      iVar8 = local_68 - iVar16 >> 1;
      if (iVar8 < 0) {
        iVar8 = iVar8 + (uint)((local_68 - iVar16 & 1U) != 0);
      }
      iVar16 = FUN_0055aa54(&local_a0,0);
      iVar18 = local_6c - iVar16 >> 1;
      if (iVar18 < 0) {
        iVar18 = iVar18 + (uint)((local_6c - iVar16 & 1U) != 0);
      }
      InflateRect(&local_a0,iVar18,iVar8);
    }
    else {
      ImageList_GetIconSize(himl,&local_74,&local_70);
      WVar7 = FUN_004ecb88(local_10);
      if (WVar7 == local_58) {
        FUN_00407c24(&local_a0,2,0);
      }
      iVar8 = FUN_0055aa68(&local_a0,0);
      uVar19 = iVar8 - (local_70 + 4 + local_68);
      iVar8 = (int)uVar19 >> 1;
      if (iVar8 < 0) {
        iVar8 = iVar8 + (uint)((uVar19 & 1) != 0);
      }
      iVar8 = (local_a0.bottom - iVar8) - local_70;
      if (iVar16 == 0) {
        UVar32 = 1;
        iVar16 = FUN_0055aa54(&local_a0,0);
        iVar18 = iVar16 - local_74 >> 1;
        if (iVar18 < 0) {
          iVar18 = iVar18 + (uint)((iVar16 - local_74 & 1U) != 0);
        }
        iVar18 = iVar18 + local_a0.left;
        FUN_0043b8dc(param_5);
        pHVar6 = (HDC)FUN_00436ed0();
        ImageList_Draw(himl,local_10c8,pHVar6,iVar18,iVar8,UVar32);
      }
      else {
        cVar2 = FUN_00404544(iVar16,PTR_PTR_004d274c);
        if ((cVar2 == '\0') ||
           (iVar8 = FUN_0056d940(local_10[0x1b]), *(char *)(*(int *)(iVar8 + 0x80) + 6) == '\0')) {
          iVar8 = FUN_0055aa54(&local_a0,0);
          iVar18 = iVar8 - local_74 >> 1;
          if (iVar18 < 0) {
            iVar18 = iVar18 + (uint)((iVar8 - local_74 & 1U) != 0);
          }
          iVar18 = iVar18 + local_a0.left;
          uVar17 = FUN_0043b8dc(param_5);
          FUN_00467e90(iVar16,uVar17,iVar18);
        }
        else {
          uVar17 = FUN_004eccd0();
          uVar26 = 0;
          uVar28 = 1;
          uVar9 = 0;
          puVar23 = local_1128;
          iVar8 = FUN_0055aa54(&local_a0,0,puVar29,puVar23,0,1,0,uVar17);
          iVar18 = iVar8 - local_74 >> 1;
          if (iVar18 < 0) {
            iVar18 = iVar18 + (uint)((iVar8 - local_74 & 1U) != 0);
          }
          FUN_004d2928(iVar16,param_5,iVar18 + local_a0.left,puVar23,uVar9,uVar28,uVar26,uVar17);
        }
      }
      iVar16 = FUN_0043b8dc(param_5);
      FUN_00436648(*(undefined4 *)(iVar16 + 0x14),1);
      iVar16 = FUN_0055aa54(&local_a0,0);
      iVar8 = iVar16 - local_6c >> 1;
      if (iVar8 < 0) {
        iVar8 = iVar8 + (uint)((iVar16 - local_6c & 1U) != 0);
      }
      iVar8 = iVar8 + local_a0.left;
      uVar17 = FUN_0043b8dc(param_5);
      FUN_00510e30(uVar17,&local_a0,iVar8);
      iVar16 = FUN_0055aa68(&local_a0,0);
      iVar8 = local_68 - iVar16 >> 1;
      if (iVar8 < 0) {
        iVar8 = iVar8 + (uint)((local_68 - iVar16 & 1U) != 0);
      }
      iVar8 = iVar8 + 2;
      iVar16 = FUN_0055aa54(&local_a0,0);
      iVar18 = local_6c - iVar16 >> 1;
      if (iVar18 < 0) {
        iVar18 = iVar18 + (uint)((local_6c - iVar16 & 1U) != 0);
      }
      InflateRect(&local_a0,iVar18,iVar8);
      iVar16 = -(local_68 + 4) >> 1;
      if (iVar16 < 0) {
        iVar16 = iVar16 + (uint)((-(local_68 + 4) & 1U) != 0);
      }
      FUN_00407c24(&local_a0,0,iVar16);
    }
    FUN_004ecf38();
  }
  else if (bVar4 == 3) {
    iVar8 = FUN_0043b8dc(param_5);
    FUN_00436648(*(undefined4 *)(iVar8 + 0x14),1);
    FUN_004ecd14(0xfffffc7c);
    FUN_00407c24(&local_a0,0xfffffffe,0xffffffff);
    uVar17 = FUN_0043b8dc(param_5);
    FUN_00510e18(uVar17,local_80,&local_90);
    local_68 = local_90;
    local_6c = local_8c;
    if ((himl == (HIMAGELIST)0x0) || (local_10c8 < 0)) {
      iVar16 = FUN_0043b8dc(param_5);
      FUN_00436648(*(undefined4 *)(iVar16 + 0x14),1);
      FUN_0055aa68(&local_a0,0);
      iVar16 = FUN_0055aa54(&local_a0,0);
      iVar8 = iVar16 - local_6c >> 1;
      if (iVar8 < 0) {
        iVar8 = iVar8 + (uint)((iVar16 - local_6c & 1U) != 0);
      }
      iVar16 = iVar8 + local_a0.left + local_6c;
      uVar17 = FUN_0043b8dc(param_5);
      FUN_00510e30(uVar17,&local_a0,iVar16);
      iVar16 = FUN_0055aa68(&local_a0,0);
      iVar8 = local_68 - iVar16 >> 1;
      if (iVar8 < 0) {
        iVar8 = iVar8 + (uint)((local_68 - iVar16 & 1U) != 0);
      }
      iVar8 = iVar8 + 2;
      iVar16 = FUN_0055aa54(&local_a0,0);
      iVar18 = local_6c - iVar16 >> 1;
      if (iVar18 < 0) {
        iVar18 = iVar18 + (uint)((local_6c - iVar16 & 1U) != 0);
      }
      InflateRect(&local_a0,iVar18,iVar8);
    }
    else {
      ImageList_GetIconSize(himl,&local_74,&local_70);
      WVar7 = FUN_004ecb88(local_10);
      if (WVar7 == local_58) {
        FUN_00407c24(&local_a0,2,0);
      }
      iVar8 = FUN_0055aa68(&local_a0,0);
      uVar19 = iVar8 - (local_70 + 4 + local_68);
      iVar8 = (int)uVar19 >> 1;
      if (iVar8 < 0) {
        iVar8 = iVar8 + (uint)((uVar19 & 1) != 0);
      }
      iVar8 = iVar8 + local_a0.top;
      if (iVar16 == 0) {
        UVar32 = 1;
        iVar16 = FUN_0055aa54(&local_a0,0);
        iVar18 = iVar16 - local_74 >> 1;
        if (iVar18 < 0) {
          iVar18 = iVar18 + (uint)((iVar16 - local_74 & 1U) != 0);
        }
        iVar18 = iVar18 + local_a0.left;
        FUN_0043b8dc(param_5);
        pHVar6 = (HDC)FUN_00436ed0();
        ImageList_Draw(himl,local_10c8,pHVar6,iVar18,iVar8,UVar32);
      }
      else {
        cVar2 = FUN_00404544(iVar16,PTR_PTR_004d274c);
        if ((cVar2 == '\0') ||
           (iVar8 = FUN_0056d940(local_10[0x1b]), *(char *)(*(int *)(iVar8 + 0x80) + 6) == '\0')) {
          iVar8 = FUN_0055aa54(&local_a0,0);
          iVar18 = iVar8 - local_74 >> 1;
          if (iVar18 < 0) {
            iVar18 = iVar18 + (uint)((iVar8 - local_74 & 1U) != 0);
          }
          iVar18 = iVar18 + local_a0.left;
          uVar17 = FUN_0043b8dc(param_5);
          FUN_00467e90(iVar16,uVar17,iVar18);
        }
        else {
          uVar17 = FUN_004eccd0();
          uVar26 = 0;
          uVar28 = 1;
          uVar9 = 0;
          puVar23 = local_1128;
          iVar8 = FUN_0055aa54(&local_a0,0,puVar30,puVar23,0,1,0,uVar17);
          iVar18 = iVar8 - local_74 >> 1;
          if (iVar18 < 0) {
            iVar18 = iVar18 + (uint)((iVar8 - local_74 & 1U) != 0);
          }
          FUN_004d2928(iVar16,param_5,iVar18 + local_a0.left,puVar23,uVar9,uVar28,uVar26,uVar17);
        }
      }
      iVar16 = FUN_0043b8dc(param_5);
      FUN_00436648(*(undefined4 *)(iVar16 + 0x14),1);
      iVar16 = FUN_0055aa54(&local_a0,0);
      iVar8 = iVar16 - local_6c >> 1;
      if (iVar8 < 0) {
        iVar8 = iVar8 + (uint)((iVar16 - local_6c & 1U) != 0);
      }
      iVar16 = iVar8 + local_a0.left + local_6c;
      uVar17 = FUN_0043b8dc(param_5);
      FUN_00510e30(uVar17,&local_a0,iVar16);
      iVar16 = FUN_0055aa68(&local_a0,0);
      iVar8 = local_68 - iVar16 >> 1;
      if (iVar8 < 0) {
        iVar8 = iVar8 + (uint)((local_68 - iVar16 & 1U) != 0);
      }
      iVar8 = iVar8 + 2;
      iVar16 = FUN_0055aa54(&local_a0,0);
      iVar18 = local_6c - iVar16 >> 1;
      if (iVar18 < 0) {
        iVar18 = iVar18 + (uint)((local_6c - iVar16 & 1U) != 0);
      }
      InflateRect(&local_a0,iVar18,iVar8);
      iVar16 = (int)(local_70 + 4U) >> 1;
      if (iVar16 < 0) {
        iVar16 = iVar16 + (uint)((local_70 + 4U & 1) != 0);
      }
      FUN_00407c24(&local_a0,0,iVar16);
    }
    FUN_004ecf38();
  }
  pvVar5 = local_64;
  FUN_0043b8dc(param_5);
  pHVar6 = (HDC)FUN_00436ed0();
  SelectObject(pHVar6,pvVar5);
  puVar23 = puStack_1140;
LAB_004ee06e:
  puStack_1140 = puVar23;
  puVar23 = puStack_1140;
  *in_FS_OFFSET = iStack_1148;
  puStack_1140 = &LAB_004ee0a3;
  piStack_1144 = (int *)0x4ee08b;
  FUN_00405300(&local_1130,2,puVar23);
  piStack_1144 = (int *)0x4ee093;
  FUN_004052dc(&local_80);
  piStack_1144 = (int *)0x4ee09b;
  FUN_004052dc(&local_78);
  return;
}

