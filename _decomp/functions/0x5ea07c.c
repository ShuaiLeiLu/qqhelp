// rea decompile_all
// name: FUN_005ea07c
// address: 0x5ea07c
// body: available
// range: 0x5ea07c-0x5ea18e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5ea0a6 (push 0x5ea18f followed by fs-segment stack chaining); handler 0x5ea18f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005ea07c(undefined4 param_1,int *param_2,undefined4 param_3,int param_4)

{
  undefined1 *puVar1;
  char cVar2;
  int *piVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar5;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  int *local_c;
  undefined4 local_8;
  
  local_c = (int *)0x0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  puStack_28 = (undefined1 *)0x5ea09b;
  local_8 = param_2;
  FUN_00407374(param_2);
  puStack_2c = &LAB_005ea18f;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00405b38(&local_10,param_1);
  (**(code **)(*local_8 + 0x24))(local_8,local_10,&local_c);
  if (local_c == (int *)0x0) {
    (**(code **)(*local_8 + 0x24))(local_8,u_inherit_005ea1a4,&local_c);
    if (local_c != (int *)0x0) {
      cVar2 = FUN_005e5b38(local_c,7);
      if (cVar2 != '\0') {
        (**(code **)(*local_c + 0x8c))(local_c,&local_14);
        uVar5 = local_14;
        piVar3 = (int *)(**(code **)(**(int **)(param_4 + -4) + 0x94))();
        iVar4 = (**(code **)(*piVar3 + 0x10))(piVar3,uVar5,DAT_005ea1b4);
        if (iVar4 == 0) {
          FUN_00407300(param_3);
        }
        else {
          FUN_005edbc8(iVar4,&local_18);
          FUN_005ea07c(param_1,local_18,param_3,param_4);
        }
        goto LAB_005ea159;
      }
    }
    FUN_00407300(param_3);
  }
  else {
    FUN_00407318(param_3,local_c);
  }
LAB_005ea159:
  puVar1 = puStack_28;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_005ea196;
  puStack_2c = (undefined1 *)0x5ea16e;
  FUN_00407300(&local_18,uStack_30,puVar1);
  puStack_2c = (undefined1 *)0x5ea17b;
  FUN_00405a00(&local_14,2);
  puStack_2c = (undefined1 *)0x5ea18e;
  FUN_00405f54(&local_c,PTR_DAT_005e53f8,2);
  return;
}

