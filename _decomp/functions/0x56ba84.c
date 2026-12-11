// rea decompile_all
// name: FUN_0056ba84
// address: 0x56ba84
// body: available
// range: 0x56ba84-0x56bc81 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0056ba84(int param_1)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  
  uVar4 = 0;
  iVar2 = FUN_0056d940(param_1);
  if ((iVar2 == 0) || (*(int *)(param_1 + 0x34) < 0)) {
    return 1;
  }
  iVar2 = FUN_0056d940(param_1);
  iVar2 = *(int *)(iVar2 + 0x7894) + *(int *)(param_1 + 0x34) * 300;
  cVar1 = FUN_00404544(*(undefined4 *)(param_1 + 0x44),PTR_LAB_00455f20);
  if (((cVar1 != '\0') ||
      (cVar1 = FUN_00404544(*(undefined4 *)(param_1 + 0x48),PTR_PTR_0052e690), cVar1 != '\0')) &&
     (iVar3 = FUN_0056d940(param_1), *(char *)(*(int *)(iVar3 + 0x80) + 7) != '\0')) {
    return 0;
  }
  if ((-1 < *(int *)(param_1 + 0x30)) &&
     (iVar3 = FUN_0056d940(param_1),
     (*(ushort *)(*(int *)(iVar3 + 0x788c) + 0x22 + *(int *)(param_1 + 0x30) * 0x38) & 4) == 4)) {
    return 0;
  }
  if (*(int *)(iVar2 + 0x40) == 100) {
    iVar2 = FUN_0056d940(param_1);
    if (-1 < *(int *)(*(int *)(iVar2 + 0x7894) + 0x9c + *(int *)(param_1 + 0x34) * 300)) {
      iVar2 = FUN_0056d940(param_1);
      iVar2 = *(int *)(*(int *)(iVar2 + 0x7894) + 0x9c + *(int *)(param_1 + 0x34) * 300);
      iVar3 = FUN_0056d940(param_1);
      if (PTR_DAT_00786700[*(short *)(*(int *)(iVar3 + 0x788c) + 0x22 + iVar2 * 0x38)] == '\n') {
        return 0;
      }
    }
    iVar2 = *(int *)(param_1 + 0x44);
    if ((iVar2 != 0) && (*(int *)(iVar2 + 0x30) != 0)) {
      cVar1 = FUN_00460e20(*(undefined4 *)(iVar2 + 0x30));
      if (cVar1 == '\0') {
        uVar4 = 2;
      }
      else {
        iVar2 = FUN_0051ca00(*(undefined4 *)(*(int *)(param_1 + 0x44) + 0x30),7,0);
        if (iVar2 == 1) {
          uVar4 = FUN_0051ca00(*(undefined4 *)(*(int *)(param_1 + 0x44) + 0x30),0x24,0);
        }
        else {
          uVar4 = 1;
        }
      }
    }
  }
  else if (((*(int *)(iVar2 + 0x40) == 0) &&
           (iVar3 = FUN_0056d940(param_1),
           *(int *)(*(int *)(iVar3 + 0x7894) + 0x30 + *(int *)(param_1 + 0x34) * 300) == 0)) &&
          (iVar3 = FUN_0056d940(param_1),
          *(int *)(*(int *)(iVar3 + 0x7894) + 0x24 + *(int *)(param_1 + 0x34) * 300) == 0)) {
    iVar3 = *(int *)(param_1 + 0x48);
    cVar1 = FUN_00404544(iVar3,PTR_PTR_0052e690);
    if (((((cVar1 == '\0') || (*(short *)(*(int *)(iVar3 + 0x264) + 0x2ba) == 0)) &&
         (*(int *)(iVar2 + 0x8c) < 0)) &&
        ((*(int *)(iVar2 + 0x90) < 0 && (*(int *)(iVar2 + 0x94) < 0)))) &&
       (*(int *)(iVar2 + 0x98) < 0)) {
      uVar4 = 1;
    }
  }
  return uVar4;
}

