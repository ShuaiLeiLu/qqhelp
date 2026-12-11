// rea decompile_all
// name: FUN_005f6694
// address: 0x5f6694
// body: available
// range: 0x5f6694-0x5f6860 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_005f6694(int param_1,int *param_2)

{
  int iVar1;
  code *pcVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint uStack_30;
  int local_2c;
  int iStack_28;
  uint uStack_24;
  int iStack_20;
  undefined4 *local_18;
  int *local_14;
  int *piStack_10;
  
  iVar3 = *(int *)(param_1 + 0x1ac);
  iVar1 = *(int *)(param_1 + 0x140);
  while ((*(int *)(param_1 + 0x90) < *(int *)(param_1 + 0x98) ||
         ((*(int *)(param_1 + 0x90) == *(int *)(param_1 + 0x98) &&
          (*(uint *)(param_1 + 0x94) <= *(uint *)(param_1 + 0x9c)))))) {
    iVar4 = (*(code *)**(undefined4 **)(param_1 + 0x1b4))();
    if (iVar4 == 0) {
      return 0;
    }
  }
  local_2c = 0;
  local_18 = (undefined4 *)(iVar3 + 0x48);
  iVar3 = *(int *)(param_1 + 0xd8);
  local_14 = param_2;
  for (; local_2c < *(int *)(param_1 + 0x24); local_2c = local_2c + 1) {
    if (*(int *)(iVar3 + 0x30) != 0) {
      piStack_10 = (int *)(**(code **)(*(int *)(param_1 + 4) + 0x20))
                                    (param_1,*local_18,
                                     *(int *)(param_1 + 0x9c) * *(int *)(iVar3 + 0xc),0,
                                     *(int *)(iVar3 + 0xc));
      if (*(uint *)(param_1 + 0x9c) < iVar1 - 1U) {
        uStack_24 = *(uint *)(iVar3 + 0xc);
      }
      else {
        uStack_24 = *(uint *)(iVar3 + 0x20) % *(uint *)(iVar3 + 0xc);
        if (uStack_24 == 0) {
          uStack_24 = *(uint *)(iVar3 + 0xc);
        }
      }
      pcVar2 = *(code **)(*(int *)(param_1 + 0x1c0) + 4 + local_2c * 4);
      iStack_20 = *local_14;
      iStack_28 = 0;
      if (0 < (int)uStack_24) {
        do {
          iVar5 = 0;
          iVar4 = *piStack_10;
          for (uStack_30 = 0; uStack_30 < *(uint *)(iVar3 + 0x1c); uStack_30 = uStack_30 + 1) {
            (*pcVar2)(param_1,iVar3,iVar4,iVar5,iStack_20);
            iVar4 = iVar4 + 0x80;
            iVar5 = iVar5 + *(int *)(iVar3 + 0x24);
          }
          iStack_20 = iStack_20 + *(int *)(iVar3 + 0x24) * 4;
          iStack_28 = iStack_28 + 1;
          piStack_10 = piStack_10 + 1;
        } while (iStack_28 < (int)uStack_24);
      }
    }
    local_18 = local_18 + 1;
    local_14 = local_14 + 1;
    iVar3 = iVar3 + 0x54;
  }
  *(int *)(param_1 + 0x9c) = *(int *)(param_1 + 0x9c) + 1;
  if (*(uint *)(param_1 + 0x9c) < *(uint *)(param_1 + 0x140)) {
    return 3;
  }
  return 4;
}

