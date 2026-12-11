// rea decompile_all
// name: FUN_005f7950
// address: 0x5f7950
// body: available
// range: 0x5f7950-0x5f7a0a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005f7950(int param_1,int param_2,undefined4 *param_3,int *param_4)

{
  undefined1 uVar1;
  int iVar2;
  uint uVar3;
  undefined1 *puVar4;
  uint uVar5;
  uint uVar6;
  undefined1 *puVar7;
  undefined1 *puVar8;
  undefined4 *local_1c;
  int local_18;
  
  iVar2 = *param_4;
  uVar6 = (uint)*(byte *)(*(int *)(param_1 + 0x1c4) + 0x8c + *(int *)(param_2 + 4));
  uVar3 = (uint)*(byte *)(*(int *)(param_1 + 0x1c4) + 0x96 + *(int *)(param_2 + 4));
  local_1c = param_3;
  for (local_18 = 0; local_18 < *(int *)(param_1 + 0x138); local_18 = local_18 + uVar3) {
    puVar7 = (undefined1 *)*local_1c;
    puVar4 = *(undefined1 **)(iVar2 + local_18 * 4);
    puVar8 = puVar4 + *(int *)(param_1 + 0x70);
    while (puVar4 < puVar8) {
      uVar1 = *puVar7;
      puVar7 = puVar7 + 1;
      uVar5 = uVar6;
      if (uVar6 != 0) {
        do {
          *puVar4 = uVar1;
          puVar4 = puVar4 + 1;
          uVar5 = uVar5 - 1;
        } while (0 < (int)uVar5);
      }
    }
    if (1 < uVar3) {
      FUN_005fabf0(iVar2,local_18,iVar2,*(undefined4 *)(param_1 + 0x70),uVar3 - 1,local_18 + 1);
    }
    local_1c = local_1c + 1;
  }
  return;
}

