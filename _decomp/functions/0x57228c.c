// rea decompile_all
// name: FUN_0057228c
// address: 0x57228c
// body: available
// range: 0x57228c-0x5724f0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0057228c(HDC param_1,int param_2,int param_3,byte param_4,COLORREF param_5,COLORREF param_6
                 ,int param_7,int param_8)

{
  int iVar1;
  int iVar2;
  bool bVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  COLORREF CVar9;
  COLORREF CVar10;
  uint uVar11;
  RECT local_70;
  RECT local_60;
  RECT local_50;
  uint local_40;
  HBRUSH local_3c;
  int local_38;
  int local_34;
  int local_30;
  COLORREF local_2c;
  int local_28;
  int local_24;
  HDC local_20;
  COLORREF local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  int local_8;
  
  local_20 = param_1;
  if (((param_5 == param_6) || (param_2 < 5)) || (param_3 < 5)) {
    local_28 = param_3;
    local_24 = param_2;
    local_3c = CreateSolidBrush(param_6);
    FUN_0042742c(0,0,local_24 + 1,&local_50,local_28 + 1);
    FillRect(local_20,&local_50,local_3c);
    DeleteObject(local_3c);
  }
  else {
    local_2c = param_5;
    local_40 = (uint)param_4;
    CVar10 = param_5;
    if (8 < local_40) {
      CVar10 = (COLORREF)(0x100 % (ulonglong)(longlong)(int)local_40);
      local_40 = (int)(0x100 / (ulonglong)(longlong)(int)local_40) + 1;
    }
    local_40 = local_40 - 1;
    if ((int)local_40 < 0) {
      local_40 = 0;
    }
    uVar4 = param_2 - 1U >> 1;
    local_70.left = uVar4 + 1;
    uVar5 = param_3 - 1U >> 1;
    local_70.bottom = uVar5 + 1;
    local_24 = uVar4 - param_8;
    local_28 = uVar5 - param_7;
    local_38 = local_24;
    if (local_24 < local_28) {
      local_38 = local_28;
    }
    local_38 = local_38 + 1;
    local_60.top = local_70.bottom;
    local_60.right = local_70.left;
    uVar4 = FUN_00408b90(param_5,CVar10);
    local_10 = (uVar4 & 0xff) << 0x10;
    uVar4 = FUN_00408b94(local_2c);
    local_c = (uVar4 & 0xff) << 0x10;
    uVar4 = FUN_00408b98(local_2c);
    local_8 = (uVar4 & 0xff) << 0x10;
    uVar4 = FUN_00408b90(param_6);
    iVar6 = (uVar4 & 0xff) * 0x10000 - local_10;
    iVar7 = iVar6 / local_38;
    uVar4 = FUN_00408b94(param_6,iVar6 % local_38);
    iVar6 = (uVar4 & 0xff) * 0x10000 - local_c;
    iVar8 = iVar6 / local_38;
    uVar4 = FUN_00408b98(param_6,iVar6 % local_38);
    iVar6 = (int)((uVar4 & 0xff) * 0x10000 - local_8) / local_38;
    local_14 = local_24 << 0x10;
    local_18 = local_28 << 0x10;
    local_30 = (int)local_14 / local_38;
    local_34 = (int)local_18 / local_38;
    local_1c = local_2c;
    do {
      CVar10 = local_1c;
      local_60.bottom = local_60.top;
      local_70.top = local_60.top;
      local_70.right = local_70.left;
      uVar11 = local_40;
      uVar5 = local_18;
      uVar4 = local_14;
      do {
        local_14 = uVar4;
        local_18 = uVar5;
        local_8 = local_8 + iVar6;
        iVar1 = local_c + iVar8;
        iVar2 = local_10 + iVar7;
        uVar4 = local_14 - local_30;
        uVar5 = local_18 - local_34;
        local_c._2_1_ = (undefined1)((uint)iVar1 >> 0x10);
        local_10._2_1_ = (undefined1)((uint)iVar2 >> 0x10);
        CVar9 = CONCAT31(CONCAT21((short)((uint)local_8 >> 0x10),local_c._2_1_),local_10._2_1_);
        uVar11 = uVar11 + -1;
        local_14._2_2_ = (ushort)(uVar4 >> 0x10);
        local_18._2_2_ = (ushort)(uVar5 >> 0x10);
        local_10 = iVar2;
        local_c = iVar1;
        if ((local_1c != CVar9) && ((int)uVar11 < 0)) break;
      } while ((local_14._2_2_ < 0x8000) || (local_18._2_2_ < 0x8000));
      local_1c = CVar9;
      local_18 = uVar5;
      local_14 = uVar4;
      if ((local_14._2_2_ < 0x8000) || (bVar3 = local_18._2_2_ < 0x8000, bVar3)) {
        local_3c = CreateSolidBrush(CVar10);
        local_70.left = local_14 >> 0x10;
        local_60.top = local_18 >> 0x10;
        local_60.left = local_70.left;
        if (local_60.top != local_60.bottom) {
          FillRect(local_20,&local_60,local_3c);
        }
        if (local_70.left != local_70.right) {
          FillRect(local_20,&local_70,local_3c);
        }
        DeleteObject(local_3c);
      }
    } while ((local_14._2_2_ < 0x8000) || (local_18._2_2_ < 0x8000));
  }
  return;
}

