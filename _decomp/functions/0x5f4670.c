// rea decompile_all
// name: FUN_005f4670
// address: 0x5f4670
// body: available
// range: 0x5f4670-0x5f4746 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005f4670(int *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  
  iVar3 = param_1[0x73];
  param_1[0x22] = *(int *)(iVar3 + 0x10);
  param_1[0x21] = *(int *)(iVar3 + 0x14);
  iVar1 = param_1[0x16];
  if (iVar1 == 0) {
    if (param_1[0x1e] == 3) {
      *(code **)(iVar3 + 4) = FUN_005f41b4;
    }
    else {
      *(code **)(iVar3 + 4) = FUN_005f4114;
    }
  }
  else if (iVar1 == 1) {
    if (param_1[0x1e] == 3) {
      *(code **)(iVar3 + 4) = FUN_005f435c;
    }
    else {
      *(code **)(iVar3 + 4) = FUN_005f4250;
    }
    *(undefined4 *)(iVar3 + 0x30) = 0;
    if (*(int *)(iVar3 + 0x1c) == 0) {
      FUN_005f3e9c(param_1);
    }
    if (*(int *)(iVar3 + 0x34) == 0) {
      FUN_005f40ac(param_1);
    }
  }
  else if (iVar1 == 2) {
    *(code **)(iVar3 + 4) = FUN_005f4474;
    *(undefined4 *)(iVar3 + 0x54) = 0;
    if (*(int *)(iVar3 + 0x44) == 0) {
      FUN_005f4630(param_1);
    }
    iVar1 = param_1[0x1c];
    puVar2 = (undefined4 *)(iVar3 + 0x44);
    for (iVar3 = 0; iVar3 < param_1[0x1e]; iVar3 = iVar3 + 1) {
      FUN_005fac4c(*puVar2,iVar1 * 2 + 4);
      puVar2 = puVar2 + 1;
    }
  }
  else {
    *(undefined4 *)(*param_1 + 0x14) = 0x30;
    (**(code **)*param_1)();
  }
  return;
}

