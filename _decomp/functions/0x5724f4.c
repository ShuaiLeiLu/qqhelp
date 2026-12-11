// rea decompile_all
// name: FUN_005724f4
// address: 0x5724f4
// body: available
// range: 0x5724f4-0x5728d7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005724f4(HDC param_1,uint param_2,uint param_3,byte param_4,COLORREF param_5,
                 COLORREF param_6)

{
  int iVar1;
  int iVar2;
  int iVar3;
  COLORREF CVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  COLORREF CVar8;
  uint uVar9;
  POINT local_64;
  uint local_5c;
  uint local_58;
  uint local_54;
  uint local_50;
  uint local_4c;
  uint local_48;
  uint local_44;
  HGDIOBJ local_40;
  HBRUSH local_3c;
  int local_38;
  int local_34;
  int local_30;
  COLORREF local_2c;
  uint local_28;
  uint local_24;
  HDC local_20;
  COLORREF local_1c;
  undefined4 local_18;
  uint local_14;
  undefined4 local_10;
  undefined4 local_c;
  int local_8;
  
  if ((int)param_2 < 1) {
    local_14 = param_2 * -0x10000;
    local_2c = param_5;
    param_5 = param_6;
  }
  else {
    local_2c = param_6;
    local_14 = 0;
  }
  local_44 = (uint)param_4;
  if (8 < local_44) {
    local_44 = (int)(0xff / (ulonglong)(longlong)(int)local_44) + 1;
  }
  local_44 = local_44 - 1;
  if ((int)local_44 < 0) {
    local_44 = 0;
  }
  local_28 = param_3;
  local_24 = param_2;
  local_20 = param_1;
  iVar5 = FUN_00403500((int)((longlong)(int)param_3 * (longlong)(int)param_3),
                       (int)((ulonglong)((longlong)(int)param_3 * (longlong)(int)param_3) >> 0x20));
  uVar9 = iVar5 + 1;
  uVar6 = FUN_00408b90(local_2c);
  local_10 = (uVar6 & 0xff) << 0x10;
  uVar6 = FUN_00408b94(local_2c);
  local_c = (uVar6 & 0xff) << 0x10;
  uVar6 = FUN_00408b98(local_2c);
  local_8 = (uVar6 & 0xff) << 0x10;
  uVar6 = FUN_00408b90(param_5);
  iVar5 = (uVar6 & 0xff) * 0x10000 - local_10;
  local_34 = iVar5 / (int)uVar9;
  uVar6 = FUN_00408b94(param_5,iVar5 % (int)uVar9);
  iVar5 = (uVar6 & 0xff) * 0x10000 - local_c;
  local_30 = iVar5 / (int)uVar9;
  uVar6 = FUN_00408b98(param_5,iVar5 % (int)uVar9);
  iVar5 = (int)((uVar6 & 0xff) * 0x10000 - local_8) / (int)uVar9;
  if ((int)local_24 < 1) {
    iVar7 = -local_14;
  }
  else {
    iVar7 = local_24 << 0x10;
  }
  iVar7 = iVar7 / (int)(uVar9 >> 1);
  local_18 = local_28 << 0x10;
  local_38 = local_18 / (int)(uVar9 >> 1);
  local_1c = local_2c;
  local_64.x = local_14 >> 0x10;
  local_58 = local_28;
  local_50 = local_28;
  local_48 = local_28;
  local_5c = local_64.x;
  local_54 = local_64.x;
  do {
    CVar4 = local_1c;
    uVar6 = local_44;
    iVar3 = local_18;
    do {
      local_18 = iVar3;
      local_8 = local_8 + iVar5;
      iVar1 = local_c + local_30;
      iVar2 = local_10 + local_34;
      local_14 = local_14 + iVar7;
      iVar3 = local_18 - local_38;
      local_c._2_1_ = (undefined1)((uint)iVar1 >> 0x10);
      local_10._2_1_ = (undefined1)((uint)iVar2 >> 0x10);
      CVar8 = CONCAT31(CONCAT21((short)((uint)local_8 >> 0x10),local_c._2_1_),local_10._2_1_);
      uVar6 = uVar6 + -1;
      local_18._2_2_ = (ushort)((uint)iVar3 >> 0x10);
      local_10 = iVar2;
      local_c = iVar1;
      if ((local_1c != CVar8) && ((int)uVar6 < 0)) break;
    } while (local_18._2_2_ < 0x8000);
    local_1c = CVar8;
    if (local_18._2_2_ < 0x8000) {
      local_64.y = (LONG)local_18._2_2_;
      local_4c = local_14 >> 0x10;
      if ((local_64.y < (int)local_58) || (local_4c != local_54)) {
        local_18 = iVar3;
        local_3c = CreateSolidBrush(CVar4);
        local_40 = SelectObject(local_20,local_3c);
        Polygon(local_20,&local_64,4);
        SelectObject(local_20,local_40);
        DeleteObject(local_3c);
        local_58 = local_64.y;
        local_54 = local_4c;
        iVar3 = local_18;
      }
    }
    local_18 = iVar3;
  } while (local_18._2_2_ < 0x8000);
  local_64.y = 0;
  if ((int)local_24 < 1) {
    local_4c = 0;
  }
  else {
    local_4c = local_24;
  }
  if ((0 < (int)local_58) || (local_4c != local_54)) {
    local_3c = CreateSolidBrush(CVar4);
    local_40 = SelectObject(local_20,local_3c);
    Polygon(local_20,&local_64,4);
    SelectObject(local_20,local_40);
    DeleteObject(local_3c);
    local_58 = local_64.y;
    local_54 = local_4c;
  }
  if ((int)local_24 < 1) {
    local_14 = local_24 * -0x10000;
  }
  else {
    local_14 = 0;
  }
  local_18 = local_28 << 0x10;
  do {
    CVar4 = local_1c;
    uVar6 = local_44;
    iVar3 = local_18;
    do {
      local_18 = iVar3;
      local_8 = local_8 + iVar5;
      iVar1 = local_c + local_30;
      iVar2 = local_10 + local_34;
      local_14 = local_14 + iVar7;
      iVar3 = local_18 - local_38;
      local_c._2_1_ = (undefined1)((uint)iVar1 >> 0x10);
      local_10._2_1_ = (undefined1)((uint)iVar2 >> 0x10);
      CVar8 = CONCAT31(CONCAT21((short)((uint)local_8 >> 0x10),local_c._2_1_),local_10._2_1_);
      uVar6 = uVar6 + -1;
      local_18._2_2_ = (ushort)((uint)iVar3 >> 0x10);
      local_10 = iVar2;
      local_c = iVar1;
      if ((local_1c != CVar8) && ((int)uVar6 < 0)) break;
    } while (local_18._2_2_ < 0x8000);
    local_1c = CVar8;
    if (local_18._2_2_ < 0x8000) {
      local_64.x = local_14 >> 0x10;
      local_48 = (uint)local_18._2_2_;
      if ((local_64.x != local_5c) || ((int)local_48 < (int)local_50)) {
        local_18 = iVar3;
        local_3c = CreateSolidBrush(CVar4);
        local_40 = SelectObject(local_20,local_3c);
        Polygon(local_20,&local_64,4);
        SelectObject(local_20,local_40);
        DeleteObject(local_3c);
        local_5c = local_64.x;
        local_50 = local_48;
        iVar3 = local_18;
      }
    }
    local_18 = iVar3;
    if (0x7fff < local_18._2_2_) {
      local_64.x = local_14 >> 0x10;
      if ((int)local_24 < 1) {
        local_48 = 0;
      }
      else {
        local_48 = local_24;
      }
      if ((local_64.x != local_5c) || ((int)local_48 < (int)local_50)) {
        local_3c = CreateSolidBrush(CVar4);
        local_40 = SelectObject(local_20,local_3c);
        Polygon(local_20,&local_64,4);
        SelectObject(local_20,local_40);
        DeleteObject(local_3c);
      }
      return;
    }
  } while( true );
}

