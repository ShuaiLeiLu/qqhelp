// rea decompile_all
// name: FUN_00611cec
// address: 0x611cec
// body: available
// range: 0x611cec-0x611dd3 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x611da3 (push 0x611dd4 followed by fs-segment stack chaining); handler 0x611dd4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00611cec(undefined4 param_1,undefined4 param_2,undefined4 param_3,char param_4)

{
  BYTE *pBVar1;
  HPALETTE hpal;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined1 auStackY_8b0 [128];
  undefined4 uVar3;
  tagPALETTEENTRY *ptVar4;
  undefined1 local_814 [1024];
  undefined2 local_414;
  undefined2 local_412;
  tagPALETTEENTRY local_410 [246];
  tagPALETTEENTRY local_38 [10];
  undefined4 local_10;
  undefined4 local_c;
  tagPALETTEENTRY local_8;
  
  ptVar4 = local_38 + 0xd;
  local_414 = 0x300;
  local_8.peRed = (BYTE)param_2;
  local_8.peGreen = (BYTE)((uint)param_2 >> 8);
  local_412._0_1_ = local_8.peRed;
  local_412._1_1_ = local_8.peGreen;
  local_8 = (tagPALETTEENTRY)param_2;
  FUN_00403aac(local_410,0x400,0);
  iVar2 = 0x100;
  pBVar1 = &local_410[0].peFlags;
  do {
    *pBVar1 = '\x04';
    pBVar1 = pBVar1 + 4;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  if (param_4 == '\0') {
    local_10 = 0;
  }
  else {
    hpal = GetStockObject(0xf);
    GetPaletteEntries(hpal,0,10,local_410);
    GetPaletteEntries(hpal,10,10,local_38);
    local_8.peRed = 0xec;
    local_8.peGreen = '\0';
    local_8.peBlue = '\0';
    local_8.peFlags = '\0';
    local_10 = 10;
    local_412 = 0x100;
  }
  local_c = FUN_00611974(PTR_DAT_0061186c,1,local_8);
  uVar3 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStackY_8b0 + 0x84;
  FUN_00611a00(local_c,param_1);
  FUN_006119ec(local_c,local_814);
  *in_FS_OFFSET = uVar3;
  FUN_004043ac(local_c,uVar3,ptVar4);
  return;
}

