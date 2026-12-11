// rea decompile_all
// name: FUN_0046aa2c
// address: 0x46aa2c
// body: available
// range: 0x46aa2c-0x46aaf9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0046aa2c(int *param_1)

{
  char cVar1;
  HMENU pHVar2;
  int iVar3;
  UINT UVar4;
  UINT uPosition;
  bool bVar5;
  UINT uFlags;
  
  if ((*(byte *)(param_1 + 7) & 8) != 0) {
    return;
  }
  if ((*(byte *)(param_1 + 7) & 2) != 0) {
    *(undefined1 *)(param_1 + 0x1d) = 1;
    return;
  }
  if (param_1[0x1b] != 0) {
    FUN_0046aa2c();
    return;
  }
  pHVar2 = (HMENU)FUN_0046ab5c(param_1);
  iVar3 = GetMenuItemCount(pHVar2);
  bVar5 = iVar3 == 0;
  for (; 0 < iVar3; iVar3 = iVar3 + -1) {
    uFlags = 0x400;
    uPosition = iVar3 - 1;
    UVar4 = uPosition;
    pHVar2 = (HMENU)FUN_0046ab5c(param_1);
    UVar4 = GetMenuState(pHVar2,UVar4,uFlags);
    if ((UVar4 & 4) == 0) {
      UVar4 = 0x400;
      pHVar2 = (HMENU)FUN_0046ab5c(param_1);
      RemoveMenu(pHVar2,uPosition,UVar4);
      bVar5 = true;
    }
  }
  if (!bVar5) {
    return;
  }
  if ((param_1[0x19] == 0) && (cVar1 = FUN_00404544(param_1[0x1c],PTR_PTR_00469508), cVar1 != '\0'))
  {
    pHVar2 = (HMENU)FUN_0046ab5c(param_1);
    iVar3 = GetMenuItemCount(pHVar2);
    if (iVar3 == 0) {
      DestroyMenu((HMENU)param_1[0xd]);
      param_1[0xd] = 0;
      goto LAB_0046aaec;
    }
  }
  FUN_0046a8ec(param_1);
LAB_0046aaec:
  (**(code **)(*param_1 + 0x3c))(param_1,0);
  return;
}

