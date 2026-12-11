// rea decompile_all
// name: FUN_004a5b58
// address: 0x4a5b58
// body: available
// range: 0x4a5b58-0x4a5bd9 inclusive
// range: 0x4a5bfe-0x4a5c06 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4a5b7b (push 0x4a5bda followed by fs-segment stack chaining); handler 0x4a5bda lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a5b58(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5)

{
  int iVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1020;
  undefined1 *puStack_101c;
  undefined1 *puStack_1018;
  undefined1 local_1008 [4];
  undefined4 uStack_1004;
  undefined4 local_8;
  
  puStack_1018 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (int *)0x0;
  puStack_101c = &LAB_004a5bda;
  uStack_1020 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1020;
  uStack_1004 = param_1;
  local_8 = (int *)FUN_0049cda8(PTR_PTR_0049c834,1,param_4);
  do {
    iVar1 = (**(code **)(*local_8 + 0xc))(local_8,local_1008,0xfff);
    FUN_0042bd2c(param_5,local_1008,iVar1);
  } while (iVar1 != 0);
  FUN_0042bae8(param_5);
  FUN_004043ac(local_8);
  *in_FS_OFFSET = uStack_1020;
  return;
}

