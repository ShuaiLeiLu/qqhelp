// rea decompile_all
// name: FUN_0053a398
// address: 0x53a398
// body: available
// range: 0x53a398-0x53a431 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_0053a398(int param_1)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  
  uVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
  cVar1 = FUN_005606c0(uVar2,*(undefined4 *)(param_1 + 0x1ec));
  if (cVar1 == '\0') {
    uVar4 = 0x10;
  }
  else {
    iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
    if (*(int *)(*(int *)(iVar3 + 0x788c) + *(int *)(param_1 + 0x1ec) * 0x38) == 0) {
      iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
      uVar4 = FUN_004b5f78(*(int *)(iVar3 + 0x788c) + *(int *)(param_1 + 0x1ec) * 0x38);
      return uVar4;
    }
    iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
    uVar4 = (**(code **)(**(int **)(*(int *)(iVar3 + 0x788c) + *(int *)(param_1 + 0x1ec) * 0x38) +
                        0x20))();
    uVar4 = uVar4 >> 1;
  }
  return uVar4;
}

