// rea decompile_all
// name: FUN_006ad9b0
// address: 0x6ad9b0
// body: available
// range: 0x6ad9b0-0x6ada4a inclusive
// range: 0x6ada55-0x6ada90 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ad9df (push 0x6ada91 followed by fs-segment stack chaining); handler 0x6ada91 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ad9ed (push 0x6ada4b followed by fs-segment stack chaining); handler 0x6ada4b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006ad9b0(undefined4 param_1)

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
  undefined1 local_44 [56];
  undefined4 local_c;
  undefined4 local_8;
  
  local_48 = 0;
  local_8 = 0;
  local_c = 0;
  puStack_58 = (undefined1 *)0x6ad9d4;
  FUN_00405e38(local_44,PTR_DAT_006cc510);
  puStack_5c = &LAB_006ada91;
  uStack_60 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_60;
  puStack_68 = &LAB_006ada4b;
  uStack_6c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_6c;
  puStack_64 = local_44 + 0x40;
  puStack_58 = local_44 + 0x40;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_SaleAllCub_006adadc,
               s_http___mc_qzone_qq_com_cgi_bin_c_006adaa8);
  FUN_0069a0c4(param_1,0x47,local_44,&local_8);
  FUN_00405b74(&local_48,local_8);
  FUN_005e5b04(local_48,&local_c);
  uVar2 = local_c;
  FUN_006e2554(PTR_DAT_006cc7a8,0x47,local_44);
  *in_FS_OFFSET = uVar2;
  FUN_00407300(&local_c,uVar2,1);
  puVar1 = puStack_64;
  *in_FS_OFFSET = uStack_6c;
  puStack_64 = &LAB_006ada98;
  puStack_68 = (undefined1 *)0x6ada72;
  FUN_004059e8(&local_48,uStack_6c,puVar1);
  puStack_68 = (undefined1 *)0x6ada80;
  FUN_00405f08(local_44,PTR_DAT_006cc510);
  puStack_68 = (undefined1 *)0x6ada88;
  FUN_00407300(&local_c);
  puStack_68 = (undefined1 *)0x6ada90;
  FUN_004052dc(&local_8);
  return;
}

