// rea decompile_all
// name: FUN_0069e504
// address: 0x69e504
// body: available
// range: 0x69e504-0x69e5b2 inclusive
// range: 0x69e5bd-0x69e5e2 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x69e52a (push 0x69e5e3 followed by fs-segment stack chaining); handler 0x69e5e3 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x69e538 (push 0x69e5b3 followed by fs-segment stack chaining); handler 0x69e5b3 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0069e504(int param_1,int *param_2)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  local_c = 0;
  puStack_1c = (undefined1 *)0x69e51f;
  local_8 = param_2;
  FUN_00407374(param_2);
  puStack_20 = &LAB_0069e5e3;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puStack_2c = &LAB_0069e5b3;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(*local_8 + 0x4c))(local_8,u_userName_0069e5f8,&local_c);
  FUN_00405564(param_1 + 0x18,local_c);
  uVar2 = (**(code **)(*local_8 + 0x34))(local_8,&DAT_0069e610);
  *(undefined4 *)(param_1 + 0x20) = uVar2;
  *(undefined4 *)(param_1 + 0x24) = extraout_EDX;
  uVar2 = (**(code **)(*local_8 + 0x34))(local_8,&PTR_DAT_0069e61c);
  *(undefined4 *)(param_1 + 0x28) = uVar2;
  *(undefined4 *)(param_1 + 0x2c) = extraout_EDX_00;
  uVar2 = (**(code **)(*local_8 + 0x34))(local_8,u_pastrueExp_0069e628);
  *(undefined4 *)(param_1 + 0x40) = uVar2;
  *(undefined4 *)(param_1 + 0x44) = extraout_EDX_01;
  FUN_0069e650(param_1);
  uVar2 = (**(code **)(*local_8 + 0x34))(local_8,u_money_0069e644);
  puVar1 = puStack_28;
  *(undefined4 *)(param_1 + 0x30) = uVar2;
  *(undefined4 *)(param_1 + 0x34) = extraout_EDX_02;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = (undefined1 *)0x69e5c5;
  FUN_00407300(&local_8,uStack_30,puVar1);
  puVar1 = puStack_1c;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_0069e5ea;
  puStack_20 = (undefined1 *)0x69e5da;
  FUN_004059e8(&local_c,uStack_24,puVar1);
  puStack_20 = (undefined1 *)0x69e5e2;
  FUN_00407300(&local_8);
  return;
}

