// rea decompile_all
// name: FUN_004372d8
// address: 0x4372d8
// body: available
// range: 0x4372d8-0x437394 inclusive
// range: 0x43739c-0x437425 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x43730c (push 0x437426 followed by fs-segment stack chaining); handler 0x437426 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x43735a (push 0x437395 followed by fs-segment stack chaining); handler 0x437395 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004372d8(HANDLE param_1,int *param_2,char param_3)

{
  HGDIOBJ h;
  HGDIOBJ h_00;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar1;
  undefined4 uStack_50;
  undefined1 local_38 [4];
  int local_34;
  int local_30;
  HDC local_20;
  HDC local_1c;
  HDC local_18;
  HBITMAP local_14;
  int local_10;
  int local_c;
  HANDLE local_8;
  
  local_10 = *param_2;
  local_c = param_2[1];
  local_8 = param_1;
  local_1c = CreateCompatibleDC((HDC)0x0);
  local_20 = CreateCompatibleDC((HDC)0x0);
  uStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50;
  GetObjectA(local_8,0x18,local_38);
  if (param_3 == '\0') {
    local_18 = GetDC((HWND)0x0);
    if (local_18 == (HDC)0x0) {
      FUN_00437220();
    }
    uVar1 = *in_FS_OFFSET;
    *in_FS_OFFSET = local_38 + -0x24;
    local_14 = CreateCompatibleBitmap(local_18,local_10,local_c);
    if (local_14 == (HBITMAP)0x0) {
      FUN_00437220();
    }
    *in_FS_OFFSET = uVar1;
    ReleaseDC((HWND)0x0,local_18);
    return;
  }
  local_14 = CreateBitmap(local_10,local_c,1,1,(void *)0x0);
  if (local_14 != (HBITMAP)0x0) {
    h = SelectObject(local_1c,local_8);
    h_00 = SelectObject(local_20,local_14);
    StretchBlt(local_20,0,0,local_10,local_c,local_1c,0,0,local_34,local_30,0xcc0020);
    if (h != (HGDIOBJ)0x0) {
      SelectObject(local_1c,h);
    }
    if (h_00 != (HGDIOBJ)0x0) {
      SelectObject(local_20,h_00);
    }
  }
  *in_FS_OFFSET = uStack_50;
  uStack_50 = 0x43741c;
  DeleteDC(local_1c);
  uStack_50 = 0x437425;
  DeleteDC(local_20);
  return;
}

