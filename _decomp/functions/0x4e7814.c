// rea decompile_all
// name: FUN_004e7814
// address: 0x4e7814
// body: available
// range: 0x4e7814-0x4e81c0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4e783c (push 0x4e81c1 followed by fs-segment stack chaining); handler 0x4e81c1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004e7814(int param_1,WPARAM param_2,int *param_3,HDC param_4)

{
  char cVar1;
  LRESULT LVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  uint uVar5;
  HDC pHVar6;
  int iVar7;
  int iVar8;
  HDC hdc;
  int iVar9;
  int iVar10;
  HIMAGELIST himl;
  HGDIOBJ pvVar11;
  int *in_FS_OFFSET;
  byte bVar12;
  int aiStackY_1c5c [1478];
  int x;
  int y;
  undefined4 uVar13;
  undefined4 uVar14;
  int *piVar15;
  undefined1 *puVar16;
  int *piVar17;
  undefined1 *puVar18;
  undefined4 uVar19;
  DWORD DVar20;
  undefined4 uVar21;
  undefined4 uVar22;
  char *lParam;
  UINT UVar23;
  tagTEXTMETRICA *lptm;
  int iStack_51c;
  undefined1 *puStack_518;
  undefined1 *puStack_514;
  undefined1 local_504 [16];
  undefined1 local_4f4 [36];
  undefined1 local_4d0 [8];
  int local_4c8;
  int local_4c4;
  int local_4c0;
  int local_4bc;
  tagTEXTMETRICA local_4b8;
  int local_480;
  int local_47c [4];
  int local_46c;
  int local_468;
  int local_464;
  undefined1 local_460 [1024];
  int local_60;
  WPARAM local_5c;
  byte local_58;
  byte local_57;
  int local_4c;
  undefined4 local_48;
  int local_44;
  int local_40;
  tagPOINT local_3c;
  int local_34;
  int local_30;
  int local_2c;
  HGDIOBJ local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  int *local_c;
  undefined4 local_8;
  
  bVar12 = 0;
  puStack_514 = local_460 + 0x45c;
  local_1c = 0;
  local_20 = 0;
  local_24 = 0;
  puStack_518 = &LAB_004e81c1;
  iStack_51c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_51c;
  lParam = (char *)&local_60;
  LVar2 = SendMessageA(*(HWND *)(param_1 + 0x54),0x417,param_2,(LPARAM)lParam);
  if (LVar2 == 0) goto LAB_004e81a6;
  uVar3 = FUN_0055aa68(param_3,1);
  uVar4 = FUN_0055aa54(param_3,1);
  local_c = (int *)FUN_00515d88(uVar4,uVar3);
  if (local_57 == 1) {
    uVar3 = FUN_00566eac(*(undefined4 *)PTR_DAT_00786e3c,s_DIVIDER_004e81dc);
    lParam = s_BORDERSMASK_004e81ec;
    local_48 = FUN_00566f04(*(undefined4 *)PTR_DAT_00786e3c,uVar3,s_DIVIDER_004e81dc);
    cVar1 = FUN_005606c0(*(undefined4 *)PTR_DAT_00786e3c,local_48);
    if (cVar1 != '\0') {
      local_4c4 = 2;
      uVar5 = (**(code **)(*local_c + 0x2c))();
      local_4c8 = (int)uVar5 >> 1;
      if (local_4c8 < 0) {
        local_4c8 = local_4c8 + (uint)((uVar5 & 1) != 0);
      }
      local_4c8 = local_4c8 + -1;
      local_4bc = (**(code **)(*local_c + 0x20))();
      local_4bc = local_4bc + -2;
      local_4c0 = local_4c8 + 4;
      DVar20 = 0xcc0020;
      iVar9 = param_3[1];
      iVar10 = *param_3;
      FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
      pHVar6 = (HDC)FUN_00436ed0();
      iVar7 = (**(code **)(*local_c + 0x20))();
      iVar8 = (**(code **)(*local_c + 0x2c))();
      y = 0;
      x = 0;
      FUN_0043b8dc(local_c);
      hdc = (HDC)FUN_00436ed0();
      BitBlt(hdc,x,y,iVar8,iVar7,pHVar6,iVar10,iVar9,DVar20);
      uVar21 = 1;
      uVar19 = 0;
      piVar17 = &local_4c8;
      FUN_00407b80(*param_3 + local_4c8,param_3[1] + local_4c4,local_4d0,piVar17,0,1);
      puVar16 = local_4d0;
      uVar14 = 0;
      uVar13 = 0xffffffff;
      uVar4 = 0xffffffff;
      piVar15 = local_c;
      FUN_0055af0c(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c),0,0,local_4f4);
      FUN_0050e9fc(uVar3,s_DIVIDER_004e81dc,local_4f4,uVar4,uVar13,uVar14,piVar15,puVar16,piVar17,
                   uVar19,uVar21);
      DVar20 = 0xcc0020;
      iVar8 = 0;
      iVar7 = 0;
      FUN_0043b8dc(local_c);
      pHVar6 = (HDC)FUN_00436ed0();
      iVar9 = (**(code **)(*local_c + 0x20))();
      iVar10 = (**(code **)(*local_c + 0x2c))();
      BitBlt(param_4,*param_3,param_3[1],iVar10,iVar9,pHVar6,iVar7,iVar8,DVar20);
      FUN_00414340(&local_c);
    }
    goto LAB_004e81a6;
  }
  local_14 = 0;
  local_10 = 0;
  local_8 = FUN_00566eac(*(undefined4 *)PTR_DAT_00786e3c,s_TOOLBUTTON_004e8200);
  local_34 = 0;
  if ((local_58 & 4) == 4) {
    if ((local_58 & 2) == 2) {
      local_2c = 2;
      local_34 = 1;
    }
    else {
      GetCursorPos(&local_3c);
      FUN_00407b64(*param_3 + *(int *)(param_1 + 0xc),param_3[1] + *(int *)(param_1 + 0x10),
                   param_3[2] + *(int *)(param_1 + 0xc),local_504,
                   param_3[3] + *(int *)(param_1 + 0x10));
      cVar1 = FUN_00407b88(local_504,&local_3c);
      if (cVar1 == '\0') {
        local_2c = 0;
      }
      else {
        local_2c = 1;
      }
    }
  }
  else {
    local_2c = 0;
  }
  uVar14 = 1;
  iVar9 = local_2c;
  uVar3 = (**(code **)(*local_c + 0x20))();
  puVar16 = local_504;
  uVar4 = (**(code **)(*local_c + 0x2c))();
  FUN_00407b64(0,0,uVar4,puVar16,uVar3);
  puVar16 = local_504;
  FUN_00407b80(*param_3,param_3[1],local_4d0,puVar16,iVar9,uVar14);
  puVar18 = local_4d0;
  uVar13 = 0;
  uVar4 = 0xffffffff;
  uVar3 = 0xffffffff;
  piVar17 = local_c;
  FUN_0055af0c(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c),0,0,local_4f4);
  FUN_0050e9fc(local_8,s_TOOLBUTTON_004e8200,local_4f4,uVar3,uVar4,uVar13,piVar17,puVar18,puVar16,
               iVar9,uVar14);
  LVar2 = SendMessageA(*(HWND *)(param_1 + 0x54),0x42d,local_5c,(LPARAM)local_460);
  if (LVar2 == -1) {
    FUN_004052dc(&local_1c);
  }
  else {
    FUN_0040dfc4(local_460,&local_1c);
  }
  if (-1 < local_60) {
    himl = (HIMAGELIST)SendMessageA(*(HWND *)(param_1 + 0x54),0x431,0,0);
    if (himl == (HIMAGELIST)0x0) {
      local_14 = 0;
      local_10 = 0;
    }
    else {
      ImageList_GetIconSize(himl,&local_10,&local_14);
      ImageList_SetBkColor(himl,0xffffffff);
      if ((local_57 & 0x80) == 0x80) {
        iVar9 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
        local_30 = *(int *)(iVar9 + 0x7954);
        if (local_30 == -1) {
          UVar23 = 0;
          iVar9 = local_34 + 4;
          iVar10 = FUN_0055aa54(param_3,0);
          iVar7 = iVar10 - local_10 >> 1;
          if (iVar7 < 0) {
            iVar7 = iVar7 + (uint)((iVar10 - local_10 & 1U) != 0);
          }
          iVar7 = iVar7 + local_34;
          FUN_0043b8dc(local_c);
          pHVar6 = (HDC)FUN_00436ed0();
          ImageList_Draw(himl,local_60,pHVar6,iVar7,iVar9,UVar23);
        }
        else {
          local_44 = FUN_004b5f40(*(int *)(*(int *)PTR_DAT_00786e3c + 0x788c) + local_30 * 0x38);
          local_40 = FUN_004b5f78(*(int *)(*(int *)PTR_DAT_00786e3c + 0x788c) + local_30 * 0x38);
          if (local_1c == 0) {
            uVar3 = 1;
            iVar9 = *(int *)(*(int *)PTR_DAT_00786e3c + 0x788c) + local_30 * 0x38;
            FUN_0055af0c(local_c,0,0,local_4f4);
            puVar16 = local_4f4;
            iVar10 = (**(code **)(*local_c + 0x20))();
            iVar7 = iVar10 - local_40 >> 1;
            if (iVar7 < 0) {
              iVar7 = iVar7 + (uint)((iVar10 - local_40 & 1U) != 0);
            }
            iVar7 = iVar7 + local_34;
            iVar10 = (**(code **)(*local_c + 0x2c))();
            FUN_00407b80(((iVar10 + -1) - local_44) - local_34,iVar7,local_4d0,puVar16,iVar9,uVar3);
            FUN_00525ecc(local_c,local_4d0,local_2c,puVar16,iVar9,uVar3);
            UVar23 = 0;
            iVar9 = local_34 + 4;
            iVar10 = FUN_0055aa54(param_3,0);
            uVar5 = (iVar10 - local_10) - local_44;
            iVar10 = (int)uVar5 >> 1;
            if (iVar10 < 0) {
              iVar10 = iVar10 + (uint)((uVar5 & 1) != 0);
            }
            iVar10 = iVar10 + local_34;
            FUN_0043b8dc(local_c);
            pHVar6 = (HDC)FUN_00436ed0();
            ImageList_Draw(himl,local_60,pHVar6,iVar10,iVar9,UVar23);
          }
          else {
            uVar3 = 1;
            iVar9 = *(int *)(*(int *)PTR_DAT_00786e3c + 0x788c) + local_30 * 0x38;
            FUN_0055af0c(local_c,0,0,local_4f4);
            puVar16 = local_4f4;
            iVar10 = (**(code **)(*local_c + 0x20))();
            iVar7 = iVar10 - local_40 >> 1;
            if (iVar7 < 0) {
              iVar7 = iVar7 + (uint)((iVar10 - local_40 & 1U) != 0);
            }
            iVar7 = iVar7 + local_34;
            iVar10 = (**(code **)(*local_c + 0x2c))();
            iVar8 = iVar10 - local_44 >> 1;
            if (iVar8 < 0) {
              iVar8 = iVar8 + (uint)((iVar10 - local_44 & 1U) != 0);
            }
            FUN_00407b80(iVar8 + local_34,iVar7,local_4d0,puVar16,iVar9,uVar3);
            FUN_00525ecc(local_c,local_4d0,local_2c,puVar16,iVar9,uVar3);
            UVar23 = 0;
            iVar9 = local_34 + 4;
            iVar10 = FUN_0055aa54(param_3,0);
            uVar5 = (iVar10 - local_10) - local_44;
            iVar10 = (int)uVar5 >> 1;
            if (iVar10 < 0) {
              iVar10 = iVar10 + (uint)((uVar5 & 1) != 0);
            }
            iVar10 = iVar10 + local_34;
            FUN_0043b8dc(local_c);
            pHVar6 = (HDC)FUN_00436ed0();
            ImageList_Draw(himl,local_60,pHVar6,iVar10,iVar9,UVar23);
          }
        }
      }
      else if (local_1c == 0) {
        UVar23 = 0;
        iVar9 = FUN_0055aa68(param_3,0);
        iVar10 = iVar9 - local_14 >> 1;
        if (iVar10 < 0) {
          iVar10 = iVar10 + (uint)((iVar9 - local_14 & 1U) != 0);
        }
        iVar10 = iVar10 + local_34;
        iVar9 = FUN_0055aa54(param_3,0);
        iVar7 = iVar9 - local_10 >> 1;
        if (iVar7 < 0) {
          iVar7 = iVar7 + (uint)((iVar9 - local_10 & 1U) != 0);
        }
        iVar7 = iVar7 + local_34;
        FUN_0043b8dc(local_c);
        pHVar6 = (HDC)FUN_00436ed0();
        ImageList_Draw(himl,local_60,pHVar6,iVar7,iVar10,UVar23);
      }
      else {
        UVar23 = 0;
        iVar9 = local_34 + 4;
        iVar10 = FUN_0055aa54(param_3,0);
        iVar7 = iVar10 - local_10 >> 1;
        if (iVar7 < 0) {
          iVar7 = iVar7 + (uint)((iVar10 - local_10 & 1U) != 0);
        }
        iVar7 = iVar7 + local_34;
        FUN_0043b8dc(local_c);
        pHVar6 = (HDC)FUN_00436ed0();
        ImageList_Draw(himl,local_60,pHVar6,iVar7,iVar9,UVar23);
      }
    }
  }
  if (local_1c != 0) {
    pvVar11 = (HGDIOBJ)SendMessageA(*(HWND *)(param_1 + 0x54),0x31,0,0);
    if (pvVar11 == (HGDIOBJ)0x0) {
      local_28 = (HGDIOBJ)0x0;
    }
    else {
      FUN_0043b8dc(local_c);
      pHVar6 = (HDC)FUN_00436ed0();
      local_28 = SelectObject(pHVar6,pvVar11);
    }
    lptm = &local_4b8;
    FUN_0043b8dc(local_c);
    pHVar6 = (HDC)FUN_00436ed0();
    GetTextMetricsA(pHVar6,lptm);
    local_47c[3] = local_34 + 2;
    iVar9 = FUN_0055aa54(param_3,0);
    local_468 = iVar9 + -2 + local_34;
    local_46c = (uint)(local_14 != 0) * (local_14 + 2) + 2 + local_34;
    iVar9 = FUN_0055aa68(param_3,0);
    local_464 = iVar9 + -2 + local_34;
    iVar9 = FUN_0043b8dc(local_c);
    FUN_00436648(*(undefined4 *)(iVar9 + 0x14),1);
    local_18 = FUN_0055ace0(local_1c,&DAT_004e820c);
    if (0 < local_18) {
      iVar9 = 1;
      local_4c = local_18;
      do {
        piVar17 = &local_24;
        iVar10 = FUN_0055aa90(iVar9,local_1c,&DAT_004e820c,piVar17);
        FUN_004057fc(local_1c,1,iVar10 + -2,piVar17);
        uVar3 = FUN_0043b8dc(local_c);
        iVar10 = FUN_00436d0c(uVar3,local_24);
        iVar7 = FUN_0055aa54(param_3,0);
        if ((iVar7 < iVar10) || (iVar9 == local_18)) {
          piVar17 = &local_20;
          iVar10 = FUN_0055aa90(iVar9 + -1,local_1c,&DAT_004e820c,piVar17);
          FUN_004057fc(local_1c,1,iVar10 + -2,piVar17);
          piVar17 = &local_24;
          uVar3 = FUN_0055aa90(iVar9 + -1,local_1c,&DAT_004e820c,piVar17);
          uVar4 = FUN_0040559c(local_1c);
          FUN_004057fc(local_1c,uVar3,uVar4,piVar17);
        }
        iVar9 = iVar9 + 1;
        local_4c = local_4c + -1;
      } while (local_4c != 0);
    }
    if (local_2c == 0) {
      iVar9 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
      if (*(char *)(*(int *)(iVar9 + 0x7894) + 0x7c +
                   *(int *)(*(int *)(param_1 + 0x6c) + 0x34) * 300) == '\0') goto LAB_004e7fe6;
      uVar3 = *(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x34);
    }
    else {
LAB_004e7fe6:
      uVar3 = local_8;
    }
    if ((local_20 == 0) || (local_24 == 0)) {
      piVar17 = local_47c + 3;
      uVar21 = 0x8015;
      uVar4 = CONCAT31((int3)((uint)piVar17 >> 8),local_2c != 0);
      uVar19 = 0;
      uVar13 = FUN_0043b8dc(local_c);
      uVar14 = FUN_0040579c(local_1c);
      FUN_00511c24(uVar13,uVar14,1,uVar19,uVar4,uVar3,uVar21,piVar17);
    }
    else {
      local_480 = local_47c[3];
      local_47c[(uint)bVar12 * -2] = local_47c[(uint)bVar12 * -2 + 4];
      local_47c[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1] =
           local_47c[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 5];
      (local_47c + (uint)bVar12 * -2 + (uint)bVar12 * -2 + 1)[(uint)bVar12 * -2 + 1] =
           (local_47c + (uint)bVar12 * -2 + (uint)bVar12 * -2 + 5)[(uint)bVar12 * -2 + 1];
      local_47c[2] = local_47c[0] + local_4b8.tmHeight;
      piVar17 = &local_480;
      uVar22 = 1;
      uVar13 = CONCAT31((int3)((uint)piVar17 >> 8),local_2c != 0);
      uVar21 = 0;
      uVar4 = uVar3;
      uVar14 = FUN_0043b8dc(local_c);
      uVar19 = FUN_0040579c(local_20);
      FUN_00511c24(uVar14,uVar19,1,uVar21,uVar13,uVar4,uVar22,piVar17);
      local_47c[0] = local_47c[2];
      local_47c[2] = local_464;
      local_480 = local_47c[3];
      local_47c[1] = local_468;
      piVar17 = &local_480;
      uVar21 = 0x8000;
      uVar4 = CONCAT31((int3)((uint)piVar17 >> 8),local_2c != 0);
      uVar19 = 0;
      uVar13 = FUN_0043b8dc(local_c);
      uVar14 = FUN_0040579c(local_24);
      FUN_00511c24(uVar13,uVar14,1,uVar19,uVar4,uVar3,uVar21,piVar17);
    }
    if (local_28 != (HGDIOBJ)0x0) {
      pvVar11 = local_28;
      FUN_0043b8dc(local_c);
      pHVar6 = (HDC)FUN_00436ed0();
      SelectObject(pHVar6,pvVar11);
    }
  }
  if ((local_58 & 4) != 4) {
    uVar3 = (**(code **)(*local_c + 0x20))();
    piVar17 = local_47c + 3;
    uVar4 = (**(code **)(*local_c + 0x2c))();
    FUN_00407b64(0,0,uVar4,piVar17,uVar3);
    FUN_00407c24(local_47c + 3,*param_3,param_3[1]);
    FUN_005128fc(local_c,0,0,0xff00ff,*(undefined4 *)PTR_DAT_007874e8,
                 *(undefined4 *)(PTR_DAT_007874e8 + 4),local_47c + 3,
                 *(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
  }
  lParam = (char *)0xcc0020;
  DVar20 = 0;
  iVar8 = 0;
  FUN_0043b8dc(local_c);
  iVar9 = FUN_00436ed0();
  pHVar6 = (HDC)(**(code **)(*local_c + 0x20))();
  iVar7 = 0x4e818d;
  iVar10 = (**(code **)(*local_c + 0x2c))();
  BitBlt(param_4,*param_3,param_3[1],iVar10,iVar7,pHVar6,iVar9,iVar8,DVar20);
  FUN_00414340(&local_c);
LAB_004e81a6:
  puVar16 = puStack_518;
  *in_FS_OFFSET = (int)lParam;
  puStack_518 = &LAB_004e81c8;
  iStack_51c = 0x4e81c0;
  FUN_00405300(&local_24,3,puVar16);
  return;
}

