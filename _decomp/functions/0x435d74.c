// rea decompile_all
// name: FUN_00435d74
// address: 0x435d74
// body: available
// range: 0x435d74-0x435ed4 inclusive
// range: 0x435edc-0x435efc inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x435d93 (push 0x435efd followed by fs-segment stack chaining); handler 0x435efd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x435dbe (push 0x435ed5 followed by fs-segment stack chaining); handler 0x435ed5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00435d74(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  HFONT pHVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_6c;
  undefined1 *puStack_68;
  undefined1 *puStack_64;
  undefined4 uStack_60;
  undefined1 *puStack_5c;
  undefined1 *puStack_58;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  LOGFONTA local_44;
  LONG local_8;
  
  puStack_58 = (undefined1 *)&(&local_44)[1].lfWidth;
  local_50 = 0;
  local_4c = 0;
  local_48 = 0;
  puStack_5c = &LAB_00435efd;
  uStack_60 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_60;
  local_8 = *(int *)(param_1 + 0x10);
  if (*(int *)(local_8 + 8) != 0) {
    *in_FS_OFFSET = uStack_60;
    puStack_58 = &LAB_00435f04;
    puStack_5c = (undefined1 *)0x435efc;
    FUN_00405300(&local_50,3,&(&local_44)[1].lfWidth);
    return;
  }
  puStack_64 = (undefined1 *)0x435db3;
  FUN_00435094(DAT_0078ac94);
  puStack_68 = &LAB_00435ed5;
  uStack_6c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_6c;
  puStack_64 = (undefined1 *)&(&local_44)[1].lfWidth;
  if (*(int *)(local_8 + 8) == 0) {
    local_44.lfHeight = *(LONG *)(local_8 + 0x14);
    local_44.lfWidth = 0;
    local_44.lfEscapement = 0;
    local_44.lfOrientation = 0;
    if ((*(byte *)(local_8 + 0x19) & 1) == 0) {
      local_44.lfWeight = 400;
    }
    else {
      local_44.lfWeight = 700;
    }
    local_44.lfItalic = (*(byte *)(local_8 + 0x19) & 2) != 0;
    local_44.lfUnderline = (*(byte *)(local_8 + 0x19) & 4) != 0;
    local_44.lfStrikeOut = (*(byte *)(local_8 + 0x19) & 8) != 0;
    local_44.lfCharSet = *(BYTE *)(local_8 + 0x1a);
    puStack_64 = (undefined1 *)&(&local_44)[1].lfWidth;
    FUN_00405540(&local_48,local_8 + 0x1b);
    iVar3 = FUN_0040ca18(local_48,s_Default_00435f14);
    if (iVar3 == 0) {
      FUN_00405540(&local_4c,&DAT_00776623);
      FUN_0040de54(local_44.lfFaceName,local_4c);
    }
    else {
      FUN_00405540(&local_50,local_8 + 0x1b);
      FUN_0040de54(local_44.lfFaceName,local_50);
    }
    local_44.lfQuality = '\0';
    local_44.lfOutPrecision = '\0';
    local_44.lfClipPrecision = '\0';
    cVar2 = FUN_00436058(param_1);
    if (cVar2 == '\x01') {
      local_44.lfPitchAndFamily = '\x02';
    }
    else if (cVar2 == '\x02') {
      local_44.lfPitchAndFamily = '\x01';
    }
    else {
      local_44.lfPitchAndFamily = '\0';
    }
    pHVar4 = CreateFontIndirectA(&local_44);
    *(HFONT *)(local_8 + 8) = pHVar4;
  }
  puVar1 = puStack_64;
  *in_FS_OFFSET = uStack_6c;
  puStack_64 = (undefined1 *)0x435edc;
  puStack_68 = (undefined1 *)0x435ed4;
  FUN_004350a0(DAT_0078ac94,uStack_6c,puVar1);
  return;
}

