// rea decompile_all
// name: FUN_004050d4
// address: 0x4050d4
// body: available
// range: 0x4050d4-0x405152 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004050d4(undefined4 param_1,undefined4 param_2,DWORD param_3)

{
  HANDLE pvVar1;
  char *lpBuffer;
  undefined *lpBuffer_00;
  DWORD DVar2;
  DWORD *lpNumberOfBytesWritten;
  DWORD *lpNumberOfBytesWritten_00;
  LPOVERLAPPED p_Var3;
  DWORD local_4;
  
  local_4 = param_3;
  if (DAT_0078804c == '\0') {
    if ((char)PTR_LAB_00408cff_1_00775034 == '\0') {
      MessageBoxA((HWND)0x0,s_Runtime_error_at_00000000_007750a4,s___Error_0077509a + 2,0);
    }
    return;
  }
  if ((DAT_00788220 == -0x284e) && (DAT_00788228 != 0)) {
    (*DAT_00788238)(&DAT_0078821c);
  }
  lpNumberOfBytesWritten = &local_4;
  lpNumberOfBytesWritten_00 = &local_4;
  p_Var3 = (LPOVERLAPPED)0x0;
  DVar2 = 0x1e;
  lpBuffer = s_Runtime_error_at_00000000_007750a4;
  pvVar1 = GetStdHandle(0xfffffff5);
  WriteFile(pvVar1,lpBuffer,DVar2,lpNumberOfBytesWritten,p_Var3);
  p_Var3 = (LPOVERLAPPED)0x0;
  DVar2 = 2;
  lpBuffer_00 = &DAT_0040515c;
  pvVar1 = GetStdHandle(0xfffffff5);
  WriteFile(pvVar1,lpBuffer_00,DVar2,lpNumberOfBytesWritten_00,p_Var3);
  return;
}

