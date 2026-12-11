// rea decompile_all
// name: FUN_0047f5f0
// address: 0x47f5f0
// body: available
// range: 0x47f5f0-0x47f6a5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x47f61b (push 0x47f6a6 followed by fs-segment stack chaining); handler 0x47f6a6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047f5f0(undefined4 *param_1)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_128;
  undefined1 *puStack_124;
  undefined1 *puStack_120;
  undefined4 local_118;
  undefined4 local_114;
  undefined4 local_110;
  CHAR local_10a [262];
  
  puStack_120 = local_10a + 0x106;
  local_114 = 0;
  local_118 = 0;
  local_110 = 0;
  puStack_124 = &LAB_0047f6a6;
  uStack_128 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_128;
  GetTempPathA(0x104,local_10a);
  FUN_0040dfc4(local_10a,&local_110);
  FUN_00413224(local_110,param_1);
  cVar2 = FUN_0047f6b4(*param_1);
  if (cVar2 == '\0') {
    FUN_0047afb4(*(undefined4 *)PTR_DAT_007870d0,&local_118);
    FUN_0040dac8(local_118,&local_114);
    FUN_00413224(local_114,param_1);
  }
  puVar1 = puStack_120;
  *in_FS_OFFSET = uStack_128;
  puStack_120 = &LAB_0047f6ad;
  puStack_124 = (undefined1 *)0x47f6a5;
  FUN_00405300(&local_118,3,puVar1);
  return;
}

