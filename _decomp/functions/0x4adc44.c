// rea decompile_all
// name: FUN_004adc44
// address: 0x4adc44
// body: available
// range: 0x4adc44-0x4adcff inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4adc63 (push 0x4add00 followed by fs-segment stack chaining); handler 0x4add00 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004adc44(int param_1)

{
  undefined1 *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)0x4adc58;
  local_8 = param_1;
  FUN_004ae1dc(*(undefined4 *)(param_1 + 0x24));
  puStack_18 = &LAB_004add00;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  if (*(int *)(local_8 + 4) == 0) {
    puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_004aded8(local_8);
  }
  puVar1 = puStack_14;
  local_10 = *(undefined4 **)(local_8 + 4);
  local_c = *local_10;
  *(undefined4 *)(local_8 + 4) = local_10[1];
  *local_10 = 0;
  local_10[1] = 0;
  if (*(int *)(local_8 + 0x10) == 0) {
    if (*(int *)(local_8 + 0xc) == 0) {
      *(undefined4 **)(local_8 + 0xc) = local_10;
    }
  }
  else {
    *(undefined4 **)(*(int *)(local_8 + 0x10) + 4) = local_10;
  }
  *(undefined4 **)(local_8 + 0x10) = local_10;
  *(int *)(local_8 + 0x1c) = *(int *)(local_8 + 0x1c) + -1;
  if (*(int *)(local_8 + 4) == 0) {
    *(undefined4 *)(local_8 + 8) = 0;
  }
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_004add07;
  puStack_18 = (undefined1 *)0x4adcff;
  FUN_004ae1e8(*(undefined4 *)(local_8 + 0x24),uStack_1c,puVar1);
  return;
}

