// rea decompile_all
// name: FUN_0043a6d8
// address: 0x43a6d8
// body: available
// range: 0x43a6d8-0x43a76b inclusive
// range: 0x43a773-0x43a776 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x43a700 (push 0x43a76c followed by fs-segment stack chaining); handler 0x43a76c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0043a6d8(int param_1)

{
  HDC hdc;
  undefined1 *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  
  if (*(int *)(param_1 + 4) == 0) {
    return;
  }
  puStack_10 = (undefined1 *)0x43a6f5;
  FUN_004369bc(param_1);
  puStack_14 = &LAB_0043a76c;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  if (*(HGDIOBJ *)(param_1 + 0x5c) != (HGDIOBJ)0x0) {
    puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
    SelectObject(*(HDC *)(param_1 + 4),*(HGDIOBJ *)(param_1 + 0x5c));
  }
  if (*(HPALETTE *)(param_1 + 0x60) != (HPALETTE)0x0) {
    SelectPalette(*(HDC *)(param_1 + 4),*(HPALETTE *)(param_1 + 0x60),-1);
  }
  hdc = *(HDC *)(param_1 + 4);
  FUN_00436f50(param_1,0);
  DeleteDC(hdc);
  FUN_00429240(DAT_007768d0,param_1);
  puVar1 = puStack_10;
  *in_FS_OFFSET = uStack_18;
  puStack_10 = (undefined1 *)0x43a773;
  puStack_14 = (undefined1 *)0x43a76b;
  FUN_00436da4(param_1,uStack_18,puVar1);
  return;
}

