// rea decompile_all
// name: FUN_00764044
// address: 0x764044
// body: available
// range: 0x764044-0x7640c1 inclusive
// range: 0x7640cc-0x7640e6 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x764067 (push 0x7640e7 followed by fs-segment stack chaining); handler 0x7640e7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x764075 (push 0x7640c2 followed by fs-segment stack chaining); handler 0x7640c2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00764044(undefined4 param_1,undefined4 *param_2,int param_3)

{
  undefined4 uVar1;
  undefined1 *puVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_130;
  undefined1 *puStack_12c;
  undefined1 *puStack_128;
  undefined4 uStack_124;
  undefined1 *puStack_120;
  undefined1 *puStack_11c;
  undefined1 local_10c [256];
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_11c = local_10c + 0x108;
  puStack_128 = local_10c + 0x108;
  local_8 = 0;
  local_c = 0;
  puStack_120 = &LAB_007640e7;
  uStack_124 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_124;
  puStack_12c = &LAB_007640c2;
  uStack_130 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_130;
  FUN_004042fc(*param_2,local_10c);
  FUN_00405540(&local_c,local_10c);
  uVar1 = *(undefined4 *)(param_3 + 4);
  FUN_0040565c(&local_8,3);
  FUN_006e9b58(PTR_DAT_006cc700,local_8);
  puVar2 = puStack_128;
  *in_FS_OFFSET = uVar1;
  *in_FS_OFFSET = uStack_130;
  puStack_128 = &LAB_007640ee;
  puStack_12c = (undefined1 *)0x7640e6;
  FUN_00405300(&local_c,2,puVar2);
  return;
}

