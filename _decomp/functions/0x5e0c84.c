// rea decompile_all
// name: FUN_005e0c84
// address: 0x5e0c84
// body: available
// range: 0x5e0c84-0x5e0d68 inclusive
// range: 0x5e0d70-0x5e0dad inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e0cbf (push 0x5e0dae followed by fs-segment stack chaining); handler 0x5e0dae lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e0d0e (push 0x5e0d69 followed by fs-segment stack chaining); handler 0x5e0d69 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005e0c84(undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6)

{
  undefined4 uVar1;
  undefined1 *puVar2;
  char cVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  uVar1 = param_6;
  local_10 = 0;
  puStack_20 = (undefined1 *)0x5e0ca4;
  local_8 = param_2;
  FUN_0040578c(param_2);
  puStack_20 = (undefined1 *)0x5e0cac;
  FUN_00407374(param_5);
  puStack_20 = (undefined1 *)0x5e0cb4;
  FUN_00407374(param_4);
  puStack_24 = &LAB_005e0dae;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  puStack_2c = (undefined1 *)0x5e0cc9;
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  iVar4 = FUN_005e3588(param_1);
  if (*(int *)(iVar4 + 0x4c) != 0) {
    puStack_2c = (undefined1 *)0x5e0cd6;
    FUN_005e3588(param_1);
    puStack_2c = (undefined1 *)0x5e0cdb;
    cVar3 = FUN_005e0364();
    if (cVar3 == '\0') goto LAB_005e0cf0;
  }
  puStack_2c = (undefined1 *)0x5e0ce6;
  uVar5 = FUN_005e3588(param_1);
  puStack_2c = (undefined1 *)0x5e0cf0;
  FUN_005ca894(uVar5,s_application_x_www_form_urlencode_005e0dc8);
LAB_005e0cf0:
  if (param_3 == 0) {
    puStack_2c = (undefined1 *)uVar1;
    puStack_30 = (undefined1 *)0x5e0d7d;
    FUN_005e05b4(param_1,local_8,0);
    puVar2 = puStack_24;
    *in_FS_OFFSET = puStack_2c;
    puStack_24 = &LAB_005e0db5;
    uStack_28 = 0x5e0d92;
    FUN_004052dc(&local_10,puStack_2c,puVar2);
    uStack_28 = 0x5e0d9a;
    FUN_004052dc(&local_8);
    uStack_28 = 0x5e0dad;
    FUN_00405f54(&param_4,PTR_DAT_00595348,2);
    return;
  }
  puStack_2c = (undefined1 *)0x5e0d00;
  local_c = FUN_0040437c(PTR_PTR_00426a34,1);
  puStack_30 = &LAB_005e0d69;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  uVar5 = param_4;
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_005e0a6c(param_1,param_3,param_5,&local_10,param_4,0,0,1);
  FUN_00599e34(local_c,local_10,0xffffffff);
  FUN_0042bae8(local_c);
  FUN_005e05b4(param_1,local_8,local_c);
  *in_FS_OFFSET = uVar1;
  FUN_00414340(&local_c,uVar1,uVar5,0x5e0d7d);
  return;
}

