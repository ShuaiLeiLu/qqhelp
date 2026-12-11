// rea decompile_all
// name: FUN_006b1d04
// address: 0x6b1d04
// body: available
// range: 0x6b1d04-0x6b1e71 inclusive
// range: 0x6b1e7c-0x6b1ec4 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b1d3c (push 0x6b1ec5 followed by fs-segment stack chaining); handler 0x6b1ec5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b1d4e (push 0x6b1e72 followed by fs-segment stack chaining); handler 0x6b1e72 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006b1d04(int param_1)

{
  undefined1 *puVar1;
  int iVar2;
  int *in_FS_OFFSET;
  undefined1 uVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  int iStack_a8;
  undefined1 *puStack_a4;
  undefined1 *puStack_a0;
  undefined1 *puStack_9c;
  undefined1 *puStack_98;
  undefined1 *puStack_94;
  undefined4 local_84 [2];
  undefined4 local_7c [2];
  undefined4 local_74;
  undefined4 local_70;
  undefined1 local_6c;
  undefined4 *local_68;
  undefined1 local_64;
  undefined4 *local_60;
  undefined1 local_5c;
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
  undefined1 local_5;
  
  local_58 = 0;
  local_74 = 0;
  local_54 = 0;
  local_50 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_94 = (undefined1 *)0x6b1d31;
  FUN_00405e38(local_4c,PTR_DAT_006cc510);
  puStack_98 = &LAB_006b1ec5;
  puStack_9c = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_9c;
  local_5 = 0;
  uVar3 = 1;
  puStack_a4 = &LAB_006b1e72;
  iStack_a8 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_a8;
  puStack_a0 = local_4c + 0x48;
  puStack_94 = local_4c + 0x48;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_HelpBirdHarvest_006b1f20,
               s_http___mc_qzone_qq_com_cgi_bin_c_006b1ee0);
  local_44 = 0;
  local_40 = 0;
  local_3c = 0;
  local_38 = 0;
  puVar5 = &local_c;
  FUN_0069a0c4(param_1,0x2b,local_4c,puVar5,1);
  FUN_00405b74(&local_50,local_c);
  FUN_005e5b04(local_50,&local_10);
  (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_006b1f34,&local_54);
  FUN_00405cb0(local_54,&DAT_006b1f44);
  if ((bool)uVar3) {
    local_5 = 1;
    puVar4 = &local_58;
    (**(code **)(*local_10 + 0x4c))(local_10,u_name_006b1f4c,&local_74,puVar4);
    local_70 = local_74;
    local_6c = 0xf;
    local_7c[0] = (**(code **)(*local_10 + 0x34))(local_10,&DAT_006b1f5c);
    local_68 = local_7c;
    local_64 = 0x10;
    local_84[0] = (**(code **)(*local_10 + 0x34))(local_10,u_power_006b1f68);
    local_60 = local_84;
    local_5c = 0x10;
    FUN_0040e878(&DAT_006b1f7c,&local_70,2,puVar4);
    FUN_006e23a0(PTR_DAT_006cc7a8,local_58,0xff);
  }
  else {
    iVar2 = FUN_004058e0(&DAT_006b1fac,local_c);
    if (0 < iVar2) {
      *(undefined1 *)(param_1 + 0x145) = 1;
    }
  }
  puVar1 = puStack_9c;
  *in_FS_OFFSET = (int)puVar5;
  *in_FS_OFFSET = (int)puStack_a4;
  puStack_9c = &LAB_006b1ecc;
  puStack_a0 = (undefined1 *)0x6b1e91;
  FUN_004059e8(&local_74,puStack_a4,puVar1);
  puStack_a0 = (undefined1 *)0x6b1e99;
  FUN_004052dc(&local_58);
  puStack_a0 = (undefined1 *)0x6b1ea6;
  FUN_00405a00(&local_54,2);
  puStack_a0 = (undefined1 *)0x6b1eb4;
  FUN_00405f08(local_4c,PTR_DAT_006cc510);
  puStack_a0 = (undefined1 *)0x6b1ebc;
  FUN_00407300(&local_10);
  puStack_a0 = (undefined1 *)0x6b1ec4;
  FUN_004052dc(&local_c);
  return;
}

