// rea decompile_all
// name: FUN_0061b5a0
// address: 0x61b5a0
// body: available
// range: 0x61b5a0-0x61b665 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x61b5c0 (push 0x61b6e9 followed by fs-segment stack chaining); handler 0x61b6e9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x61b609 (push 0x61b6c7 followed by fs-segment stack chaining); handler 0x61b6c7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x61b643 (push 0x61b666 followed by fs-segment stack chaining); handler 0x61b666 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0061b5a0(int param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_60;
  undefined1 *puStack_5c;
  undefined1 *puStack_58;
  undefined4 uStack_54;
  undefined1 *puStack_50;
  undefined1 *puStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_20;
  undefined1 local_1c [16];
  int *local_c;
  undefined4 local_8;
  
  puStack_30 = local_1c + 0x18;
  local_20 = 0;
  puStack_34 = &LAB_0061b6e9;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  uStack_3c = 0;
  uStack_40 = 0;
  puStack_44 = (undefined1 *)0x0;
  puStack_48 = local_1c;
  puStack_4c = (undefined1 *)0x61b5d8;
  local_8 = param_1;
  FUN_0042742c(0,0,0);
  puStack_44 = local_1c;
  puStack_48 = (undefined1 *)0x61b5e9;
  FUN_004077e0(&PTR_DAT_0060ebf0,&local_20);
  puStack_48 = (undefined1 *)local_20;
  puStack_4c = (undefined1 *)0x61b5fe;
  FUN_004045b4(local_8,local_8,0);
  puStack_50 = &LAB_0061b6c7;
  uStack_54 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_54;
  puStack_58 = (undefined1 *)0x61b619;
  puStack_4c = local_1c + 0x18;
  (**(code **)(**(int **)(local_8 + 0x30) + 0x18))(*(int **)(local_8 + 0x30),param_2);
  puStack_58 = (undefined1 *)0x61b626;
  (**(code **)(**(int **)(local_8 + 0x2c) + 0x10))(*(int **)(local_8 + 0x2c),param_2);
  puStack_58 = (undefined1 *)0x61b635;
  local_c = (int *)FUN_00612d44(PTR_PTR_0060e304,1,local_8);
  puStack_5c = &LAB_0061b666;
  uStack_60 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_60;
  puStack_58 = local_1c + 0x18;
  (**(code **)(*local_c + 0x18))(local_c,param_2);
  puVar1 = puStack_58;
  *in_FS_OFFSET = uStack_60;
  puStack_58 = &LAB_0061b66d;
  puStack_5c = (undefined1 *)0x61b665;
  FUN_004043ac(local_c,uStack_60,puVar1);
  return;
}

