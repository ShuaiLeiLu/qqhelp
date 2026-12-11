// rea decompile_all
// name: FUN_00462aa0
// address: 0x462aa0
// body: available
// range: 0x462aa0-0x462b22 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_00462aa0(int param_1,char param_2)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 uStack_1c;
  
  iVar3 = param_1;
  while( true ) {
    if (iVar3 == *(int *)(*(int *)(param_1 + 0x1c) + 100)) {
      piVar1 = *(int **)(*(int *)(param_1 + 0x1c) + 0x14);
      (**(code **)(*piVar1 + 0x44))(piVar1,&local_20);
      piVar1 = *(int **)(*(int *)(param_1 + 0x1c) + 0x14);
      (**(code **)(*piVar1 + 0x8c))(piVar1,&local_20);
      if (param_2 == '\x01') {
        local_24 = uStack_1c;
      }
      else if (param_2 == '\x02') {
        local_24 = local_20;
      }
      else {
        local_24 = 0;
      }
      return local_24;
    }
    if ((param_2 == *(char *)(*(int *)(iVar3 + 0x14) + 0x10)) && (*(int *)(iVar3 + 0x18) != 0))
    break;
    iVar3 = *(int *)(iVar3 + 0x14);
  }
  uVar2 = FUN_00462ef4(*(undefined4 *)(iVar3 + 0x18));
  return uVar2;
}

