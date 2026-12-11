// rea decompile_all
// name: FUN_0076e80c
// address: 0x76e80c
// body: available
// range: 0x76e80c-0x76e9a7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x76e832 (push 0x76e9a8 followed by fs-segment stack chaining); handler 0x76e9a8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0076e80c(int param_1)

{
  undefined *puVar1;
  undefined1 *puVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined1 local_1c;
  undefined4 local_18;
  undefined1 local_14;
  undefined4 local_10;
  undefined1 local_c;
  undefined4 local_8;
  
  puVar1 = PTR_DAT_00786c48;
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  local_28 = 0;
  local_24 = 0;
  local_8 = 0;
  puStack_38 = &LAB_0076e9a8;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  local_20 = *(undefined4 *)(*(int *)puVar1 + 0x1a8);
  local_1c = 0;
  local_18 = *(undefined4 *)(*(int *)puVar1 + 0x1ac);
  local_14 = 0;
  local_10 = *(undefined4 *)(*(int *)puVar1 + 0x1b0);
  local_c = 0;
  FUN_0040e878(&DAT_0076e9c0,&local_20,2,&local_8);
  FUN_0046c470(*(undefined4 *)(param_1 + 0x718),local_8);
  local_20 = *(undefined4 *)(*(int *)puVar1 + 0x1a8);
  local_1c = 0;
  local_18 = *(undefined4 *)(*(int *)puVar1 + 0x1ac);
  local_14 = 0;
  local_10 = *(undefined4 *)(*(int *)puVar1 + 0x1b0);
  local_c = 0;
  FUN_0040e878(&DAT_0076e9f0,&local_20,2,&local_24);
  FUN_0046c470(*(undefined4 *)(param_1 + 0x71c),local_24);
  local_20 = *(undefined4 *)(*(int *)puVar1 + 0x1a8);
  local_1c = 0;
  local_18 = *(undefined4 *)(*(int *)puVar1 + 0x1ac);
  local_14 = 0;
  local_10 = *(undefined4 *)(*(int *)puVar1 + 0x1b0);
  local_c = 0;
  FUN_0040e878(&DAT_0076ea20,&local_20,2,&local_28);
  FUN_0046c470(*(undefined4 *)(param_1 + 0x764),local_28);
  FUN_0046c534(*(undefined4 *)(param_1 + 0x718),0);
  FUN_0046c534(*(undefined4 *)(param_1 + 0x71c),0);
  FUN_0046c534(*(undefined4 *)(param_1 + 0x764),0);
  iVar3 = FUN_00499cd4(*(undefined4 *)(param_1 + 0x710));
  if (iVar3 != 0) {
    FUN_0046c534(*(undefined4 *)(param_1 + 0x718),1);
    FUN_0046c534(*(undefined4 *)(param_1 + 0x71c),1);
    FUN_0046c534(*(undefined4 *)(param_1 + 0x764),1);
  }
  puVar2 = puStack_34;
  *in_FS_OFFSET = uStack_3c;
  puStack_34 = &LAB_0076e9af;
  puStack_38 = (undefined1 *)0x76e99f;
  FUN_00405300(&local_28,2,puVar2);
  puStack_38 = (undefined1 *)0x76e9a7;
  FUN_004052dc(&local_8);
  return;
}

