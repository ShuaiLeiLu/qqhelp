// rea decompile_all
// name: FUN_005f037c
// address: 0x5f037c
// body: available
// range: 0x5f037c-0x5f0487 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005f037c(int *param_1,int param_2)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  int iVar4;
  
  iVar1 = param_1[1];
  if ((param_2 < 0) || (1 < param_2)) {
    iVar4 = *param_1;
    *(undefined4 *)(iVar4 + 0x14) = 0xe;
    *(int *)(iVar4 + 0x18) = param_2;
    (**(code **)*param_1)();
  }
  if (param_2 == 1) {
    for (iVar4 = *(int *)(iVar1 + 0x44); iVar4 != 0; iVar4 = *(int *)(iVar4 + 0x2c)) {
      if (*(int *)(iVar4 + 0x28) != 0) {
        *(undefined4 *)(iVar4 + 0x28) = 0;
        (**(code **)(iVar4 + 0x38))(param_1,iVar4 + 0x30);
      }
    }
    *(undefined4 *)(iVar1 + 0x44) = 0;
    for (iVar4 = *(int *)(iVar1 + 0x48); iVar4 != 0; iVar4 = *(int *)(iVar4 + 0x2c)) {
      if (*(int *)(iVar4 + 0x28) != 0) {
        *(undefined4 *)(iVar4 + 0x28) = 0;
        (**(code **)(iVar4 + 0x38))(param_1,iVar4 + 0x30);
      }
    }
    *(undefined4 *)(iVar1 + 0x48) = 0;
  }
  puVar2 = *(undefined4 **)(iVar1 + 0x3c + param_2 * 4);
  *(undefined4 *)(iVar1 + 0x3c + param_2 * 4) = 0;
  while (puVar2 != (undefined4 *)0x0) {
    puVar3 = (undefined4 *)*puVar2;
    iVar4 = puVar2[1] + puVar2[2] + 0xc;
    FUN_005f05cc(param_1,puVar2,iVar4);
    *(int *)(iVar1 + 0x4c) = *(int *)(iVar1 + 0x4c) - iVar4;
    puVar2 = puVar3;
  }
  puVar2 = *(undefined4 **)(iVar1 + 0x34 + param_2 * 4);
  *(undefined4 *)(iVar1 + 0x34 + param_2 * 4) = 0;
  while (puVar2 != (undefined4 *)0x0) {
    puVar3 = (undefined4 *)*puVar2;
    iVar4 = puVar2[1] + puVar2[2] + 0xc;
    FUN_005f05bc(param_1,puVar2,iVar4);
    *(int *)(iVar1 + 0x4c) = *(int *)(iVar1 + 0x4c) - iVar4;
    puVar2 = puVar3;
  }
  return;
}

