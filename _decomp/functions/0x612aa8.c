// rea decompile_all
// name: FUN_00612aa8
// address: 0x612aa8
// body: available
// range: 0x612aa8-0x612b64 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00612aa8(int param_1,int param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int local_8;
  
  iVar4 = param_4 + -0x800;
  local_8 = param_1;
  do {
    *(undefined4 *)(param_4 + -0x804) =
         *(undefined4 *)(iVar4 + ((uint)(local_8 + param_2) >> 1) * 8);
    iVar2 = param_2;
    iVar3 = local_8;
    do {
      while (0 < *(int *)(iVar4 + iVar3 * 8) - *(int *)(param_4 + -0x804)) {
        iVar3 = iVar3 + 1;
      }
      while (*(int *)(iVar4 + iVar2 * 8) - *(int *)(param_4 + -0x804) < 0) {
        iVar2 = iVar2 + -1;
      }
      iVar1 = param_4;
      if (iVar3 <= iVar2) {
        *(undefined4 *)(param_4 + -0x80c) = *(undefined4 *)(iVar4 + iVar3 * 8);
        *(undefined4 *)(param_4 + -0x808) = *(undefined4 *)(param_4 + -0x7fc + iVar3 * 8);
        *(undefined4 *)(iVar4 + iVar3 * 8) = *(undefined4 *)(iVar4 + iVar2 * 8);
        *(undefined4 *)(param_4 + -0x7fc + iVar3 * 8) =
             *(undefined4 *)(param_4 + -0x7fc + iVar2 * 8);
        *(undefined4 *)(iVar4 + iVar2 * 8) = *(undefined4 *)(param_4 + -0x80c);
        iVar1 = *(int *)(param_4 + -0x808);
        *(int *)(param_4 + -0x7fc + iVar2 * 8) = iVar1;
        iVar3 = iVar3 + 1;
        iVar2 = iVar2 + -1;
      }
    } while (iVar3 <= iVar2);
    if (local_8 < iVar2) {
      FUN_00612aa8(local_8,iVar2,iVar1,param_4);
    }
    local_8 = iVar3;
  } while (iVar3 < param_2);
  return;
}

