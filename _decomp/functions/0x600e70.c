// rea decompile_all
// name: FUN_00600e70
// address: 0x600e70
// body: available
// range: 0x600e70-0x601051 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00600e70(int *param_1,int param_2,int *param_3)

{
  int iVar1;
  int *piVar2;
  char *pcVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  char *pcVar7;
  undefined1 *puVar8;
  int iVar9;
  undefined4 local_83c;
  char local_838 [31];
  char acStack_819 [5];
  int local_814 [257];
  int local_410 [257];
  
  local_83c = param_3;
  FUN_005edfcc();
  FUN_005edfcc();
  iVar4 = 0;
  piVar2 = local_410;
  do {
    *piVar2 = -1;
    iVar4 = iVar4 + 1;
    piVar2 = piVar2 + 1;
  } while (iVar4 < 0x101);
  local_83c[0x100] = 1;
  while( true ) {
    iVar4 = -1;
    iVar9 = 1000000000;
    iVar5 = 0;
    piVar2 = local_83c;
    do {
      iVar6 = *piVar2;
      if ((iVar6 != 0) && (iVar6 <= iVar9)) {
        iVar4 = iVar5;
        iVar9 = iVar6;
      }
      iVar5 = iVar5 + 1;
      piVar2 = piVar2 + 1;
    } while (iVar5 < 0x101);
    iVar9 = -1;
    iVar5 = 1000000000;
    iVar6 = 0;
    piVar2 = local_83c;
    do {
      iVar1 = *piVar2;
      if (((iVar1 != 0) && (iVar1 <= iVar5)) && (iVar4 != iVar6)) {
        iVar9 = iVar6;
        iVar5 = iVar1;
      }
      iVar6 = iVar6 + 1;
      piVar2 = piVar2 + 1;
    } while (iVar6 < 0x101);
    if (iVar9 < 0) break;
    local_83c[iVar4] = local_83c[iVar4] + local_83c[iVar9];
    local_83c[iVar9] = 0;
    local_814[iVar4] = local_814[iVar4] + 1;
    while (iVar5 = local_410[iVar4], -1 < iVar5) {
      local_814[iVar5] = local_814[iVar5] + 1;
      iVar4 = iVar5;
    }
    local_410[iVar4] = iVar9;
    local_814[iVar9] = local_814[iVar9] + 1;
    while (iVar9 = local_410[iVar9], -1 < iVar9) {
      local_814[iVar9] = local_814[iVar9] + 1;
    }
  }
  iVar4 = 0;
  piVar2 = local_814;
  do {
    if (*piVar2 != 0) {
      if (0x20 < *piVar2) {
        *(undefined4 *)(*param_1 + 0x14) = 0x27;
        (**(code **)*param_1)();
      }
      local_838[*piVar2] = local_838[*piVar2] + '\x01';
    }
    iVar4 = iVar4 + 1;
    piVar2 = piVar2 + 1;
  } while (iVar4 < 0x101);
  pcVar7 = acStack_819 + 1;
  iVar4 = 0x20;
  do {
    while (iVar9 = iVar4, *pcVar7 != '\0') {
      iVar4 = iVar9 + -2;
      for (pcVar3 = local_838 + iVar9 + -2; *pcVar3 == '\0'; pcVar3 = pcVar3 + -1) {
        iVar4 = iVar4 + -1;
      }
      *pcVar7 = *pcVar7 + -2;
      pcVar7[-1] = pcVar7[-1] + '\x01';
      local_838[iVar4 + 1] = local_838[iVar4 + 1] + '\x02';
      local_838[iVar4] = local_838[iVar4] + -1;
      iVar4 = iVar9;
    }
    iVar4 = iVar9 + -1;
    pcVar7 = pcVar7 + -1;
  } while (0x10 < iVar4);
  for (pcVar7 = local_838 + iVar9 + -1; *pcVar7 == '\0'; pcVar7 = pcVar7 + -1) {
    iVar4 = iVar4 + -1;
  }
  local_838[iVar4] = local_838[iVar4] + -1;
  FUN_005edfe4();
  iVar9 = 0;
  iVar4 = 1;
  do {
    iVar5 = 0;
    puVar8 = (undefined1 *)(param_2 + 0x11 + iVar9);
    piVar2 = local_814;
    do {
      if (iVar4 == *piVar2) {
        *puVar8 = (char)iVar5;
        iVar9 = iVar9 + 1;
        puVar8 = puVar8 + 1;
      }
      iVar5 = iVar5 + 1;
      piVar2 = piVar2 + 1;
    } while (iVar5 < 0x100);
    iVar4 = iVar4 + 1;
  } while (iVar4 < 0x21);
  *(undefined4 *)(param_2 + 0x114) = 0;
  return;
}

