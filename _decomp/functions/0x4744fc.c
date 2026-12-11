// rea decompile_all
// name: FUN_004744fc
// address: 0x4744fc
// body: available
// range: 0x4744fc-0x474590 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004744fc(undefined4 param_1,undefined4 param_2,uint param_3)

{
  char cVar1;
  HWND pHVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  uint dwNewLong;
  uint local_10;
  
  local_10 = param_3;
  FUN_00472de4(param_1);
  cVar1 = FUN_00460e20(param_1);
  if (cVar1 != '\0') {
    iVar5 = -0x14;
    pHVar2 = (HWND)FUN_00460b1c(param_1);
    local_10 = GetWindowLongA(pHVar2,iVar5);
    local_10 = local_10 & 0xffff8fff;
    FUN_0045d908(param_1,&local_10);
    iVar5 = -0x14;
    dwNewLong = local_10;
    pHVar2 = (HWND)FUN_00460b1c(param_1);
    SetWindowLongA(pHVar2,iVar5,dwNewLong);
  }
  iVar5 = FUN_004328ec(param_1);
  if (-1 < iVar5 + -1) {
    iVar4 = 0;
    do {
      uVar3 = FUN_004328c0(param_1,iVar4);
      cVar1 = FUN_00404544(uVar3,PTR_PTR_00469414);
      if (cVar1 != '\0') {
        FUN_004328c0(param_1,iVar4);
        FUN_0046e714();
      }
      iVar4 = iVar4 + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  return;
}

