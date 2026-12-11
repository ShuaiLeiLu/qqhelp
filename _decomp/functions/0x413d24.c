// rea decompile_all
// name: FUN_00413d24
// address: 0x413d24
// body: available
// range: 0x413d24-0x413dad inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


HGLOBAL FUN_00413d24(void)

{
  undefined4 *puVar1;
  HMODULE hModule;
  HRSRC pHVar2;
  HGLOBAL pvVar3;
  HGLOBAL local_10;
  
  if (*(int *)PTR_DAT_00786a5c == 0) {
    for (puVar1 = *(undefined4 **)PTR_DAT_0078747c; local_10 = (HGLOBAL)0x0,
        puVar1 != (undefined4 *)0x0; puVar1 = (undefined4 *)*puVar1) {
      hModule = (HMODULE)puVar1[1];
      pHVar2 = FindResourceA(hModule,s_DVCLAL_00413db0,&DAT_0000000a);
      pvVar3 = LoadResource(hModule,pHVar2);
      if (pvVar3 != (HGLOBAL)0x0) {
        return pvVar3;
      }
    }
  }
  else {
    pHVar2 = FindResourceA(*(HMODULE *)PTR_DAT_00786a5c,s_DVCLAL_00413db0,&DAT_0000000a);
    local_10 = LoadResource(*(HMODULE *)PTR_DAT_00786a5c,pHVar2);
  }
  return local_10;
}

