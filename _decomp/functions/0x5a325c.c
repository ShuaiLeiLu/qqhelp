// rea decompile_all
// name: FUN_005a325c
// address: 0x5a325c
// body: available
// range: 0x5a325c-0x5a32d5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a329b (push 0x5a32d6 followed by fs-segment stack chaining); handler 0x5a32d6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005a325c(undefined4 param_1)

{
  undefined1 *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  int *local_c;
  undefined4 local_8;
  
  local_c = DAT_0077f7e0;
  local_8 = param_1;
  if (DAT_0077f7e0 == (int *)0x0) {
    puStack_10 = (undefined1 *)0x5a3284;
    FUN_00594e4c(PTR_PTR_005a2704,1,s_GStackCriticalSection_is_nil_in_T_005a32ec);
    puStack_10 = (undefined1 *)0x5a3289;
    FUN_00404c50();
  }
  puStack_10 = (undefined1 *)0x5a3290;
  (**(code **)*local_c)();
  puStack_14 = &LAB_005a32d6;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  if ((DAT_0077f7dc != 0) &&
     (DAT_0077f7dc = DAT_0077f7dc + -1, puStack_10 = (undefined1 *)((int)register0x00000010 + -4),
     DAT_0077f7dc == 0)) {
    puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_00414340(&DAT_0077f7d0);
  }
  puVar1 = puStack_10;
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_005a32dd;
  puStack_14 = (undefined1 *)0x5a32d5;
  (**(code **)(*local_c + 4))(local_c,*local_c,puVar1);
  return;
}

