// rea decompile_all
// name: FUN_00520dbc
// address: 0x520dbc
// body: available
// range: 0x520dbc-0x520ec0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00520dbc(int param_1,int param_2,char param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  if (param_2 != 0) {
    iVar1 = FUN_0046c608(*(undefined4 *)(param_2 + 0x34));
    if (-1 < iVar1 + -1) {
      iVar3 = 0;
      do {
        if (param_3 == '\0') {
          iVar2 = FUN_0046c618(*(undefined4 *)(param_2 + 0x34),iVar3);
          if (*(code **)(iVar2 + 0x98) == FUN_00520454) {
            iVar2 = FUN_0046c618(*(undefined4 *)(param_2 + 0x34),iVar3);
            *(undefined4 *)(iVar2 + 0x98) = 0;
            *(undefined4 *)(iVar2 + 0x9c) = 0;
          }
          iVar2 = FUN_0046c618(*(undefined4 *)(param_2 + 0x34),iVar3);
          if (*(undefined1 **)(iVar2 + 0xa0) == &LAB_00520bf4) {
            iVar2 = FUN_0046c618(*(undefined4 *)(param_2 + 0x34),iVar3);
            *(undefined4 *)(iVar2 + 0xa0) = 0;
            *(undefined4 *)(iVar2 + 0xa4) = 0;
          }
        }
        else if (*(char *)(*(int *)(param_1 + 0x38) + 0x3c) != '\0') {
          if (*(char *)(*(int *)(param_1 + 0x38) + 0x58) == '\0') {
            return;
          }
          iVar2 = FUN_0046c618(*(undefined4 *)(param_2 + 0x34),iVar3);
          *(int *)(iVar2 + 0x9c) = param_1;
          *(code **)(iVar2 + 0x98) = FUN_00520454;
          iVar2 = FUN_0046c618(*(undefined4 *)(param_2 + 0x34),iVar3);
          *(int *)(iVar2 + 0xa4) = param_1;
          *(undefined1 **)(iVar2 + 0xa0) = &LAB_00520bf4;
        }
        iVar3 = iVar3 + 1;
        iVar1 = iVar1 + -1;
      } while (iVar1 != 0);
    }
    if (((*(byte *)(param_2 + 0x1c) & 8) == 0) &&
       (iVar1 = FUN_0046c608(*(undefined4 *)(param_2 + 0x34)), 0 < iVar1)) {
      FUN_0046e1d0(param_2,param_3);
    }
  }
  return;
}

