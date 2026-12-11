// rea decompile_all
// name: FUN_0056d5dc
// address: 0x56d5dc
// body: available
// range: 0x56d5dc-0x56d6bb inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_0056d5dc(int param_1)

{
  undefined4 uVar1;
  char cVar2;
  HWND pHVar3;
  HWND pHVar4;
  int iVar5;
  uint uVar6;
  bool bVar7;
  
  uVar6 = 0;
  if ((((param_1 != 0) && (*(int *)(param_1 + 0x44) != 0)) &&
      ((*(byte *)(*(int *)(param_1 + 0x44) + 0x1c) & 8) == 0)) &&
     ((cVar2 = (**(code **)(**(int **)(param_1 + 0x44) + 0x50))(), cVar2 != '\0' &&
      ((*(byte *)(*(int *)(param_1 + 0x44) + 0x1c) & 0x10) == 0)))) {
    if (*(char *)(param_1 + 0x54) == '\0') {
      uVar1 = *(undefined4 *)(param_1 + 0x44);
      cVar2 = FUN_00404544(uVar1,PTR_LAB_00455f20);
      if ((cVar2 != '\0') && (cVar2 = FUN_00460e20(uVar1), cVar2 != '\0')) {
        pHVar3 = (HWND)FUN_00460b1c(*(undefined4 *)(param_1 + 0x44));
        pHVar4 = GetFocus();
        if (pHVar3 == pHVar4) {
          uVar6 = FUN_00404544(*(undefined4 *)(param_1 + 0x44),PTR_LAB_004503a8);
          return uVar6 ^ 1;
        }
      }
      if (*(char *)(param_1 + 0x55) != '\0') {
        iVar5 = FUN_0056d940(param_1);
        if (iVar5 != 0) {
          iVar5 = FUN_0056d940(param_1);
          cVar2 = FUN_00569920(*(undefined4 *)(iVar5 + 0xc4),1);
          if (cVar2 != '\0') {
            return 0;
          }
        }
        uVar6 = *(uint *)(param_1 + 0x50);
        bVar7 = uVar6 < 0xff;
        if (uVar6 < 0x100) {
          bVar7 = ((byte)PTR_DAT_007869f8[(int)uVar6 >> 3] >> (uVar6 & 7) & 1) != 0;
        }
        uVar6 = (uint)(bVar7 ^ 1);
      }
    }
    else {
      uVar6 = 1;
    }
  }
  return uVar6;
}

