// rea decompile_all
// name: FUN_00611a00
// address: 0x611a00
// body: available
// range: 0x611a00-0x611ab3 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_00611a00(int param_1,undefined4 *param_2)

{
  int iVar1;
  int iVar2;
  int iStack_18;
  undefined1 *puStack_10;
  
  iVar1 = (**(code **)(*(int *)param_2[1] + 0x20))();
  if (-1 < iVar1 + -1) {
    iStack_18 = 0;
    do {
      puStack_10 = (undefined1 *)(**(code **)*param_2)(param_2,iStack_18);
      iVar2 = (**(code **)(*(int *)param_2[1] + 0x2c))();
      if (-1 < iVar2 + -1) {
        do {
          FUN_00611ab4(param_1,param_1 + 4,puStack_10[2],param_1 + 0xc,param_1 + 8,0,
                       *(undefined4 *)(param_1 + 0x30),*puStack_10,puStack_10[1]);
          while (*(int *)(param_1 + 0x2c) < *(int *)(param_1 + 8)) {
            FUN_00611c54(param_1,*(undefined4 *)(param_1 + 0x30),param_1 + 8,param_1 + 0xc);
          }
          puStack_10 = puStack_10 + 3;
          iVar2 = iVar2 + -1;
        } while (iVar2 != 0);
      }
      iStack_18 = iStack_18 + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  return 1;
}

