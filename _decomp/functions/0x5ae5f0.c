// rea decompile_all
// name: FUN_005ae5f0
// address: 0x5ae5f0
// body: available
// range: 0x5ae5f0-0x5ae68a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005ae5f0(int *param_1)

{
  int iVar1;
  
  iVar1 = param_1[0x36];
  (**(code **)(*param_1 + 0xd8))();
  FUN_005a52c0(iVar1,*(undefined1 *)((int)param_1 + 0x107));
  FUN_005a4a48(iVar1,1,0);
  (**(code **)(*param_1 + 0xe0))();
  if (param_1[0x37] != 0) {
    FUN_00405330(iVar1 + 0x18,param_1[0x37]);
  }
  *(short *)(iVar1 + 0x20) = (short)param_1[0x38];
  *(short *)(iVar1 + 0xc) = (short)param_1[0x39];
  *(undefined2 *)(iVar1 + 0xe) = *(undefined2 *)((int)param_1 + 0xe2);
  *(undefined1 *)(iVar1 + 0x36) = *(undefined1 *)((int)param_1 + 0x106);
  FUN_005a4c60(iVar1);
  FUN_005a5348(iVar1,*(undefined1 *)((int)param_1 + 0x105));
  (**(code **)(*param_1 + 0xdc))();
  return;
}

