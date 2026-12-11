// rea decompile_all
// name: FUN_004f0eac
// address: 0x4f0eac
// body: available
// range: 0x4f0eac-0x4f0fc4 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004f0eac(int param_1)

{
  undefined4 uVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined4 uVar8;
  undefined1 auStack_3c [8];
  undefined1 auStack_34 [36];
  
  iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
  if (iVar3 != 0) {
    cVar2 = FUN_00404544(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x44),PTR_LAB_00489f98);
    if (cVar2 != '\0') {
      iVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
      iVar3 = *(int *)(*(int *)(param_1 + 0x6c) + 0x44);
      if (*(char *)(iVar3 + 0x215) != '\0') {
        cVar2 = FUN_005606c0(iVar4,*(undefined4 *)(iVar4 + 0x7a5c));
        if (cVar2 != '\0') {
          iVar5 = (**(code **)(**(int **)(*(int *)(param_1 + 0x6c) + 0x4c) + 0x20))();
          iVar6 = FUN_004b5f78(*(int *)(iVar4 + 0x788c) + *(int *)(iVar4 + 0x7a5c) * 0x38);
          iVar7 = (iVar5 - iVar6) - *(int *)(iVar3 + 0x16c);
          iVar5 = (**(code **)(**(int **)(*(int *)(param_1 + 0x6c) + 0x4c) + 0x2c))();
          iVar6 = FUN_004b5f40(*(int *)(iVar4 + 0x788c) + *(int *)(iVar4 + 0x7a5c) * 0x38);
          FUN_00407b80((iVar5 - iVar6) - *(int *)(iVar3 + 0x16c),iVar7,auStack_3c);
          uVar8 = 1;
          iVar3 = *(int *)(iVar4 + 0x788c) + *(int *)(iVar4 + 0x7a5c) * 0x38;
          uVar1 = *(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c);
          FUN_0055af0c(uVar1,0,0,auStack_34);
          FUN_00525ecc(uVar1,auStack_3c,0,auStack_34,iVar3,uVar8);
        }
      }
    }
  }
  return;
}

