// rea decompile_all
// name: FUN_005dcc40
// address: 0x5dcc40
// body: available
// range: 0x5dcc40-0x5dcd5b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005dcc40(int param_1)

{
  int iVar1;
  int iVar2;
  undefined1 uVar3;
  
  iVar2 = FUN_005ddd1c(PTR_DAT_005da95c,1);
  *(int *)(param_1 + 0x94) = iVar2;
  *(int *)(iVar2 + 0x38) = param_1;
  FUN_00405330(iVar2 + 8,*(undefined4 *)(*(int *)(param_1 + 0x90) + 4));
  FUN_00405330(*(int *)(param_1 + 0x94) + 0xc,*(undefined4 *)(*(int *)(param_1 + 0x90) + 8));
  FUN_00405330(*(int *)(param_1 + 0x94) + 0x10,*(undefined4 *)(*(int *)(param_1 + 0x90) + 0xc));
  FUN_00405330(*(int *)(param_1 + 0x94) + 0x14,*(undefined4 *)(*(int *)(param_1 + 0x90) + 0x10));
  iVar2 = *(int *)(param_1 + 0x94);
  *(undefined4 *)(iVar2 + 0x18) = *(undefined4 *)(*(int *)(param_1 + 0x90) + 0x18);
  *(undefined1 *)(iVar2 + 0x1c) = *(undefined1 *)(*(int *)(param_1 + 0x90) + 0x1c);
  FUN_00405330(iVar2 + 0x20,*(undefined4 *)(*(int *)(param_1 + 0x90) + 0x20));
  FUN_00405330(*(int *)(param_1 + 0x94) + 0x24,*(undefined4 *)(*(int *)(param_1 + 0x90) + 0x24));
  *(bool *)(*(int *)(param_1 + 0x94) + 0x2d) = *(short *)(param_1 + 0xba) != 0;
  if ((*(short *)(param_1 + 0x9a) == 0) && (*(short *)(param_1 + 0xa2) == 0)) {
    uVar3 = 0;
  }
  else {
    uVar3 = 1;
  }
  iVar2 = *(int *)(param_1 + 0x94);
  *(undefined1 *)(iVar2 + 0x2c) = uVar3;
  *(undefined1 *)(iVar2 + 4) = *(undefined1 *)(*(int *)(param_1 + 0x90) + 0x14);
  *(undefined1 *)(iVar2 + 6) = *(undefined1 *)(*(int *)(param_1 + 0x90) + 0x16);
  iVar1 = *(int *)(param_1 + 0x90);
  *(undefined1 *)(iVar2 + 5) = *(undefined1 *)(iVar1 + 0x15);
  FUN_005dde0c(iVar2,CONCAT31((int3)((uint)iVar1 >> 8),1));
  return;
}

