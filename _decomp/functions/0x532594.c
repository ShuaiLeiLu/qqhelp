// rea decompile_all
// name: FUN_00532594
// address: 0x532594
// body: available
// range: 0x532594-0x53262c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00532594(int param_1)

{
  char cVar1;
  int iVar2;
  HWND hWnd;
  LRESULT LVar3;
  
  if (*PTR_PTR_007865b4 == '\0') {
    return;
  }
  if (*(int *)PTR_DAT_0078718c != 0) {
    return;
  }
  if ((((*(int *)(*(int *)PTR_DAT_007870d0 + 0x44) == 0) ||
       (cVar1 = FUN_00460e20(*(int *)(*(int *)PTR_DAT_007870d0 + 0x44)), cVar1 == '\0')) ||
      (iVar2 = FUN_00460b1c(*(undefined4 *)(*(int *)PTR_DAT_007870d0 + 0x44)), param_1 != iVar2)) &&
     (*(int *)(*(int *)PTR_DAT_007870d0 + 0x44) != 0)) {
    return;
  }
  *(int *)PTR_DAT_0078718c = param_1;
  *PTR_PTR_007865b4 = 0;
  iVar2 = 0x65;
  while( true ) {
    hWnd = FindWindowA((LPCSTR)0x0,s_AlphaSkins_Editor_00532630);
    if (hWnd == (HWND)0x0) {
      return;
    }
    LVar3 = SendMessageA(hWnd,0xa400,3,param_1);
    if (LVar3 == 1) break;
    iVar2 = iVar2 + -1;
    if (iVar2 == 0) {
      return;
    }
  }
  return;
}

