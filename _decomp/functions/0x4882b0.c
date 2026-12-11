// rea decompile_all
// name: FUN_004882b0
// address: 0x4882b0
// body: available
// range: 0x4882b0-0x4883c8 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004882b0(int param_1,int param_2,undefined4 param_3)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  
  FUN_00429eb0(param_1,param_2,param_3,param_3);
  iVar5 = *(int *)(param_1 + 0x28);
  if ((((iVar5 != 0) && (param_2 != 0)) && (*(char *)(iVar5 + 0xa0) != '\0')) &&
     ((*(char *)(iVar5 + 0xb0) == '\0' &&
      (iVar5 = *(int *)(*(int *)(iVar5 + 0x50) + 8), -1 < iVar5 + -1)))) {
    iVar6 = 0;
    do {
      iVar2 = FUN_00428d5c(*(undefined4 *)(*(int *)(param_1 + 0x28) + 0x50),iVar6);
      cVar1 = FUN_00404544(*(undefined4 *)(iVar2 + 0x20),PTR_PTR_0048ed58);
      if (cVar1 == '\0') {
        cVar1 = FUN_00404544(*(undefined4 *)(iVar2 + 0x20),PTR_PTR_0048d6f0);
        if (cVar1 != '\0') {
          uVar3 = FUN_00429868(param_2);
          uVar3 = FUN_00496590(*(undefined4 *)(*(int *)(iVar2 + 0x20) + 0x22c),uVar3);
          FUN_00495f98(uVar3,*(undefined4 *)(param_2 + 0x10));
          FUN_00496150(uVar3,0,*(undefined4 *)(param_2 + 0x18));
          FUN_00496048(uVar3,*(undefined4 *)(param_2 + 0x14));
        }
      }
      else {
        iVar2 = FUN_00404568(*(undefined4 *)(iVar2 + 0x20),PTR_PTR_0048ed58);
        uVar3 = FUN_00429868(param_2);
        piVar4 = (int *)FUN_00487bb0(*(undefined4 *)(iVar2 + 0x28c),uVar3);
        (**(code **)(*piVar4 + 0x20))(piVar4,*(undefined4 *)(param_2 + 0x10));
        (**(code **)(*piVar4 + 0x28))(piVar4,*(undefined4 *)(param_2 + 0x18));
        (**(code **)(*piVar4 + 0x24))(piVar4,*(undefined4 *)(param_2 + 0x14));
      }
      iVar6 = iVar6 + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  return;
}

