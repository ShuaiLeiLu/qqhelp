// rea decompile_all
// name: FUN_005f6260
// address: 0x5f6260
// body: available
// range: 0x5f6260-0x5f649d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_005f6260(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  code *pcVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  undefined4 uVar9;
  int iVar10;
  int iVar11;
  int iStack_30;
  int iStack_2c;
  int iStack_28;
  int local_24;
  int iStack_1c;
  int *piStack_10;
  
  iVar1 = *(int *)(param_1 + 0x1ac);
  uVar6 = *(int *)(param_1 + 0x15c) - 1;
  iVar2 = *(int *)(param_1 + 0x140);
  local_24 = *(int *)(iVar1 + 0x18);
  do {
    if (*(int *)(iVar1 + 0x1c) <= local_24) {
      *(int *)(param_1 + 0x9c) = *(int *)(param_1 + 0x9c) + 1;
      *(int *)(param_1 + 0x94) = *(int *)(param_1 + 0x94) + 1;
      if (*(uint *)(param_1 + 0x94) < *(uint *)(param_1 + 0x140)) {
        FUN_005f61c8(param_1);
        uVar9 = 3;
      }
      else {
        (**(code **)(*(int *)(param_1 + 0x1b4) + 0xc))();
        uVar9 = 4;
      }
      return uVar9;
    }
    for (uVar3 = *(uint *)(iVar1 + 0x14); uVar3 <= uVar6; uVar3 = uVar3 + 1) {
      FUN_005fac4c(*(undefined4 *)(iVar1 + 0x20),*(int *)(param_1 + 0x164) << 7);
      iVar7 = (**(code **)(*(int *)(param_1 + 0x1bc) + 4))(param_1,iVar1 + 0x20);
      if (iVar7 == 0) {
        *(int *)(iVar1 + 0x18) = local_24;
        *(uint *)(iVar1 + 0x14) = uVar3;
        return 0;
      }
      iStack_30 = 0;
      piStack_10 = (int *)(param_1 + 0x14c);
      for (iStack_2c = 0; iStack_2c < *(int *)(param_1 + 0x148); iStack_2c = iStack_2c + 1) {
        iVar7 = *piStack_10;
        if (*(int *)(iVar7 + 0x30) == 0) {
          iStack_30 = iStack_30 + *(int *)(iVar7 + 0x3c);
        }
        else {
          pcVar4 = *(code **)(*(int *)(param_1 + 0x1c0) + 4 + *(int *)(iVar7 + 4) * 4);
          if (uVar3 < uVar6) {
            iVar8 = *(int *)(iVar7 + 0x34);
          }
          else {
            iVar8 = *(int *)(iVar7 + 0x44);
          }
          iStack_1c = *(int *)(param_2 + *(int *)(iVar7 + 4) * 4) +
                      local_24 * *(int *)(iVar7 + 0x24) * 4;
          iVar5 = *(int *)(iVar7 + 0x40);
          for (iStack_28 = 0; iStack_28 < *(int *)(iVar7 + 0x38); iStack_28 = iStack_28 + 1) {
            if (((*(uint *)(param_1 + 0x94) < iVar2 - 1U) ||
                (local_24 + iStack_28 < *(int *)(iVar7 + 0x48))) &&
               (iVar10 = 0, iVar11 = uVar3 * iVar5, 0 < iVar8)) {
              do {
                (*pcVar4)(param_1,iVar7,*(undefined4 *)(iVar1 + 0x20 + (iStack_30 + iVar10) * 4),
                          iVar11,iStack_1c);
                iVar11 = iVar11 + *(int *)(iVar7 + 0x24);
                iVar10 = iVar10 + 1;
              } while (iVar10 < iVar8);
            }
            iStack_30 = iStack_30 + *(int *)(iVar7 + 0x34);
            iStack_1c = iStack_1c + *(int *)(iVar7 + 0x24) * 4;
          }
        }
        piStack_10 = piStack_10 + 1;
      }
    }
    *(undefined4 *)(iVar1 + 0x14) = 0;
    local_24 = local_24 + 1;
  } while( true );
}

