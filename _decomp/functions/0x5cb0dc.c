// rea decompile_all
// name: FUN_005cb0dc
// address: 0x5cb0dc
// body: available
// range: 0x5cb0dc-0x5cb1ea inclusive
// range: 0x5cb202-0x5cb21b inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5cb100 (push 0x5cb263 followed by fs-segment stack chaining); handler 0x5cb263 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5cb120 (push 0x5cb239 followed by fs-segment stack chaining); handler 0x5cb239 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5cb176 (push 0x5cb21c followed by fs-segment stack chaining); handler 0x5cb21c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5cb1d3 (push 0x5cb1eb followed by fs-segment stack chaining); handler 0x5cb1eb lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005cb0dc(int *param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_60;
  undefined1 *puStack_5c;
  undefined1 *puStack_58;
  undefined4 uStack_54;
  undefined *puStack_50;
  undefined1 *puStack_4c;
  undefined4 *puStack_48;
  undefined1 *puStack_44;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_1c;
  undefined4 local_18;
  int *local_14;
  int local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_1c = 0;
  local_c = 0;
  local_10 = 0;
  puStack_30 = &LAB_005cb263;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_38 = (undefined1 *)0x5cb10d;
  local_8 = param_1;
  FUN_0040ca88(param_2,&local_10);
  puStack_38 = (undefined1 *)0x5cb115;
  (**(code **)(*local_8 + 0x20))();
  puStack_3c = &LAB_005cb239;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  puStack_44 = (undefined1 *)0x5cb12b;
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00429b24(local_8);
  puStack_44 = (undefined1 *)0x5cb138;
  iVar2 = FUN_004058e0(&DAT_005cb27c,local_10);
  if (0 < iVar2) {
    puStack_44 = (undefined1 *)0x1;
    puStack_48 = &local_c;
    puStack_4c = (undefined1 *)0x5cb151;
    FUN_00597884(&local_10,&DAT_005cb27c,1);
  }
  puStack_44 = (undefined1 *)0x5cb15c;
  FUN_005cb28c(local_8,local_c);
  puStack_44 = (undefined1 *)0x5cb168;
  local_14 = (int *)FUN_0040437c(PTR_PTR_00426744,1);
  puStack_48 = (undefined4 *)&LAB_005cb21c;
  puStack_4c = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_4c;
  puStack_50 = &DAT_005cb288;
  uStack_54 = 0;
  puStack_58 = (undefined1 *)0x5cb18d;
  puStack_44 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00598784(local_10,local_14,1);
  puStack_58 = (undefined1 *)0x5cb195;
  iVar2 = (**(code **)(*local_14 + 0x14))();
  if (-1 < iVar2 + -1) {
    iVar3 = 0;
    do {
      puStack_58 = (undefined1 *)0x5cb1ac;
      (**(code **)(*local_14 + 0xc))(local_14,iVar3,&local_1c);
      puStack_58 = (undefined1 *)0x5cb1b7;
      FUN_0040ca88(local_1c,&local_10);
      if (local_10 != 0) {
        puStack_58 = (undefined1 *)0x5cb1c5;
        local_18 = FUN_005caff0(local_8);
        puStack_5c = &LAB_005cb1eb;
        uStack_60 = *in_FS_OFFSET;
        *in_FS_OFFSET = &uStack_60;
        puStack_58 = (undefined1 *)((int)register0x00000010 + -4);
        FUN_005cae54(local_18,local_10);
        *in_FS_OFFSET = uStack_60;
      }
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  puVar1 = puStack_4c;
  *in_FS_OFFSET = uStack_54;
  puStack_4c = &LAB_005cb223;
  puStack_50 = (undefined *)0x5cb21b;
  FUN_004043ac(local_14,uStack_54,puVar1);
  return;
}

