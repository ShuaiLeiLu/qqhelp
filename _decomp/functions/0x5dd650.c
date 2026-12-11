// rea decompile_all
// name: FUN_005dd650
// address: 0x5dd650
// body: available
// range: 0x5dd650-0x5dd778 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005dd650(int param_1)

{
  int iVar1;
  undefined1 uVar2;
  
  if (*(int *)(param_1 + 0x110) == 0) {
    iVar1 = FUN_005ddd1c(PTR_DAT_005da95c,1);
    *(int *)(param_1 + 0x110) = iVar1;
    *(int *)(iVar1 + 0x38) = param_1;
    FUN_00405330(iVar1 + 8,*(undefined4 *)(*(int *)(param_1 + 0x114) + 4));
    FUN_00405330(*(int *)(param_1 + 0x110) + 0xc,*(undefined4 *)(*(int *)(param_1 + 0x114) + 8));
    FUN_00405330(*(int *)(param_1 + 0x110) + 0x10,*(undefined4 *)(*(int *)(param_1 + 0x114) + 0xc));
    FUN_00405330(*(int *)(param_1 + 0x110) + 0x14,*(undefined4 *)(*(int *)(param_1 + 0x114) + 0x10))
    ;
    iVar1 = *(int *)(param_1 + 0x110);
    *(undefined4 *)(iVar1 + 0x18) = *(undefined4 *)(*(int *)(param_1 + 0x114) + 0x18);
    *(undefined1 *)(iVar1 + 0x1c) = *(undefined1 *)(*(int *)(param_1 + 0x114) + 0x1c);
    FUN_00405330(iVar1 + 0x20,*(undefined4 *)(*(int *)(param_1 + 0x114) + 0x20));
    FUN_00405330(*(int *)(param_1 + 0x110) + 0x24,*(undefined4 *)(*(int *)(param_1 + 0x114) + 0x24))
    ;
    *(bool *)(*(int *)(param_1 + 0x110) + 0x2d) = *(short *)(param_1 + 0x142) != 0;
    if ((*(short *)(param_1 + 0x122) == 0) && (*(short *)(param_1 + 0x12a) == 0)) {
      uVar2 = 0;
    }
    else {
      uVar2 = 1;
    }
    iVar1 = *(int *)(param_1 + 0x110);
    *(undefined1 *)(iVar1 + 0x2c) = uVar2;
    *(undefined1 *)(iVar1 + 4) = *(undefined1 *)(*(int *)(param_1 + 0x114) + 0x14);
    *(undefined1 *)(iVar1 + 5) = *(undefined1 *)(*(int *)(param_1 + 0x114) + 0x15);
    *(undefined1 *)(iVar1 + 6) = *(undefined1 *)(*(int *)(param_1 + 0x114) + 0x16);
    FUN_005dde0c(iVar1,0);
  }
  return;
}

