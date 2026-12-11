// rea decompile_all
// name: FUN_0043fc2c
// address: 0x43fc2c
// body: available
// range: 0x43fc2c-0x43fd1e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x43fc53 (push 0x43fd1f followed by fs-segment stack chaining); handler 0x43fd1f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0043fc2c(int param_1,undefined4 param_2,int param_3)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  int *local_1c;
  int *local_18;
  undefined4 local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_1c = (int *)0x0;
  local_18 = (int *)0x0;
  local_14 = 0;
  puStack_30 = &LAB_0043fd1f;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = param_3;
  local_8 = param_2;
  if (param_3 != 0) {
    FUN_00405330(param_1 + 0x24,param_3);
    puVar1 = puStack_2c;
  }
  puStack_2c = puVar1;
  iVar4 = *(int *)(*(int *)(param_1 + 0x14) + 8);
  if (iVar4 == 0) {
    FUN_0041259c(PTR_DAT_0043f1ec,1,&PTR_DAT_0043f444);
    FUN_00404c50();
  }
  else if (-1 < iVar4 + -1) {
    local_10 = 0;
    do {
      iVar3 = FUN_0043dec0(*(undefined4 *)(param_1 + 0x14),local_10);
      FUN_00407318(&local_14,*(undefined4 *)(iVar3 + 4));
      FUN_00407344(&local_18,local_14,&DAT_0043fd30);
      cVar2 = (**(code **)(*local_18 + 0x38))(local_18,local_8,local_c);
      if (cVar2 != '\0') {
        FUN_00407344(&local_1c,local_14,&DAT_0043fd30);
        (**(code **)(*local_1c + 0x3c))(local_1c,local_8,local_c);
        break;
      }
      local_10 = local_10 + 1;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
  }
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_0043fd26;
  puStack_30 = (undefined1 *)0x43fd16;
  FUN_00405f54(&local_1c,PTR_DAT_0043f138,2);
  puStack_30 = (undefined1 *)0x43fd1e;
  FUN_00407300(&local_14);
  return;
}

