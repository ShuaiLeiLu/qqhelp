// rea decompile_all
// name: FUN_0053ab30
// address: 0x53ab30
// body: available
// range: 0x53ab30-0x53ac2e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0053ab30(int param_1,undefined4 param_2,undefined4 param_3)

{
  char cVar1;
  
  if (*(char *)(param_1 + 0x49) == '\x01') {
    cVar1 = (**(code **)(**(int **)(param_1 + 0x264) + 0x50))();
    if (cVar1 != '\0') {
      PTR_LAB_00408cff_1_0077aebc._0_1_ = 1;
      DAT_0078cc48 = GetDesktopWindow();
      DAT_0078cc4c = GetWindowDC(DAT_0078cc48);
      DAT_0078cc74 = SaveDC(DAT_0078cc4c);
      DAT_0078cc50 = *(undefined4 *)(*(int *)(param_1 + 0x264) + 0x44);
      DAT_0078cc54 = *(undefined4 *)(*(int *)(param_1 + 0x264) + 0x40);
      SetROP2(DAT_0078cc4c,6);
      if (DAT_0078cc44 == '\0') {
        DAT_0078cc6c = *(undefined4 *)(*(int *)(*(int *)(param_1 + 0x264) + 0x74) + 0x10);
        DAT_0078cc70 = *(undefined4 *)(*(int *)(*(int *)(param_1 + 0x264) + 0x74) + 0x14);
        DAT_0078cc58 = *(int *)(*(int *)(param_1 + 0x264) + 0x44) +
                       *(int *)(*(int *)(param_1 + 0x264) + 0x4c);
        DAT_0078cc5c = *(int *)(*(int *)(param_1 + 0x264) + 0x40) +
                       *(int *)(*(int *)(param_1 + 0x264) + 0x48);
        FUN_0053ad30(param_1,0,0);
      }
      else {
        _DAT_0078cc60 = param_2;
        _DAT_0078cc64 = param_3;
        FUN_0053ad30(param_1,DAT_0078cc54,DAT_0078cc50);
      }
    }
  }
  return;
}

