// rea decompile_all
// name: FUN_0050b7c4
// address: 0x50b7c4
// body: available
// range: 0x50b7c4-0x50b8fc inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x50b7ea (push 0x50b8fd followed by fs-segment stack chaining); handler 0x50b8fd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0050b7c4(HDC param_1,int param_2,LONG param_3)

{
  undefined1 *puVar1;
  uint uVar2;
  HFONT h;
  COLORREF color;
  int iVar3;
  char *pcVar4;
  CHAR *pCVar5;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar6;
  byte bVar7;
  undefined4 uStack_6c;
  undefined1 *puStack_68;
  undefined1 *puStack_64;
  undefined4 local_54;
  undefined4 local_50;
  LOGFONTA local_4c;
  LOGFONTA *local_10;
  HGDIOBJ local_c;
  LONG local_8;
  
  bVar7 = 0;
  puStack_64 = (undefined1 *)&(&local_4c)[1].lfOrientation;
  local_54 = 0;
  local_50 = 0;
  puStack_68 = &LAB_0050b8fd;
  uStack_6c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_6c;
  local_10 = &local_4c;
  local_8 = param_3;
  GetObjectA(param_1,0x3c,&local_4c);
  local_4c.lfEscapement = local_8;
  local_4c.lfHeight = FUN_00435f40(param_2);
  uVar2 = FUN_00436020(param_2);
  local_4c.lfStrikeOut = (uVar2 & 8) != 0;
  uVar2 = FUN_00436020(param_2);
  local_4c.lfItalic = (uVar2 & 2) != 0;
  uVar2 = FUN_00436020(param_2);
  local_4c.lfUnderline = (uVar2 & 4) != 0;
  uVar2 = FUN_00436020(param_2);
  if ((uVar2 & 1) == 0) {
    local_4c.lfWeight = 400;
  }
  else {
    local_4c.lfWeight = 700;
  }
  local_4c.lfCharSet = FUN_00436088(param_2);
  uVar6 = 1;
  local_4c.lfWidth = 0;
  local_4c.lfOutPrecision = '\0';
  local_4c.lfClipPrecision = '\0';
  local_4c.lfOrientation = local_4c.lfEscapement;
  local_4c.lfPitchAndFamily = '\0';
  local_4c.lfQuality = '\0';
  FUN_00435f70(param_2,&local_50);
  FUN_004056e8(local_50,s_MS_Sans_Serif_0050b918);
  if ((bool)uVar6) {
    pcVar4 = s_Arial_0050b928;
    pCVar5 = local_4c.lfFaceName;
    for (iVar3 = 8; iVar3 != 0; iVar3 = iVar3 + -1) {
      *(undefined4 *)pCVar5 = *(undefined4 *)pcVar4;
      pcVar4 = pcVar4 + ((uint)bVar7 * -2 + 1) * 4;
      pCVar5 = pCVar5 + ((uint)bVar7 * -2 + 1) * 4;
    }
  }
  else {
    FUN_00435f70(param_2,&local_54);
    FUN_0040de54(local_4c.lfFaceName,local_54);
  }
  h = CreateFontIndirectA(&local_4c);
  local_c = SelectObject(param_1,h);
  color = FUN_004358a0(*(undefined4 *)(param_2 + 0x18));
  SetTextColor(param_1,color);
  DeleteObject(h);
  puVar1 = puStack_64;
  *in_FS_OFFSET = uStack_6c;
  puStack_64 = &LAB_0050b904;
  puStack_68 = (undefined1 *)0x50b8fc;
  FUN_00405300(&local_54,2,puVar1);
  return;
}

