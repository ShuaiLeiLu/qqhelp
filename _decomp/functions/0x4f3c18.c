// rea decompile_all
// name: FUN_004f3c18
// address: 0x4f3c18
// body: available
// range: 0x4f3c18-0x4f3d22 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004f3c18(int *param_1,undefined4 param_2,byte param_3,int *param_4)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = param_1[1];
  iVar2 = param_1[2];
  iVar3 = param_1[3];
  *param_4 = *param_1;
  param_4[1] = iVar4;
  param_4[2] = iVar2;
  param_4[3] = iVar3;
  iVar4 = FUN_0056d940(param_2);
  piVar1 = (int *)(iVar4 + 0x7904 + (uint)param_3 * 0x18);
  if (((-1 < *piVar1) && (*(char *)(*(int *)(iVar4 + 0x7894) + 0x7d + *piVar1 * 300) != '\0')) &&
     (-1 < piVar1[1])) {
    if (param_3 == 0) {
      iVar4 = FUN_004b5f40(*(int *)(iVar4 + 0x788c) + piVar1[1] * 0x38);
      param_4[2] = param_4[2] + iVar4 + -0x11;
    }
    else if (param_3 == 1) {
      iVar4 = FUN_004b5f78(*(int *)(iVar4 + 0x788c) + piVar1[1] * 0x38);
      param_4[3] = param_4[3] + iVar4 + -0x11;
    }
    else if (param_3 == 2) {
      iVar4 = FUN_004b5f40(*(int *)(iVar4 + 0x788c) + piVar1[1] * 0x38);
      *param_4 = *param_4 - (iVar4 + -0x11);
    }
    else if (param_3 == 3) {
      iVar4 = FUN_004b5f78(*(int *)(iVar4 + 0x788c) + piVar1[1] * 0x38);
      param_4[1] = param_4[1] - (iVar4 + -0x11);
    }
  }
  return;
}

