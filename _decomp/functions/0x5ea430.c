// rea decompile_all
// name: FUN_005ea430
// address: 0x5ea430
// body: available
// range: 0x5ea430-0x5ea55e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5ea45c (push 0x5ea55f followed by fs-segment stack chaining); handler 0x5ea55f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005ea430(undefined4 param_1,int *param_2,undefined4 param_3,int param_4)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  int *piVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  int *local_10;
  int *local_c;
  undefined4 local_8;
  
  local_10 = (int *)0x0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  puStack_28 = (undefined1 *)0x5ea451;
  local_c = param_2;
  local_8 = param_1;
  FUN_00407374(param_2);
  puStack_2c = &LAB_005ea55f;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(*local_c + 0x24))(local_c,u_mapping_005ea570,&local_10);
  cVar2 = FUN_005e5b38(local_10,5);
  if (cVar2 != '\0') {
    uVar3 = (**(code **)(*local_10 + 0x94))();
    FUN_005edd7c(uVar3,local_8,&local_14);
    FUN_00407318(&local_10,local_14);
    if (local_10 != (int *)0x0) {
      FUN_00407318(param_3,local_10);
      goto LAB_005ea52e;
    }
  }
  (**(code **)(*local_c + 0x24))(local_c,u_inherit_005ea584,&local_10);
  cVar2 = FUN_005e5b38(local_10,7);
  if (cVar2 == '\0') {
    FUN_00407300(param_3);
  }
  else {
    (**(code **)(*local_10 + 0x8c))(local_10,&local_18);
    uVar3 = local_18;
    piVar4 = (int *)(**(code **)(**(int **)(param_4 + -4) + 0x94))();
    iVar5 = (**(code **)(*piVar4 + 0x10))(piVar4,uVar3,DAT_005ea594);
    if (iVar5 == 0) {
      FUN_00407300(param_3);
    }
    else {
      FUN_005edbc8(iVar5,&local_1c);
      FUN_005ea430(local_8,local_1c,param_3,param_4);
    }
  }
LAB_005ea52e:
  puVar1 = puStack_28;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_005ea566;
  puStack_2c = (undefined1 *)0x5ea543;
  FUN_00407300(&local_1c,uStack_30,puVar1);
  puStack_2c = (undefined1 *)0x5ea54b;
  FUN_004059e8(&local_18);
  puStack_2c = (undefined1 *)0x5ea55e;
  FUN_00405f54(&local_14,PTR_DAT_005e53f8,3);
  return;
}

