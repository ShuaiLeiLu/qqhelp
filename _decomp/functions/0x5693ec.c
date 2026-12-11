// rea decompile_all
// name: FUN_005693ec
// address: 0x5693ec
// body: available
// range: 0x5693ec-0x569401 inclusive
// range: 0x56945e-0x569588 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005693ec(int param_1,undefined4 param_2,undefined4 param_3)

{
  switch(param_2) {
  case 0:
    FUN_00405330(param_3,*(undefined4 *)(param_1 + 4));
    return;
  case 1:
    FUN_00405330(param_3,*(undefined4 *)(param_1 + 8));
    return;
  case 2:
    FUN_00405330(param_3,*(undefined4 *)(param_1 + 0xc));
    return;
  case 3:
    FUN_00405330(param_3,*(undefined4 *)(param_1 + 0x10));
    return;
  case 4:
    FUN_00405330(param_3,*(undefined4 *)(param_1 + 0x28));
    return;
  case 5:
    FUN_00405330(param_3,*(undefined4 *)(param_1 + 0x20));
    return;
  case 6:
    FUN_00405330(param_3,*(undefined4 *)(param_1 + 0x14));
    return;
  case 7:
    FUN_00405330(param_3,*(undefined4 *)(param_1 + 0x18));
    return;
  case 8:
    FUN_00405330(param_3,*(undefined4 *)(param_1 + 0x1c));
    return;
  case 9:
    FUN_00405330(param_3,*(undefined4 *)(param_1 + 0x24));
    return;
  case 10:
    FUN_00405330(param_3,*(undefined4 *)(param_1 + 0x2c));
    return;
  case 0xb:
    FUN_00405330(param_3,*(undefined4 *)(param_1 + 0x34));
    return;
  case 0xc:
    FUN_00405330(param_3,*(undefined4 *)(param_1 + 0x30));
    return;
  case 0xd:
    FUN_00405330(param_3,*(undefined4 *)(param_1 + 0x38));
    return;
  case 0xe:
    FUN_00405330(param_3,*(undefined4 *)(param_1 + 0x3c));
    return;
  case 0xf:
    FUN_00405330(param_3,*(undefined4 *)(param_1 + 0x40));
    return;
  case 0x10:
    FUN_00405330(param_3,*(undefined4 *)(param_1 + 0x44));
    return;
  case 0x11:
    FUN_00405330(param_3,*(undefined4 *)(param_1 + 0x48));
    return;
  case 0x12:
    FUN_00405330(param_3,*(undefined4 *)(param_1 + 0x4c));
    return;
  case 0x13:
    FUN_00405330(param_3,*(undefined4 *)(param_1 + 0x50));
    return;
  case 0x14:
    FUN_00405330(param_3,*(undefined4 *)(param_1 + 0x54));
    return;
  case 0x15:
    FUN_00405330(param_3,*(undefined4 *)(param_1 + 0x58));
    return;
  case 0x16:
    FUN_00405330(param_3,*(undefined4 *)(param_1 + 0x5c));
  }
  return;
}

