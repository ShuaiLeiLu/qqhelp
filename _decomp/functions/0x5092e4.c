// rea decompile_all
// name: FUN_005092e4
// address: 0x5092e4
// body: available
// range: 0x5092e4-0x5093a1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005092e4(int param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  
  iVar1 = FUN_00490fbc(param_1);
  if (-1 < iVar1 + -1) {
    iVar5 = 0;
    do {
      iVar2 = FUN_00490fa4(param_1,iVar5);
      if (*(char *)(iVar2 + 0x210) != '\0') {
        iVar2 = FUN_00490fa4(param_1,iVar5);
        iVar3 = FUN_00505448(param_1);
        if (iVar2 != iVar3) {
          if (iVar5 == *(int *)(param_1 + 0x2e8)) {
            FUN_005086bc(param_1,iVar5,2,param_2);
          }
          else {
            FUN_005086bc(param_1,iVar5,iVar5 == *(int *)(param_1 + 0x2e4),param_2);
          }
        }
      }
      iVar5 = iVar5 + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  iVar1 = (**(code **)(**(int **)(param_1 + 0x228) + 0x14))();
  if (0 < iVar1) {
    iVar1 = FUN_00505448(param_1);
    if (iVar1 != 0) {
      iVar1 = FUN_00505448(param_1);
      if (*(char *)(iVar1 + 0x230) == '\x02') {
        FUN_00505448(param_1);
        uVar4 = FUN_0049061c();
        FUN_005086bc(param_1,uVar4,2,param_2);
      }
    }
  }
  return;
}

