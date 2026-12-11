// rea decompile_all
// name: FUN_005ea298
// address: 0x5ea298
// body: available
// range: 0x5ea298-0x5ea3e4 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5ea2cb (push 0x5ea3e5 followed by fs-segment stack chaining); handler 0x5ea3e5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005ea298(int *param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_1c;
  undefined1 local_18 [4];
  undefined4 local_14;
  int *local_c;
  undefined4 local_8;
  
  local_1c = 0;
  local_c = (int *)0x0;
  puStack_24 = (undefined1 *)0x5ea2b2;
  local_8 = param_1;
  FUN_00407374(param_1);
  puStack_24 = (undefined1 *)0x5ea2c0;
  FUN_00405e38(local_18,PTR_DAT_005e580c);
  puStack_28 = &LAB_005ea3e5;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puStack_24 = local_18 + 0x14;
  (**(code **)(*local_8 + 0x24))(local_8,u_name_005ea3f8,&local_c);
  cVar2 = FUN_005e5b38(local_c,7);
  if (cVar2 != '\0') {
    (**(code **)(*local_c + 0x8c))(local_c,&local_1c);
    (**(code **)(**(int **)(param_4 + -4) + 0x28))(*(int **)(param_4 + -4),local_1c,local_8);
  }
  cVar2 = FUN_005ea1b8(local_8);
  if (cVar2 == '\a') {
    (**(code **)(*local_8 + 0x24))(local_8,u_mapping_005ea408,&local_c);
    cVar2 = FUN_005e5b38(local_c,5);
    if (cVar2 != '\0') {
      cVar2 = FUN_005e5b6c(local_c,local_18);
      while (cVar2 != '\0') {
        cVar2 = FUN_005e5b38(local_14,5);
        if (cVar2 != '\0') {
          FUN_005ea298(local_14);
        }
        cVar2 = FUN_005e5c14(local_18);
      }
      FUN_005e5c8c(local_18);
    }
  }
  else if (cVar2 == '\b') {
    (**(code **)(*local_8 + 0x24))(local_8,u_sequence_005ea41c,&local_c);
    cVar2 = FUN_005e5b38(local_c,5);
    if (cVar2 != '\0') {
      FUN_005ea298(local_c);
    }
  }
  puVar1 = puStack_24;
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_005ea3ec;
  puStack_28 = (undefined1 *)0x5ea3c3;
  FUN_004059e8(&local_1c,uStack_2c,puVar1);
  puStack_28 = (undefined1 *)0x5ea3d1;
  FUN_00405f08(local_18,PTR_DAT_005e580c);
  puStack_28 = (undefined1 *)0x5ea3e4;
  FUN_00405f54(&local_c,PTR_DAT_005e53f8,2);
  return;
}

