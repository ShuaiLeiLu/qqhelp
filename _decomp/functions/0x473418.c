// rea decompile_all
// name: FUN_00473418
// address: 0x473418
// body: available
// range: 0x473418-0x473521 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00473418(int param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  char cVar2;
  undefined4 uVar3;
  
  FUN_00459680(param_1,param_2,param_3);
  if ((char)param_3 == '\0') {
    cVar2 = FUN_00404544(param_2,PTR_PTR_00465dd0);
    if (cVar2 == '\0') {
      if (((((*(byte *)(param_1 + 0x1c) & 1) == 0) && (*(int *)(param_1 + 0x248) == 0)) &&
          (param_1 == *(int *)(param_2 + 4))) &&
         (cVar2 = FUN_00404544(param_2,PTR_PTR_00469508), cVar2 != '\0')) {
        FUN_00474a8c(param_1,param_2);
      }
    }
    else {
      if (*(int *)(param_1 + 0x2f0) == 0) {
        uVar3 = FUN_0040437c(PTR_PTR_004260e0,1);
        *(undefined4 *)(param_1 + 0x2f0) = uVar3;
      }
      FUN_00428b94(*(undefined4 *)(param_1 + 0x2f0),param_2);
    }
  }
  else if ((char)param_3 == '\x01') {
    iVar1 = *(int *)(param_1 + 0x2f0);
    if ((iVar1 == 0) || (cVar2 = FUN_00404544(param_2,PTR_PTR_00465dd0), cVar2 == '\0')) {
      if (param_2 == *(int *)(param_1 + 0x248)) {
        FUN_00474a8c(param_1,0);
      }
      if (param_2 == *(int *)(param_1 + 600)) {
        FUN_00474a64(param_1,0);
      }
      if (param_2 == *(int *)(param_1 + 0x260)) {
        FUN_00474a40(param_1,0);
      }
    }
    else {
      FUN_00428f1c(iVar1,param_2);
    }
  }
  if (*(int *)(param_1 + 0x250) != 0) {
    (**(code **)(**(int **)(param_1 + 0x250) + 0x10))(*(int **)(param_1 + 0x250),param_2,param_3);
  }
  return;
}

