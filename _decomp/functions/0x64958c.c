// rea decompile_all
// name: FUN_0064958c
// address: 0x64958c
// body: available
// range: 0x64958c-0x64962f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6495ba (push 0x649630 followed by fs-segment stack chaining); handler 0x649630 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0064958c(int *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  char cVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  int *local_c;
  undefined4 local_8;
  
  local_18 = 0;
  local_14 = 0;
  puStack_20 = (undefined1 *)0x6495af;
  local_10 = param_2;
  local_c = param_1;
  local_8 = param_3;
  FUN_00405e18(&local_8);
  puStack_24 = &LAB_00649630;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  cVar1 = (**(code **)(*local_c + 0x38))();
  if (cVar1 == '\0') {
    FUN_006344ac(local_c);
  }
  if ((char)local_c[0x23] == '\0') {
    FUN_0064939c(&local_18);
    FUN_00407318(param_4,local_18,(int)register0x00000010 + -4);
  }
  else {
    FUN_00649444(&local_14);
    FUN_00407318(param_4,local_14,(int)register0x00000010 + -4);
  }
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_00649637;
  puStack_24 = (undefined1 *)0x649627;
  FUN_00405f54(&local_18,PTR_DAT_00643118,2);
  puStack_24 = (undefined1 *)0x64962f;
  FUN_004059e8(&local_8);
  return;
}

