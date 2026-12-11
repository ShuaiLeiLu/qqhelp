// rea decompile_all
// name: FUN_005a9874
// address: 0x5a9874
// body: available
// range: 0x5a9874-0x5a9930 inclusive
// range: 0x5a994c-0x5a9963 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a98a1 (push 0x5a998c followed by fs-segment stack chaining); handler 0x5a998c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a98c5 (push 0x5a9964 followed by fs-segment stack chaining); handler 0x5a9964 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a98df (push 0x5a9942 followed by fs-segment stack chaining); handler 0x5a9942 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a98ed (push 0x5a9931 followed by fs-segment stack chaining); handler 0x5a9931 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005a9874(int *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  undefined1 *puVar2;
  char cVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_54;
  undefined1 *puStack_50;
  undefined1 *puStack_4c;
  undefined4 uStack_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  
  puStack_20 = (undefined1 *)0x5a988e;
  FUN_00407374(param_2);
  puStack_20 = (undefined1 *)0x5a9896;
  FUN_00407374(param_3);
  puStack_24 = &LAB_005a998c;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  uStack_2c = 0x5a98ac;
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_004052dc(param_4);
  uStack_2c = 0;
  uStack_30 = 0;
  puStack_34 = (undefined1 *)0x5a98ba;
  (**(code **)(*param_1 + 0x34))(param_1,0);
  puStack_38 = &LAB_005a9964;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  puStack_40 = (undefined1 *)0x5a98d0;
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  cVar3 = (**(code **)(*param_1 + 0x70))();
  if (cVar3 == '\0') {
    *in_FS_OFFSET = uStack_3c;
    puStack_34 = &LAB_005a996b;
    puStack_38 = (undefined1 *)0x5a9963;
    (**(code **)(*param_1 + 0x3c))(param_1,0);
    return;
  }
  puStack_44 = &LAB_005a9942;
  uStack_48 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_48;
  puStack_50 = &LAB_005a9931;
  uStack_54 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_54;
  puStack_4c = (undefined1 *)((int)register0x00000010 + -4);
  puStack_40 = (undefined1 *)((int)register0x00000010 + -4);
  do {
    iVar4 = FUN_005a8ae8(param_1,0,0xfa,0);
    puVar2 = puStack_50;
    uVar1 = uStack_54;
  } while (iVar4 != 0);
  *in_FS_OFFSET = uStack_54;
  puStack_50 = &DAT_005a9938;
  uStack_54 = 0x5a991a;
  cVar3 = FUN_005a9ee8(param_1,uVar1,puVar2);
  if (cVar3 == '\0') {
    uStack_54 = param_4;
    FUN_005a97b4(param_1,param_2,param_3);
  }
  return;
}

