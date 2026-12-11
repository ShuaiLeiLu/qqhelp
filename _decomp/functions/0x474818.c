// rea decompile_all
// name: FUN_00474818
// address: 0x474818
// body: available
// range: 0x474818-0x4748fe inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_00474818(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  uVar1 = FUN_00460b1c(param_1,param_2,param_3,2,0);
  iVar2 = (**(code **)PTR_DAT_00786d58)();
  iVar3 = FUN_004782e4(DAT_0078af30);
  if (-1 < iVar3 + -1) {
    iVar5 = 0;
    do {
      iVar4 = FUN_004782d0(DAT_0078af30,iVar5);
      if (iVar2 == *(int *)(iVar4 + 4)) {
        uVar1 = FUN_004782d0(DAT_0078af30,iVar5);
        return uVar1;
      }
      iVar5 = iVar5 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  iVar3 = FUN_004782e4(DAT_0078af30);
  if (-1 < iVar3 + -1) {
    iVar5 = 0;
    do {
      FUN_00428d5c(*(undefined4 *)(DAT_0078af30 + 0x58),iVar5);
      FUN_004043ac();
      iVar5 = iVar5 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  (**(code **)(**(int **)(DAT_0078af30 + 0x58) + 8))();
  (**(code **)PTR_DAT_00786e64)();
  iVar3 = FUN_004782e4(DAT_0078af30);
  if (-1 < iVar3 + -1) {
    iVar5 = 0;
    do {
      iVar4 = FUN_004782d0(DAT_0078af30,iVar5);
      if (iVar2 == *(int *)(iVar4 + 4)) {
        uVar1 = FUN_004782d0(DAT_0078af30,iVar5);
        return uVar1;
      }
      iVar5 = iVar5 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  return uVar1;
}

