// rea decompile_all
// name: FUN_00466674
// address: 0x466674
// body: available
// range: 0x466674-0x4666ff inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_00466674(int param_1,int param_2)

{
  int *piVar1;
  char cVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  uVar3 = FUN_00471918(*(undefined4 *)(param_2 + 8));
  uVar3 = FUN_00469bec(*(undefined2 *)(param_2 + 4),uVar3);
  if (((short)uVar3 != 0) && (iVar6 = *(int *)(*(int *)(param_1 + 0x30) + 8), -1 < iVar6 + -1)) {
    iVar7 = 0;
    do {
      piVar1 = *(int **)(*(int *)(*(int *)(param_1 + 0x30) + 4) + iVar7 * 4);
      cVar2 = FUN_00404544(piVar1,PTR_PTR_00466004);
      if (cVar2 != '\0') {
        if ((short)uVar3 == (short)piVar1[0x21]) {
LAB_004666eb:
          uVar3 = (**(code **)(*piVar1 + 0x50))();
          return uVar3;
        }
        if (piVar1[0x24] != 0) {
          uVar4 = FUN_00466e7c(piVar1);
          iVar5 = FUN_00466f34(uVar4,uVar3);
          if (iVar5 != -1) goto LAB_004666eb;
        }
      }
      iVar7 = iVar7 + 1;
      iVar6 = iVar6 + -1;
    } while (iVar6 != 0);
  }
  return 0;
}

