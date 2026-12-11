// rea decompile_all
// name: FUN_005108f8
// address: 0x5108f8
// body: available
// range: 0x5108f8-0x510a22 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x510943 (push 0x510a23 followed by fs-segment stack chaining); handler 0x510a23 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005108f8(HDC param_1,int *param_2,int param_3,undefined4 param_4,int param_5,int param_6,
                 int param_7)

{
  COLORREF color;
  undefined4 *in_FS_OFFSET;
  undefined1 auStackY_c8 [128];
  HBRUSH pHVar1;
  undefined4 uVar2;
  RECT local_24;
  int local_14;
  HBRUSH local_10;
  HGDIOBJ local_c;
  HDC local_8;
  
  local_8 = param_1;
  local_14 = SaveDC(param_1);
  color = FUN_004358a0(param_4);
  local_10 = CreateSolidBrush(color);
  local_c = SelectObject(local_8,local_10);
  uVar2 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStackY_c8 + 0x8c;
  pHVar1 = local_10;
  FUN_00407b64(*param_2,param_2[1],param_2[2],&local_24,param_2[1] + param_7);
  FillRect(local_8,&local_24,pHVar1);
  pHVar1 = local_10;
  FUN_00407b64(*param_2,param_2[1] + param_7,*param_2 + param_3,&local_24,param_2[3]);
  FillRect(local_8,&local_24,pHVar1);
  pHVar1 = local_10;
  FUN_00407b64(*param_2 + param_3,param_2[3] - param_5,param_2[2],&local_24,param_2[3]);
  FillRect(local_8,&local_24,pHVar1);
  pHVar1 = local_10;
  FUN_00407b64(param_2[2] - param_6,param_2[1] + param_7,param_2[2],&local_24,param_2[3] - param_5);
  FillRect(local_8,&local_24,pHVar1);
  *in_FS_OFFSET = uVar2;
  SelectObject(local_8,local_c);
  DeleteObject(local_10);
  RestoreDC(local_8,local_14);
  return;
}

