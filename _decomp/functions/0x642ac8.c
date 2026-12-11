// rea decompile_all
// name: FUN_00642ac8
// address: 0x642ac8
// body: available
// range: 0x642ac8-0x642bbc inclusive
// range: 0x642bd7-0x642bed inclusive
// range: 0x642c06-0x642c34 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x642ae9 (push 0x642c35 followed by fs-segment stack chaining); handler 0x642c35 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x642afc (push 0x642bee followed by fs-segment stack chaining); handler 0x642bee lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x642b90 (push 0x642bbd followed by fs-segment stack chaining); handler 0x642bbd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00642ac8(undefined4 param_1,undefined4 param_2,byte param_3)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 local_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_18;
  int local_14;
  int *local_10;
  byte local_9;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  local_18 = 0;
  puStack_2c = &LAB_00642c35;
  local_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_30;
  local_10 = (int *)0x0;
  puStack_38 = &LAB_00642bee;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  puStack_40 = (undefined1 *)0x642b06;
  local_9 = param_3;
  local_8 = param_1;
  FUN_0063cee8(param_2);
  puStack_40 = (undefined1 *)0x642b0d;
  iVar2 = FUN_00429bc8(param_2);
  if (iVar2 == 0) {
    *in_FS_OFFSET = uStack_3c;
  }
  else {
    puStack_40 = (undefined1 *)0x642b2c;
    local_10 = (int *)FUN_0063cc34(PTR_PTR_0062efa8,1,0);
    puStack_40 = (undefined1 *)0x642b39;
    (**(code **)(*local_10 + 8))(local_10,param_2);
    puStack_40 = (undefined1 *)0x642b41;
    iVar2 = FUN_00429bc8(local_10);
    if (-1 < iVar2 + -1) {
      local_14 = iVar2 + -1;
      do {
        if (DAT_00642c48 == local_9) {
LAB_00642b85:
          puStack_44 = &LAB_00642bbd;
          uStack_48 = *in_FS_OFFSET;
          *in_FS_OFFSET = &uStack_48;
          puStack_40 = (undefined1 *)((int)register0x00000010 + -4);
          uVar3 = FUN_0063ced4(local_10,local_14);
          FUN_0063cb3c(uVar3,&local_18);
          FUN_00642660(local_8,0,local_18);
          *in_FS_OFFSET = uStack_48;
        }
        else {
          puStack_40 = (undefined1 *)0x642b63;
          iVar2 = FUN_0063ced4(local_10,local_14);
          if (DAT_00642c48 != (*(byte *)(iVar2 + 0x20) & local_9)) goto LAB_00642b85;
          puStack_40 = (undefined1 *)0x642b7e;
          FUN_0063ced4(local_10,local_14);
          puStack_40 = (undefined1 *)0x642b83;
          FUN_004043ac();
        }
        local_14 = local_14 + -1;
      } while (local_14 != -1);
    }
    puVar1 = puStack_34;
    *in_FS_OFFSET = uStack_3c;
    puStack_34 = (undefined1 *)0x642c0e;
    iVar2 = FUN_00429bc8(local_10,uStack_3c,puVar1);
    if (iVar2 == 0) {
      puStack_34 = (undefined1 *)0x642c1a;
      FUN_004043ac(local_10);
      local_10 = (int *)0x0;
    }
  }
  puVar1 = puStack_28;
  *in_FS_OFFSET = local_30;
  puStack_28 = &LAB_00642c3c;
  puStack_2c = (undefined1 *)0x642c34;
  FUN_004052dc(&local_18,local_30,puVar1);
  return;
}

