// rea decompile_all
// name: FUN_004eaa88
// address: 0x4eaa88
// body: available
// range: 0x4eaa88-0x4eab3a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_004eaa88(int param_1)

{
  int iVar1;
  char cVar2;
  BOOL BVar3;
  HWND pHVar4;
  uint uVar5;
  undefined4 uVar6;
  
  cVar2 = FUN_004e6d18(param_1);
  if (cVar2 == '\0') {
    BVar3 = IsWindowEnabled(*(HWND *)(param_1 + 0x54));
    if (BVar3 == 0) {
      uVar6 = 0;
    }
    else {
      pHVar4 = GetFocus();
      if ((pHVar4 == *(HWND *)(param_1 + 0x54)) ||
         (*(HWND *)(param_1 + 0x54) == *(HWND *)(*(int *)PTR_DAT_00786e3c + 0x70))) {
        uVar6 = 1;
      }
      else {
        iVar1 = *(int *)(*(int *)(param_1 + 0x6c) + 0x44);
        if (((iVar1 != 0) && (cVar2 = FUN_00404544(iVar1,PTR_LAB_00483a14), cVar2 != '\0')) &&
           (*(char *)(iVar1 + 0x210) != '\0')) {
          pHVar4 = GetFocus();
          if (pHVar4 == (HWND)0x0) {
            return 3;
          }
          uVar5 = GetWindowLongA(pHVar4,-0x10);
          if ((uVar5 & 8) == 8) {
            return 0;
          }
          return 3;
        }
        uVar6 = 0;
      }
    }
  }
  else {
    uVar6 = 2;
    FUN_004c1df8(*(int *)(param_1 + 0x6c) + 0x24);
    FUN_004c1ec0(0);
  }
  return uVar6;
}

