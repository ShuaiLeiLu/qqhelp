// rea decompile_all
// name: FUN_00406e94
// address: 0x406e94
// body: available
// range: 0x406e94-0x406f97 inclusive
// range: 0x406f9f-0x4070d5 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x406f21 (push 0x406f98 followed by fs-segment stack chaining); handler 0x406f98 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


HMODULE FUN_00406e94(LPCSTR param_1)

{
  LSTATUS LVar1;
  HMODULE pHVar2;
  LCID Locale;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar3;
  LCTYPE LCType;
  char *lpLCData;
  int iVar4;
  char cStack_126;
  char local_125 [261];
  char *local_20;
  DWORD local_1c;
  BYTE local_16 [4];
  undefined1 local_12;
  char local_11 [2];
  undefined1 local_f;
  HKEY local_c;
  LPCSTR local_8;
  
  local_8 = param_1;
  GetModuleFileNameA((HMODULE)0x0,local_125,0x105);
  local_16[0] = '\0';
  LVar1 = RegOpenKeyExA((HKEY)0x80000001,s_Software_Borland_Locales_004070d8,0,0xf0019,&local_c);
  if (LVar1 != 0) {
    LVar1 = RegOpenKeyExA((HKEY)&DAT_80000002,s_Software_Borland_Locales_004070d8,0,0xf0019,&local_c
                         );
    if (LVar1 != 0) {
      LVar1 = RegOpenKeyExA((HKEY)0x80000001,s_Software_Borland_Delphi_Locales_004070f4,0,0xf0019,
                            &local_c);
      if (LVar1 != 0) {
        lstrcpynA(local_125,local_8,0x105);
        iVar4 = 5;
        lpLCData = local_11;
        LCType = 3;
        Locale = GetThreadLocale();
        GetLocaleInfoA(Locale,LCType,lpLCData,iVar4);
        pHVar2 = (HMODULE)0x0;
        if ((local_125[0] != '\0') && ((local_11[0] != '\0' || (local_16[0] != '\0')))) {
          iVar4 = lstrlenA(local_125);
          for (local_20 = local_125 + iVar4; (*local_20 != '.' && (local_125 != local_20));
              local_20 = local_20 + -1) {
          }
          if (local_125 != local_20) {
            local_20 = local_20 + 1;
            if (local_16[0] != '\0') {
              lstrcpynA(local_20,(LPCSTR)local_16,0x105 - ((int)local_20 - (int)local_125));
              pHVar2 = LoadLibraryExA(local_125,(HANDLE)0x0,2);
            }
            if ((pHVar2 == (HMODULE)0x0) && (local_11[0] != '\0')) {
              lstrcpynA(local_20,local_11,0x105 - ((int)local_20 - (int)local_125));
              pHVar2 = LoadLibraryExA(local_125,(HANDLE)0x0,2);
              if (pHVar2 == (HMODULE)0x0) {
                local_f = 0;
                lstrcpynA(local_20,local_11,0x105 - ((int)local_20 - (int)local_125));
                pHVar2 = LoadLibraryExA(local_125,(HANDLE)0x0,2);
              }
            }
          }
        }
        return pHVar2;
      }
    }
  }
  uVar3 = *in_FS_OFFSET;
  *in_FS_OFFSET = local_125 + -0x13;
  local_1c = 5;
  FUN_00406cbc(local_125,0x105);
  LVar1 = RegQueryValueExA(local_c,local_125,(LPDWORD)0x0,(LPDWORD)0x0,local_16,&local_1c);
  if (LVar1 != 0) {
    LVar1 = RegQueryValueExA(local_c,&DAT_00407114,(LPDWORD)0x0,(LPDWORD)0x0,local_16,&local_1c);
    if (LVar1 != 0) {
      local_16[0] = '\0';
    }
  }
  local_12 = 0;
  *in_FS_OFFSET = uVar3;
  pHVar2 = (HMODULE)RegCloseKey(local_c);
  return pHVar2;
}

