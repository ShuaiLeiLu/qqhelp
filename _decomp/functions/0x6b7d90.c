// rea decompile_all
// name: FUN_006b7d90
// address: 0x6b7d90
// body: available
// range: 0x6b7d90-0x6b7f75 inclusive
// range: 0x6b7f80-0x6b7fd5 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b7dce (push 0x6b7fd6 followed by fs-segment stack chaining); handler 0x6b7fd6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b7de0 (push 0x6b7f76 followed by fs-segment stack chaining); handler 0x6b7f76 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006b7d90(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  undefined1 *puVar2;
  undefined4 uVar3;
  int *in_FS_OFFSET;
  undefined1 uVar4;
  undefined4 *puVar5;
  int iStack_a0;
  undefined1 *puStack_9c;
  undefined1 *puStack_98;
  undefined1 *puStack_94;
  undefined1 *puStack_90;
  undefined1 *puStack_8c;
  undefined4 local_7c;
  undefined1 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined1 local_6c;
  int local_68;
  undefined1 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined1 local_54 [8];
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  int local_38;
  int local_1c;
  int *local_18;
  undefined4 local_14;
  int local_10;
  undefined4 local_c;
  undefined1 local_5;
  
  local_74 = 0;
  local_60 = 0;
  local_5c = 0;
  local_58 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = (int *)0x0;
  puStack_8c = (undefined1 *)0x6b7dc3;
  FUN_00405e38(local_54,PTR_DAT_006cc510);
  puStack_90 = &LAB_006b7fd6;
  puStack_94 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_94;
  local_5 = 0;
  puStack_9c = &LAB_006b7f76;
  iStack_a0 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_a0;
  local_4c = 0;
  local_48 = 0;
  local_44 = 0;
  local_40 = 0;
  puStack_98 = local_54 + 0x50;
  puStack_8c = local_54 + 0x50;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_MCFullBag_006b8030,
               s_http___mc_qzone_qq_com_cgi_bin_c_006b7ff0);
  local_38 = param_1 + -0x15e;
  uVar4 = local_38 == 0;
  puVar5 = &local_c;
  FUN_0069a0c4(*(undefined4 *)(param_4 + -4),0x3c,local_54,puVar5,1);
  FUN_00405b74(&local_58,local_c);
  FUN_005e5b04(local_58,&local_18);
  (**(code **)(*local_18 + 0x4c))(local_18,u_ecode_006b8040,&local_5c);
  FUN_00405cb0(local_5c,&DAT_006b8050);
  if ((bool)uVar4) {
    local_5 = 1;
    FUN_004052dc(&local_10);
    if (param_1 == 0x15e) {
      FUN_00405374(&local_14,&DAT_006b805c);
    }
    else if (param_1 == 0x15f) {
      FUN_00405374(&local_14,&DAT_006b8070);
    }
    else if (param_1 == 0x160) {
      FUN_00405374(&local_14,&DAT_006b8084);
    }
    else if (param_1 == 0x161) {
      FUN_00405374(&local_14,&DAT_006b8098);
    }
    uVar3 = (**(code **)(*local_18 + 0x34))(local_18,&DAT_006b80a8);
    local_1c = FUN_00698d4c(*(undefined4 *)PTR_DAT_007871f4,uVar3);
    if (local_1c != 0) {
      FUN_00405374(&local_10,*(undefined4 *)(local_1c + 8));
    }
    if (local_10 == 0) {
      local_7c = local_14;
      local_78 = 0xb;
      FUN_0040e878(&DAT_006b80d0,&local_7c,0,&local_74);
      FUN_006e23a0(PTR_DAT_006cc7a8,local_74,0xff);
    }
    else {
      local_70 = local_14;
      local_6c = 0xb;
      local_68 = local_10;
      local_64 = 0xb;
      FUN_0040e878(&DAT_006b80b8,&local_70,1,&local_60);
      FUN_006e23a0(PTR_DAT_006cc7a8,local_60,0xff);
    }
  }
  iVar1 = iStack_a0;
  *in_FS_OFFSET = (int)puVar5;
  iStack_a0 = 0x6b7f88;
  FUN_00407300(&local_18,puVar5,iVar1);
  puVar2 = puStack_94;
  *in_FS_OFFSET = (int)puStack_9c;
  puStack_94 = &LAB_006b7fdd;
  puStack_98 = (undefined1 *)0x6b7f9d;
  FUN_004052dc(&local_74,puStack_9c,puVar2);
  puStack_98 = (undefined1 *)0x6b7fa5;
  FUN_004052dc(&local_60);
  puStack_98 = (undefined1 *)0x6b7fb2;
  FUN_00405a00(&local_5c,2);
  puStack_98 = (undefined1 *)0x6b7fc0;
  FUN_00405f08(local_54,PTR_DAT_006cc510);
  puStack_98 = (undefined1 *)0x6b7fc8;
  FUN_00407300(&local_18);
  puStack_98 = (undefined1 *)0x6b7fd5;
  FUN_00405300(&local_14,3);
  return;
}

