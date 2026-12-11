// rea decompile_all
// name: FUN_005c479c
// address: 0x5c479c
// body: available
// range: 0x5c479c-0x5c4855 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5c47c8 (push 0x5c4880 followed by fs-segment stack chaining); handler 0x5c4880 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5c47e5 (push 0x5c4856 followed by fs-segment stack chaining); handler 0x5c4856 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005c479c(int *param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  int iVar2;
  uint uVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_18;
  undefined4 local_14;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_18 = 0;
  local_14 = 0;
  puStack_28 = (undefined1 *)0x5c47bd;
  local_c = param_3;
  local_8 = param_2;
  FUN_0040578c(param_2);
  puStack_2c = &LAB_005c4880;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_34 = (undefined1 *)0x5c47d7;
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = (int *)FUN_0040437c(PTR_PTR_00426744,1);
  puStack_38 = &LAB_005c4856;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_005c4890(param_1,local_8,local_10);
  iVar2 = (**(code **)(*local_10 + 0x14))();
  (**(code **)(*local_10 + 0xc))(local_10,iVar2 + -1,&local_14);
  (**(code **)(*param_1 + 0x20))(param_1,local_c,local_14);
  uVar3 = iVar2 - 2;
  if (-1 < (int)uVar3) {
    do {
      (**(code **)(*local_10 + 0xc))(local_10,uVar3,&local_18);
      (**(code **)(*param_1 + 0x60))(param_1,local_c,local_18);
      uVar3 = uVar3 - 1;
    } while (uVar3 < 0x80000000);
  }
  puVar1 = puStack_34;
  *in_FS_OFFSET = uStack_3c;
  puStack_34 = &LAB_005c485d;
  puStack_38 = (undefined1 *)0x5c4855;
  FUN_00414340(&local_10,uStack_3c,puVar1);
  return;
}

