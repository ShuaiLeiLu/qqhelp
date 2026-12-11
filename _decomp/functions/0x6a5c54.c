// rea decompile_all
// name: FUN_006a5c54
// address: 0x6a5c54
// body: available
// range: 0x6a5c54-0x6a5d05 inclusive
// range: 0x6a5d10-0x6a5d4b inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a5c83 (push 0x6a5d4c followed by fs-segment stack chaining); handler 0x6a5d4c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a5c91 (push 0x6a5d06 followed by fs-segment stack chaining); handler 0x6a5d06 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006a5c54(int param_1)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_6c;
  undefined1 *puStack_68;
  undefined1 *puStack_64;
  undefined4 uStack_60;
  undefined1 *puStack_5c;
  undefined1 *puStack_58;
  undefined4 local_48;
  undefined1 local_44 [8];
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_c;
  undefined4 local_8;
  
  local_48 = 0;
  local_8 = 0;
  local_c = 0;
  puStack_58 = (undefined1 *)0x6a5c78;
  FUN_00405e38(local_44,PTR_DAT_006cc510);
  puStack_5c = &LAB_006a5d4c;
  uStack_60 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_60;
  puStack_68 = &LAB_006a5d06;
  uStack_6c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_6c;
  puStack_64 = local_44 + 0x40;
  puStack_58 = local_44 + 0x40;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_HarvestP_006a5d9c,
               s_http___mc__s_qq_com_cgi_bin_cgi__006a5d64);
  local_3c = *(undefined4 *)(param_1 + 0x20);
  local_38 = *(undefined4 *)(param_1 + 0x24);
  FUN_00405374(local_44,*(undefined4 *)(param_1 + 0x18));
  FUN_0069a0c4(param_1,3,local_44,&local_8);
  FUN_00405b74(&local_48,local_8);
  FUN_005e5b04(local_48,&local_c);
  uVar2 = local_c;
  FUN_006e2554(PTR_DAT_006cc7a8,3,local_44);
  *in_FS_OFFSET = uVar2;
  FUN_00407300(&local_c,uVar2,1);
  puVar1 = puStack_64;
  *in_FS_OFFSET = uStack_6c;
  puStack_64 = &LAB_006a5d53;
  puStack_68 = (undefined1 *)0x6a5d2d;
  FUN_004059e8(&local_48,uStack_6c,puVar1);
  puStack_68 = (undefined1 *)0x6a5d3b;
  FUN_00405f08(local_44,PTR_DAT_006cc510);
  puStack_68 = (undefined1 *)0x6a5d43;
  FUN_00407300(&local_c);
  puStack_68 = (undefined1 *)0x6a5d4b;
  FUN_004052dc(&local_8);
  return;
}

