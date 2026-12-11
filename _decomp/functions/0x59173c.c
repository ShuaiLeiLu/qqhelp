// rea decompile_all
// name: FUN_0059173c
// address: 0x59173c
// body: available
// range: 0x59173c-0x5917ea inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_0059173c(int param_1,int param_2,UINT param_3,undefined1 *param_4,int param_5)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  undefined1 *local_1c;
  int local_18;
  WCHAR local_12;
  UINT local_10;
  int local_c;
  int local_8;
  
  iVar2 = 0;
  iVar3 = 0;
  local_10 = param_3;
  local_c = param_2;
  local_8 = param_1;
  if (0 < param_5) {
    do {
      bVar1 = *(byte *)(local_8 + iVar3);
      if (bVar1 < 0x80) {
        *param_4 = 0;
        local_18 = 1;
        *(byte *)(local_c + iVar2) = bVar1;
      }
      else {
        local_18 = FUN_005931e4(local_8 + iVar3);
        FUN_005914f8(local_8 + iVar3,&local_12,1);
        *param_4 = 0;
        local_1c = param_4;
        WideCharToMultiByte(local_10,0,&local_12,1,(LPSTR)(local_c + iVar2),1,
                            (LPCSTR)&PTR_s__00408d2c_0x13_0077f3ec,(LPBOOL)&local_1c);
        *param_4 = local_1c != (undefined1 *)0x0;
      }
      iVar2 = iVar2 + 1;
      iVar3 = iVar3 + local_18;
    } while (iVar3 < param_5);
  }
  return iVar2;
}

