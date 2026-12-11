// rea decompile_all
// name: FUN_00617864
// address: 0x617864
// body: available
// range: 0x617864-0x617936 inclusive
// range: 0x61793e-0x617b00 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6178cf (push 0x617937 followed by fs-segment stack chaining); handler 0x617937 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x61795f (push 0x617c4b followed by fs-segment stack chaining); handler 0x617c4b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x617986 (push 0x617c18 followed by fs-segment stack chaining); handler 0x617c18 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6179a4 (push 0x617bfa followed by fs-segment stack chaining); handler 0x617bfa lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6179c3 (push 0x617b3d followed by fs-segment stack chaining); handler 0x617b3d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6179ec (push 0x617b1f followed by fs-segment stack chaining); handler 0x617b1f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x617a0a (push 0x617b01 followed by fs-segment stack chaining); handler 0x617b01 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00617864(HDC param_1,int param_2,int param_3,int param_4,int param_5,HDC param_6,
                 int param_7,int param_8,int param_9,int param_10,HDC param_11,int param_12,
                 int param_13)

{
  HGDIOBJ pvVar1;
  HBITMAP hbmMask;
  DWORD rop;
  HDC hdc;
  HDC hdc_00;
  HPALETTE hPal;
  undefined4 *in_FS_OFFSET;
  undefined1 auStackY_124 [128];
  undefined4 uVar2;
  undefined1 auStack_2e [42];
  
  if (((*(int *)PTR_DAT_0078773c == 2) && (param_8 == param_13)) && (param_7 == param_12)) {
    CreateCompatibleBitmap(param_11,1,1);
    pvVar1 = (HGDIOBJ)FUN_0060eccc();
    hbmMask = SelectObject(param_6,pvVar1);
    uVar2 = *in_FS_OFFSET;
    *in_FS_OFFSET = auStack_2e + -0x16;
    rop = FUN_00408b68(0xaa0029,0xcc0020);
    MaskBlt(param_1,param_2,param_3,param_13,param_12,param_11,param_10,param_9,hbmMask,param_5,
            param_4,rop);
    *in_FS_OFFSET = uVar2;
    pvVar1 = SelectObject(param_6,hbmMask);
    DeleteObject(pvVar1);
    return;
  }
  CreateCompatibleDC(param_1);
  hdc = (HDC)FUN_0060eccc();
  *in_FS_OFFSET = auStack_2e + -0x16;
  CreateCompatibleBitmap(param_1,param_8,param_7);
  pvVar1 = (HGDIOBJ)FUN_0060eccc();
  *in_FS_OFFSET = auStack_2e + -0x22;
  SelectObject(hdc,pvVar1);
  *in_FS_OFFSET = auStack_2e + -0x2e;
  CreateCompatibleDC(param_1);
  hdc_00 = (HDC)FUN_0060eccc();
  *in_FS_OFFSET = auStack_2e + -0x3a;
  CreateBitmap(param_8,param_7,1,1,(void *)0x0);
  pvVar1 = (HGDIOBJ)FUN_0060eccc();
  *in_FS_OFFSET = auStackY_124 + 0xb0;
  pvVar1 = SelectObject(hdc_00,pvVar1);
  uVar2 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStackY_124 + 0xa4;
  BitBlt(hdc_00,param_10,param_9,param_8,param_7,param_6,param_10,param_9,0x330008);
  hPal = SelectPalette(param_11,*(HPALETTE *)PTR_DAT_00786764,0);
  SelectPalette(param_11,hPal,0);
  if (hPal == (HPALETTE)0x0) {
    SelectPalette(hdc,*(HPALETTE *)PTR_DAT_00786764,-1);
  }
  else {
    SelectPalette(hdc,hPal,-1);
  }
  RealizePalette(hdc);
  BitBlt(hdc,param_10,param_9,param_8,param_7,hdc_00,param_10,param_9,0xcc0020);
  BitBlt(hdc,param_10,param_9,param_8,param_7,param_11,param_10,param_9,0x8800c6);
  *in_FS_OFFSET = uVar2;
  if (pvVar1 != (HGDIOBJ)0x0) {
    SelectObject(hdc_00,pvVar1);
  }
  return;
}

