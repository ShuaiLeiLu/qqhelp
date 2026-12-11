// rea decompile_all
// name: FUN_006bc24c
// address: 0x6bc24c
// body: available
// range: 0x6bc24c-0x6bc39c inclusive
// range: 0x6bc3a7-0x6bc3fc inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6bc294 (push 0x6bc3fd followed by fs-segment stack chaining); handler 0x6bc3fd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6bc2a2 (push 0x6bc39d followed by fs-segment stack chaining); handler 0x6bc39d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006bc24c(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 int param_5)

{
  int iVar1;
  undefined1 *puVar2;
  int *in_FS_OFFSET;
  undefined1 uVar3;
  undefined4 *puVar4;
  int iStack_7c;
  undefined1 *puStack_78;
  undefined1 *puStack_74;
  undefined1 *puStack_70;
  undefined1 *puStack_6c;
  undefined1 *puStack_68;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined1 local_4c [8];
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_28;
  undefined4 local_24;
  int local_1c;
  int *local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  iVar1 = param_5;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = (int *)0x0;
  puStack_68 = (undefined1 *)0x6bc27b;
  local_8 = param_3;
  FUN_0040578c(param_4);
  puStack_68 = (undefined1 *)0x6bc289;
  FUN_00405e38(local_4c,PTR_DAT_006cc510);
  puStack_6c = &LAB_006bc3fd;
  puStack_70 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_70;
  uVar3 = 1;
  puStack_78 = &LAB_006bc39d;
  iStack_7c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_7c;
  puStack_74 = local_4c + 0x48;
  puStack_68 = local_4c + 0x48;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_MCHBookDian_006bc450,
               s_http___mc_qzone_qq_com_cgi_bin_c_006bc418);
  local_44 = 0;
  local_40 = 0;
  local_3c = 0;
  local_38 = 0;
  local_24 = local_8;
  local_1c = iVar1;
  puVar4 = &local_c;
  local_28 = param_2;
  FUN_0069a0c4(param_1,0x57,local_4c,puVar4,1);
  FUN_00405b74(&local_50,local_c);
  FUN_005e5b04(local_50,&local_14);
  (**(code **)(*local_14 + 0x4c))(local_14,u_ecode_006bc460,&local_54);
  FUN_00405cb0(local_54,&DAT_006bc470);
  if ((bool)uVar3) {
    if (iVar1 == 1) {
      FUN_00405374(&local_10,&DAT_006bc47c);
    }
    else if (iVar1 == 2) {
      FUN_00405374(&local_10,&DAT_006bc48c);
    }
    FUN_0040565c(&local_58,5);
    FUN_006e23a0(PTR_DAT_006cc7a8,local_58,0xff);
  }
  else {
    FUN_006e23a0(PTR_DAT_006cc7a8,local_c,0);
  }
  iVar1 = iStack_7c;
  *in_FS_OFFSET = (int)puVar4;
  iStack_7c = 0x6bc3af;
  FUN_00407300(&local_14,puVar4,iVar1);
  puVar2 = puStack_70;
  *in_FS_OFFSET = (int)puStack_78;
  puStack_70 = &LAB_006bc404;
  puStack_74 = (undefined1 *)0x6bc3c4;
  FUN_004052dc(&local_58,puStack_78,puVar2);
  puStack_74 = (undefined1 *)0x6bc3d1;
  FUN_00405a00(&local_54,2);
  puStack_74 = (undefined1 *)0x6bc3df;
  FUN_00405f08(local_4c,PTR_DAT_006cc510);
  puStack_74 = (undefined1 *)0x6bc3e7;
  FUN_00407300(&local_14);
  puStack_74 = (undefined1 *)0x6bc3f4;
  FUN_00405300(&local_10,2);
  puStack_74 = (undefined1 *)0x6bc3fc;
  FUN_004052dc(&param_4);
  return;
}

