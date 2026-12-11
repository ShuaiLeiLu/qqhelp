// rea decompile_all
// name: FUN_005eae30
// address: 0x5eae30
// body: available
// range: 0x5eae30-0x5eb00a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5eae64 (push 0x5eb00b followed by fs-segment stack chaining); handler 0x5eb00b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005eae30(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  char cVar1;
  byte bVar2;
  undefined4 uVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  int *local_14;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_10 = (int *)0x0;
  local_14 = (int *)0x0;
  puStack_24 = (undefined1 *)0x5eae51;
  local_c = param_2;
  local_8 = param_1;
  FUN_00407374(param_1);
  puStack_24 = (undefined1 *)0x5eae59;
  FUN_00407374(local_c);
  puStack_28 = &LAB_005eb00b;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_005ea07c(u_range_005eb01c,local_c,&local_10);
  cVar1 = FUN_005e5b5c(local_10);
  if (cVar1 != '\0') {
    if (cVar1 == '\x05') {
      uVar3 = (**(code **)(*local_10 + 0x94))();
      FUN_005edd7c(uVar3,&PTR_DAT_005eb02c,&local_14);
      if (local_14 != (int *)0x0) {
        cVar1 = (**(code **)(*local_14 + 200))(local_14,local_8);
        if ((cVar1 == '\x02') && (*(int *)(param_4 + 0xc) != 0)) {
          (**(code **)(param_4 + 0xc))(*(undefined4 *)(param_4 + 8),8,param_3);
        }
      }
      uVar3 = (**(code **)(*local_10 + 0x94))();
      FUN_005edd7c(uVar3,&DAT_005eb038,&local_14);
      if (local_14 != (int *)0x0) {
        cVar1 = (**(code **)(*local_14 + 200))(local_14,local_8);
        if ((cVar1 == '\0') && (*(int *)(param_4 + 0xc) != 0)) {
          (**(code **)(param_4 + 0xc))(*(undefined4 *)(param_4 + 8),8,param_3);
        }
      }
      uVar3 = (**(code **)(*local_10 + 0x94))();
      FUN_005edd7c(uVar3,u_minex_005eb044,&local_14);
      if (local_14 != (int *)0x0) {
        cVar1 = (**(code **)(*local_14 + 200))(local_14,local_8);
        if (((byte)(cVar1 - 1U) < 2) && (*(int *)(param_4 + 0xc) != 0)) {
          (**(code **)(param_4 + 0xc))(*(undefined4 *)(param_4 + 8),8,param_3);
        }
      }
      uVar3 = (**(code **)(*local_10 + 0x94))();
      FUN_005edd7c(uVar3,u_maxex_005eb054,&local_14);
      if (local_14 != (int *)0x0) {
        bVar2 = (**(code **)(*local_14 + 200))(local_14,local_8);
        if ((bVar2 < 2) && (*(int *)(param_4 + 0xc) != 0)) {
          (**(code **)(param_4 + 0xc))(*(undefined4 *)(param_4 + 8),8,param_3);
        }
      }
    }
    else if (*(int *)(param_4 + 0xc) != 0) {
      (**(code **)(param_4 + 0xc))(*(undefined4 *)(param_4 + 8),0,0);
    }
  }
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_005eb012;
  puStack_28 = (undefined1 *)0x5eb00a;
  FUN_00405f54(&local_14,PTR_DAT_005e53f8,4);
  return;
}

