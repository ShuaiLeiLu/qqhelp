// rea decompile_all
// name: FUN_00420d70
// address: 0x420d70
// body: available
// range: 0x420d70-0x420e06 inclusive
// range: 0x420e0e-0x420e32 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x420d93 (push 0x420e33 followed by fs-segment stack chaining); handler 0x420e33 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x420dcb (push 0x420e07 followed by fs-segment stack chaining); handler 0x420e07 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00420d70(short *param_1,short *param_2,undefined4 param_3)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStackY_4c;
  undefined1 *puStackY_48;
  undefined1 *puVar1;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puVar2;
  VARIANTARG local_25;
  VARIANTARG local_15;
  undefined1 local_5;
  
  puVar2 = (undefined1 *)((int)register0x00000010 + -4);
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_3c = (undefined1 *)0x420d88;
  VariantInit(&local_15);
  puStack_3c = &LAB_00420e33;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  FUN_0041b874(&local_15,param_1);
  if (*param_1 == 0x101) {
    (*DAT_0078abc8)(&local_15);
  }
  if (*param_2 == 0x101) {
    puStackY_48 = (undefined1 *)0x420dc0;
    VariantInit(&local_25);
    puStackY_48 = &LAB_00420e07;
    uStackY_4c = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStackY_4c;
    FUN_0041b874(&local_25,param_2);
    (*DAT_0078abc8)(&local_25);
    local_5 = FUN_00421624(&local_15,&local_25,param_3);
    *in_FS_OFFSET = uStackY_4c;
    puStackY_48 = (undefined1 *)0x420e06;
    FUN_0041b434(&local_25,uStackY_4c,puVar1);
    return;
  }
  local_5 = FUN_00421624(&local_15,param_2,param_3);
  *in_FS_OFFSET = uStack_40;
  puStack_3c = (undefined1 *)0x420e32;
  FUN_0041b434(&local_15,uStack_40,puVar2);
  return;
}

