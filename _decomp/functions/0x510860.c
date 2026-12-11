// rea decompile_all
// name: FUN_00510860
// address: 0x510860
// body: available
// range: 0x510860-0x5108e7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5108a6 (push 0x5108e8 followed by fs-segment stack chaining); handler 0x5108e8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00510860(HDC param_1,RECT *param_2,undefined4 param_3)

{
  int nSavedDC;
  COLORREF color;
  HBRUSH hbr;
  HGDIOBJ h;
  undefined4 *in_FS_OFFSET;
  undefined1 auStackY_b4 [128];
  undefined4 uVar1;
  
  nSavedDC = SaveDC(param_1);
  color = FUN_004358a0(param_3);
  hbr = CreateSolidBrush(color);
  h = SelectObject(param_1,hbr);
  uVar1 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStackY_b4 + 0x8c;
  FillRect(param_1,param_2,hbr);
  *in_FS_OFFSET = uVar1;
  SelectObject(param_1,h);
  DeleteObject(hbr);
  RestoreDC(param_1,nSavedDC);
  return;
}

