// rea decompile_all
// name: FUN_006ae5a4
// address: 0x6ae5a4
// body: available
// range: 0x6ae5a4-0x6ae70c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ae5c2 (push 0x6aee29 followed by fs-segment stack chaining); handler 0x6aee29 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ae5d0 (push 0x6aed33 followed by fs-segment stack chaining); handler 0x6aed33 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ae602 (push 0x6aed22 followed by fs-segment stack chaining); handler 0x6aed22 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ae663 (push 0x6ae70d followed by fs-segment stack chaining); handler 0x6ae70d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006ae5a4(void)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  undefined1 *local_30;
  undefined1 *local_2c;
  undefined4 local_28;
  undefined1 *local_24;
  undefined4 uStack_20;
  int local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  uStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 0x10;
  do {
    local_8 = 0;
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_24 = &LAB_006aee29;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_30 = &LAB_006aed33;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_38 = (undefined1 *)0x6ae5e8;
  FUN_004055e8(&local_8,s_https___hydra_qzone_qq_com_cgi_b_006aee44,*(undefined4 *)PTR_DAT_00787348)
  ;
  puStack_38 = (undefined1 *)0x6ae5f4;
  local_c = FUN_0040437c(PTR_PTR_00426744,1);
  puStack_3c = &LAB_006aed22;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  puStack_44 = (undefined1 *)0x6ae617;
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_0042afa4(local_c,&DAT_006aee8c,&DAT_006aee80);
  puStack_44 = (undefined1 *)0x6ae62c;
  FUN_0042afa4(local_c,&PTR_LAB_006aee98,*(undefined4 *)PTR_DAT_0078762c);
  puStack_44 = (undefined1 *)0x6ae63e;
  FUN_0042afa4(local_c,s_appid_006aeeb0,&DAT_006aeea4);
  puStack_44 = (undefined1 *)0x6ae650;
  FUN_0042afa4(local_c,s_types_006aeecc,&DAT_006aeec0);
  puStack_44 = (undefined1 *)0x6ae655;
  iVar2 = FUN_0061d548();
  puStack_48 = &LAB_006ae70d;
  uStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_4c;
  local_2c = *(undefined1 **)PTR_DAT_00787348;
  local_28 = CONCAT31(local_28._1_3_,0xb);
  puStack_44 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_0040e878(local_8,&local_2c,0,&local_24);
  FUN_00405330(iVar2 + 0x38,local_24);
  FUN_00405330(iVar2 + 0x4c,*(undefined4 *)PTR_DAT_00787388);
  *(undefined4 *)(iVar2 + 0x50) = *(undefined4 *)PTR_DAT_0078681c;
  *(undefined4 *)(iVar2 + 0x3c) = *(undefined4 *)PTR_DAT_00786504;
  (**(code **)(**(int **)(iVar2 + 0x30) + 8))(*(int **)(iVar2 + 0x30),local_c);
  FUN_0061e39c(iVar2);
  FUN_0061d6b4(iVar2,&local_10);
  FUN_00405b74(&local_30,local_10);
  FUN_005e5b04(local_30,(int)register0x00000010 + -0x1c);
  puVar1 = puStack_44;
  *in_FS_OFFSET = uStack_4c;
  puStack_44 = &LAB_006ae714;
  puStack_48 = (undefined1 *)0x6ae70c;
  FUN_0061d554(iVar2,uStack_4c,puVar1);
  return;
}

