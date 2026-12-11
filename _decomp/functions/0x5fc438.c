// rea decompile_all
// name: FUN_005fc438
// address: 0x5fc438
// body: available
// range: 0x5fc438-0x5fc4f4 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005fc438(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  
  iVar1 = *(int *)(param_1 + 0x158);
  if (*(int *)(param_1 + 0xb0) == 0) {
    piVar4 = (int *)(param_1 + 0xf4);
    for (iVar3 = 0; iVar3 < *(int *)(param_1 + 0xf0); iVar3 = iVar3 + 1) {
      iVar2 = *piVar4;
      if (*(int *)(param_1 + 0xe0) == 0) {
        FUN_005fbf08(param_1,*(undefined4 *)(iVar2 + 0x14),0);
        FUN_005fbf08(param_1,*(undefined4 *)(iVar2 + 0x18),1);
      }
      else if (*(int *)(param_1 + 0x138) == 0) {
        if (*(int *)(param_1 + 0x140) == 0) {
          FUN_005fbf08(param_1,*(undefined4 *)(iVar2 + 0x14),0);
        }
      }
      else {
        FUN_005fbf08(param_1,*(undefined4 *)(iVar2 + 0x18),1);
      }
      piVar4 = piVar4 + 1;
    }
  }
  else {
    FUN_005fbfe4(param_1);
  }
  if (*(int *)(iVar1 + 0x1c) != *(int *)(param_1 + 0xc4)) {
    FUN_005fbfe8(param_1);
    *(undefined4 *)(iVar1 + 0x1c) = *(undefined4 *)(param_1 + 0xc4);
  }
  FUN_005fc0b8(param_1);
  return;
}

