// rea decompile_all
// name: FUN_0043f910
// address: 0x43f910
// body: available
// range: 0x43f910-0x43f9f4 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x43f930 (push 0x43f9f5 followed by fs-segment stack chaining); handler 0x43f9f5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0043f910(int param_1,undefined4 param_2,int param_3,undefined4 param_4,undefined2 param_5)

{
  undefined1 *puVar1;
  int iVar2;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  int *local_14;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  local_10 = (int *)0x0;
  local_14 = (int *)0x0;
  puStack_28 = &LAB_0043f9f5;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = param_2;
  if (param_3 != 0) {
    FUN_00405330(param_1 + 0x24,param_3);
    puVar1 = puStack_24;
  }
  puStack_24 = puVar1;
  iVar2 = *(int *)(*(int *)(param_1 + 0x18) + 8);
  if (0 < iVar2) {
    if (iVar2 == 1) {
      iVar2 = FUN_0043dec0(*(undefined4 *)(param_1 + 0x18),0);
      FUN_00407318(&local_c,*(undefined4 *)(iVar2 + 4));
      FUN_00407344(&local_10,local_c,&DAT_0043fa08,param_4,CONCAT22(extraout_var,param_5));
      (**(code **)(*local_10 + 0x40))(local_10,local_8,param_3);
    }
    else {
      iVar2 = FUN_0043dec0(*(undefined4 *)(param_1 + 0x18),0);
      FUN_00407318(&local_c,*(undefined4 *)(iVar2 + 4));
      FUN_00407344(&local_14,local_c,&DAT_0043fa08,param_4,CONCAT22(extraout_var_00,param_5));
      (**(code **)(*local_14 + 0x40))(local_14,local_8,param_3);
    }
  }
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_0043f9fc;
  puStack_28 = (undefined1 *)0x43f9ec;
  FUN_00405f54(&local_14,PTR_DAT_0043f174,2);
  puStack_28 = (undefined1 *)0x43f9f4;
  FUN_00407300(&local_c);
  return;
}

