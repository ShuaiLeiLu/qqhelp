// rea decompile_all
// name: FUN_0040e0ec
// address: 0x40e0ec
// body: available
// range: 0x40e0ec-0x40e1cd inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x40e12b to 0x40e453 FUN_0040e453 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0040e0ec(char *param_1,int param_2,char *param_3,undefined4 param_4,undefined4 param_5,
                 int param_6)

{
  char cVar1;
  char cVar2;
  char *pcVar3;
  char *extraout_ECX;
  char *extraout_ECX_00;
  char *extraout_ECX_01;
  char *pcVar4;
  char *extraout_EDX;
  char *extraout_EDX_00;
  char *pcVar5;
  char *pcVar6;
  char *pcVar7;
  char *pcVar8;
  bool bVar9;
  byte bVar10;
  int local_14;
  char *local_10;
  char *local_c;
  undefined4 local_8;
  
  bVar10 = 0;
  local_8 = 0;
  pcVar3 = param_3 + param_6;
  local_10 = (char *)0x0;
  local_14 = 0;
  local_c = param_1;
LAB_0040e115:
  if (param_2 != 0) {
    do {
      if (param_3 == pcVar3) break;
      pcVar6 = param_3 + (uint)bVar10 * -2 + 1;
      cVar1 = *param_3;
      param_3 = pcVar6;
      if (cVar1 == '%') {
        if (pcVar6 == pcVar3) break;
        param_3 = pcVar6 + (uint)bVar10 * -2 + 1;
        cVar1 = *pcVar6;
        if (cVar1 != '%') goto code_r0x0040e139;
      }
      pcVar6 = param_1 + (uint)bVar10 * -2 + 1;
      *param_1 = cVar1;
      param_2 = param_2 + -1;
      param_1 = pcVar6;
      if (param_2 == 0) break;
    } while( true );
  }
LAB_0040e126:
  FUN_0040e453((int)param_1 - (int)local_c);
  return;
code_r0x0040e139:
  pcVar6 = param_3 + -2;
  while( true ) {
    pcVar7 = param_3;
    cVar2 = cVar1;
    if (cVar1 == '-') {
      if (param_3 == pcVar3) goto LAB_0040e126;
      pcVar7 = param_3 + (uint)bVar10 * -2 + 1;
      cVar2 = *param_3;
    }
    cVar2 = FUN_0040e1ce(cVar2);
    pcVar3 = extraout_ECX;
    if (cVar2 != ':') break;
    local_10 = pcVar6;
    if (pcVar7 == extraout_ECX) goto LAB_0040e126;
    param_3 = pcVar7 + (uint)bVar10 * -2 + 1;
    cVar1 = *pcVar7;
  }
  pcVar5 = extraout_EDX;
  param_3 = pcVar7;
  if (cVar2 == '.') {
    if (pcVar7 == extraout_ECX) goto LAB_0040e126;
    param_3 = pcVar7 + (uint)bVar10 * -2 + 1;
    FUN_0040e1ce(*pcVar7);
    pcVar3 = extraout_ECX_00;
    pcVar5 = extraout_EDX_00;
  }
  FUN_0040e216();
  pcVar7 = pcVar6 + -(int)extraout_ECX_01;
  if (pcVar6 < extraout_ECX_01) {
    pcVar7 = (char *)0x0;
  }
  pcVar6 = extraout_ECX_01;
  pcVar8 = param_3;
  if (cVar1 == '-') {
    bVar9 = pcVar5 < extraout_ECX_01;
    pcVar5 = pcVar5 + -(int)extraout_ECX_01;
    pcVar4 = extraout_ECX_01;
    if (bVar9) {
      pcVar4 = extraout_ECX_01 + (int)pcVar5;
      pcVar5 = (char *)0x0;
    }
    for (; pcVar6 = (char *)0x0, pcVar4 != (char *)0x0; pcVar4 = pcVar4 + -1) {
      *param_1 = *pcVar8;
      pcVar8 = pcVar8 + (uint)bVar10 * -2 + 1;
      param_1 = param_1 + (uint)bVar10 * -2 + 1;
    }
  }
  pcVar4 = pcVar5 + -(int)pcVar7;
  if (pcVar5 < pcVar7) {
    pcVar7 = pcVar7 + (int)pcVar4;
    pcVar4 = (char *)0x0;
  }
  for (; pcVar7 != (char *)0x0; pcVar7 = pcVar7 + -1) {
    *param_1 = ' ';
    param_1 = param_1 + (uint)bVar10 * -2 + 1;
  }
  param_2 = (int)pcVar4 - (int)pcVar6;
  if (pcVar4 < pcVar6) {
    pcVar6 = pcVar6 + param_2;
    param_2 = 0;
  }
  for (; pcVar6 != (char *)0x0; pcVar6 = pcVar6 + -1) {
    *param_1 = *pcVar8;
    pcVar8 = pcVar8 + (uint)bVar10 * -2 + 1;
    param_1 = param_1 + (uint)bVar10 * -2 + 1;
  }
  if (local_14 != 0) {
    FUN_0040e0c0(&local_14);
  }
  goto LAB_0040e115;
}

