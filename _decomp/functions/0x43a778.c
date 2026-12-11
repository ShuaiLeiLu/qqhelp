// rea decompile_all
// name: FUN_0043a778
// address: 0x43a778
// body: available
// range: 0x43a778-0x43a856 inclusive
// range: 0x43a85e-0x43a862 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x43a7a1 (push 0x43a857 followed by fs-segment stack chaining); handler 0x43a857 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0043a778(int param_1)

{
  undefined1 *puVar1;
  HDC hdc;
  HGDIOBJ pvVar2;
  HPALETTE pHVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  
  if (*(int *)(param_1 + 0x58) == 0) {
    return;
  }
  puStack_14 = (undefined1 *)0x43a796;
  FUN_004369bc(param_1);
  puStack_18 = &LAB_0043a857;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_0043bb88(*(undefined4 *)(param_1 + 0x58));
  FUN_0043a5f4(*(undefined4 *)(*(int *)(*(int *)(param_1 + 0x58) + 0x28) + 8));
  FUN_0043bc88(*(undefined4 *)(param_1 + 0x58));
  hdc = CreateCompatibleDC((HDC)0x0);
  pvVar2 = *(HGDIOBJ *)(*(int *)(*(int *)(param_1 + 0x58) + 0x28) + 8);
  if (pvVar2 == (HGDIOBJ)0x0) {
    *(undefined4 *)(param_1 + 0x5c) = 0;
  }
  else {
    pvVar2 = SelectObject(hdc,pvVar2);
    *(HGDIOBJ *)(param_1 + 0x5c) = pvVar2;
  }
  pHVar3 = *(HPALETTE *)(*(int *)(*(int *)(param_1 + 0x58) + 0x28) + 0x10);
  if (pHVar3 == (HPALETTE)0x0) {
    *(undefined4 *)(param_1 + 0x60) = 0;
  }
  else {
    pHVar3 = SelectPalette(hdc,pHVar3,-1);
    *(HPALETTE *)(param_1 + 0x60) = pHVar3;
    RealizePalette(hdc);
  }
  FUN_00436f50(param_1,hdc);
  FUN_004291a4(DAT_007768d0,param_1);
  puVar1 = puStack_14;
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = (undefined1 *)0x43a85e;
  puStack_18 = (undefined1 *)0x43a856;
  FUN_00436da4(param_1,uStack_1c,puVar1);
  return;
}

