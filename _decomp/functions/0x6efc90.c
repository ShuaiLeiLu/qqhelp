// rea decompile_all
// name: FUN_006efc90
// address: 0x6efc90
// body: available
// range: 0x6efc90-0x6efd53 inclusive
// range: 0x6efd5e-0x6efd90 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6efcb4 (push 0x6efd91 followed by fs-segment stack chaining); handler 0x6efd91 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6efcc2 (push 0x6efd54 followed by fs-segment stack chaining); handler 0x6efd54 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006efc90(int param_1,int *param_2)

{
  undefined1 *puVar1;
  undefined1 uVar2;
  undefined4 uVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  puStack_24 = (undefined1 *)0x6efca9;
  local_8 = param_2;
  FUN_00407374(param_2);
  puStack_28 = &LAB_006efd91;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puStack_34 = &LAB_006efd54;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  if (local_8 == (int *)0x0) {
    *(undefined4 *)(param_1 + 0x88) = 0xffffffff;
    puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
    puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_004052dc(param_1 + 0x8c);
    *(undefined1 *)(param_1 + 0x90) = 1;
  }
  else {
    puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
    puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
    uVar3 = (**(code **)(*local_8 + 0x34))(local_8,u_dogId_006efda4);
    *(undefined4 *)(param_1 + 0x88) = uVar3;
    (**(code **)(*local_8 + 0x4c))(local_8,u_dogId_006efda4,&local_14);
    FUN_00405564(&local_10,local_14);
    FUN_0042a880(*(undefined4 *)PTR_DAT_007871b8,local_10,&local_c);
    FUN_00405330(param_1 + 0x8c,local_c);
    uVar2 = (**(code **)(*local_8 + 0x2c))(local_8,u_isHungry_006efdb4);
    *(undefined1 *)(param_1 + 0x90) = uVar2;
  }
  puVar1 = puStack_30;
  *in_FS_OFFSET = uStack_38;
  puStack_30 = (undefined1 *)0x6efd66;
  FUN_00407300(&local_8,uStack_38,puVar1);
  puVar1 = puStack_24;
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_006efd98;
  puStack_28 = (undefined1 *)0x6efd7b;
  FUN_004059e8(&local_14,uStack_2c,puVar1);
  puStack_28 = (undefined1 *)0x6efd88;
  FUN_00405300(&local_10,2);
  puStack_28 = (undefined1 *)0x6efd90;
  FUN_00407300(&local_8);
  return;
}

