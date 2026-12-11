// rea decompile_all
// name: FUN_005a97b4
// address: 0x5a97b4
// body: available
// range: 0x5a97b4-0x5a9863 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a97e7 (push 0x5a9864 followed by fs-segment stack chaining); handler 0x5a9864 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005a97b4(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 *in_FS_OFFSET;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_14 = 0;
  local_10 = 0;
  puStack_20 = (undefined1 *)0x5a97d4;
  local_c = param_3;
  local_8 = param_2;
  FUN_00407374(param_2);
  puStack_20 = (undefined1 *)0x5a97dc;
  FUN_00407374(local_c);
  puStack_24 = &LAB_005a9864;
  puStack_28 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_28;
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00597ba0(local_8,*(undefined4 *)(param_1 + 0xcc),3,&local_10);
  FUN_00407318(&local_8,local_10);
  FUN_00597ba0(local_c,*(undefined4 *)(param_1 + 0xd0),1,&local_14);
  FUN_00407318(&local_c,local_14);
  FUN_005a5d6c(*(int *)(param_1 + 0x98),*(undefined4 *)(*(int *)(param_1 + 0x98) + 0x20),local_8,
               param_4,local_c);
  *in_FS_OFFSET = param_4;
  puStack_28 = &LAB_005a986b;
  FUN_00405f54(&local_14,PTR_DAT_00595348,4);
  return;
}

