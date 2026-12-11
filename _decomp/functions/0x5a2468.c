// rea decompile_all
// name: FUN_005a2468
// address: 0x5a2468
// body: available
// range: 0x5a2468-0x5a2542 inclusive
// range: 0x5a254a-0x5a2555 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a24b9 (push 0x5a2543 followed by fs-segment stack chaining); handler 0x5a2543 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


DWORD FUN_005a2468(undefined4 param_1,undefined4 param_2)

{
  LPCSTR lpFileName;
  int iVar1;
  undefined4 *in_FS_OFFSET;
  undefined1 auStack_44 [4];
  DWORD DVar2;
  DWORD dwShareMode;
  LPSECURITY_ATTRIBUTES lpSecurityAttributes;
  DWORD dwCreationDisposition;
  DWORD dwFlagsAndAttributes;
  HANDLE hTemplateFile;
  DWORD local_1c;
  DWORD local_18 [2];
  HANDLE local_10;
  DWORD local_c;
  DWORD local_8;
  
  local_c = 0;
  local_8 = 0;
  hTemplateFile = (HANDLE)0x0;
  dwFlagsAndAttributes = 0x8000080;
  dwCreationDisposition = 3;
  lpSecurityAttributes = (LPSECURITY_ATTRIBUTES)0x0;
  dwShareMode = 1;
  DVar2 = 0x80000000;
  lpFileName = (LPCSTR)FUN_0040579c(param_2);
  local_10 = CreateFileA(lpFileName,DVar2,dwShareMode,lpSecurityAttributes,dwCreationDisposition,
                         dwFlagsAndAttributes,hTemplateFile);
  if (local_10 == (HANDLE)0xffffffff) {
    return local_c;
  }
  *in_FS_OFFSET = auStack_44 + 0x14;
  iVar1 = (**(code **)PTR_DAT_00786e48)();
  if (iVar1 != 0) {
    if (DAT_0077f7b4 == (code *)0x0) {
      local_1c = GetFileSize(local_10,local_18);
      if ((local_1c == 0xffffffff) && (DVar2 = GetLastError(), DVar2 != 0)) {
        FUN_00404cfc();
        return local_c;
      }
    }
    else {
      iVar1 = (*DAT_0077f7b4)();
      if (iVar1 == 0) {
        FUN_00404cfc();
        return local_c;
      }
    }
    local_c = local_1c;
    local_8 = local_18[0];
  }
  *in_FS_OFFSET = param_1;
  DVar2 = CloseHandle(local_10);
  return DVar2;
}

