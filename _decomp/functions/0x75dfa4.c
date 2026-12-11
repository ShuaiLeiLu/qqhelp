// rea decompile_all
// name: FUN_0075dfa4
// address: 0x75dfa4
// body: available
// range: 0x75dfa4-0x75e213 inclusive
// range: 0x75e22f-0x75e24c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x75dfc0 (push 0x75e24d followed by fs-segment stack chaining); handler 0x75e24d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x75dfce (push 0x75e225 followed by fs-segment stack chaining); handler 0x75e225 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x75e035 (push 0x75e214 followed by fs-segment stack chaining); handler 0x75e214 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0075dfa4(int param_1,int *param_2)

{
  undefined *puVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined *puStack_40;
  undefined1 *puStack_3c;
  undefined *puStack_38;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  int local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  local_10 = 0;
  puStack_24 = &LAB_0075e24d;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  puStack_30 = &LAB_0075e225;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  local_8 = param_1;
  if (*(int *)(param_1 + 0x7f8) == 0) {
    *in_FS_OFFSET = uStack_34;
    *in_FS_OFFSET = local_28;
    puStack_20 = &LAB_0075e254;
    puStack_24 = (undefined1 *)0x75e244;
    puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
    FUN_004052dc(&local_10,local_28,(int)register0x00000010 + -4);
    puStack_24 = (undefined1 *)0x75e24c;
    FUN_004052dc(&local_c);
    return;
  }
  puStack_38 = (undefined *)0x75dff8;
  iVar2 = FUN_0050a034(*(undefined4 *)(param_1 + 0x330));
  if (iVar2 == 0) {
    puStack_38 = &DAT_0075e264;
    puStack_3c = *(undefined1 **)(*(int *)(local_8 + 0x7f8) + 0x18);
    puStack_40 = &DAT_0075e278;
    FUN_0040565c(&local_c,3);
    puStack_38 = (undefined *)0x75e02a;
    FUN_0075d07c(local_8,local_c);
  }
  puStack_3c = &LAB_0075e214;
  puStack_40 = (undefined *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_40;
  if (param_2 == *(int **)PTR_DAT_0078692c) {
    puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0045a1e0(*(undefined4 *)(local_8 + 0x40c),&DAT_0075e284);
    FUN_0049080c(*(undefined4 *)(local_8 + 0x5f0),1);
    FUN_0049080c(*(undefined4 *)(local_8 + 0x7bc),1);
  }
  else {
    puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0045a1e0(*(undefined4 *)(local_8 + 0x40c),&DAT_0075e298);
    FUN_0049080c(*(undefined4 *)(local_8 + 0x5f0),0);
    FUN_0049080c(*(undefined4 *)(local_8 + 0x7bc),0);
  }
  FUN_0045a1e0(*(undefined4 *)(local_8 + 0x3bc),param_2[6]);
  FUN_00770b24(local_8,*(undefined4 *)(local_8 + 0x5c4));
  FUN_0076ac48(local_8,param_2);
  FUN_00770368(local_8,param_2);
  FUN_0076d6ac(local_8,param_2);
  FUN_0076eb78(local_8,param_2);
  if (param_2 == *(int **)PTR_DAT_0078692c) {
    FUN_0076fa98(local_8,*(undefined4 *)PTR_DAT_0078692c);
  }
  iVar2 = FUN_00406858(param_2[0x28]);
  if (iVar2 != 0) goto LAB_0075e17b;
  FUN_006ef1b8(param_2);
  FUN_006f247c(param_2);
  if ((char)param_2[0x2c] == '\0') {
    iVar2 = FUN_00406858(param_2[0x28]);
    if ((iVar2 == 0) || (*(double *)(param_2 + 0x2e) == (double)_DAT_0075e2a4)) goto LAB_0075e152;
  }
  else {
LAB_0075e152:
    (**(code **)*param_2)(param_2,0);
  }
  if ((*(char *)((int)param_2 + 0xb1) != '\0') ||
     (*(double *)(param_2 + 0x32) == (double)_DAT_0075e2a4)) {
    (**(code **)(*param_2 + 4))();
  }
LAB_0075e17b:
  if ((char)param_2[0x24] == '\0') {
    FUN_0045a1e0(*(undefined4 *)(local_8 + 0x3ec),&DAT_0075e2bc);
  }
  else {
    FUN_0045a1e0(*(undefined4 *)(local_8 + 0x3ec),&DAT_0075e2b0);
  }
  FUN_0045a1e0(*(undefined4 *)(local_8 + 0x3e0),param_2[0x23]);
  FUN_0045a1b0(*(undefined4 *)(local_8 + 0x3e0),&local_10);
  if (local_10 == 0) {
    FUN_0045a1e0(*(undefined4 *)(local_8 + 0x3e0),&DAT_0075e2b0);
  }
  FUN_0075e2c0(local_8,param_2);
  FUN_0076335c(local_8,param_2);
  puVar1 = puStack_38;
  *in_FS_OFFSET = puStack_40;
  puStack_38 = &DAT_0075e21b;
  puStack_3c = (undefined1 *)0x75e213;
  FUN_0075d130(local_8,puStack_40,puVar1);
  return;
}

