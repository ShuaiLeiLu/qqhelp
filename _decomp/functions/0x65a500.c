// rea decompile_all
// name: FUN_0065a500
// address: 0x65a500
// body: available
// range: 0x65a500-0x65a5e5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x65a522 (push 0x65a610 followed by fs-segment stack chaining); handler 0x65a610 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x65a538 (push 0x65a5e6 followed by fs-segment stack chaining); handler 0x65a5e6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0065a500(undefined4 param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 *puVar3;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined1 local_18;
  undefined4 local_14;
  undefined1 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  local_20 = 0;
  local_24 = 0;
  puStack_34 = &LAB_0065a610;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  puStack_3c = (undefined1 *)0x65a52a;
  local_8 = FUN_0061d548();
  puStack_40 = &LAB_0065a5e6;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00405330(local_8 + 0x4c,*(undefined4 *)PTR_DAT_00787388);
  *(undefined4 *)(local_8 + 0x50) = *(undefined4 *)PTR_DAT_0078681c;
  uVar2 = FUN_0065a3ec(param_1);
  *(undefined4 *)(local_8 + 0x3c) = uVar2;
  puVar3 = &local_c;
  FUN_0065a404(param_1,&local_20);
  local_1c = local_20;
  local_18 = 0xb;
  FUN_00403ae8();
  FUN_0040f778(&local_24);
  local_14 = local_24;
  local_10 = 0xb;
  FUN_0040e878(s_https___ssl_ptlogin2_qq_com_chec_0065a628,&local_1c,1,puVar3);
  FUN_00405330(local_8 + 0x38,local_c);
  FUN_0061e394(local_8);
  FUN_0061d6b4(local_8,param_2);
  puVar1 = puStack_3c;
  *in_FS_OFFSET = uStack_44;
  puStack_3c = &LAB_0065a5ed;
  puStack_40 = (undefined1 *)0x65a5e5;
  FUN_0061d554(local_8,uStack_44,puVar1);
  return;
}

