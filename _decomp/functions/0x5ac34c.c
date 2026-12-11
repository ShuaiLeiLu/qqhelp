// rea decompile_all
// name: FUN_005ac34c
// address: 0x5ac34c
// body: available
// range: 0x5ac34c-0x5ac40c inclusive
// range: 0x5ac414-0x5ac4b5 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5ac365 (push 0x5ac4b6 followed by fs-segment stack chaining); handler 0x5ac4b6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5ac3a4 (push 0x5ac40d followed by fs-segment stack chaining); handler 0x5ac40d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005ac34c(undefined4 param_1,undefined4 param_2,undefined4 param_3,int *param_4,int *param_5
                 ,undefined1 param_6,undefined2 param_7)

{
  undefined4 *puVar1;
  undefined1 *puVar2;
  byte bVar3;
  undefined4 uVar4;
  int iVar5;
  uint *in_FS_OFFSET;
  undefined4 uVar6;
  uint uStack_28;
  undefined1 *puStack_24;
  undefined4 *puStack_20;
  uint uStack_1c;
  undefined1 *puStack_18;
  int iStack_14;
  undefined4 local_c;
  undefined4 local_8;
  
  iStack_14 = (int)register0x00000010 + -4;
  local_c = 0;
  puStack_18 = &LAB_005ac4b6;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = (uint)&uStack_1c;
  *(undefined1 *)*param_5 = 5;
  *(undefined1 *)(*param_5 + 1) = param_6;
  *(undefined1 *)(*param_5 + 2) = 0;
  puStack_20 = (undefined4 *)0x5ac390;
  local_8 = FUN_005abbdc(PTR_PTR_005abad8,param_3);
  if (local_8 == 0) {
    puStack_20 = &local_c;
    puStack_24 = (undefined1 *)0x5ac423;
    FUN_005996b8(param_3,0,0);
    *(undefined1 *)(*param_5 + 3) = 3;
    puStack_24 = (undefined1 *)0x5ac434;
    uVar4 = FUN_00406858(local_c);
    puStack_24 = (undefined1 *)0x5ac43e;
    bVar3 = FUN_00598624(uVar4,0xff);
    *(byte *)(*param_5 + 4) = bVar3;
    if (bVar3 != 0) {
      puStack_24 = (undefined1 *)0x5;
      uStack_28 = (uint)bVar3;
      FUN_00597850(local_c,0,param_5);
    }
    *param_4 = *(byte *)(*param_5 + 4) + 5;
    puStack_24 = (undefined1 *)0x5ac487;
    uVar4 = (**(code **)(**(int **)PTR_DAT_007874fc + 0x2c))(*(int **)PTR_DAT_007874fc,param_7);
    puStack_24 = (undefined1 *)0x5ac494;
    FUN_00597874(uVar4,param_5,*param_4);
    puVar2 = puStack_18;
    *param_4 = *param_4 + 2;
    *in_FS_OFFSET = (uint)puStack_20;
    puStack_18 = &LAB_005ac4bd;
    uStack_1c = 0x5ac4b5;
    FUN_00406b60(&local_c,PTR_DAT_005952f4,puVar2);
    return;
  }
  puStack_24 = &LAB_005ac40d;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = (uint)&uStack_28;
  if (*(char *)(local_8 + 8) == '\x01') {
    *(undefined1 *)(*param_5 + 3) = 4;
  }
  else {
    *(undefined1 *)(*param_5 + 3) = 1;
  }
  puStack_20 = (undefined4 *)((int)register0x00000010 + -4);
  FUN_005abb78(local_8,&local_c);
  uVar6 = 4;
  uVar4 = FUN_00406858(local_c);
  FUN_00597850(local_c,0,param_5,uVar4,uVar6);
  iVar5 = FUN_00406858(local_c);
  puVar1 = puStack_20;
  *param_4 = iVar5 + 4;
  *in_FS_OFFSET = uStack_28;
  puStack_20 = (undefined4 *)0x5ac477;
  puStack_24 = (undefined1 *)0x5ac40c;
  FUN_00414340(&local_8,uStack_28,puVar1);
  return;
}

