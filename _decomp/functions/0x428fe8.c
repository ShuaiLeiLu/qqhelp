// rea decompile_all
// name: FUN_00428fe8
// address: 0x428fe8
// body: available
// range: 0x428fe8-0x42906e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00428fe8(int param_1,int param_2,int param_3,code *param_4)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int local_8;
  
  local_8 = param_2;
  do {
    uVar1 = *(undefined4 *)(param_1 + ((uint)(local_8 + param_3) >> 1) * 4);
    iVar4 = local_8;
    iVar5 = param_3;
    do {
      while (iVar3 = (*param_4)(*(undefined4 *)(param_1 + iVar4 * 4),uVar1), iVar3 < 0) {
        iVar4 = iVar4 + 1;
      }
      while (iVar3 = (*param_4)(*(undefined4 *)(param_1 + iVar5 * 4),uVar1), 0 < iVar3) {
        iVar5 = iVar5 + -1;
      }
      if (iVar4 <= iVar5) {
        uVar2 = *(undefined4 *)(param_1 + iVar4 * 4);
        *(undefined4 *)(param_1 + iVar4 * 4) = *(undefined4 *)(param_1 + iVar5 * 4);
        *(undefined4 *)(param_1 + iVar5 * 4) = uVar2;
        iVar4 = iVar4 + 1;
        iVar5 = iVar5 + -1;
      }
    } while (iVar4 <= iVar5);
    if (local_8 < iVar5) {
      FUN_00428fe8(param_1,local_8,iVar5,param_4);
    }
    local_8 = iVar4;
  } while (iVar4 < param_3);
  return;
}

