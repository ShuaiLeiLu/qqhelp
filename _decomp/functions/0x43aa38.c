// rea decompile_all
// name: FUN_0043aa38
// address: 0x43aa38
// body: available
// range: 0x43aa38-0x43ad8f inclusive
// range: 0x43ad97-0x43afd9 inclusive
// range: 0x43afe1-0x43b003 inclusive
// range: 0x43b08d-0x43b098 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x43aaf2 (push 0x43b086 followed by fs-segment stack chaining); handler 0x43b086 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x43ab74 (push 0x43ad90 followed by fs-segment stack chaining); handler 0x43ad90 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x43adbf (push 0x43b037 followed by fs-segment stack chaining); handler 0x43b037 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x43adcd (push 0x43b026 followed by fs-segment stack chaining); handler 0x43b026 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x43ae03 (push 0x43b004 followed by fs-segment stack chaining); handler 0x43b004 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x43af0b (push 0x43afda followed by fs-segment stack chaining); handler 0x43afda lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


HPALETTE FUN_0043aa38(HBITMAP param_1,HPALETTE param_2,HPALETTE param_3,int param_4,int param_5)

{
  int iVar1;
  int iVar2;
  UINT UVar3;
  HBRUSH hbr;
  COLORREF CVar4;
  HGDIOBJ h;
  uint uVar5;
  HPALETTE pHVar6;
  DWORD *pDVar7;
  LPBITMAPINFO ptVar8;
  undefined4 *in_FS_OFFSET;
  byte bVar9;
  undefined1 auStackY_188 [128];
  undefined4 uVar10;
  undefined1 *puVar11;
  undefined1 *puVar12;
  RECT local_9c;
  undefined1 local_8c [4];
  int local_88;
  int local_84;
  int local_78;
  int local_74;
  HPALETTE local_38;
  RGBQUAD local_34;
  undefined4 local_30;
  LPVOID local_2c;
  LPBITMAPINFO local_28;
  HDC local_24;
  HDC local_20;
  HDC local_1c;
  HGDIOBJ local_18;
  HPALETTE local_14;
  HPALETTE local_10;
  HPALETTE local_c;
  undefined4 local_8;
  
  bVar9 = 0;
  puVar11 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = (HPALETTE)0x0;
  if (((*(int *)(param_5 + 0x18) == 0) ||
      ((*(int *)(param_5 + 0x1c) != 0 && (*(int *)(param_5 + 0x20) != 0)))) &&
     ((*(int *)(param_5 + 0x18) != 0 ||
      ((*(int *)(param_5 + 4) != 0 && (*(int *)(param_5 + 8) != 0)))))) {
    local_10 = param_3;
    local_c = param_2;
    local_8 = param_1;
    FUN_0043a5f4(param_1);
    local_74 = 0;
    if (local_8 != (HBITMAP)0x0) {
      iVar1 = GetObjectA(local_8,0x54,local_8c);
      if (iVar1 < 0x18) {
        FUN_004371a8();
      }
    }
    GetDC((HWND)0x0);
    local_1c = (HDC)FUN_004372c8();
    CreateCompatibleDC(local_1c);
    local_20 = (HDC)FUN_004372c8();
    *in_FS_OFFSET = local_8c + -0x28;
    if (*(uint *)(param_5 + 0x18) < 0x28) {
      if ((*(ushort *)(param_5 + 0x10) | *(ushort *)(param_5 + 0x12)) == 1) {
        CreateBitmap(*(int *)(param_5 + 4),*(int *)(param_5 + 8),1,1,(void *)0x0);
        local_14 = (HPALETTE)FUN_004372c8();
      }
      else {
        CreateCompatibleBitmap(local_1c,*(int *)(param_5 + 4),*(int *)(param_5 + 8));
        local_14 = (HPALETTE)FUN_004372c8();
      }
      FUN_004372c8(local_14);
      SelectObject(local_20,local_14);
      local_18 = (HGDIOBJ)FUN_004372c8();
      *in_FS_OFFSET = local_8c + -0x34;
      *in_FS_OFFSET = auStackY_188 + 0xbc;
      local_38 = (HPALETTE)0x0;
      pHVar6 = (HPALETTE)0x0;
      if (local_10 != (HPALETTE)0x0) {
        local_38 = SelectPalette(local_20,local_10,0);
        RealizePalette(local_20);
      }
      uVar10 = *in_FS_OFFSET;
      *in_FS_OFFSET = auStackY_188 + 0xb0;
      if (param_4 == 0) {
        PatBlt(local_20,0,0,*(int *)(param_5 + 4),*(int *)(param_5 + 8),0xff0062);
      }
      else {
        hbr = (HBRUSH)FUN_00436560(*(undefined4 *)(param_4 + 0x14));
        FUN_0042742c(0,0,*(undefined4 *)(param_5 + 4));
        FillRect(local_20,&local_9c,hbr);
        CVar4 = FUN_004358a0(*(undefined4 *)(*(int *)(param_4 + 0xc) + 0x18));
        SetTextColor(local_20,CVar4);
        FUN_00436524(*(undefined4 *)(param_4 + 0x14));
        CVar4 = FUN_004358a0();
        SetBkColor(local_20,CVar4);
        if ((*(short *)(param_5 + 0x26) == 1) && (*(int *)(param_5 + 0x14) != 0)) {
          local_34 = (RGBQUAD)FUN_004358a0(*(undefined4 *)(*(int *)(param_4 + 0xc) + 0x18));
          FUN_00436524(*(undefined4 *)(param_4 + 0x14));
          local_30 = FUN_004358a0();
          SetDIBColorTable(local_20,0,2,&local_34);
        }
      }
      if (local_8 == (HBITMAP)0x0) {
        pHVar6 = (HPALETTE)0x0;
        *in_FS_OFFSET = uVar10;
        if (local_10 != (HPALETTE)0x0) {
          pHVar6 = SelectPalette(local_20,local_38,-1);
        }
        return pHVar6;
      }
      CreateCompatibleDC(local_1c);
      local_24 = (HDC)FUN_004372c8();
      uVar10 = *in_FS_OFFSET;
      *in_FS_OFFSET = auStackY_188 + 0xa4;
      SelectObject(local_24,local_8);
      h = (HGDIOBJ)FUN_004372c8();
      if (local_c != (HPALETTE)0x0) {
        pHVar6 = SelectPalette(local_24,local_c,0);
        RealizePalette(local_24);
      }
      if (param_4 != 0) {
        CVar4 = FUN_004358a0(*(undefined4 *)(*(int *)(param_4 + 0xc) + 0x18));
        SetTextColor(local_24,CVar4);
        FUN_00436524(*(undefined4 *)(param_4 + 0x14));
        CVar4 = FUN_004358a0();
        SetBkColor(local_24,CVar4);
      }
      BitBlt(local_20,0,0,*(int *)(param_5 + 4),*(int *)(param_5 + 8),local_24,0,0,0xcc0020);
      if (local_c != (HPALETTE)0x0) {
        SelectPalette(local_24,pHVar6,-1);
      }
      SelectObject(local_24,h);
      FUN_004372c8();
      *in_FS_OFFSET = uVar10;
      pHVar6 = (HPALETTE)DeleteDC(local_24);
      return pHVar6;
    }
    local_28 = (LPBITMAPINFO)FUN_00402ee0(0x42c);
    uVar10 = *in_FS_OFFSET;
    *in_FS_OFFSET = local_8c + -0x34;
    *(undefined4 *)(param_5 + 0x18) = 0x28;
    *(undefined2 *)(param_5 + 0x24) = 1;
    puVar12 = (undefined1 *)((int)register0x00000010 + -4);
    if (*(short *)(param_5 + 0x26) == 0) {
      iVar1 = GetDeviceCaps(local_1c,0xc);
      iVar2 = GetDeviceCaps(local_1c,0xe);
      *(short *)(param_5 + 0x26) = (short)iVar1 * (short)iVar2;
      puVar12 = puVar11;
    }
    pDVar7 = (DWORD *)(param_5 + 0x18);
    ptVar8 = local_28;
    for (iVar1 = 10; iVar1 != 0; iVar1 = iVar1 + -1) {
      (ptVar8->bmiHeader).biSize = *pDVar7;
      pDVar7 = pDVar7 + (uint)bVar9 * -2 + 1;
      ptVar8 = (LPBITMAPINFO)((int)ptVar8 + (uint)bVar9 * -8 + 4);
    }
    *(undefined4 *)(param_5 + 4) = *(undefined4 *)(param_5 + 0x1c);
    *(undefined4 *)(param_5 + 8) = *(undefined4 *)(param_5 + 0x20);
    if (*(ushort *)(param_5 + 0x26) < 9) {
      if ((*(short *)(param_5 + 0x26) == 1) && ((local_8 == (HBITMAP)0x0 || (local_78 == 0)))) {
        local_28->bmiColors[0].rgbBlue = '\0';
        local_28->bmiColors[0].rgbGreen = '\0';
        local_28->bmiColors[0].rgbRed = '\0';
        local_28->bmiColors[0].rgbReserved = '\0';
        local_28[1].bmiHeader.biSize = 0xffffff;
      }
      else if (local_10 == (HPALETTE)0x0) {
        if (local_8 != (HBITMAP)0x0) {
          local_18 = SelectObject(local_20,local_8);
          if ((local_74 == 0) || (local_78 == 0)) {
            uVar5 = (int)*(uint *)(param_5 + 0x20) >> 0x1f;
            GetDIBits(local_20,local_8,0,(*(uint *)(param_5 + 0x20) ^ uVar5) - uVar5,(LPVOID)0x0,
                      local_28,0);
          }
          else {
            UVar3 = GetDIBColorTable(local_20,0,0x100,local_28->bmiColors);
            *(UINT *)(param_5 + 0x38) = UVar3;
          }
          SelectObject(local_20,local_18);
        }
      }
      else {
        FUN_00437a68(local_10,local_28->bmiColors,0xff);
      }
    }
    else if (((*(short *)(param_5 + 0x26) == 0x10) || (*(short *)(param_5 + 0x26) == 0x20)) &&
            ((*(byte *)(param_5 + 0x28) & 3) != 0)) {
      FUN_0043a9ec(param_5,param_5);
      FUN_00403188(param_5 + 0x40,local_28->bmiColors,0xc);
    }
    CreateDIBSection(local_1c,local_28,0,&local_2c,(HANDLE)0x0,0);
    local_14 = (HPALETTE)FUN_004372c8();
    if (local_2c == (LPVOID)0x0) {
      FUN_00437220();
    }
    if ((((local_8 == (HBITMAP)0x0) || (*(int *)(param_5 + 0x1c) != local_88)) ||
        (*(int *)(param_5 + 0x20) != local_84)) || (*(ushort *)(param_5 + 0x26) < 9)) {
      *in_FS_OFFSET = uVar10;
      pHVar6 = (HPALETTE)FUN_00402f10(local_28,uVar10,puVar12);
      return pHVar6;
    }
    uVar5 = (int)*(uint *)(param_5 + 0x20) >> 0x1f;
    GetDIBits(local_20,local_8,0,(*(uint *)(param_5 + 0x20) ^ uVar5) - uVar5,local_2c,local_28,0);
    FUN_00404cfc();
    FUN_00404cfc();
  }
  return local_14;
}

