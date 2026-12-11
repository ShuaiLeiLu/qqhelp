// rea decompile_all
// name: FUN_0043bf70
// address: 0x43bf70
// body: available
// range: 0x43bf70-0x43c316 inclusive
// range: 0x43c34a-0x43c3a9 inclusive
// range: 0x43c3c2-0x43c3da inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x43bfdc (push 0x43c48d followed by fs-segment stack chaining); handler 0x43c48d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x43bfea (push 0x43c460 followed by fs-segment stack chaining); handler 0x43c460 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x43c1f2 (push 0x43c3db followed by fs-segment stack chaining); handler 0x43c3db lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x43c22b (push 0x43c343 followed by fs-segment stack chaining); handler 0x43c343 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x43c2aa (push 0x43c317 followed by fs-segment stack chaining); handler 0x43c317 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x43c390 (push 0x43c3aa followed by fs-segment stack chaining); handler 0x43c3aa lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0043bf70(undefined4 param_1,int *param_2,int param_3,undefined2 *param_4)

{
  WORD WVar1;
  uint uVar2;
  longlong lVar3;
  BITMAPINFO *pBVar4;
  int iVar5;
  undefined2 uVar7;
  undefined2 extraout_var;
  DWORD DVar6;
  HBITMAP h;
  HGDIOBJ ho;
  undefined2 extraout_var_00;
  uint uVar8;
  uint uVar9;
  undefined4 *in_FS_OFFSET;
  undefined1 auStackY_190 [128];
  undefined4 uVar10;
  undefined4 uVar11;
  undefined4 uStack_d4;
  undefined1 *puStack_d0;
  undefined1 *puStack_cc;
  undefined4 uStack_c8;
  undefined1 *puStack_c4;
  undefined1 *puStack_c0;
  undefined2 local_ae;
  int local_ac;
  ushort local_48;
  ushort local_46;
  WORD local_44;
  WORD local_42;
  BITMAPINFO *local_40;
  int *local_3c;
  HPALETTE local_38;
  HPALETTE local_34;
  HGDIOBJ local_30;
  HBITMAP local_2c;
  byte local_25;
  DWORD local_24;
  int local_20;
  BITMAPINFO *local_1c;
  void *local_18;
  HDC local_14;
  HDC local_10;
  int *local_c;
  undefined4 local_8;
  
  local_34 = (HPALETTE)0x0;
  local_2c = (HBITMAP)0x0;
  local_3c = (int *)0x0;
  puStack_c0 = (undefined1 *)0x43bfa3;
  local_c = param_2;
  local_8 = param_1;
  (**(code **)(*param_2 + 0xc))(param_2,&local_24,4);
  local_25 = local_24 == 0xc;
  if ((bool)local_25) {
    local_24 = 0x28;
  }
  puStack_c0 = (undefined1 *)0x43bfc8;
  local_40 = (BITMAPINFO *)FUN_00402ee0(local_24 + 0x40c);
  puStack_c4 = &LAB_0043c48d;
  uStack_c8 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_c8;
  puStack_d0 = &LAB_0043c460;
  uStack_d4 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_d4;
  local_1c = local_40;
  if (local_25 == 0) {
    puStack_cc = (undefined1 *)((int)register0x00000010 + -4);
    puStack_c0 = (undefined1 *)((int)register0x00000010 + -4);
    (**(code **)(*local_c + 0xc))(local_c,&(local_40->bmiHeader).biWidth,local_24 - 4);
    param_3 = param_3 - local_24;
    DVar6 = (local_40->bmiHeader).biCompression;
    if ((DVar6 != 3) && (DVar6 != 0)) {
      local_3c = (int *)FUN_0040437c(PTR_PTR_00426a34,1);
      if (param_4 == (undefined2 *)0x0) {
        FUN_00403aac(&local_ae,0xe,0);
        local_ae = 0x4d42;
        local_ac = local_24 + param_3;
        param_4 = &local_ae;
      }
      (**(code **)(*local_3c + 0x10))(local_3c,param_4,0xe);
      (**(code **)(*local_3c + 0x10))(local_3c,&local_24,4);
      (**(code **)(*local_3c + 0x10))(local_3c,&(local_1c->bmiHeader).biWidth,local_24 - 4);
      FUN_0042bd64(local_3c,local_c);
      (**(code **)(*local_3c + 0x14))(local_3c,-param_3,CONCAT22(extraout_var_00,2));
      local_c = local_3c;
    }
  }
  else {
    puStack_cc = (undefined1 *)((int)register0x00000010 + -4);
    puStack_c0 = (undefined1 *)((int)register0x00000010 + -4);
    (**(code **)(*local_c + 0xc))(local_c,&local_48,8);
    pBVar4 = local_40;
    FUN_00403aac(local_40,0x28,0);
    (pBVar4->bmiHeader).biWidth = (uint)local_48;
    (pBVar4->bmiHeader).biHeight = (uint)local_46;
    (pBVar4->bmiHeader).biPlanes = local_44;
    (pBVar4->bmiHeader).biBitCount = local_42;
    param_3 = param_3 + -0xc;
  }
  pBVar4 = local_40;
  (local_40->bmiHeader).biSize = local_24;
  iVar5 = (int)&(((BITMAPINFO *)(local_1c->bmiColors + -10))->bmiHeader).biSize + local_24;
  local_20 = iVar5;
  if ((local_40->bmiHeader).biPlanes != 1) {
    iVar5 = FUN_004371a8();
  }
  uVar7 = (undefined2)((uint)iVar5 >> 0x10);
  if (local_24 == 0x28) {
    WVar1 = (pBVar4->bmiHeader).biBitCount;
    if (((WVar1 == 0x10) || (WVar1 == 0x20)) && ((pBVar4->bmiHeader).biCompression == 3)) {
      FUN_0042bcf4(local_c,local_20,0xc);
      local_20 = local_20 + 0xc;
      param_3 = param_3 + -0xc;
      uVar7 = extraout_var;
    }
  }
  if ((pBVar4->bmiHeader).biClrUsed == 0) {
    DVar6 = FUN_00437438(CONCAT22(uVar7,(pBVar4->bmiHeader).biBitCount));
    (pBVar4->bmiHeader).biClrUsed = DVar6;
  }
  uVar9 = (uint)local_25;
  FUN_0042bcf4(local_c,local_20,(pBVar4->bmiHeader).biClrUsed * (uint)(byte)(&DAT_007768d4)[uVar9]);
  lVar3 = (longlong)(int)(pBVar4->bmiHeader).biClrUsed *
          (longlong)(int)(uint)(byte)(&DAT_007768d4)[uVar9];
  uVar8 = (uint)((ulonglong)lVar3 >> 0x20);
  uVar9 = param_3 - (int)lVar3;
  if ((pBVar4->bmiHeader).biSizeImage == 0) {
    iVar5 = FUN_00437458((pBVar4->bmiHeader).biWidth,(pBVar4->bmiHeader).biBitCount,0x20);
    uVar2 = (pBVar4->bmiHeader).biHeight;
    uVar8 = (int)uVar2 >> 0x1f;
    (pBVar4->bmiHeader).biSizeImage = iVar5 * ((uVar2 ^ uVar8) - uVar8);
  }
  uVar2 = (pBVar4->bmiHeader).biSizeImage;
  if (uVar2 < uVar9) {
    uVar9 = uVar2;
  }
  if (local_25 != 0) {
    FUN_00437700(local_20,uVar8);
  }
  GetDC((HWND)0x0);
  local_10 = (HDC)FUN_004372c8();
  uVar10 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStackY_190 + 0xb0;
  DVar6 = (local_40->bmiHeader).biCompression;
  if (((DVar6 == 0) || (DVar6 == 3)) && ((char)PTR_LAB_00408cff_1_00776644 == '\0')) {
    local_2c = CreateDIBSection(local_10,local_1c,0,&local_18,(HANDLE)0x0,0);
    if ((local_2c == (HBITMAP)0x0) || (local_18 == (void *)0x0)) {
      DVar6 = GetLastError();
      if (DVar6 == 0) {
        FUN_004371a8();
      }
      else {
        FUN_00413be0();
      }
    }
    uVar11 = *in_FS_OFFSET;
    *in_FS_OFFSET = auStackY_190 + 0xa4;
    FUN_0042bcf4(local_c,local_18,uVar9);
    *in_FS_OFFSET = uVar11;
    *in_FS_OFFSET = uVar10;
    ReleaseDC((HWND)0x0,local_10);
    return;
  }
  local_14 = (HDC)0x0;
  local_18 = (void *)FUN_00402ee0(uVar9);
  *in_FS_OFFSET = auStackY_190 + 0xa4;
  FUN_0042bcf4(local_c,local_18,uVar9);
  CreateCompatibleDC(local_10);
  local_14 = (HDC)FUN_004372c8();
  h = CreateCompatibleBitmap(local_10,1,1);
  local_30 = SelectObject(local_14,h);
  local_38 = (HPALETTE)0x0;
  DVar6 = (local_40->bmiHeader).biClrUsed;
  if (DVar6 != 0) {
    local_34 = (HPALETTE)FUN_004379c4(0,local_20,DVar6);
    local_38 = SelectPalette(local_14,local_34,0);
    RealizePalette(local_14);
  }
  uVar10 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStackY_190 + 0x98;
  local_2c = CreateDIBitmap(local_14,&local_1c->bmiHeader,4,local_18,local_1c,0);
  if (local_2c == (HBITMAP)0x0) {
    DVar6 = GetLastError();
    if (DVar6 == 0) {
      FUN_004371a8();
    }
    else {
      FUN_00413be0();
    }
  }
  *in_FS_OFFSET = uVar10;
  if (local_38 != (HPALETTE)0x0) {
    SelectPalette(local_14,local_38,-1);
  }
  ho = SelectObject(local_14,local_30);
  DeleteObject(ho);
  return;
}

