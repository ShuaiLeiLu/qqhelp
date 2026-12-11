// rea decompile_all
// name: FUN_00429490
// address: 0x429490
// body: available
// range: 0x429490-0x429545 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4294af (push 0x429546 followed by fs-segment stack chaining); handler 0x429546 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00429490(undefined4 *param_1,undefined4 *param_2)

{
  undefined1 *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar2;
  undefined1 *puStack_12c;
  undefined1 *puStack_128;
  undefined1 *puStack_124;
  undefined4 local_118;
  undefined1 local_114;
  undefined1 *local_110;
  undefined1 local_10c;
  undefined1 local_108 [256];
  undefined4 local_8;
  
  puStack_124 = local_108 + 0x104;
  local_8 = 0;
  puStack_128 = &LAB_00429546;
  puStack_12c = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_12c;
  if (param_2 == (undefined4 *)0x0) {
    FUN_00405374(&local_8,&DAT_0042955c);
  }
  else {
    puStack_124 = local_108 + 0x104;
    FUN_004042fc(*param_2,local_108);
    FUN_00405540(&local_8,local_108);
  }
  local_118 = local_8;
  local_114 = 0xb;
  FUN_004042fc(*param_1,local_108);
  local_110 = local_108;
  local_10c = 4;
  uVar2 = 1;
  FUN_004125d8(PTR_DAT_0040c0b4,1,PTR_PTR_00786cfc,1,&local_118);
  FUN_00404c50();
  puVar1 = puStack_12c;
  *in_FS_OFFSET = uVar2;
  puStack_12c = &LAB_0042954d;
  FUN_004052dc(&local_8,uVar2,puVar1);
  return;
}

