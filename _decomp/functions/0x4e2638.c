// rea decompile_all
// name: FUN_004e2638
// address: 0x4e2638
// body: available
// range: 0x4e2638-0x4e2c20 inclusive
// range: 0x4e2c28-0x4e2c70 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4e2a14 (push 0x4e2c21 followed by fs-segment stack chaining); handler 0x4e2c21 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_004e2638(int param_1,int *param_2)

{
  short sVar1;
  BOOL BVar2;
  LRESULT LVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  HWND pHVar7;
  HDC hdc;
  int iVar8;
  int x1;
  HDC hdcSrc;
  int cy;
  int cx;
  int iVar9;
  int iVar10;
  undefined2 extraout_var;
  undefined4 *puVar11;
  undefined4 *puVar12;
  undefined4 *puVar13;
  undefined4 *in_FS_OFFSET;
  byte bVar14;
  undefined4 auStackY_1814 [1494];
  undefined1 *puVar15;
  tagRECT *lpRect;
  DWORD rop;
  undefined4 uVar16;
  undefined1 local_80 [2];
  undefined1 auStack_7e [14];
  undefined4 local_70;
  undefined4 local_6c;
  int local_68;
  int local_64;
  char local_40;
  undefined1 local_3f;
  tagRECT local_38;
  int local_28;
  int local_24;
  int local_20;
  HDC local_1c;
  int local_18;
  tagRECT local_14;
  
  bVar14 = 0;
  iVar10 = *param_2;
  local_18 = param_1;
  if (iVar10 < 0x114) {
    if (iVar10 < 0x86) {
      if (iVar10 == 0x85) {
        if (*(char *)(param_1 + 0x5c) == '\0') {
          FUN_004d615c(*(undefined4 *)(param_1 + 0x54),param_1 + 0x3c,param_1 + 0xc);
          FUN_004e24e4();
          if (*(char *)(local_18 + 4) == '\0') {
            FUN_004d68c0(*(undefined4 *)(local_18 + 0x6c),0,local_18);
          }
          local_1c = GetWindowDC(*(HWND *)(local_18 + 0x54));
          local_20 = SaveDC(local_1c);
          uVar16 = *in_FS_OFFSET;
          *in_FS_OFFSET = local_80 + -0x18;
          uVar4 = (**(code **)(**(int **)(*(int *)(local_18 + 0x6c) + 0x4c) + 0x2c))();
          uVar5 = (**(code **)(**(int **)(*(int *)(local_18 + 0x6c) + 0x4c) + 0x20))();
          FUN_0043b8dc(*(undefined4 *)(*(int *)(local_18 + 0x6c) + 0x4c));
          uVar6 = FUN_00436ed0();
          FUN_00510a34(local_1c,0,0,2,0,0,uVar6,uVar5,uVar4);
          iVar10 = FUN_004d9580(local_18,*(undefined4 *)(local_18 + 0x54),0xffffffff,local_1c);
          param_2[3] = iVar10;
          if (*(char *)(local_18 + 0xc9) != '\0') {
            local_3f = 0;
            pHVar7 = GetParent(*(HWND *)(local_18 + 0x54));
            pHVar7 = GetParent(pHVar7);
            FUN_0050c810(&local_70,pHVar7,0);
            GetWindowRect(*(HWND *)(local_18 + 0x3c),&local_38);
            iVar10 = local_38.bottom - *(int *)(local_18 + 0x18);
            FUN_00407c24(local_18 + 0xc,-*(int *)(local_18 + 0xc),-*(int *)(local_18 + 0x10));
            FUN_00407c24(&local_38,-local_38.left,-local_38.top);
            uVar4 = FUN_0055aa68(&local_38,0);
            FUN_00407b64(0,*(undefined4 *)(local_18 + 0x18),*(undefined4 *)(local_18 + 0x14),
                         &local_14,uVar4);
            pHVar7 = GetParent(*(HWND *)(local_18 + 0x54));
            hdc = GetWindowDC(pHVar7);
            lpRect = &local_14;
            pHVar7 = GetParent(*(HWND *)(local_18 + 0x3c));
            GetWindowRect(pHVar7,lpRect);
            puVar11 = (undefined4 *)(local_18 + 0x30 + (uint)bVar14 * -8);
            local_38.left = *(int *)(local_18 + 0x2c);
            puVar13 = (undefined4 *)((int)&local_38 + (uint)bVar14 * -8 + (uint)bVar14 * -8 + 8);
            puVar12 = puVar11 + (uint)bVar14 * -2 + 1;
            *(undefined4 *)((int)&local_38 + (uint)bVar14 * -8 + 4) = *puVar11;
            *puVar13 = *puVar12;
            puVar13[(uint)bVar14 * -2 + 1] = puVar12[(uint)bVar14 * -2 + 1];
            if (local_40 == '\x02') {
              rop = 0xcc0020;
              iVar8 = (local_38.top - local_14.top) + *(int *)(local_18 + 0x20) + local_64;
              x1 = (local_38.left - local_14.left) + local_68;
              FUN_0043b8dc(local_70);
              hdcSrc = (HDC)FUN_00436ed0();
              cy = FUN_0055aa68(&local_38,0);
              cx = FUN_0055aa54(&local_38,0);
              iVar9 = FUN_0055aa68(&local_38,0);
              BitBlt(hdc,0,iVar9 - iVar10,cx,cy,hdcSrc,x1,iVar8,rop);
            }
            else {
              uVar4 = FUN_0055aa68(&local_38,0);
              puVar15 = local_80;
              uVar5 = FUN_0055aa54(&local_38,0);
              iVar8 = FUN_0055aa68(&local_38,0);
              FUN_00407b64(0,iVar8 - iVar10,uVar5,puVar15,uVar4);
              FUN_00510860(hdc,local_80,local_6c);
            }
            pHVar7 = GetParent(*(HWND *)(local_18 + 0x54));
            ReleaseDC(pHVar7,hdc);
          }
          *in_FS_OFFSET = uVar16;
          RestoreDC(local_1c,local_20);
          iVar10 = ReleaseDC(*(HWND *)(local_18 + 0x54),local_1c);
          return iVar10;
        }
      }
      else {
        if (iVar10 == 0x14) {
          if (param_2[1] == 0) {
            iVar10 = FUN_004e5c34(param_1,*(undefined4 *)(param_1 + 0x54),0x14);
            param_2[3] = iVar10;
            return iVar10;
          }
          param_2[3] = 1;
          FUN_00407b64(0,0,*(undefined4 *)(param_1 + 0x1c));
          iVar10 = FUN_00510860(param_2[1],local_80,*(undefined4 *)(local_18 + 0xb4));
          return iVar10;
        }
        if (iVar10 == 0x83) {
          iVar10 = FUN_004d9a98(param_1,*(undefined4 *)(param_1 + 0x54),param_2[1]);
          param_2[3] = iVar10;
          return iVar10;
        }
      }
    }
    else if ((iVar10 == 0xa1) || (iVar10 == 0xa3)) {
      iVar8 = FUN_004daba4(param_1,*(undefined4 *)(param_1 + 0x54),param_2[1]);
      param_2[1] = iVar8;
      iVar10 = param_2[1];
      if ((iVar10 == 6) || (iVar10 == 7)) {
        iVar10 = FUN_004daef0(local_18,*(undefined4 *)(local_18 + 0x54),iVar10);
        param_2[3] = iVar10;
        return iVar10;
      }
      return iVar8;
    }
  }
  else if (iVar10 < 0x1b0) {
    if (iVar10 == 0x1af) {
      *(undefined1 *)(param_1 + 200) = 0;
      if (*(int *)(param_1 + 0x6c) != 0) {
        *(undefined1 *)(*(int *)(param_1 + 0x6c) + 0x80) = 1;
      }
    }
    else {
      if (iVar10 - 0x114U < 2) {
        iVar10 = FUN_004e5c34(param_1,*(undefined4 *)(param_1 + 0x54),iVar10);
        param_2[3] = iVar10;
        return iVar10;
      }
      if (iVar10 == 0x1ae) {
        *(undefined1 *)(param_1 + 200) = 1;
      }
    }
  }
  else {
    if (iVar10 == 0x202) {
      FUN_004d615c(*(undefined4 *)(param_1 + 0x54),param_1 + 0x3c,param_1 + 0xc);
      iVar10 = param_2[2];
      local_28 = (int)(short)param_2[2];
      sVar1 = FUN_00408b00(iVar10);
      local_28 = local_28 + *(int *)(local_18 + 0xc);
      local_24 = (int)sVar1 + *(int *)(local_18 + 0x10);
      iVar8 = FUN_00408bd0(CONCAT22((short)((uint)*(int *)(local_18 + 0x10) >> 0x10),
                                    (undefined2)local_28),
                           CONCAT22(extraout_var,(undefined2)local_24));
      param_2[2] = iVar8;
      iVar8 = FUN_004daba4(local_18,*(undefined4 *)(local_18 + 0x54),param_2[1]);
      param_2[1] = iVar8;
      iVar8 = param_2[1];
      if ((iVar8 == 0) || (iVar8 == 1)) {
        param_2[2] = iVar10;
        FUN_004db140(local_18,*(undefined4 *)(local_18 + 0x54),param_2[1]);
        iVar10 = FUN_004e5c34(local_18,*(undefined4 *)(local_18 + 0x54),*param_2);
        param_2[3] = iVar10;
        return iVar10;
      }
      iVar10 = FUN_004db140(local_18,*(undefined4 *)(local_18 + 0x54),iVar8);
      param_2[3] = iVar10;
      if (*(char *)(local_18 + 0xc9) == '\0') {
        return local_18;
      }
      BVar2 = ReleaseCapture();
      return BVar2;
    }
    if (iVar10 - 0x317U < 2) {
      if (param_2[1] == 0) {
        return iVar10 + -0x319;
      }
      BVar2 = IsWindowVisible(*(HWND *)(param_1 + 0x54));
      if (BVar2 == 0) {
        return 0;
      }
      FUN_004e24e4();
      iVar10 = FUN_004e5c34(local_18,*(undefined4 *)(local_18 + 0x54),*param_2);
      param_2[3] = iVar10;
      if (*param_2 == 0x318) {
        return iVar10;
      }
      LVar3 = SendMessageA(*(HWND *)(local_18 + 0x54),0x18b,0,0);
      if (LVar3 < 1) {
        return LVar3 + -1;
      }
      local_1c = (HDC)param_2[1];
      FUN_00407c24(&local_14,-local_14.left,-local_14.top);
      if ((DAT_0077adcc == -1) && (*(char *)(local_18 + 200) == '\0')) {
        FUN_0055aa54(&local_14,0);
        FUN_0055aa68(&local_14,0);
        FUN_0043b8dc(*(undefined4 *)(*(int *)(local_18 + 0x6c) + 0x4c));
        FUN_00436ed0();
        FUN_00510a34(local_1c,local_14.left,local_14.top,1,0,0);
      }
      iVar10 = FUN_004d9580(local_18,*(undefined4 *)(local_18 + 0x54),0xffffffff);
      param_2[3] = iVar10;
      return iVar10;
    }
  }
  FUN_004dc100(param_1,param_2);
  iVar10 = *param_2 + -0x47;
  if (iVar10 == 0) {
    iVar10 = FUN_004d6f10(local_18,1);
  }
  return iVar10;
}

