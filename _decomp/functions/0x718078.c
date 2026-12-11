// rea decompile_all
// name: FUN_00718078
// address: 0x718078
// body: available
// range: 0x718078-0x71819e inclusive
// range: 0x7181a9-0x7181e9 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7180af (push 0x7181ea followed by fs-segment stack chaining); handler 0x7181ea lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7180c1 (push 0x71819f followed by fs-segment stack chaining); handler 0x71819f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00718078(undefined4 param_1,int param_2)

{
  undefined1 *puVar1;
  undefined2 extraout_var;
  int *in_FS_OFFSET;
  undefined1 uVar2;
  undefined4 *puVar3;
  int iStack_9c;
  undefined1 *puStack_98;
  undefined1 *puStack_94;
  undefined1 *puStack_90;
  undefined1 *puStack_8c;
  undefined1 *puStack_88;
  undefined4 local_78;
  undefined1 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  int local_44;
  int local_40;
  int local_14;
  int *local_10;
  undefined4 local_c;
  undefined1 local_5;
  
  local_70 = 0;
  local_6c = 0;
  local_68 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_88 = (undefined1 *)0x7180a4;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_8c = &LAB_007181ea;
  puStack_90 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_90;
  local_5 = 0;
  uVar2 = 1;
  puStack_98 = &LAB_0071819f;
  iStack_9c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_9c;
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  local_40 = param_2 >> 0x1f;
  puStack_94 = local_64 + 0x60;
  puStack_88 = local_64 + 0x60;
  local_44 = param_2;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCFishMaker_00718248,
               s_http___nc_qzone_qq_com_cgi_bin_c_00718204);
  puVar3 = &local_c;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0xc2),local_64,puVar3,1);
  FUN_00405b74(&local_68,local_c);
  FUN_005e5b04(local_68,&local_10);
  (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_00718258,&local_6c);
  FUN_00405cb0(local_6c,&DAT_00718268);
  if ((bool)uVar2) {
    local_5 = 1;
    local_14 = FUN_006c2724(*(undefined4 *)PTR_DAT_00787630,param_2);
    if (local_14 != 0) {
      local_78 = *(undefined4 *)(local_14 + 4);
      local_74 = 0xb;
      FUN_0040e878(&DAT_00718274,&local_78,0,&local_70);
      FUN_006d28f8(PTR_DAT_006cc754,local_70,0xff);
    }
  }
  puVar1 = puStack_90;
  *in_FS_OFFSET = (int)puVar3;
  *in_FS_OFFSET = (int)puStack_98;
  puStack_90 = &LAB_007181f1;
  puStack_94 = (undefined1 *)0x7181be;
  FUN_004052dc(&local_70,puStack_98,puVar1);
  puStack_94 = (undefined1 *)0x7181cb;
  FUN_00405a00(&local_6c,2);
  puStack_94 = (undefined1 *)0x7181d9;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_94 = (undefined1 *)0x7181e1;
  FUN_00407300(&local_10);
  puStack_94 = (undefined1 *)0x7181e9;
  FUN_004052dc(&local_c);
  return;
}

