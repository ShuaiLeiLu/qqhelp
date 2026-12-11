// rea decompile_all
// name: FUN_00505308
// address: 0x505308
// body: available
// range: 0x505308-0x505446 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00505308(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int iVar6;
  
  if ((*(byte *)(param_1 + 0x1c) & 8) == 0) {
    FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x288) + 0x4c));
    FUN_004369bc();
    iVar1 = FUN_00490fbc(param_1);
    if (-1 < iVar1 + -1) {
      iVar6 = 0;
      do {
        iVar2 = FUN_00490fa4(param_1,iVar6);
        if (*(char *)(iVar2 + 0x210) != '\0') {
          iVar2 = FUN_00490fa4(param_1,iVar6);
          iVar3 = FUN_00505448(param_1);
          if (iVar2 == iVar3) {
            iVar2 = FUN_00490fa4(param_1,iVar6);
            if (*(char *)(iVar2 + 0x230) == '\x02') goto LAB_005053cf;
          }
          if (iVar6 == *(int *)(param_1 + 0x2e8)) {
            FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x288) + 0x4c));
            uVar4 = FUN_00436ed0();
            FUN_005049cc(param_1,iVar6,2,uVar4);
          }
          else {
            FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x288) + 0x4c));
            uVar4 = FUN_00436ed0();
            FUN_005049cc(param_1,iVar6,iVar6 == *(int *)(param_1 + 0x2e4),uVar4);
          }
        }
LAB_005053cf:
        iVar6 = iVar6 + 1;
        iVar1 = iVar1 + -1;
      } while (iVar1 != 0);
    }
    iVar1 = (**(code **)(**(int **)(param_1 + 0x228) + 0x14))();
    if (0 < iVar1) {
      iVar1 = FUN_00505448(param_1);
      if (iVar1 != 0) {
        iVar1 = FUN_00505448(param_1);
        if (*(char *)(iVar1 + 0x230) == '\x02') {
          FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x288) + 0x4c));
          uVar4 = FUN_00436ed0();
          FUN_00505448(param_1);
          uVar5 = FUN_0049061c();
          FUN_005049cc(param_1,uVar5,2,uVar4);
        }
      }
    }
    FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x288) + 0x4c));
    FUN_00436da4();
  }
  return;
}

