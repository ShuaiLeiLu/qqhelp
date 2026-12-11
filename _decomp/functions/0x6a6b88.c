// rea decompile_all
// name: FUN_006a6b88
// address: 0x6a6b88
// body: available
// range: 0x6a6b88-0x6a6c2c inclusive
// range: 0x6a6c37-0x6a6c72 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a6bb7 (push 0x6a6c73 followed by fs-segment stack chaining); handler 0x6a6c73 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a6bc5 (push 0x6a6c2d followed by fs-segment stack chaining); handler 0x6a6c2d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006a6b88(undefined4 param_1)

{
  int iVar1;
  undefined1 *puVar2;
  int *in_FS_OFFSET;
  undefined1 uVar3;
  undefined4 *puVar4;
  int iStack_6c;
  undefined1 *puStack_68;
  undefined1 *puStack_64;
  undefined1 *puStack_60;
  undefined1 *puStack_5c;
  undefined1 *puStack_58;
  undefined4 local_48;
  undefined1 local_44 [56];
  int *local_c;
  undefined4 local_8;
  
  local_48 = 0;
  local_8 = 0;
  local_c = (int *)0x0;
  puStack_58 = (undefined1 *)0x6a6bac;
  FUN_00405e38(local_44,PTR_DAT_006cc510);
  puStack_5c = &LAB_006a6c73;
  puStack_60 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_60;
  uVar3 = 1;
  puStack_68 = &LAB_006a6c2d;
  iStack_6c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_6c;
  puStack_64 = local_44 + 0x40;
  puStack_58 = local_44 + 0x40;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_MCVIP_006a6cc4,
               s_http___mc_qzone_qq_com_cgi_bin_c_006a6c8c);
  puVar4 = &local_8;
  FUN_0069a0c4(param_1,0x41,local_44,puVar4,1);
  (**(code **)(*local_c + 0x4c))(local_c,u_ecode_006a6cd0,&local_48);
  FUN_00405cb0(local_48,&DAT_006a6ce0);
  if ((bool)uVar3) {
    FUN_006e23a0(PTR_DAT_006cc7a8,&DAT_006a6cec,0xff);
  }
  iVar1 = iStack_6c;
  *in_FS_OFFSET = (int)puVar4;
  iStack_6c = 0x6a6c3f;
  FUN_00407300(&local_c,puVar4,iVar1);
  puVar2 = puStack_60;
  *in_FS_OFFSET = (int)puStack_68;
  puStack_60 = &LAB_006a6c7a;
  puStack_64 = (undefined1 *)0x6a6c54;
  FUN_004059e8(&local_48,puStack_68,puVar2);
  puStack_64 = (undefined1 *)0x6a6c62;
  FUN_00405f08(local_44,PTR_DAT_006cc510);
  puStack_64 = (undefined1 *)0x6a6c6a;
  FUN_00407300(&local_c);
  puStack_64 = (undefined1 *)0x6a6c72;
  FUN_004052dc(&local_8);
  return;
}

