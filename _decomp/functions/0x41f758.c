// rea decompile_all
// name: FUN_0041f758
// address: 0x41f758
// body: available
// range: 0x41f758-0x41f7c1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x41f778 (push 0x41f7c2 followed by fs-segment stack chaining); handler 0x41f7c2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0041f758(undefined4 param_1,undefined4 param_2)

{
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined1 *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStackY_28;
  undefined1 *puStackY_24;
  _union_2683 local_14;
  
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  puStackY_24 = (undefined1 *)0x41f76d;
  VariantInit((VARIANTARG *)&local_14.n2);
  puStackY_24 = &LAB_0041f7c2;
  uStackY_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStackY_28;
  FUN_0041b874(&local_14,param_2);
  (*DAT_0078abc8)(&local_14);
  if (local_14.n2.vt != 0xd) {
    FUN_0041abfc(CONCAT22(extraout_var,0x101),CONCAT22(extraout_var_00,0xd));
  }
  FUN_00407318(param_1,local_14._8_4_);
  *in_FS_OFFSET = uStackY_28;
  puStackY_24 = (undefined1 *)0x41f7c1;
  FUN_0041b434(&local_14,uStackY_28,puVar1);
  return;
}

