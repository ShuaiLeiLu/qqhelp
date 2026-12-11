// rea decompile_all
// name: FUN_00421c28
// address: 0x421c28
// body: available
// range: 0x421c28-0x421cd5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00421c28(LONG *param_1,uint param_2,VARTYPE param_3,ushort *param_4)

{
  char cVar1;
  SAFEARRAYBOUND *pSVar2;
  UINT UVar3;
  SAFEARRAYBOUND local_210 [64];
  SAFEARRAY *local_10;
  UINT local_c;
  VARTYPE local_6;
  
  local_6 = param_3;
  if (((param_2 & 1) != 0) && ((int)param_2 < 0x80)) {
    cVar1 = FUN_00421e84(param_3);
    if (cVar1 != '\0') goto LAB_00421c57;
  }
  FUN_0041addc();
LAB_00421c57:
  UVar3 = (int)(param_2 + 1) >> 1;
  if ((int)UVar3 < 0) {
    UVar3 = UVar3 + ((param_2 + 1 & 1) != 0);
  }
  local_c = UVar3;
  if (-1 < (int)(UVar3 - 1)) {
    pSVar2 = local_210;
    do {
      pSVar2->lLbound = *param_1;
      pSVar2->cElements = (param_1[1] - pSVar2->lLbound) + 1;
      param_1 = param_1 + 2;
      pSVar2 = pSVar2 + 1;
      UVar3 = UVar3 - 1;
    } while (UVar3 != 0);
  }
  local_10 = SafeArrayCreate(local_6,local_c,local_210);
  if (local_10 == (SAFEARRAY *)0x0) {
    FUN_0041addc();
  }
  FUN_0041b434(param_4);
  *param_4 = local_6 | 0x2000;
  *(SAFEARRAY **)(param_4 + 4) = local_10;
  return;
}

