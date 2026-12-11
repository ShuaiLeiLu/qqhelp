// rea decompile_all
// name: FUN_004d9580
// address: 0x4d9580
// body: available
// range: 0x4d9580-0x4d9a4d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_004d9580(int param_1,HWND param_2,undefined4 param_3,HDC param_4)

{
  char cVar1;
  BOOL BVar2;
  WPARAM wParam;
  HWND hWnd;
  undefined4 uVar3;
  undefined4 uVar4;
  HDC pHVar5;
  int iVar6;
  int iVar7;
  HDC hdc;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 uVar8;
  int iVar9;
  int iVar10;
  LONG x1;
  undefined1 *puVar11;
  LONG y1;
  LPARAM lParam;
  DWORD DVar12;
  undefined1 local_c8 [8];
  undefined1 local_c0 [36];
  undefined1 local_9c [16];
  undefined4 local_8c;
  undefined4 local_88;
  char local_5c;
  undefined1 local_5b;
  tagRECT local_54;
  tagRECT local_44;
  tagRECT local_34;
  tagRECT local_24;
  int *local_14;
  HDC local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_c = 0;
  if (param_1 == 0) {
    return 0;
  }
  local_8 = param_3;
  if (*(int *)(param_1 + 0x6c) != 0) {
    cVar1 = FUN_0056b834(*(int *)(param_1 + 0x6c),0);
    if (cVar1 != '\0') {
      return local_c;
    }
    uVar8 = extraout_var;
    if (*(int *)(*(int *)(param_1 + 0x6c) + 0x44) != 0) {
      if ((*(byte *)(*(int *)(*(int *)(param_1 + 0x6c) + 0x44) + 0x54) & 0x40) != 0) {
        return local_c;
      }
      BVar2 = IsWindowVisible(*(HWND *)(param_1 + 0x54));
      uVar8 = extraout_var_00;
      if ((BVar2 == 0) && (*(char *)(*(int *)(*(int *)(param_1 + 0x6c) + 0x44) + 0x1a6) == '\0')) {
        return local_c;
      }
    }
    if (*(char *)(*(int *)(param_1 + 0x6c) + 0x80) != '\0') {
      lParam = 0;
      wParam = FUN_00408bc8(0,CONCAT22(uVar8,0x17));
      SendMessageA(*(HWND *)(param_1 + 0x54),0xa100,wParam,lParam);
    }
  }
  GetWindowRect(param_2,&local_24);
  if (param_4 == (HDC)0x0) {
    local_10 = GetWindowDC(param_2);
  }
  else {
    local_10 = param_4;
  }
  iVar6 = *(int *)(param_1 + 0x7c);
  if (iVar6 != 0) {
    if (*(char *)(iVar6 + 0x24) != '\0') {
      FUN_004d7c10(param_1,param_2,&local_34);
      FUN_00407c24(&local_34,-local_24.left,-local_24.top);
      if (DAT_0077adb8 == 0) {
        FUN_004d8444(iVar6,param_2,local_10,local_8,DAT_0077adc0,&local_34);
      }
      else {
        FUN_004d8444(iVar6,param_2,local_10,local_8,0xffffffff,&local_34);
      }
    }
    iVar6 = *(int *)(param_1 + 0x80);
    if (iVar6 != 0) {
      if (*(char *)(iVar6 + 0x24) != '\0') {
        FUN_004d7cb0(param_1,param_2,&local_34);
        FUN_00407c24(&local_34,-local_24.left,-local_24.top);
        if (DAT_0077adb8 == 1) {
          FUN_004d8cdc(iVar6,param_2,local_10,local_8,DAT_0077adc0,&local_34);
        }
        else {
          FUN_004d8cdc(iVar6,param_2,local_10,local_8,0xffffffff,&local_34);
        }
      }
      if ((*(char *)(*(int *)(param_1 + 0x7c) + 0x24) != '\0') &&
         (*(char *)(*(int *)(param_1 + 0x80) + 0x24) != '\0')) {
        GetWindowRect(param_2,&local_34);
        FUN_00407c24(&local_34,-local_24.left,-local_24.top);
        local_34.bottom = local_34.bottom - *(int *)(param_1 + 0x94);
        local_34.top = FUN_004d7ad8(*(undefined4 *)(param_1 + 0x7c),1,0);
        local_34.top = local_34.bottom - local_34.top;
        if (*(char *)(param_1 + 0x85) == '\0') {
          local_34.right = local_34.right - *(int *)(param_1 + 0x8c);
          local_34.left = FUN_004d7ad8(*(undefined4 *)(param_1 + 0x80),1,0);
          local_34.left = local_34.right - local_34.left;
        }
        else {
          local_34.left = local_34.left + *(int *)(param_1 + 0x88);
          local_34.right = FUN_004d7ad8(*(undefined4 *)(param_1 + 0x80),1,0);
          local_34.right = local_34.right + local_34.left;
        }
        hWnd = GetParent(param_2);
        GetClientRect(hWnd,&local_44);
        MapWindowPoints(hWnd,(HWND)0x0,(LPPOINT)&local_44,2);
        CopyRect(&local_54,&local_34);
        FUN_00407c24(&local_54,local_24.left,local_24.top);
        local_5b = 0;
        FUN_0050c810(&local_8c,param_2,0);
        uVar3 = FUN_0055aa68(&local_34,1);
        uVar4 = FUN_0055aa54(&local_34,1);
        local_14 = (int *)FUN_00515d88(uVar4,uVar3);
        if (local_5c == '\x02') {
          DVar12 = 0xcc0020;
          x1 = local_34.left;
          y1 = local_34.top;
          FUN_0043b8dc(local_8c);
          pHVar5 = (HDC)FUN_00436ed0();
          iVar6 = (**(code **)(*local_14 + 0x20))();
          iVar7 = (**(code **)(*local_14 + 0x2c))();
          iVar10 = 0;
          iVar9 = 0;
          FUN_0043b8dc(local_14);
          hdc = (HDC)FUN_00436ed0();
          BitBlt(hdc,iVar9,iVar10,iVar7,iVar6,pHVar5,x1,y1,DVar12);
        }
        else {
          cVar1 = FUN_005606e4(*(int *)(param_1 + 0x58),
                               *(undefined4 *)(*(int *)(param_1 + 0x58) + 0x7964));
          if ((cVar1 == '\0') ||
             (*(int *)(*(int *)(*(int *)(param_1 + 0x58) + 0x7894) + 0x40 +
                      *(int *)(*(int *)(param_1 + 0x58) + 0x7964) * 300) != 100)) {
            local_88 = FUN_0055ecc4(*(undefined4 *)(param_1 + 0x58));
          }
          uVar3 = (**(code **)(*local_14 + 0x20))();
          puVar11 = local_9c;
          uVar4 = (**(code **)(*local_14 + 0x2c))();
          FUN_00407b64(0,0,uVar4,puVar11,uVar3);
          puVar11 = local_9c;
          FUN_0043b8dc(local_14);
          uVar3 = FUN_00436ed0();
          FUN_00510860(uVar3,puVar11,local_88);
        }
        cVar1 = FUN_004d7d4c(param_1,param_2,&local_54);
        if (cVar1 != '\0') {
          iVar6 = *(int *)(*(int *)(param_1 + 0x58) + 0x7a5c);
          cVar1 = FUN_005606c0(*(undefined4 *)(param_1 + 0x58),iVar6);
          if (cVar1 != '\0') {
            uVar3 = 1;
            iVar7 = *(int *)(*(int *)(param_1 + 0x58) + 0x788c) + iVar6 * 0x38;
            FUN_0050c930(&local_8c,local_c0);
            puVar11 = local_c0;
            iVar9 = FUN_0055aa68(*(int *)(*(int *)(param_1 + 0x58) + 0x788c) + 0xc + iVar6 * 0x38,0)
            ;
            iVar9 = iVar9 / (*(short *)(*(int *)(*(int *)(param_1 + 0x58) + 0x788c) + 0x1e +
                                       iVar6 * 0x38) + 1);
            iVar10 = (**(code **)(*local_14 + 0x20))();
            iVar10 = iVar10 - iVar9;
            iVar9 = FUN_0055aa54(*(int *)(*(int *)(param_1 + 0x58) + 0x788c) + 0xc + iVar6 * 0x38,0)
            ;
            iVar9 = iVar9 / (int)*(short *)(*(int *)(*(int *)(param_1 + 0x58) + 0x788c) + 0x1c +
                                           iVar6 * 0x38);
            iVar6 = (**(code **)(*local_14 + 0x2c))();
            FUN_00407b80(iVar6 - iVar9,iVar10,local_c8,puVar11);
            FUN_00525ecc(local_14,local_c8,0,puVar11,iVar7,uVar3);
          }
        }
        DVar12 = 0xcc0020;
        iVar10 = 0;
        iVar9 = 0;
        FUN_0043b8dc(local_14);
        pHVar5 = (HDC)FUN_00436ed0();
        iVar6 = (**(code **)(*local_14 + 0x20))();
        iVar7 = (**(code **)(*local_14 + 0x2c))();
        BitBlt(local_10,local_34.left,local_34.top,iVar7,iVar6,pHVar5,iVar9,iVar10,DVar12);
        FUN_00414340(&local_14);
      }
      if (param_4 == (HDC)0x0) {
        ReleaseDC(param_2,local_10);
      }
    }
  }
  return local_c;
}

