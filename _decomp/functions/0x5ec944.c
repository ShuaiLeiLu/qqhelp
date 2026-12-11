// rea decompile_all
// name: FUN_005ec944
// address: 0x5ec944
// body: available
// range: 0x5ec944-0x5ec9f8 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005ec944(int param_1,char param_2)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  if (0 < *(int *)(param_1 + 8)) {
    iVar2 = 0;
    iVar4 = 0;
    do {
      for (; (iVar4 < *(int *)(param_1 + 8) && (*(int *)(*(int *)(param_1 + 4) + iVar4 * 4) == 0));
          iVar4 = iVar4 + 1) {
      }
      iVar3 = iVar4;
      if (iVar4 < *(int *)(param_1 + 8)) {
        for (; (iVar3 < *(int *)(param_1 + 8) && (*(int *)(*(int *)(param_1 + 4) + iVar3 * 4) != 0))
            ; iVar3 = iVar3 + 1) {
        }
        if (iVar2 < iVar4) {
          FUN_00403188(*(int *)(param_1 + 4) + iVar4 * 4,*(int *)(param_1 + 4) + iVar2 * 4,
                       (((iVar3 + -1) - iVar4) + 1) * 4);
        }
        iVar2 = iVar2 + ((iVar3 + -1) - iVar4) + 1;
      }
      iVar4 = iVar3;
    } while (iVar3 < *(int *)(param_1 + 8));
    FUN_00403aac(*(int *)(param_1 + 4) + iVar2 * 4,(*(int *)(param_1 + 8) - iVar2) * 4,0);
    *(int *)(param_1 + 8) = iVar2;
    if ((param_2 != '\0') && (-1 < iVar2 + -1)) {
      iVar4 = 0;
      do {
        piVar1 = *(int **)(*(int *)(param_1 + 4) + iVar4 * 4);
        (**(code **)(*piVar1 + 0xa4))(piVar1,param_2);
        iVar4 = iVar4 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
  }
  return;
}

