// rea decompile_all
// name: FUN_00574020
// address: 0x574020
// body: available
// range: 0x574020-0x5740a2 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00574020(undefined4 param_1,int *param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5)

{
  HDC pHVar1;
  LONG left;
  LONG top;
  LONG right;
  LONG bottom;
  HRGN hrgn;
  tagRECT local_24;
  int local_14;
  int iStack_10;
  int iStack_c;
  int iStack_8;
  
  local_24.left = *param_2;
  local_24.top = param_2[1];
  local_24.right = param_2[2];
  local_24.bottom = param_2[3];
  if (DAT_0078ce09 != '\0') {
    local_14 = local_24.left;
    iStack_10 = local_24.top;
    iStack_c = local_24.right;
    iStack_8 = local_24.bottom;
    InflateRect(&local_24,-2,-2);
    left = local_24.left;
    top = local_24.top;
    right = local_24.right;
    bottom = local_24.bottom;
    pHVar1 = (HDC)FUN_00436ed0(param_1);
    ExcludeClipRect(pHVar1,left,top,right,bottom);
    FUN_00571fe0(param_1,&local_14,param_3,1,param_4,param_5);
    hrgn = (HRGN)0x0;
    pHVar1 = (HDC)FUN_00436ed0(param_1);
    SelectClipRgn(pHVar1,hrgn);
  }
  return;
}

