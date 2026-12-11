// rea decompile_all
// name: FUN_00427ffc
// address: 0x427ffc
// body: available
// range: 0x427ffc-0x428060 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x428017 (push 0x428061 followed by fs-segment stack chaining); handler 0x428061 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00427ffc(undefined *param_1)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_14;
  undefined1 *puStack_10;
  undefined4 uStack_c;
  
  uStack_c = (undefined1 *)0x42800c;
  FUN_00427c18(DAT_0078ac10);
  puStack_10 = &LAB_00428061;
  uStack_14 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_14;
  uStack_c = (undefined1 *)((int)register0x00000010 + -4);
  while( true ) {
    cVar2 = FUN_00427c3c(DAT_0078ac10,param_1);
    if (cVar2 != '\0') break;
    FUN_00427c24(DAT_0078ac10,param_1);
    if (param_1 == PTR_PTR_004261f0) break;
    param_1 = (undefined *)FUN_00404338(param_1);
  }
  puVar1 = uStack_c;
  *in_FS_OFFSET = uStack_14;
  uStack_c = &LAB_00428068;
  puStack_10 = (undefined1 *)0x428060;
  FUN_00427cd0(DAT_0078ac10,uStack_14,puVar1);
  return;
}

