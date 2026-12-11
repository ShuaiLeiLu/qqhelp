// rea decompile_all
// name: FUN_005ac020
// address: 0x5ac020
// body: available
// range: 0x5ac020-0x5ac1ba inclusive
// range: 0x5ac1db-0x5ac1fd inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5ac046 (push 0x5ac1fe followed by fs-segment stack chaining); handler 0x5ac1fe lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5ac06f (push 0x5ac1bb followed by fs-segment stack chaining); handler 0x5ac1bb lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005ac020(int param_1,int *param_2,undefined4 param_3,undefined1 param_4,undefined2 param_5)

{
  undefined1 *puVar1;
  undefined1 uVar2;
  undefined4 uVar3;
  undefined2 extraout_var;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 uStack_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  uStack_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  local_20 = 0;
  puStack_34 = &LAB_005ac1fe;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  puStack_3c = (undefined1 *)0x5ac051;
  local_8 = param_2;
  uVar2 = FUN_005aa0a8(param_2);
  uStack_10 = CONCAT13(uVar2,(undefined3)uStack_10) ^ 0x1000000;
  if (uStack_10._3_1_ != '\0') {
    puStack_3c = (undefined1 *)0x5ac064;
    FUN_005aa194(local_8);
  }
  puStack_40 = &LAB_005ac1bb;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_005a7f6c(local_8,4);
  FUN_005a7f6c(local_8,param_4);
  FUN_005a832c(local_8,CONCAT22(extraout_var,param_5),1);
  if (*(char *)(param_1 + 0xa1) == '\x02') {
    FUN_00405374(&local_c,s_0_0_0_1_005ac218);
  }
  else {
    FUN_005a3160(*(undefined4 *)PTR_DAT_007874fc,param_3,0,&local_c);
  }
  FUN_00597884(&local_c,&DAT_005ac228,1,&local_14,1);
  uVar3 = FUN_00599554(local_14);
  FUN_005a7f6c(local_8,uVar3);
  FUN_00597884(&local_c,&DAT_005ac228,1,&local_18,1);
  uVar3 = FUN_00599554(local_18);
  FUN_005a7f6c(local_8,uVar3);
  FUN_00597884(&local_c,&DAT_005ac228,1,&local_1c,1);
  uVar3 = FUN_00599554(local_1c);
  FUN_005a7f6c(local_8,uVar3);
  FUN_00597884(&local_c,&DAT_005ac228,1,&local_20,1);
  uVar3 = FUN_00599554(local_20);
  FUN_005a7f6c(local_8,uVar3);
  uVar3 = 0;
  (**(code **)(*local_8 + 0x90))(local_8,*(undefined4 *)(param_1 + 0x94),0);
  FUN_005a7f6c(local_8,0);
  if (*(char *)(param_1 + 0xa1) == '\x02') {
    (**(code **)(*local_8 + 0x90))(local_8,param_3,0,0);
    FUN_005a7f6c(local_8,0);
  }
  if (uStack_10._3_1_ != '\0') {
    (**(code **)(*local_8 + 200))();
  }
  puVar1 = puStack_34;
  *in_FS_OFFSET = uVar3;
  *in_FS_OFFSET = puStack_3c;
  puStack_34 = &LAB_005ac205;
  uStack_38 = 0x5ac1f5;
  FUN_00405300(&local_20,4,puVar1);
  uStack_38 = 0x5ac1fd;
  FUN_004052dc(&local_c);
  return;
}

