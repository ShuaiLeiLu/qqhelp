// rea decompile_all
// name: FUN_0042f310
// address: 0x42f310
// body: available
// range: 0x42f310-0x42f46e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x42f32c (push 0x42f4b9 followed by fs-segment stack chaining); handler 0x42f4b9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x42f35b (push 0x42f494 followed by fs-segment stack chaining); handler 0x42f494 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x42f3c4 (push 0x42f46f followed by fs-segment stack chaining); handler 0x42f46f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0042f310(undefined2 *param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  int *local_20;
  undefined4 local_1c;
  int local_18;
  int local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_1c = 0;
  local_20 = (int *)0x0;
  puStack_2c = &LAB_0042f4b9;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_34 = (undefined1 *)0x42f33c;
  FUN_0042ced4(*(undefined4 *)(param_4 + -4),10);
  local_c = 0;
  puStack_34 = (undefined1 *)0x42f34d;
  local_8 = FUN_0040437c(PTR_PTR_00426a34,1);
  puStack_38 = &LAB_0042f494;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  puStack_40 = (undefined1 *)0x42f36a;
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = FUN_0040437c(PTR_PTR_00426a34,1);
  puStack_40 = (undefined1 *)0x42f380;
  FUN_0042d36c(*(undefined4 *)(param_4 + -4),&local_14,4);
  puStack_40 = (undefined1 *)(local_14 >> 0x1f);
  puStack_44 = (undefined1 *)local_14;
  uStack_48 = 0x42f38e;
  FUN_0042bb4c(local_8);
  puStack_40 = (undefined1 *)0x42f3a2;
  FUN_0042d36c(*(undefined4 *)(param_4 + -4),*(undefined4 *)(local_8 + 4),local_14);
  puStack_40 = (undefined1 *)0x400;
  puStack_44 = (undefined1 *)0x42f3b6;
  local_10 = FUN_0042c764(PTR_PTR_00426e0c,1,local_8);
  puStack_44 = &LAB_0042f46f;
  uStack_48 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_48;
  puStack_40 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_0042ec20(local_10,&local_1c);
  FUN_0042d36c(local_10,&local_14,4);
  FUN_0042bb4c(local_c);
  FUN_0042d36c(local_10,*(undefined4 *)(local_c + 4),local_14);
  cVar2 = FUN_00423744(local_1c,&local_18);
  if (cVar2 != '\0') {
    uVar3 = FUN_00407300(&local_20);
    cVar2 = FUN_00414374(local_18,&DAT_0042f4c8,uVar3);
    if (cVar2 != '\0') goto LAB_0042f442;
  }
  FUN_0041259c(PTR_DAT_00425d50,1,PTR_PTR_00787500);
  FUN_00404c50();
LAB_0042f442:
  *param_1 = *(undefined2 *)(local_18 + 4);
  (**(code **)(*local_20 + 0xc))(local_20,param_1,local_c);
  puVar1 = puStack_40;
  *in_FS_OFFSET = uStack_48;
  puStack_40 = &LAB_0042f476;
  puStack_44 = (undefined1 *)0x42f46e;
  FUN_004043ac(local_10,uStack_48,puVar1);
  return;
}

