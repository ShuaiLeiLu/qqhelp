// rea decompile_all
// name: FUN_0045eb20
// address: 0x45eb20
// body: available
// range: 0x45eb20-0x45ec73 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0045eb20(int param_1,HDC param_2,undefined4 param_3,undefined4 param_4)

{
  HWND pHVar1;
  uint uVar2;
  UINT grfFlags;
  int iVar3;
  tagRECT local_24;
  int local_14;
  int local_10;
  UINT local_c;
  int local_8;
  
  *(ushort *)(param_1 + 0x54) = *(ushort *)(param_1 + 0x54) | 0x80;
  local_10 = SaveDC(param_2);
  FUN_00458aec(param_2,param_3,param_4);
  IntersectClipRect(param_2,0,0,*(int *)(param_1 + 0x48),*(int *)(param_1 + 0x4c));
  grfFlags = 0;
  local_c = 0;
  iVar3 = -0x14;
  pHVar1 = (HWND)FUN_00460b1c(param_1);
  uVar2 = GetWindowLongA(pHVar1,iVar3);
  if ((uVar2 & 0x200) == 0) {
    iVar3 = -0x10;
    pHVar1 = (HWND)FUN_00460b1c(param_1);
    uVar2 = GetWindowLongA(pHVar1,iVar3);
    if ((uVar2 & 0x800000) != 0) {
      local_c = 3;
      grfFlags = 0xa00f;
    }
  }
  else {
    local_c = 10;
    grfFlags = 0x200f;
  }
  if (grfFlags != 0) {
    SetRect(&local_24,0,0,*(int *)(param_1 + 0x48),*(int *)(param_1 + 0x4c));
    DrawEdge(param_2,&local_24,local_c,grfFlags);
    FUN_00458aec(param_2,local_24.left,local_24.top);
    IntersectClipRect(param_2,0,0,local_24.right - local_24.left,local_24.bottom - local_24.top);
  }
  FUN_0045b388(param_1,0x14,param_2,0);
  FUN_0045b388(param_1,0xf,param_2,0);
  if ((*(int *)(param_1 + 0x19c) != 0) &&
     (iVar3 = *(int *)(*(int *)(param_1 + 0x19c) + 8), -1 < iVar3 + -1)) {
    local_8 = 0;
    local_14 = iVar3;
    do {
      iVar3 = FUN_00428d5c(*(undefined4 *)(param_1 + 0x19c),local_8);
      if (*(char *)(iVar3 + 0x57) != '\0') {
        FUN_0045eb20(iVar3,param_2,*(undefined4 *)(iVar3 + 0x40),*(undefined4 *)(iVar3 + 0x44));
      }
      local_8 = local_8 + 1;
      local_14 = local_14 + -1;
    } while (local_14 != 0);
  }
  RestoreDC(param_2,local_10);
  *(ushort *)(param_1 + 0x54) = *(ushort *)(param_1 + 0x54) & 0xff7f;
  return;
}

