// rea decompile_all
// name: FUN_00511a78
// address: 0x511a78
// body: available
// range: 0x511a78-0x511c02 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00511a78(int *param_1)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iStack_1c;
  undefined4 uStack_18;
  int iStack_14;
  
  iVar1 = (**(code **)(*param_1 + 0x20))();
  piVar2 = (int *)FUN_00402ee0(iVar1 << 2);
  iVar1 = (**(code **)(*param_1 + 0x20))();
  iVar1 = FUN_00402ee0(iVar1 << 2);
  iVar3 = FUN_0043ba4c(param_1,0);
  *piVar2 = iVar3;
  iVar3 = (**(code **)(*param_1 + 0x20))();
  if (1 < iVar3) {
    iVar3 = FUN_0043ba4c(param_1,1);
    piVar2[1] = iVar3;
    iVar3 = (**(code **)(*param_1 + 0x20))();
    if (2 < iVar3) {
      iVar3 = piVar2[1];
      iVar5 = *piVar2;
      iVar4 = (**(code **)(*param_1 + 0x20))();
      if (1 < iVar4 + -1) {
        iStack_14 = iVar4 + -2;
        iVar4 = 2;
        do {
          piVar2[iVar4] = *piVar2 + iVar4 * (iVar3 - iVar5);
          iVar4 = iVar4 + 1;
          iStack_14 = iStack_14 + -1;
        } while (iStack_14 != 0);
      }
    }
  }
  iVar3 = (**(code **)(*param_1 + 0x2c))();
  uStack_18 = FUN_0040c77c(iVar3 << 2);
  iVar3 = (**(code **)(*param_1 + 0x20))();
  if (-1 < iVar3 + -1) {
    iVar5 = 0;
    iStack_14 = iVar3;
    do {
      iVar3 = (**(code **)(*param_1 + 0x2c))();
      FUN_005117cc(piVar2[iVar5],iVar3 + -1,uStack_18);
      iVar5 = iVar5 + 1;
      iStack_14 = iStack_14 + -1;
    } while (iStack_14 != 0);
  }
  iVar3 = (**(code **)(*param_1 + 0x20))();
  FUN_00402f30(&uStack_18,iVar3 << 2);
  iVar3 = (**(code **)(*param_1 + 0x2c))();
  if (-1 < iVar3 + -1) {
    iStack_1c = 0;
    iStack_14 = iVar3;
    do {
      iVar3 = (**(code **)(*param_1 + 0x20))();
      if (-1 < iVar3 + -1) {
        iVar5 = 0;
        do {
          *(undefined4 *)(iVar1 + iVar5 * 4) = *(undefined4 *)(piVar2[iVar5] + iStack_1c * 4);
          iVar5 = iVar5 + 1;
          iVar3 = iVar3 + -1;
        } while (iVar3 != 0);
      }
      iVar3 = (**(code **)(*param_1 + 0x20))();
      FUN_005117cc(iVar1,iVar3 + -1,uStack_18);
      iVar3 = (**(code **)(*param_1 + 0x20))();
      if (-1 < iVar3 + -1) {
        iVar5 = 0;
        do {
          *(undefined4 *)(piVar2[iVar5] + iStack_1c * 4) = *(undefined4 *)(iVar1 + iVar5 * 4);
          iVar5 = iVar5 + 1;
          iVar3 = iVar3 + -1;
        } while (iVar3 != 0);
      }
      iStack_1c = iStack_1c + 1;
      iStack_14 = iStack_14 + -1;
    } while (iStack_14 != 0);
  }
  FUN_00402f10(piVar2);
  FUN_00402f10(iVar1);
  FUN_00402f30(&uStack_18,0);
  return;
}

