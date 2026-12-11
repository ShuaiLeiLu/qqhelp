// rea decompile_all
// name: FUN_0062ae74
// address: 0x62ae74
// body: available
// range: 0x62ae74-0x62b04c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x62aea9 (push 0x62b04d followed by fs-segment stack chaining); handler 0x62b04d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0062ae74(undefined4 param_1,undefined4 param_2,undefined4 *param_3)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  int *in_FS_OFFSET;
  int *piVar4;
  undefined1 *puVar5;
  int iStack_5c;
  undefined1 *puStack_58;
  undefined1 *puStack_54;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined1 local_30;
  undefined1 local_2f;
  undefined1 local_2c [4];
  undefined4 local_28;
  undefined1 local_21;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  int local_14;
  undefined1 local_10 [4];
  int local_c;
  undefined4 local_8;
  
  puStack_54 = local_10 + 0xc;
  local_40 = 0;
  local_44 = 0;
  local_34 = 0;
  local_38 = 0;
  local_3c = 0;
  local_28 = 0;
  local_1c = 0;
  local_20 = 0;
  puStack_58 = &LAB_0062b04d;
  iStack_5c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_5c;
  local_21 = *PTR_DAT_0078765c;
  local_8 = param_3;
  uVar1 = FUN_0040559c(param_1,param_2,param_3,&local_20);
  uVar2 = FUN_0040559c(param_2);
  puVar5 = local_10;
  piVar4 = &local_c;
  FUN_0062a8a8(param_1,param_2,&local_1c,piVar4,&local_14,puVar5,uVar2,uVar1);
  local_18 = FUN_0040579c(local_20);
  local_14 = local_14 + -1;
  if (-1 < local_14) {
    do {
      FUN_0040d214(local_1c);
      local_14 = local_14 + -1;
    } while (local_14 != -1);
  }
  FUN_0040d194(local_8);
  if (local_c != -0xff) {
    iVar3 = FUN_0040559c(*local_8);
    iVar3 = iVar3 - local_c;
    if (iVar3 == 0) {
      FUN_00403990(local_2c,&DAT_0062b05c);
      local_2f = local_21;
      local_30 = 1;
      FUN_00403960(local_2c,&local_30,2);
      FUN_00405540(&local_28,local_2c);
      FUN_004055e8(local_8,local_28,*local_8);
    }
    else if (iVar3 < 1) {
      if (iVar3 < 0) {
        FUN_004054c4(&local_40,local_21);
        FUN_0040598c(0x30,-iVar3,&local_44,local_40);
        FUN_0040565c(local_8,3);
      }
    }
    else {
      FUN_004057fc(*local_8,1,iVar3,&local_34);
      FUN_004054c4(&local_38,local_21);
      FUN_004057fc(*local_8,iVar3 + 1,local_c,&local_3c);
      FUN_0040565c(local_8,3);
    }
  }
  *in_FS_OFFSET = (int)piVar4;
  FUN_00405300(&local_44,5,puVar5,&LAB_0062b054);
  FUN_004052dc(&local_28);
  FUN_00405300(&local_20,2);
  return;
}

