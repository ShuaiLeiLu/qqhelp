// rea decompile_all
// name: FUN_0043d078
// address: 0x43d078
// body: available
// range: 0x43d078-0x43d0ef inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0043d078(int param_1)

{
  int iVar1;
  undefined1 auStack_14 [2];
  short local_12;
  undefined2 local_10;
  undefined4 local_c;
  
  iVar1 = *(int *)(param_1 + 0x28);
  if ((*(int *)(iVar1 + 8) == 0) && (*(int *)(iVar1 + 0xc) != 0)) {
    FUN_0042bae8();
    FUN_0042bcf4(*(undefined4 *)(iVar1 + 0xc),auStack_14,6);
    if (local_12 == 0) {
      local_c = DAT_0078ac60;
    }
    else if (local_12 == 1) {
      FUN_00437d1c(*(undefined4 *)(iVar1 + 0xc),&local_c,local_10,iVar1 + 0x10,param_1 + 0x2c,6);
    }
    else {
      FUN_004371b4();
    }
    *(undefined4 *)(iVar1 + 8) = local_c;
  }
  return;
}

