// rea decompile_all
// name: FUN_00500190
// address: 0x500190
// body: available
// range: 0x500190-0x5002ba inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00500190(int *param_1,char param_2)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  
  if ((*(byte *)(param_1 + 7) & 0x10) == 0) {
    iVar4 = param_1[0x6c];
    if (iVar4 == 0) {
      iVar4 = 1;
    }
    else {
      iVar4 = *(int *)(iVar4 + 0x58) - *(int *)(iVar4 + 0x5c);
      FUN_00414340(param_1 + 0x6c);
    }
    if (*PTR_PTR_007876a4 == '\0') {
      if (param_1[0x6c] == 0) {
        iVar2 = FUN_004ff6d0(PTR_PTR_004ff048,1,0);
        param_1[0x6c] = iVar2;
        FUN_00451b1c(iVar2,0);
        FUN_004ff8e0(param_1[0x6c],param_1[0x66]);
        if (param_2 != '\0') {
          uVar1 = *(uint *)(param_1[0x6c] + 0x58);
          iVar2 = (int)uVar1 >> 1;
          if (iVar2 < 0) {
            iVar2 = iVar2 + (uint)((uVar1 & 1) != 0);
          }
          *(int *)(param_1[0x6c] + 0x58) = iVar2;
        }
        *(int *)(param_1[0x6c] + 0x5c) = iVar4;
        uVar3 = FUN_0043b8dc(*(undefined4 *)(param_1[0x66] + 0x4c));
        FUN_004fffa0(param_1,uVar3);
        (**(code **)(**(int **)(param_1[0x6c] + 0x4c) + 8))
                  (*(int **)(param_1[0x6c] + 0x4c),*(undefined4 *)(param_1[0x66] + 0x4c));
      }
      (**(code **)(*param_1 + 0xa0))();
      uVar3 = FUN_0043b8dc(*(undefined4 *)(param_1[0x66] + 0x4c));
      FUN_004fffa0(param_1,uVar3);
      uVar3 = (**(code **)(*param_1 + 0xa4))();
      FUN_00527f4c(param_1[0x66],uVar3,DAT_005002bc);
      FUN_00451b1c(param_1[0x6c],1);
      FUN_004ff78c(param_1[0x6c]);
    }
  }
  return;
}

