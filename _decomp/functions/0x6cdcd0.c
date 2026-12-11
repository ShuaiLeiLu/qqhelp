// rea decompile_all
// name: FUN_006cdcd0
// address: 0x6cdcd0
// body: available
// range: 0x6cdcd0-0x6cddb8 inclusive
// range: 0x6cddc3-0x6cdddd inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6cdce9 (push 0x6cddde followed by fs-segment stack chaining); handler 0x6cddde lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6cdcf7 (push 0x6cddb9 followed by fs-segment stack chaining); handler 0x6cddb9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_006cdcd0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  puStack_20 = &LAB_006cddde;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  puStack_2c = &LAB_006cddb9;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  if ((double)CONCAT44(param_5,param_4) == (double)_DAT_006cddf0) {
    if (_DAT_0078da40 == (double)_DAT_006cddf0) {
      puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
      puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
      FUN_006e7914(PTR_DAT_006cc700);
      iVar2 = FUN_006cc9f0(PTR_DAT_006cc700);
    }
    else {
      puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
      puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
      FUN_006cee98(param_1);
      iVar2 = FUN_006cc9f0(PTR_DAT_006cc700);
    }
  }
  else {
    iVar2 = FUN_006cc9f0(PTR_DAT_006cc700,param_2,param_3,param_4,param_5);
  }
  FUN_00405374(&local_8,DAT_0078daa4);
  FUN_0040583c(&local_8,1,iVar2 % 10);
  FUN_0040d0a8(iVar2,&local_c);
  FUN_004055e8(&local_8,local_c,local_8);
  FUN_005841d4(local_8,param_2);
  puVar1 = puStack_1c;
  *in_FS_OFFSET = uStack_30;
  *in_FS_OFFSET = local_24;
  puStack_1c = &LAB_006cdde5;
  puStack_20 = (undefined1 *)0x6cdddd;
  FUN_00405300(&local_c,2,puVar1);
  return;
}

