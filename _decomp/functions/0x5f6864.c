// rea decompile_all
// name: FUN_005f6864
// address: 0x5f6864
// body: available
// range: 0x5f6864-0x5f6973 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_005f6864(int param_1)

{
  short *psVar1;
  undefined4 uVar2;
  int *piVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  int *piVar7;
  undefined4 local_14;
  int local_10;
  
  iVar6 = *(int *)(param_1 + 0x1ac);
  local_14 = 0;
  if ((*(int *)(param_1 + 0xdc) == 0) || (*(int *)(param_1 + 0xa0) == 0)) {
    local_14 = 0;
  }
  else {
    if (*(int *)(iVar6 + 0x70) == 0) {
      uVar2 = (*(code *)**(undefined4 **)(param_1 + 4))(param_1,1,*(int *)(param_1 + 0x24) * 0x18);
      *(undefined4 *)(iVar6 + 0x70) = uVar2;
    }
    piVar7 = *(int **)(iVar6 + 0x70);
    local_10 = *(int *)(param_1 + 0xd8);
    for (iVar6 = 0; iVar6 < *(int *)(param_1 + 0x24); iVar6 = iVar6 + 1) {
      psVar1 = *(short **)(local_10 + 0x4c);
      if (psVar1 == (short *)0x0) {
        return 0;
      }
      if ((((*psVar1 == 0) || (psVar1[1] == 0)) || (psVar1[8] == 0)) ||
         (((psVar1[0x10] == 0 || (psVar1[9] == 0)) || (psVar1[2] == 0)))) {
        return 0;
      }
      piVar3 = (int *)(*(int *)(param_1 + 0xa0) + iVar6 * 0x100);
      if (*piVar3 < 0) {
        return 0;
      }
      iVar4 = 1;
      piVar5 = piVar7;
      do {
        piVar5 = piVar5 + 1;
        piVar3 = piVar3 + 1;
        *piVar5 = *piVar3;
        if (*piVar3 != 0) {
          local_14 = 1;
        }
        iVar4 = iVar4 + 1;
      } while (iVar4 < 6);
      piVar7 = piVar7 + 6;
      local_10 = local_10 + 0x54;
    }
  }
  return local_14;
}

