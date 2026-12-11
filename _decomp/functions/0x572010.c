// rea decompile_all
// name: FUN_00572010
// address: 0x572010
// body: available
// range: 0x572010-0x57228a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00572010(HDC param_1,int param_2,int param_3,byte param_4,COLORREF param_5,COLORREF param_6
                 ,int param_7)

{
  int iVar1;
  int iVar2;
  COLORREF CVar3;
  uint uVar4;
  int iVar5;
  COLORREF CVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  RECT local_54;
  uint local_44;
  char local_3d;
  HBRUSH local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  COLORREF local_28;
  COLORREF local_24;
  int local_20;
  int local_1c;
  HDC local_18;
  COLORREF local_14;
  undefined4 local_10;
  undefined4 local_c;
  int local_8;
  
  iVar7 = 0;
  iVar8 = 0;
  local_34 = 0;
  local_38 = 0;
  if (param_2 == 0) {
    local_3d = '\0';
    if (param_3 < 0) {
      iVar8 = param_7;
    }
    else {
      iVar8 = param_3 + 1;
    }
    local_38 = 1;
    local_20 = param_3;
  }
  else {
    local_20 = 0;
    local_3d = '\x01';
    if (param_2 < 0) {
      iVar7 = param_7;
    }
    else {
      iVar7 = param_2 + 1;
    }
    local_34 = 1;
  }
  local_24 = param_6;
  local_28 = param_5;
  local_44 = (uint)param_4;
  if (8 < local_44) {
    local_44 = (int)(0xff / (ulonglong)(longlong)(int)local_44) + 1;
  }
  local_44 = local_44 - 1;
  local_1c = param_2;
  local_18 = param_1;
  if ((int)local_44 < 0) {
    local_44 = 0;
  }
  do {
    if (local_3d == '\0') {
      iVar9 = iVar8 - local_38;
    }
    else {
      iVar9 = iVar7 - local_34;
    }
    iVar9 = iVar9 + 1;
    uVar4 = FUN_00408b90(local_28);
    local_10 = (uVar4 & 0xff) << 0x10;
    uVar4 = FUN_00408b94(local_28);
    local_c = (uVar4 & 0xff) << 0x10;
    uVar4 = FUN_00408b98(local_28);
    local_8 = (uVar4 & 0xff) << 0x10;
    if (iVar9 < 1) {
      local_30 = 0;
      local_2c = 0;
      iVar9 = 0;
    }
    else {
      uVar4 = FUN_00408b90(local_24);
      iVar5 = (uVar4 & 0xff) * 0x10000 - local_10;
      local_30 = iVar5 / iVar9;
      uVar4 = FUN_00408b94(local_24,iVar5 % iVar9);
      iVar5 = (uVar4 & 0xff) * 0x10000 - local_c;
      local_2c = iVar5 / iVar9;
      uVar4 = FUN_00408b98(local_24,iVar5 % iVar9);
      iVar9 = (int)((uVar4 & 0xff) * 0x10000 - local_8) / iVar9;
    }
    local_14 = local_28;
    if (local_3d == '\0') {
      local_54.left = 0;
      local_54.right = 8;
      iVar5 = iVar8;
      do {
        CVar3 = local_14;
        uVar4 = local_44;
        iVar8 = iVar5;
        do {
          local_8 = local_8 + iVar9;
          iVar1 = local_c + local_2c;
          iVar2 = local_10 + local_30;
          local_c._2_1_ = (undefined1)((uint)iVar1 >> 0x10);
          local_10._2_1_ = (undefined1)((uint)iVar2 >> 0x10);
          CVar6 = CONCAT31(CONCAT21((short)((uint)local_8 >> 0x10),local_c._2_1_),local_10._2_1_);
          iVar8 = iVar8 + -1;
          uVar4 = uVar4 + -1;
          local_10 = iVar2;
          local_c = iVar1;
          if ((local_14 != CVar6) && ((int)uVar4 < 0)) break;
        } while (local_38 <= iVar8);
        local_54.top = iVar8;
        local_54.bottom = iVar5;
        local_14 = CVar6;
        local_3c = CreateSolidBrush(CVar3);
        FillRect(local_18,&local_54,local_3c);
        DeleteObject(local_3c);
        iVar5 = iVar8;
      } while (local_38 <= iVar8);
    }
    else {
      local_54.top = 0;
      local_54.bottom = 8;
      iVar5 = iVar7;
      do {
        CVar3 = local_14;
        uVar4 = local_44;
        iVar7 = iVar5;
        do {
          local_8 = local_8 + iVar9;
          iVar1 = local_c + local_2c;
          iVar2 = local_10 + local_30;
          local_c._2_1_ = (undefined1)((uint)iVar1 >> 0x10);
          local_10._2_1_ = (undefined1)((uint)iVar2 >> 0x10);
          CVar6 = CONCAT31(CONCAT21((short)((uint)local_8 >> 0x10),local_c._2_1_),local_10._2_1_);
          iVar7 = iVar7 + -1;
          uVar4 = uVar4 + -1;
          local_10 = iVar2;
          local_c = iVar1;
          if ((local_14 != CVar6) && ((int)uVar4 < 0)) break;
        } while (local_34 <= iVar7);
        local_54.left = iVar7;
        local_54.right = iVar5;
        local_14 = CVar6;
        local_3c = CreateSolidBrush(CVar3);
        FillRect(local_18,&local_54,local_3c);
        DeleteObject(local_3c);
        iVar5 = iVar7;
      } while (local_34 <= iVar7);
    }
    local_24 = param_5;
    local_28 = param_6;
    if (local_1c < 1) {
      if (local_20 < 1) {
        return;
      }
      local_38 = local_20 + 2;
      local_20 = 0;
      iVar8 = param_7;
    }
    else {
      local_34 = local_1c + 2;
      local_1c = 0;
      iVar7 = param_7;
    }
  } while( true );
}

