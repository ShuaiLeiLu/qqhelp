// rea decompile_all
// name: FUN_005a0764
// address: 0x5a0764
// body: available
// range: 0x5a0764-0x5a0822 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a0786 (push 0x5a0845 followed by fs-segment stack chaining); handler 0x5a0845 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a07c5 (push 0x5a0823 followed by fs-segment stack chaining); handler 0x5a0823 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005a0764(undefined4 param_1,undefined4 param_2,int *param_3)

{
  int iVar1;
  undefined1 *puVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  uint uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_18;
  undefined4 local_14;
  int local_10;
  undefined4 *local_c;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_18 = 0;
  local_14 = 0;
  puStack_28 = &LAB_005a0845;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  uStack_30 = 0;
  uStack_38 = 0x5a0795;
  uStack_34 = param_2;
  local_8 = param_3;
  uStack_38 = (**(code **)PTR_DAT_00786afc)();
  uStack_38 = uStack_38 & 0xffff;
  puStack_3c = (undefined1 *)0x5a07a2;
  local_c = (undefined4 *)(**(code **)PTR_DAT_0078748c)();
  if (local_c == (undefined4 *)0x0) {
    puStack_3c = (undefined1 *)0x5a07b2;
    FUN_005a3500(param_1);
  }
  puStack_3c = (undefined1 *)0x5a07ba;
  FUN_0042a12c(local_8);
  puStack_40 = &LAB_005a0823;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_004054d4(&local_14,*local_c);
  (**(code **)(*local_8 + 0x38))(local_8,local_14);
  iVar3 = 0;
  local_10 = local_c[1];
  while( true ) {
    puVar2 = puStack_3c;
    iVar1 = *(int *)(local_10 + iVar3 * 4);
    if (iVar1 == 0) break;
    FUN_004054d4(&local_18,iVar1);
    (**(code **)(*local_8 + 0x38))(local_8,local_18);
    iVar3 = iVar3 + 1;
  }
  *in_FS_OFFSET = uStack_44;
  puStack_3c = &LAB_005a082a;
  puStack_40 = (undefined1 *)0x5a0822;
  FUN_0042a1e8(local_8,uStack_44,puVar2);
  return;
}

