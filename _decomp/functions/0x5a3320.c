// rea decompile_all
// name: FUN_005a3320
// address: 0x5a3320
// body: available
// range: 0x5a3320-0x5a33ff inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a333c (push 0x5a3422 followed by fs-segment stack chaining); handler 0x5a3422 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a3375 (push 0x5a3400 followed by fs-segment stack chaining); handler 0x5a3400 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005a3320(undefined4 param_1)

{
  undefined1 *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_14;
  undefined4 local_10;
  int *local_c;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = 0;
  local_10 = 0;
  puStack_1c = &LAB_005a3422;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  local_c = DAT_0077f7e0;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = param_1;
  if (DAT_0077f7e0 == (int *)0x0) {
    puStack_24 = (undefined1 *)0x5a335e;
    FUN_00594e4c(PTR_PTR_005a2704,1,s_GStackCriticalSection_is_nil_in_T_005a3438);
    puStack_24 = (undefined1 *)0x5a3363;
    FUN_00404c50();
    puVar1 = puStack_18;
  }
  puStack_18 = puVar1;
  puStack_24 = (undefined1 *)0x5a336a;
  (**(code **)*local_c)();
  puStack_28 = &LAB_005a3400;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  if (DAT_0077f7dc == 0) {
    puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
    if (DAT_0077f7d0 != 0) {
      puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
      FUN_004077e0(PTR_PTR_00786f08,&local_10);
      FUN_00594e4c(PTR_PTR_005a2704,1,local_10);
      FUN_00404c50();
    }
    if (DAT_0077f7d8 == 0) {
      FUN_004077e0(PTR_PTR_007869cc,&local_14);
      FUN_00594e4c(PTR_PTR_005a2704,1,local_14);
      FUN_00404c50();
    }
    DAT_0077f7d0 = (**(code **)(DAT_0077f7d8 + 0x14))(DAT_0077f7d8,1);
  }
  puVar1 = puStack_24;
  DAT_0077f7dc = DAT_0077f7dc + 1;
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_005a3407;
  puStack_28 = (undefined1 *)0x5a33ff;
  (**(code **)(*local_c + 4))(local_c,*local_c,puVar1);
  return;
}

