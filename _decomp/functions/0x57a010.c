// rea decompile_all
// name: FUN_0057a010
// address: 0x57a010
// body: available
// range: 0x57a010-0x57a0c4 inclusive
// range: 0x57a0cc-0x57a0d0 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x57a045 (push 0x57a0c5 followed by fs-segment stack chaining); handler 0x57a0c5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0057a010(int *param_1,undefined4 *param_2)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  
  *param_2 = 0;
  if (*(int *)(param_1[6] + 8) < 1) {
    return;
  }
  puStack_14 = (undefined1 *)0x57a03a;
  FUN_004ae1dc(param_1[1]);
  puStack_18 = &LAB_0057a0c5;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  param_1[0x14] = 0;
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  uVar2 = FUN_00428d5c(param_1[6],0);
  *param_2 = uVar2;
  FUN_00428ec0(param_1[6],param_1[0x14],0);
  FUN_00428be0(param_1[6],param_1[0x14]);
  if (*(int *)(param_1[6] + 8) == 0) {
    (**(code **)(*param_1 + 4))(param_1,0);
    (**(code **)(*(int *)param_1[6] + 8))();
    param_1[0x14] = 0;
  }
  puVar1 = puStack_14;
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = (undefined1 *)0x57a0cc;
  puStack_18 = (undefined1 *)0x57a0c4;
  FUN_004ae1e8(param_1[1],uStack_1c,puVar1);
  return;
}

