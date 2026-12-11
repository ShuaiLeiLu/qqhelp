// rea decompile_all
// name: FUN_005dbe4c
// address: 0x5dbe4c
// body: available
// range: 0x5dbe4c-0x5dbf79 inclusive
// range: 0x5dbfcc-0x5dbfe1 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5dbe6b (push 0x5dbfe2 followed by fs-segment stack chaining); handler 0x5dbfe2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5dbe83 (push 0x5dbfc5 followed by fs-segment stack chaining); handler 0x5dbfc5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5dbe95 (push 0x5dbf8b followed by fs-segment stack chaining); handler 0x5dbf8b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5dbeea (push 0x5dbf7a followed by fs-segment stack chaining); handler 0x5dbf7a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005dbe4c(void)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 in_stack_00000008;
  undefined4 uStack_60;
  undefined1 *puStack_5c;
  undefined1 *puStack_58;
  undefined4 uStack_54;
  undefined1 *puStack_50;
  undefined1 *puStack_4c;
  undefined4 uStack_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (int *)0x0;
  puStack_38 = &LAB_005dbfe2;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  puStack_40 = (undefined1 *)0x5dbe78;
  FUN_00441760(DAT_007826e8);
  puStack_44 = &LAB_005dbfc5;
  uStack_48 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_48;
  puStack_50 = &LAB_005dbf8b;
  uStack_54 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_54;
  puStack_58 = (undefined1 *)0x5dbe9f;
  puStack_4c = (undefined1 *)((int)register0x00000010 + -4);
  puStack_40 = (undefined1 *)((int)register0x00000010 + -4);
  iVar3 = FUN_005d97d0(in_stack_00000008);
  puVar1 = puStack_4c;
  if (iVar3 == 0) {
    local_c = in_stack_00000004;
    *in_FS_OFFSET = uStack_54;
    puStack_4c = (undefined1 *)0x5dbeb8;
    FUN_00404cfc(0,uStack_54,puVar1);
    puVar1 = puStack_34;
    *in_FS_OFFSET = uStack_3c;
    puStack_34 = &LAB_005dbfe9;
    puStack_38 = (undefined1 *)0x5dbfe1;
    FUN_00407300(&local_8,uStack_3c,puVar1);
    return;
  }
  puStack_58 = (undefined1 *)in_stack_00000008;
  puStack_5c = (undefined1 *)0x5dbec7;
  local_10 = (**(code **)PTR_DAT_0078749c)();
  puStack_58 = (undefined1 *)0x0;
  puStack_5c = (undefined1 *)0x5dbedc;
  local_14 = FUN_005dee10(PTR_PTR_005db154,1,local_10);
  puStack_5c = &LAB_005dbf7a;
  uStack_60 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_60;
  puStack_58 = (undefined1 *)((int)register0x00000010 + -4);
  iVar3 = FUN_005d9794(iVar3);
  uVar4 = (**(code **)PTR_DAT_00786abc)();
  iVar5 = (**(code **)PTR_DAT_00786ec0)();
  if ((in_stack_00000004 < 1) || (*(int *)(*(int *)(iVar3 + 0x14) + 0x18) < iVar5)) {
    in_stack_00000004 = 0;
  }
  uVar6 = FUN_00407300(&local_8);
  cVar2 = FUN_00414374(*(undefined4 *)(iVar3 + 4),&DAT_005dbff4,uVar6);
  if (cVar2 != '\0') {
    (**(code **)(*local_8 + 0x14))(local_8,local_14,in_stack_00000004 == 1,uVar4,iVar5);
    FUN_00407300(&local_8);
  }
  puVar1 = puStack_58;
  *in_FS_OFFSET = uStack_60;
  puStack_58 = &LAB_005dbf81;
  puStack_5c = (undefined1 *)0x5dbf79;
  FUN_00414340(&local_14,uStack_60,puVar1);
  return;
}

