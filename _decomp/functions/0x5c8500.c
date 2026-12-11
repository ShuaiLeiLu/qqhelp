// rea decompile_all
// name: FUN_005c8500
// address: 0x5c8500
// body: available
// range: 0x5c8500-0x5c8562 inclusive
// range: 0x5c856a-0x5c8574 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5c8523 (push 0x5c8563 followed by fs-segment stack chaining); handler 0x5c8563 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_005c8500(int param_1)

{
  undefined4 uVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined1 local_9;
  undefined4 local_8;
  
  if (*(int *)(param_1 + 0x44) == 0) {
    return 1;
  }
  uStack_10 = 0x5c8518;
  local_8 = param_1;
  FUN_00441760();
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  if (((*(char *)(local_8 + 0xd) == '\0') && ((*(byte *)(local_8 + 0x51) & 1) == 0)) &&
     (*(char *)(local_8 + 0xe) == '\0')) {
    local_9 = 0;
  }
  else {
    local_9 = 1;
  }
  *in_FS_OFFSET = uStack_18;
  uStack_10 = 0x5c856e;
  uStack_14 = 0x5c8562;
  uVar1 = FUN_00441768(*(undefined4 *)(local_8 + 0x44),uStack_18,(int)register0x00000010 + -4);
  return uVar1;
}

