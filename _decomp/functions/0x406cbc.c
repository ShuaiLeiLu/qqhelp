// rea decompile_all
// name: FUN_00406cbc
// address: 0x406cbc
// body: available
// range: 0x406cbc-0x406e6d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


char * FUN_00406cbc(char *param_1,int param_2)

{
  HMODULE hModule;
  int iVar1;
  HANDLE hFindFile;
  int iVar2;
  CHAR local_25f [261];
  undefined1 local_15a [322];
  char *local_18;
  char *local_14;
  char *local_10;
  int local_c;
  char *local_8;
  
  local_10 = param_1;
  local_c = param_2;
  local_8 = param_1;
  hModule = GetModuleHandleA(s_kernel32_dll_00406e70);
  if (((hModule == (HMODULE)0x0) ||
      (local_15a._318_4_ = GetProcAddress(hModule,s_GetLongPathNameA_00406e80),
      (FARPROC)local_15a._318_4_ == (FARPROC)0x0)) ||
     (iVar1 = (*(code *)local_15a._318_4_)(), iVar1 == 0)) {
    if (*local_8 == '\\') {
      if (local_8[1] != '\\') {
        return local_10;
      }
      local_14 = (char *)FUN_00406c90(local_8 + 2);
      if (*local_14 == '\0') {
        return local_10;
      }
      local_14 = (char *)FUN_00406c90(local_14 + 1);
      if (*local_14 == '\0') {
        return local_10;
      }
    }
    else {
      local_14 = local_8 + 2;
    }
    iVar1 = (int)local_14 - (int)local_8;
    lstrcpynA(local_25f,local_8,iVar1 + 1);
    while (*local_14 != '\0') {
      local_18 = (char *)FUN_00406c90(local_14 + 1);
      if (0x105 < (int)(local_18 + (iVar1 - (int)local_14) + 1)) {
        return local_10;
      }
      lstrcpynA(local_25f + iVar1,local_14,(int)(local_18 + (1 - (int)local_14)));
      hFindFile = FindFirstFileA(local_25f,(LPWIN32_FIND_DATAA)local_15a);
      if (hFindFile == (HANDLE)0xffffffff) {
        return local_10;
      }
      FindClose(hFindFile);
      iVar2 = lstrlenA(local_15a + 0x2c);
      if (0x105 < iVar2 + iVar1 + 2) {
        return local_10;
      }
      local_25f[iVar1] = '\\';
      lstrcpynA(local_25f + iVar1 + 1,local_15a + 0x2c,0x104 - iVar1);
      iVar2 = lstrlenA(local_15a + 0x2c);
      iVar1 = iVar1 + iVar2 + 1;
      local_14 = local_18;
    }
    lstrcpynA(local_8,local_25f,local_c);
  }
  else {
    lstrcpynA(local_8,local_25f,local_c);
  }
  return local_10;
}

