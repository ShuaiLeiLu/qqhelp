// rea decompile_all
// name: FUN_00641f90
// address: 0x641f90
// body: available
// range: 0x641f90-0x64200b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


char FUN_00641f90(int *param_1)

{
  char cVar1;
  
  FUN_00641080(param_1);
  cVar1 = *(char *)((int)param_1 + 0x9d) + -4;
  if ((byte)(*(char *)((int)param_1 + 0x9d) - 2U) < 2) {
    (**(code **)(*param_1 + 0xac))(param_1,7,0);
    (**(code **)(*param_1 + 0xf4))();
    FUN_00642204(param_1);
    (**(code **)(*param_1 + 0x10c))();
    FUN_0063f2a8(param_1,1);
    (**(code **)(*param_1 + 0x250))(param_1,DAT_0064200c);
    cVar1 = (**(code **)(*param_1 + 0xd0))();
  }
  return cVar1;
}

