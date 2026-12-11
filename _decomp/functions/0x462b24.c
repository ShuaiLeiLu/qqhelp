// rea decompile_all
// name: FUN_00462b24
// address: 0x462b24
// body: available
// range: 0x462b24-0x462bd9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_00462b24(int param_1,char param_2)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iStack_20;
  int iStack_1c;
  int iStack_18;
  int iStack_14;
  
  if ((param_1 == *(int *)(*(int *)(param_1 + 0x1c) + 100)) ||
     (((iVar2 = *(int *)(*(int *)(param_1 + 0x1c) + 100), iVar2 == *(int *)(param_1 + 0x14) &&
       (*(int *)(param_1 + 4) != 0)) && (iVar2 = FUN_004629b8(iVar2), iVar2 == 1)))) {
    piVar1 = *(int **)(*(int *)(param_1 + 0x1c) + 0x14);
    (**(code **)(*piVar1 + 0x44))(piVar1,&iStack_20);
    piVar1 = *(int **)(*(int *)(param_1 + 0x1c) + 0x14);
    (**(code **)(*piVar1 + 0x8c))(piVar1,&iStack_20);
    if (param_2 == '\x01') {
      iStack_14 = iStack_14 - iStack_1c;
    }
    else {
      iStack_14 = iStack_18 - iStack_20;
    }
  }
  else {
    for (iVar2 = param_1; iVar2 != *(int *)(*(int *)(param_1 + 0x1c) + 100);
        iVar2 = *(int *)(iVar2 + 0x14)) {
      if (param_2 == *(char *)(*(int *)(iVar2 + 0x14) + 0x10)) {
        iVar3 = FUN_00462ef4(iVar2);
        iVar2 = FUN_00462a10(iVar2);
        return iVar3 - iVar2;
      }
    }
    iVar2 = *(int *)(*(int *)(param_1 + 0x1c) + 100);
    if (param_2 == *(char *)(iVar2 + 0x10)) {
      iStack_14 = *(int *)(*(int *)(param_1 + 0x1c) + 0x68);
    }
    else {
      iStack_14 = FUN_00462ef4(iVar2);
    }
  }
  return iStack_14;
}

