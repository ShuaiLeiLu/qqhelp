// rea decompile_all
// name: FUN_005742b8
// address: 0x5742b8
// body: available
// range: 0x5742b8-0x5742cc inclusive
// range: 0x5742f1-0x57447c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_005742b8(uint param_1)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  switch(param_1 & 0x7f) {
  case 0:
    if (((*(int *)PTR_DAT_0078773c == 1) || (*(int *)PTR_DAT_0078773c == 2)) &&
       ((3 < *(int *)PTR_DAT_00786a64 && (-1 < *(int *)PTR_DAT_0078725c)))) {
      return 1;
    }
    uVar1 = 0;
    break;
  case 1:
    if ((*(int *)PTR_DAT_0078773c == 2) && (3 < *(int *)PTR_DAT_00786a64)) {
      return 1;
    }
    uVar1 = 0;
    break;
  case 2:
    if ((((*(int *)PTR_DAT_0078773c == 1) || (*(int *)PTR_DAT_0078773c == 2)) &&
        (3 < *(int *)PTR_DAT_00786a64)) && (9 < *(int *)PTR_DAT_0078725c)) {
      return 1;
    }
    uVar1 = 0;
    break;
  case 3:
    if (((*(int *)PTR_DAT_0078773c == 1) || (*(int *)PTR_DAT_0078773c == 2)) &&
       (((3 < *(int *)PTR_DAT_00786a64 && (0x59 < *(int *)PTR_DAT_0078725c)) ||
        (4 < *(int *)PTR_DAT_00786a64)))) {
      return 1;
    }
    uVar1 = 0;
    break;
  case 4:
    if ((*(int *)PTR_DAT_0078773c == 2) && (4 < *(int *)PTR_DAT_00786a64)) {
      return 1;
    }
    uVar1 = 0;
    break;
  case 5:
    if ((*(int *)PTR_DAT_0078773c == 2) &&
       (((*(int *)PTR_DAT_00786a64 == 5 && (0 < *(int *)PTR_DAT_0078725c)) ||
        (5 < *(int *)PTR_DAT_00786a64)))) {
      return 1;
    }
    uVar1 = 0;
    break;
  case 6:
    if ((*(int *)PTR_DAT_0078773c == 2) &&
       (((4 < *(int *)PTR_DAT_00786a64 && (1 < *(int *)PTR_DAT_0078725c)) ||
        (5 < *(int *)PTR_DAT_00786a64)))) {
      return 1;
    }
    uVar1 = 0;
    break;
  case 7:
    if ((*(int *)PTR_DAT_0078773c == 2) && (5 < *(int *)PTR_DAT_00786a64)) {
      return 1;
    }
    uVar1 = 0;
    break;
  case 8:
    if (((*(int *)PTR_DAT_0078773c == 2) && (5 < *(int *)PTR_DAT_00786a64)) &&
       (0 < *(int *)PTR_DAT_0078725c)) {
      uVar1 = 1;
    }
    else {
      uVar1 = 0;
    }
  }
  return uVar1;
}

