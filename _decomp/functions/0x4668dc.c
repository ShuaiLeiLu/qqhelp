// rea decompile_all
// name: FUN_004668dc
// address: 0x4668dc
// body: available
// range: 0x4668dc-0x466987 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004668dc(int param_1,int *param_2)

{
  char cVar1;
  undefined2 extraout_var;
  
  cVar1 = FUN_00404544(param_2,PTR_PTR_00466004);
  if (cVar1 == '\0') {
    FUN_00429560(param_1,param_2);
  }
  else {
    FUN_00466988(param_2,*(undefined4 *)(param_1 + 100));
    FUN_004669e8(param_2,*(undefined1 *)(param_1 + 0x69));
    FUN_00466af0(param_2,*(undefined1 *)(param_1 + 0x6a));
    (**(code **)(*param_2 + 0x48))(param_2,*(undefined4 *)(param_1 + 0x74));
    FUN_00466c28(param_2,*(undefined4 *)(param_1 + 0x7c));
    FUN_00466c88(param_2,*(undefined4 *)(param_1 + 0x80));
    FUN_00466ce4(param_2,CONCAT22(extraout_var,*(undefined2 *)(param_1 + 0x84)));
    FUN_00466d48(param_2,*(undefined1 *)(param_1 + 0x86));
    (**(code **)(*param_2 + 0x34))();
    param_2[0x12] = *(int *)(param_1 + 0x48);
    param_2[0x13] = *(int *)(param_1 + 0x4c);
    param_2[0xe] = *(int *)(param_1 + 0x38);
    param_2[0xf] = *(int *)(param_1 + 0x3c);
  }
  return;
}

