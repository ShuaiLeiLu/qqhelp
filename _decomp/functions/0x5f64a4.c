// rea decompile_all
// name: FUN_005f64a4
// address: 0x5f64a4
// body: available
// range: 0x5f64a4-0x5f6692 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_005f64a4(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int *piVar9;
  int iVar10;
  uint local_3c;
  int local_38;
  int local_34;
  int *local_28;
  int *local_20;
  int local_1c [4];
  
  piVar9 = local_1c;
  iVar1 = *(int *)(param_1 + 0x1ac);
  piVar4 = (int *)(param_1 + 0x14c);
  for (local_38 = 0; local_38 < *(int *)(param_1 + 0x148); local_38 = local_38 + 1) {
    iVar8 = *(int *)(*piVar4 + 0xc);
    iVar8 = (**(code **)(*(int *)(param_1 + 4) + 0x20))
                      (param_1,*(undefined4 *)(iVar1 + 0x48 + *(int *)(*piVar4 + 4) * 4),
                       *(int *)(param_1 + 0x94) * iVar8,1,iVar8);
    *piVar9 = iVar8;
    piVar9 = piVar9 + 1;
    piVar4 = piVar4 + 1;
  }
  local_34 = *(int *)(iVar1 + 0x18);
  do {
    if (*(int *)(iVar1 + 0x1c) <= local_34) {
      *(int *)(param_1 + 0x94) = *(int *)(param_1 + 0x94) + 1;
      if (*(uint *)(param_1 + 0x94) < *(uint *)(param_1 + 0x140)) {
        FUN_005f61c8(param_1);
        uVar5 = 3;
      }
      else {
        (**(code **)(*(int *)(param_1 + 0x1b4) + 0xc))();
        uVar5 = 4;
      }
      return uVar5;
    }
    for (local_3c = *(uint *)(iVar1 + 0x14); local_3c < *(uint *)(param_1 + 0x15c);
        local_3c = local_3c + 1) {
      iVar8 = 0;
      local_20 = local_1c;
      local_28 = (int *)(param_1 + 0x14c);
      for (local_38 = 0; local_38 < *(int *)(param_1 + 0x148); local_38 = local_38 + 1) {
        iVar2 = *local_28;
        iVar3 = *(int *)(iVar2 + 0x34);
        for (iVar10 = 0; iVar10 < *(int *)(iVar2 + 0x38); iVar10 = iVar10 + 1) {
          iVar7 = *(int *)(*local_20 + (local_34 + iVar10) * 4) + iVar3 * local_3c * 0x80;
          piVar4 = (int *)(iVar1 + 0x20 + iVar8 * 4);
          for (iVar6 = 0; iVar6 < *(int *)(iVar2 + 0x34); iVar6 = iVar6 + 1) {
            *piVar4 = iVar7;
            iVar7 = iVar7 + 0x80;
            iVar8 = iVar8 + 1;
            piVar4 = piVar4 + 1;
          }
        }
        local_20 = local_20 + 1;
        local_28 = local_28 + 1;
      }
      iVar8 = (**(code **)(*(int *)(param_1 + 0x1bc) + 4))(param_1,iVar1 + 0x20);
      if (iVar8 == 0) {
        *(int *)(iVar1 + 0x18) = local_34;
        *(uint *)(iVar1 + 0x14) = local_3c;
        return 0;
      }
    }
    *(undefined4 *)(iVar1 + 0x14) = 0;
    local_34 = local_34 + 1;
  } while( true );
}

