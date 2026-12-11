// rea decompile_all
// name: FUN_005adeec
// address: 0x5adeec
// body: available
// range: 0x5adeec-0x5adfca inclusive
// range: 0x5adfd2-0x5ae0a9 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5adf08 (push 0x5ae0aa followed by fs-segment stack chaining); handler 0x5ae0aa lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5adf60 (push 0x5adfcb followed by fs-segment stack chaining); handler 0x5adfcb lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005adeec(undefined4 param_1,undefined4 param_2,undefined4 param_3,int *param_4,
                 undefined2 param_5)

{
  undefined4 *puVar1;
  undefined1 *puVar2;
  byte bVar3;
  undefined4 uVar4;
  int iVar5;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 uVar6;
  uint *in_FS_OFFSET;
  undefined4 uVar7;
  uint uStack_30;
  undefined1 *puStack_2c;
  undefined4 *puStack_28;
  uint uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = 0;
  puStack_20 = &LAB_005ae0aa;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = (uint)&uStack_24;
  puStack_28 = (undefined4 *)0x400;
  puStack_2c = (undefined1 *)0x5adf23;
  local_8 = param_2;
  FUN_00406a34(param_4,PTR_DAT_005952f4,1);
  *(undefined1 *)*param_4 = 0;
  *(undefined1 *)(*param_4 + 1) = 0;
  *(undefined1 *)(*param_4 + 2) = 0;
  puStack_28 = (undefined4 *)0x5adf4c;
  local_10 = FUN_005abbdc(PTR_PTR_005abad8,param_3);
  if (local_10 == 0) {
    puStack_28 = &local_14;
    puStack_2c = (undefined1 *)0x5adfe1;
    FUN_005996b8(param_3,0,0);
    *(undefined1 *)(*param_4 + 3) = 3;
    puStack_2c = (undefined1 *)0x5adff2;
    uVar4 = FUN_00406858(local_14);
    puStack_2c = (undefined1 *)0x5adffc;
    bVar3 = FUN_00598624(uVar4,0xff);
    *(byte *)(*param_4 + 4) = bVar3;
    uVar6 = extraout_var;
    if (bVar3 != 0) {
      puStack_2c = (undefined1 *)0x5;
      uStack_30 = (uint)bVar3;
      FUN_00597850(local_14,0,param_4);
      uVar6 = extraout_var_00;
    }
    local_c = *(byte *)(*param_4 + 4) + 5;
    puStack_2c = (undefined1 *)0x5ae043;
    uVar4 = (**(code **)(**(int **)PTR_DAT_007874fc + 0x2c))
                      (*(int **)PTR_DAT_007874fc,CONCAT22(uVar6,param_5));
    puStack_2c = (undefined1 *)0x5ae04e;
    FUN_00597874(uVar4,param_4,local_c);
    local_c = local_c + 2;
    puStack_2c = (undefined1 *)0x5ae05a;
    iVar5 = FUN_00406858(local_8);
    puStack_2c = (undefined1 *)(iVar5 + local_c);
    uStack_30 = 0x5ae071;
    FUN_00406a34(param_4,PTR_DAT_005952f4,1);
    puStack_2c = (undefined1 *)local_c;
    uStack_30 = 0x5ae080;
    uStack_30 = FUN_00406858(local_8);
    FUN_00597850(local_8,0,param_4);
    puVar2 = puStack_20;
    *in_FS_OFFSET = (uint)puStack_28;
    puStack_20 = &LAB_005ae0b1;
    uStack_24 = 0x5ae0a9;
    FUN_00406b60(&local_14,PTR_DAT_005952f4,puVar2);
    return;
  }
  puStack_2c = &LAB_005adfcb;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = (uint)&uStack_30;
  if (*(char *)(local_10 + 8) == '\x01') {
    *(undefined1 *)(*param_4 + 3) = 4;
  }
  else {
    *(undefined1 *)(*param_4 + 3) = 1;
  }
  local_c = 4;
  puStack_28 = (undefined4 *)((int)register0x00000010 + -4);
  FUN_005abb78(local_10,&local_14);
  uVar7 = 4;
  uVar4 = FUN_00406858(local_14);
  FUN_00597850(local_14,0,param_4,uVar4,uVar7);
  iVar5 = FUN_00406858(local_14);
  puVar1 = puStack_28;
  local_c = local_c + iVar5;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = (undefined4 *)0x5ae033;
  puStack_2c = (undefined1 *)0x5adfca;
  FUN_00414340(&local_10,uStack_30,puVar1);
  return;
}

