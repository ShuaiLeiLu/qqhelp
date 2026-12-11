// rea decompile_all
// name: FUN_005ea85c
// address: 0x5ea85c
// body: available
// range: 0x5ea85c-0x5ea957 inclusive
// range: 0x5ea95f-0x5eaa01 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5ea88b (push 0x5eaa02 followed by fs-segment stack chaining); handler 0x5eaa02 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5ea8de (push 0x5ea958 followed by fs-segment stack chaining); handler 0x5ea958 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005ea85c(int *param_1,int *param_2,undefined4 param_3,int param_4)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_20;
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
  local_20 = 0;
  puStack_2c = (undefined1 *)0x5ea878;
  local_c = param_2;
  local_8 = param_1;
  FUN_00407374(param_1);
  puStack_2c = (undefined1 *)0x5ea880;
  FUN_00407374(local_c);
  puStack_30 = &LAB_005eaa02;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  *(undefined1 *)(param_4 + -9) = 1;
  puStack_38 = (undefined1 *)0x5ea8a5;
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(*local_c + 0x24))(local_c,u_mapping_005eaa14,&local_10);
  puStack_38 = (undefined1 *)0x5ea8af;
  cVar2 = FUN_005e5b38(local_10,5);
  if (cVar2 == '\0') {
    puStack_38 = (undefined1 *)0x5ea96f;
    (**(code **)(*local_c + 0x24))(local_c,u_inherit_005eaa2c,&local_10);
    puStack_38 = (undefined1 *)0x5ea979;
    cVar2 = FUN_005e5b38(local_10,7);
    if (cVar2 != '\0') {
      puStack_38 = (undefined1 *)0x5ea98b;
      (**(code **)(*local_10 + 0x8c))(local_10,&local_1c);
      puStack_38 = (undefined1 *)local_1c;
      puStack_3c = (undefined1 *)0x5ea99d;
      piVar5 = (int *)(**(code **)(**(int **)(param_4 + -4) + 0x94))();
      puVar1 = puStack_38;
      puStack_38 = (undefined1 *)0x5ea9a9;
      iVar4 = (**(code **)(*piVar5 + 0x10))(piVar5,puVar1,DAT_005eaa24);
      if (iVar4 != 0) {
        puStack_38 = (undefined1 *)param_4;
        puStack_3c = (undefined1 *)0x5ea9bd;
        FUN_005edbc8(iVar4,&local_20);
        puStack_3c = (undefined1 *)0x5ea9c8;
        FUN_005ea85c(local_8,local_20);
      }
    }
    puVar1 = puStack_2c;
    *in_FS_OFFSET = uStack_34;
    puStack_2c = &LAB_005eaa09;
    puStack_30 = (undefined1 *)0x5ea9de;
    FUN_00407300(&local_20,uStack_34,puVar1);
    puStack_30 = (undefined1 *)0x5ea9e6;
    FUN_004059e8(&local_1c);
    puStack_30 = (undefined1 *)0x5ea9ee;
    FUN_00407300(&local_18);
    puStack_30 = (undefined1 *)0x5eaa01;
    FUN_00405f54(&local_10,PTR_DAT_005e53f8,3);
    return;
  }
  puStack_38 = (undefined1 *)0x5ea8c2;
  uVar3 = (**(code **)(*local_10 + 0x94))();
  puStack_38 = (undefined1 *)0x5ea8d0;
  local_14 = FUN_005eda5c(PTR_PTR_005e4edc,1,uVar3);
  puStack_3c = &LAB_005ea958;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_005eda88(local_14);
  iVar4 = FUN_005edac0(local_14);
  puVar1 = puStack_38;
  while (iVar4 != 0) {
    puStack_38 = puVar1;
    piVar5 = (int *)(**(code **)(*local_8 + 0x94))();
    iVar6 = (**(code **)(*piVar5 + 0x10))(piVar5,*(undefined4 *)(iVar4 + 0x14),DAT_005eaa24);
    if (iVar6 == 0) {
      FUN_005edbc8(iVar4,&local_18);
      (**(code **)(*local_8 + 0x28))(local_8,*(undefined4 *)(iVar4 + 0x14),local_18);
    }
    FUN_005edadc(local_14);
    iVar4 = FUN_005edac0(local_14);
    puVar1 = puStack_38;
  }
  *in_FS_OFFSET = uStack_40;
  puStack_38 = (undefined1 *)0x5ea95f;
  puStack_3c = (undefined1 *)0x5ea957;
  FUN_004043ac(local_14,uStack_40,puVar1);
  return;
}

