// rea decompile_all
// name: FUN_0040cd3c
// address: 0x40cd3c
// body: available
// range: 0x40cd3c-0x40ce4d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0040cd3c(int *param_1,undefined4 param_2,undefined4 *param_3)

{
  int iVar1;
  char cVar2;
  int iVar3;
  int local_18;
  int local_14;
  
  FUN_004052dc(param_3);
  if ((*param_1 != 0) && (cVar2 = (char)param_2, cVar2 == *(char *)*param_1)) {
    *param_1 = *param_1 + 1;
    iVar3 = 1;
    local_18 = *param_1;
    iVar1 = FUN_00413480(*param_1,param_2);
    *param_1 = iVar1;
    while ((*param_1 != 0 && (*param_1 = *param_1 + 1, cVar2 == *(char *)*param_1))) {
      *param_1 = *param_1 + 1;
      iVar3 = iVar3 + 1;
      iVar1 = FUN_00413480(*param_1,param_2);
      *param_1 = iVar1;
    }
    if (*param_1 == 0) {
      iVar1 = FUN_0040ddd4(local_18);
      *param_1 = iVar1;
    }
    iVar1 = *param_1 - local_18;
    if (1 < iVar1) {
      if (iVar3 == 1) {
        FUN_004053cc(param_3,local_18,iVar1 + -1);
      }
      else {
        FUN_00405928(param_3,iVar1 - iVar3);
        local_14 = FUN_0040579c(*param_3);
        iVar1 = FUN_00413480(local_18,param_2);
        *param_1 = iVar1;
        while ((*param_1 != 0 && (*param_1 = *param_1 + 1, cVar2 == *(char *)*param_1))) {
          FUN_00403188(local_18,local_14,*param_1 - local_18);
          local_14 = local_14 + (*param_1 - local_18);
          *param_1 = *param_1 + 1;
          local_18 = *param_1;
          iVar1 = FUN_00413480(*param_1,param_2);
          *param_1 = iVar1;
        }
        if (*param_1 == 0) {
          iVar1 = FUN_0040ddd4(local_18);
          *param_1 = iVar1;
        }
        FUN_00403188(local_18,local_14,(*param_1 - local_18) + -1);
      }
    }
  }
  return;
}

