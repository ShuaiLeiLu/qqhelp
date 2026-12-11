// rea decompile_all
// name: FUN_005fbb08
// address: 0x5fbb08
// body: available
// range: 0x5fbb08-0x5fbbe1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005fbb08(int *param_1)

{
  int iVar1;
  uint uVar2;
  
  if ((param_1[5] == 0x65) || (param_1[5] == 0x66)) {
    if ((uint)param_1[0x37] < (uint)param_1[8]) {
      *(undefined4 *)(*param_1 + 0x14) = 0x43;
      (**(code **)*param_1)();
    }
    (**(code **)(param_1[0x52] + 8))();
  }
  else if (param_1[5] != 0x67) {
    iVar1 = *param_1;
    *(undefined4 *)(iVar1 + 0x14) = 0x14;
    *(int *)(iVar1 + 0x18) = param_1[5];
    (**(code **)*param_1)();
  }
  while (*(int *)(param_1[0x52] + 0x10) == 0) {
    (**(code **)param_1[0x52])();
    for (uVar2 = 0; uVar2 < (uint)param_1[0x3b]; uVar2 = uVar2 + 1) {
      iVar1 = param_1[2];
      if (iVar1 != 0) {
        *(uint *)(iVar1 + 4) = uVar2;
        *(int *)(iVar1 + 8) = param_1[0x3b];
        (**(code **)param_1[2])();
      }
      iVar1 = (**(code **)(param_1[0x55] + 4))(param_1,0);
      if (iVar1 == 0) {
        *(undefined4 *)(*param_1 + 0x14) = 0x18;
        (**(code **)*param_1)();
      }
    }
    (**(code **)(param_1[0x52] + 8))();
  }
  (**(code **)(param_1[0x56] + 0xc))();
  (**(code **)(param_1[6] + 0x10))();
  FUN_005fac5c(param_1);
  return;
}

