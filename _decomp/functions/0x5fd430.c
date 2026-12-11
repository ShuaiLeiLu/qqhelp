// rea decompile_all
// name: FUN_005fd430
// address: 0x5fd430
// body: available
// range: 0x5fd430-0x5fd5d7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005fd430(int param_1,int param_2,uint *param_3,uint param_4,uint *param_5,
                 undefined4 param_6,uint param_7)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  undefined4 *puVar5;
  int iVar6;
  undefined4 *local_20;
  int local_18;
  
  iVar1 = *(int *)(param_1 + 0x150);
  iVar2 = *(int *)(param_1 + 0xe8) * 3;
  do {
    if (param_4 <= *param_5) {
      return;
    }
    if (*param_3 < param_7) {
      uVar3 = *(int *)(iVar1 + 0x3c) - *(int *)(iVar1 + 0x34);
      uVar4 = param_7 - *param_3;
      if (uVar3 < uVar4) {
        uVar4 = uVar3;
      }
      (**(code **)(*(int *)(param_1 + 0x15c) + 4))
                (param_1,*param_3 * 4 + param_2,iVar1 + 8,uVar4,*(undefined4 *)(iVar1 + 0x34));
      if (*(int *)(param_1 + 0x20) == *(int *)(iVar1 + 0x30)) {
        local_20 = (undefined4 *)(iVar1 + 8);
        for (local_18 = 0; local_18 < *(int *)(param_1 + 0x38); local_18 = local_18 + 1) {
          for (iVar6 = 1; iVar6 <= *(int *)(param_1 + 0xe8); iVar6 = iVar6 + 1) {
            FUN_005fabf0(*local_20,0,*local_20,*(undefined4 *)(param_1 + 0x1c),1,-iVar6);
          }
          local_20 = local_20 + 1;
        }
      }
      *param_3 = *param_3 + uVar4;
      *(int *)(iVar1 + 0x34) = *(int *)(iVar1 + 0x34) + uVar4;
      *(int *)(iVar1 + 0x30) = *(int *)(iVar1 + 0x30) - uVar4;
    }
    else {
      if (*(int *)(iVar1 + 0x30) != 0) {
        return;
      }
      if (*(int *)(iVar1 + 0x34) < *(int *)(iVar1 + 0x3c)) {
        puVar5 = (undefined4 *)(iVar1 + 8);
        for (local_18 = 0; local_18 < *(int *)(param_1 + 0x38); local_18 = local_18 + 1) {
          FUN_005fd298(*puVar5,*(undefined4 *)(param_1 + 0x1c),*(undefined4 *)(iVar1 + 0x34),
                       *(undefined4 *)(iVar1 + 0x3c));
          puVar5 = puVar5 + 1;
        }
        *(undefined4 *)(iVar1 + 0x34) = *(undefined4 *)(iVar1 + 0x3c);
      }
    }
    if (*(int *)(iVar1 + 0x34) == *(int *)(iVar1 + 0x3c)) {
      (**(code **)(*(int *)(param_1 + 0x160) + 4))
                (param_1,iVar1 + 8,*(undefined4 *)(iVar1 + 0x38),*param_5,param_6);
      *param_5 = *param_5 + 1;
      *(int *)(iVar1 + 0x38) = *(int *)(iVar1 + 0x38) + *(int *)(param_1 + 0xe8);
      if (iVar2 <= *(int *)(iVar1 + 0x38)) {
        *(undefined4 *)(iVar1 + 0x38) = 0;
      }
      if (iVar2 <= *(int *)(iVar1 + 0x34)) {
        *(undefined4 *)(iVar1 + 0x34) = 0;
      }
      *(int *)(iVar1 + 0x3c) = *(int *)(param_1 + 0xe8) + *(int *)(iVar1 + 0x34);
    }
  } while( true );
}

