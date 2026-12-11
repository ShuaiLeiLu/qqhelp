// rea decompile_all
// name: FUN_006b3fdc
// address: 0x6b3fdc
// body: available
// range: 0x6b3fdc-0x6b40cb inclusive
// range: 0x6b40d6-0x6b415f inclusive
// range: 0x6b416a-0x6b4173 inclusive
// range: 0x6b417e-0x6b41b6 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b4015 (push 0x6b41b7 followed by fs-segment stack chaining); handler 0x6b41b7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b4023 (push 0x6b4174 followed by fs-segment stack chaining); handler 0x6b4174 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b404d (push 0x6b40cc followed by fs-segment stack chaining); handler 0x6b40cc lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b40e1 (push 0x6b4160 followed by fs-segment stack chaining); handler 0x6b4160 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006b3fdc(undefined4 param_1)

{
  undefined1 *puVar1;
  int *in_FS_OFFSET;
  undefined1 uVar2;
  undefined4 *puVar3;
  undefined4 *puStack_94;
  undefined1 *puStack_90;
  undefined1 *puStack_8c;
  undefined1 *puStack_88;
  undefined1 *puStack_84;
  int iStack_80;
  undefined1 *puStack_7c;
  undefined1 *puStack_78;
  int iStack_74;
  undefined1 *puStack_70;
  undefined1 *puStack_6c;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined1 local_4c [8];
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_6c = (undefined1 *)0x6b400a;
  local_8 = param_1;
  FUN_00405e38(local_4c,PTR_DAT_006cc510);
  puStack_70 = &LAB_006b41b7;
  iStack_74 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_74;
  puStack_7c = &LAB_006b4174;
  iStack_80 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_80;
  local_44 = 0;
  local_40 = 0;
  local_3c = 0;
  local_38 = 0;
  uVar2 = 1;
  puStack_88 = &LAB_006b40cc;
  puStack_8c = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_8c;
  puStack_90 = (undefined1 *)0x6b4066;
  puStack_84 = local_4c + 0x48;
  puStack_78 = local_4c + 0x48;
  puStack_6c = local_4c + 0x48;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_MCVIPGift_006b4210,
               s_http___mc_qzone_qq_com_cgi_bin_c_006b41d0);
  puStack_90 = (undefined1 *)0x1;
  puStack_94 = &local_c;
  FUN_0069a0c4(local_8,4,local_4c);
  FUN_00405b74(&local_50,local_c);
  FUN_005e5b04(local_50,&local_10);
  (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_006b4220,&local_54);
  FUN_00405cb0(local_54,&DAT_006b4230);
  if ((bool)uVar2) {
    FUN_006e23a0(PTR_DAT_006cc7a8,&LAB_006b423c,0xff);
  }
  *in_FS_OFFSET = (int)puStack_94;
  uVar2 = 1;
  puStack_90 = &LAB_006b4160;
  puStack_94 = (undefined4 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_94;
  puStack_8c = local_4c + 0x48;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_MCVIPGift_006b4210,
               s_https___mc_qzone_qq_com_cgi_bin__006b425c);
  puVar3 = &local_c;
  FUN_0069a0c4(local_8,4,local_4c,puVar3,1);
  FUN_00405b74(&local_58,local_c);
  FUN_005e5b04(local_58,&local_10);
  (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_006b4220,&local_5c);
  FUN_00405cb0(local_5c,&DAT_006b4230);
  if ((bool)uVar2) {
    FUN_006e23a0(PTR_DAT_006cc7a8,&LAB_006b42a0,0xff);
  }
  puVar1 = puStack_7c;
  *in_FS_OFFSET = (int)puVar3;
  *in_FS_OFFSET = (int)puStack_90;
  *in_FS_OFFSET = (int)puStack_84;
  puStack_7c = &LAB_006b41be;
  iStack_80 = 0x6b4198;
  FUN_00405a00(&local_5c,4,puVar1);
  iStack_80 = 0x6b41a6;
  FUN_00405f08(local_4c,PTR_DAT_006cc510);
  iStack_80 = 0x6b41ae;
  FUN_00407300(&local_10);
  iStack_80 = 0x6b41b6;
  FUN_004052dc(&local_c);
  return;
}

