// rea decompile_all
// name: FUN_0045cb4c
// address: 0x45cb4c
// body: available
// range: 0x45cb4c-0x45cb67 inclusive
// range: 0x45cb84-0x45cbd6 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0045cb4c(int param_1,int param_2,undefined1 param_3,int param_4)

{
  undefined4 uVar1;
  int iVar2;
  
  uVar1 = 0;
  switch(param_3) {
  case 1:
    uVar1 = CONCAT31((int3)((uint)*(int *)(param_2 + 0x44) >> 8),
                     *(int *)(param_1 + 0x44) < *(int *)(param_2 + 0x44));
    break;
  case 2:
    iVar2 = *(int *)(param_2 + 0x44) + *(int *)(param_2 + 0x4c);
    uVar1 = CONCAT31((int3)((uint)iVar2 >> 8),
                     iVar2 <= *(int *)(param_1 + 0x44) + *(int *)(param_1 + 0x4c));
    break;
  case 3:
    uVar1 = CONCAT31((int3)((uint)*(int *)(param_2 + 0x40) >> 8),
                     *(int *)(param_1 + 0x40) < *(int *)(param_2 + 0x40));
    break;
  case 4:
    iVar2 = *(int *)(param_2 + 0x40) + *(int *)(param_2 + 0x48);
    uVar1 = CONCAT31((int3)((uint)iVar2 >> 8),
                     iVar2 <= *(int *)(param_1 + 0x40) + *(int *)(param_1 + 0x48));
    break;
  case 6:
    uVar1 = (**(code **)(**(int **)(param_4 + -4) + 0xa4))(*(int **)(param_4 + -4),param_1,param_2);
  }
  return uVar1;
}

