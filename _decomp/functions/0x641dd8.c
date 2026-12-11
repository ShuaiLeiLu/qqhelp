// rea decompile_all
// name: FUN_00641dd8
// address: 0x641dd8
// body: available
// range: 0x641dd8-0x641e69 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


char FUN_00641dd8(int *param_1)

{
  char cVar1;
  undefined4 uVar2;
  
  cVar1 = *(char *)((int)param_1 + 0x9d) + -4;
  if (1 < (byte)(*(char *)((int)param_1 + 0x9d) - 2U)) {
    if (param_1[0x14] == 0) {
      cVar1 = FUN_00641e6c(param_1);
    }
    else {
      FUN_0064259c(param_1);
      FUN_00642604(param_1);
      (**(code **)(*param_1 + 0xe8))();
      FUN_00641dc4(param_1);
      FUN_00642204(param_1);
      uVar2 = FUN_00641864(param_1);
      (**(code **)(*param_1 + 0x120))(param_1,uVar2);
      FUN_0063f2a8(param_1,2);
      (**(code **)(*param_1 + 0xac))(param_1,1,0);
      cVar1 = (**(code **)(*param_1 + 0xc4))();
    }
  }
  return cVar1;
}

