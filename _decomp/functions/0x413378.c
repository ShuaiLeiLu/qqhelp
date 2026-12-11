// rea decompile_all
// name: FUN_00413378
// address: 0x413378
// body: available
// range: 0x413378-0x413434 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


PCNZCH FUN_00413378(char *param_1,PCNZCH param_2)

{
  char cVar1;
  int iVar2;
  uint cchCount1;
  int iVar3;
  PCNZCH local_18;
  
  if ((((param_1 != (char *)0x0) && (*param_1 != '\0')) && (param_2 != (PCNZCH)0x0)) &&
     (*param_2 != '\0')) {
    iVar2 = FUN_0040ddbc(param_1);
    cchCount1 = FUN_0040ddbc(param_2);
    for (local_18 = (PCNZCH)FUN_0040df70(param_1,param_2);
        (local_18 != (PCNZCH)0x0 && (cchCount1 <= (uint)(iVar2 - ((int)local_18 - (int)param_1))));
        local_18 = (PCNZCH)FUN_0040df70(local_18 + 1,param_2)) {
      cVar1 = FUN_00412f10(param_1,(int)local_18 - (int)param_1);
      if ((cVar1 != '\x02') &&
         (iVar3 = CompareStringA(0x400,0,local_18,cchCount1,param_2,cchCount1), iVar3 == 2)) {
        return local_18;
      }
      if (cVar1 == '\x01') {
        local_18 = local_18 + 1;
      }
    }
  }
  return (PCNZCH)0x0;
}

