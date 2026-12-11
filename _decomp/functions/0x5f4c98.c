// rea decompile_all
// name: FUN_005f4c98
// address: 0x5f4c98
// body: available
// range: 0x5f4c98-0x5f4db1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_005f4c98(undefined4 param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  
  while( true ) {
    if (param_4 <= param_3) {
      return param_3;
    }
    if (param_4 < param_3 * 2) {
      piVar2 = (int *)FUN_005f48a0(param_2,param_3);
    }
    else {
      piVar2 = (int *)FUN_005f4874(param_2,param_3);
    }
    if (piVar2 == (int *)0x0) break;
    piVar5 = (int *)(param_3 * 0x20 + param_2);
    piVar5[1] = piVar2[1];
    piVar5[3] = piVar2[3];
    piVar5[5] = piVar2[5];
    *piVar5 = *piVar2;
    piVar5[2] = piVar2[2];
    piVar5[4] = piVar2[4];
    iVar4 = (piVar2[3] - piVar2[2]) * 0xc;
    iVar1 = (piVar2[5] - piVar2[4]) * 0x10;
    iVar3 = 1;
    if (iVar4 < iVar1) {
      iVar3 = 2;
      iVar4 = iVar1;
    }
    if (iVar4 < (piVar2[1] - *piVar2) * 8) {
      iVar3 = 0;
    }
    if (iVar3 == 0) {
      iVar4 = piVar2[1] + *piVar2 >> 1;
      if (iVar4 < 0) {
        iVar4 = iVar4 + (uint)((piVar2[1] + *piVar2 & 1U) != 0);
      }
      piVar2[1] = iVar4;
      *piVar5 = iVar4 + 1;
    }
    else if (iVar3 == 1) {
      iVar4 = piVar2[3] + piVar2[2] >> 1;
      if (iVar4 < 0) {
        iVar4 = iVar4 + (uint)((piVar2[3] + piVar2[2] & 1U) != 0);
      }
      piVar2[3] = iVar4;
      piVar5[2] = iVar4 + 1;
    }
    else if (iVar3 == 2) {
      iVar4 = piVar2[5] + piVar2[4] >> 1;
      if (iVar4 < 0) {
        iVar4 = iVar4 + (uint)((piVar2[5] + piVar2[4] & 1U) != 0);
      }
      piVar2[5] = iVar4;
      piVar5[4] = iVar4 + 1;
    }
    FUN_005f48c8(param_1,piVar2);
    FUN_005f48c8(param_1,piVar5);
    param_3 = param_3 + 1;
  }
  return param_3;
}

