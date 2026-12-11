// rea decompile_all
// name: FUN_005fb9e8
// address: 0x5fb9e8
// body: available
// range: 0x5fb9e8-0x5fbaaf inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005fb9e8(int *param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  
  param_1[1] = 0;
  if (param_2 != 0x3e) {
    iVar2 = *param_1;
    *(undefined4 *)(iVar2 + 0x14) = 0xc;
    *(undefined4 *)(iVar2 + 0x18) = 0x3e;
    *(int *)(iVar2 + 0x1c) = param_2;
    (**(code **)*param_1)();
  }
  if (param_3 != 0x174) {
    iVar2 = *param_1;
    *(undefined4 *)(iVar2 + 0x14) = 0x15;
    *(undefined4 *)(iVar2 + 0x18) = 0x174;
    *(int *)(iVar2 + 0x1c) = param_3;
    (**(code **)*param_1)();
  }
  iVar2 = *param_1;
  iVar1 = param_1[3];
  FUN_005edfcc();
  *param_1 = iVar2;
  param_1[3] = iVar1;
  param_1[4] = 0;
  FUN_005f04c0(param_1);
  param_1[2] = 0;
  param_1[6] = 0;
  piVar3 = param_1 + 0x11;
  param_1[0x10] = 0;
  iVar2 = 0;
  do {
    iVar2 = iVar2 + 1;
    *piVar3 = 0;
    piVar3 = piVar3 + 1;
  } while (iVar2 < 4);
  iVar2 = 0;
  piVar3 = param_1 + 0x15;
  do {
    iVar2 = iVar2 + 1;
    *piVar3 = 0;
    piVar3[4] = 0;
    piVar3 = piVar3 + 1;
  } while (iVar2 < 4);
  param_1[0x5b] = 0;
  param_1[0xb] = 0;
  param_1[0xc] = 0x3ff00000;
  param_1[5] = 100;
  return;
}

