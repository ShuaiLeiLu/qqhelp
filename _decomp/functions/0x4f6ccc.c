// rea decompile_all
// name: FUN_004f6ccc
// address: 0x4f6ccc
// body: available
// range: 0x4f6ccc-0x4f6d78 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004f6ccc(int param_1,int *param_2)

{
  int iVar1;
  
  iVar1 = *param_2;
  if (((iVar1 == 0xf) || (iVar1 == 0x14)) || (iVar1 == 0x85)) {
    FUN_004e5c34(param_1,*(undefined4 *)(param_1 + 0x54),iVar1,param_2 + 2,param_2[1]);
  }
  else if (iVar1 == 0xa100) {
    if (*(short *)((int)param_2 + 6) == 0x17) {
      iVar1 = FUN_004e5c34(param_1,*(undefined4 *)(param_1 + 0x54),0xa100,param_2 + 2,param_2[1]);
      param_2[3] = iVar1;
      if (*(char *)(*(int *)(param_1 + 0x6c) + 0x80) != '\0') {
        FUN_004d615c(*(undefined4 *)(param_1 + 0x54),param_1 + 0x3c,param_1 + 0xc,param_1 + 0x24,
                     param_1 + 0x1c,param_1 + 0x2c);
        FUN_004f5ba4(param_1);
        FUN_004d68c0(*(undefined4 *)(param_1 + 0x6c),0,param_1);
      }
    }
    else {
      FUN_004f5624(param_1,param_2);
    }
  }
  else {
    FUN_004f5624(param_1,param_2);
  }
  return;
}

