// rea decompile_all
// name: FUN_00599008
// address: 0x599008
// body: available
// range: 0x599008-0x599078 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x599036 (push 0x599079 followed by fs-segment stack chaining); handler 0x599079 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00599008(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_dc;
  undefined1 *puStack_d8;
  undefined1 *puStack_d4;
  undefined1 local_c4 [192];
  
  puStack_d4 = (undefined1 *)0x59902b;
  FUN_00405e38(local_c4,PTR_DAT_0040c508);
  puStack_d8 = &LAB_00599079;
  uStack_dc = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_dc;
  puStack_d4 = local_c4 + 0xc0;
  FUN_00598bc0(local_c4);
  FUN_0040e88c(param_1,param_2,param_3,param_4,local_c4);
  puVar1 = puStack_d4;
  *in_FS_OFFSET = uStack_dc;
  puStack_d4 = &LAB_00599080;
  puStack_d8 = (undefined1 *)0x599078;
  FUN_00405f08(local_c4,PTR_DAT_0040c508,puVar1);
  return;
}

