// rea decompile_all
// name: FUN_0061a0e4
// address: 0x61a0e4
// body: available
// range: 0x61a0e4-0x61a319 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0061a0e4(int param_1)

{
  byte bVar1;
  int iVar2;
  bool bVar3;
  DWORD DVar4;
  HPALETTE pHVar5;
  HDC pHVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;
  undefined1 *puVar12;
  BOOL BVar13;
  undefined1 *puVar14;
  undefined1 local_3c [16];
  undefined1 local_2c [17];
  undefined4 local_1b;
  undefined4 uStack_17;
  undefined4 uStack_13;
  undefined4 uStack_f;
  char local_b;
  char local_a;
  char local_9;
  int local_8;
  
  local_8 = param_1;
  if (((*(byte *)(param_1 + 0x58) & 0x20) == 0) ||
     (DVar4 = GetObjectType(*(HGDIOBJ *)(param_1 + 0x74)), DVar4 == 3)) {
    iVar11 = 0;
    if (((*(byte *)(local_8 + 0x58) & 0x80) == 0) || (*(int *)(local_8 + 0x60) != 0)) {
      local_9 = '\0';
    }
    else {
      local_9 = '\x01';
    }
    local_a = '\0';
    bVar3 = false;
    local_b = '\0';
    bVar1 = *(byte *)(local_8 + 100);
    if (bVar1 < 2) {
      iVar11 = FUN_0043b8dc(*(undefined4 *)(local_8 + 0x68));
      uVar7 = FUN_0043b8dc(*(undefined4 *)(local_8 + 0x68));
      FUN_00436eac(uVar7,&local_1b);
      bVar3 = true;
    }
    else if (bVar1 == 2) {
      iVar11 = FUN_0043b8dc(*(undefined4 *)(local_8 + 0x68));
      uVar7 = FUN_0043b8dc(*(undefined4 *)(local_8 + 0x68));
      FUN_00436eac(uVar7,&local_1b);
      bVar3 = true;
      local_b = '\x01';
    }
    else if (bVar1 == 3) {
      if (*(byte *)(local_8 + 0x65) < 2) {
        iVar11 = *(int *)(local_8 + 0x44);
        local_1b = *(undefined4 *)(local_8 + 0x48);
        uStack_17 = *(undefined4 *)(local_8 + 0x4c);
        uStack_13 = *(undefined4 *)(local_8 + 0x50);
        uStack_f = *(undefined4 *)(local_8 + 0x54);
      }
      else if ((byte)(*(byte *)(local_8 + 0x65) - 2) < 2) {
        iVar11 = FUN_0043b8dc(*(undefined4 *)(local_8 + 0x6c));
        uVar7 = FUN_0043b8dc(*(undefined4 *)(local_8 + 0x6c));
        FUN_00436eac(uVar7,&local_1b);
        local_a = '\x01';
        bVar3 = true;
      }
    }
    FUN_0061964c(*(undefined4 *)(*(int *)(local_8 + 0x40) + 0x2c),*(undefined4 *)(local_8 + 0x60));
    pHVar5 = (HPALETTE)FUN_006156d4();
    if (pHVar5 == (HPALETTE)0x0) {
      pHVar5 = *(HPALETTE *)PTR_DAT_00786764;
    }
    BVar13 = 0;
    pHVar6 = (HDC)FUN_00436ed0(iVar11);
    pHVar5 = SelectPalette(pHVar6,pHVar5,BVar13);
    pHVar6 = (HDC)FUN_00436ed0(iVar11);
    RealizePalette(pHVar6);
    if (local_9 != '\0') {
      FUN_00619da0();
    }
    if (local_a != '\0') {
      uVar7 = FUN_0043b8dc(*(undefined4 *)(local_8 + 0x68));
      FUN_00436eac(uVar7,local_2c);
      puVar14 = local_2c;
      uVar7 = FUN_0043b8dc(*(undefined4 *)(local_8 + 0x6c));
      FUN_00436eac(uVar7,local_3c);
      puVar12 = local_3c;
      uVar7 = FUN_0043b8dc(*(undefined4 *)(local_8 + 0x68));
      uVar8 = FUN_0043b8dc(*(undefined4 *)(local_8 + 0x6c));
      FUN_0043679c(uVar8,puVar12,uVar7,puVar14);
    }
    if (iVar11 != 0) {
      uVar9 = (uint)((*(byte *)(local_8 + 0x58) & 2) != 0);
      uVar10 = (uint)((*(byte *)(local_8 + 0x59) & 1) != 0);
      uVar7 = FUN_0061964c(*(undefined4 *)(*(int *)(local_8 + 0x40) + 0x2c),
                           *(undefined4 *)(local_8 + 0x60));
      FUN_00617c60(uVar7,iVar11,&local_1b,uVar10,uVar9);
    }
    if (bVar3) {
      iVar2 = *(int *)(local_8 + 0x44);
      *(undefined4 *)(iVar2 + 0x20) = 0xcc0020;
      FUN_0043679c(iVar2,local_8 + 0x48,iVar11,&local_1b);
    }
    if (pHVar5 != (HPALETTE)0x0) {
      BVar13 = 0;
      pHVar6 = (HDC)FUN_00436ed0(iVar11);
      SelectPalette(pHVar6,pHVar5,BVar13);
    }
    if (local_b != '\0') {
      FUN_00619da0();
    }
    *(undefined1 *)(local_8 + 0x79) = 1;
  }
  else {
    FUN_0043221c(local_8);
  }
  return;
}

