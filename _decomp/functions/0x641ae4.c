// rea decompile_all
// name: FUN_00641ae4
// address: 0x641ae4
// body: available
// range: 0x641ae4-0x641ba6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x641b4d (push 0x641ba7 followed by fs-segment stack chaining); handler 0x641ba7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00641ae4(int *param_1)

{
  bool bVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  
  puStack_10 = (undefined1 *)0x641af4;
  FUN_0064259c(param_1);
  puStack_10 = (undefined1 *)0x641aff;
  (**(code **)(*param_1 + 0xfc))();
  bVar1 = false;
  if ((char)param_1[0x22] == '\0') {
    puStack_10 = (undefined1 *)0x641b42;
    (**(code **)(*param_1 + 0x90))();
  }
  else {
    if ((char)param_1[0x28] == '\0') {
      puStack_10 = (undefined1 *)0x641b26;
      (**(code **)(*param_1 + 0x178))(param_1,0);
      puStack_10 = (undefined1 *)0x641b33;
      (**(code **)(*param_1 + 0x178))(param_1,1);
    }
    bVar1 = true;
  }
  puStack_14 = &LAB_00641ba7;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(*param_1 + 0x1c8))();
  if (!bVar1) {
    (**(code **)(*param_1 + 0x140))();
    (**(code **)(*param_1 + 0x13c))();
  }
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_00641bae;
  *(undefined1 *)(param_1 + 0x28) = 1;
  puStack_14 = (undefined1 *)0x641b9b;
  (**(code **)(*param_1 + 0xac))(param_1,2,0);
  puStack_14 = (undefined1 *)0x641ba6;
  (**(code **)(*param_1 + 0xd8))();
  return;
}

