// rea decompile_all
// name: FUN_004b4b4c
// address: 0x4b4b4c
// body: available
// range: 0x4b4b4c-0x4b4bb3 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4b4b69 (push 0x4b4bb4 followed by fs-segment stack chaining); handler 0x4b4bb4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004b4b4c(int param_1,int param_2)

{
  undefined1 *puVar1;
  int *in_FS_OFFSET;
  int iStack_1c;
  int iStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  undefined4 local_8;
  
  puStack_10 = (undefined1 *)0x4b4b5e;
  local_8 = param_2;
  FUN_00407374(param_2);
  puStack_14 = &LAB_004b4bb4;
  iStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_18;
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  if (*(int *)(param_1 + 0xc) != 0) {
    iStack_1c = 0x4b4b79;
    puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_004b4bd0(param_1);
  }
  if (local_8 != 0) {
    iStack_1c = param_1 + 0x10;
    FUN_004b37ac(local_8,&DAT_004b4bc0,*(undefined4 *)(param_1 + 0x14));
  }
  FUN_00407318(param_1 + 0xc,local_8);
  puVar1 = puStack_14;
  *in_FS_OFFSET = iStack_1c;
  puStack_14 = &LAB_004b4bbb;
  iStack_18 = 0x4b4bb3;
  FUN_00407300(&local_8,iStack_1c,puVar1);
  return;
}

