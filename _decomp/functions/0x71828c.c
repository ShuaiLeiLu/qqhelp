// rea decompile_all
// name: FUN_0071828c
// address: 0x71828c
// body: available
// range: 0x71828c-0x7183fc inclusive
// range: 0x718407-0x71844c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7182cc (push 0x71844d followed by fs-segment stack chaining); handler 0x71844d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7182de (push 0x7183fd followed by fs-segment stack chaining); handler 0x7183fd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0071828c(int param_1,int param_2,int param_3,int param_4)

{
  undefined1 *puVar1;
  undefined2 extraout_var;
  int *in_FS_OFFSET;
  undefined1 uVar2;
  undefined4 *puVar3;
  int iStack_ac;
  undefined1 *puStack_a8;
  undefined1 *puStack_a4;
  undefined1 *puStack_a0;
  undefined1 *puStack_9c;
  undefined1 *puStack_98;
  undefined4 local_88;
  undefined1 local_84;
  undefined4 local_80;
  undefined1 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined1 local_6c [8];
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  int local_34;
  int local_30;
  int *local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined1 local_9;
  undefined4 local_8;
  
  local_78 = 0;
  local_74 = 0;
  local_70 = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = (int *)0x0;
  puStack_98 = (undefined1 *)0x7182c1;
  local_8 = param_3;
  FUN_00405e38(local_6c,PTR_DAT_006cc4e0);
  puStack_9c = &LAB_0071844d;
  puStack_a0 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_a0;
  local_9 = 0;
  uVar2 = 1;
  puStack_a8 = &LAB_007183fd;
  iStack_ac = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_ac;
  local_64 = 0;
  local_60 = 0;
  local_5c = 0;
  local_58 = 0;
  local_48 = param_2 >> 0x1f;
  local_30 = local_8 >> 0x1f;
  local_34 = local_8;
  local_40 = param_4 >> 0x1f;
  local_44 = param_4;
  puStack_a4 = local_6c + 0x68;
  puStack_98 = local_6c + 0x68;
  local_4c = param_2;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCFishPutIn_007184a8,
               s_http___nc_qzone_qq_com_cgi_bin_c_00718468);
  puVar3 = &local_10;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0xc0),local_6c,puVar3,1);
  FUN_00405b74(&local_70,local_10);
  FUN_005e5b04(local_70,&local_18);
  (**(code **)(*local_18 + 0x4c))(local_18,u_ecode_007184b8,&local_74);
  FUN_00405cb0(local_74,&DAT_007184c8);
  if ((bool)uVar2) {
    local_9 = 1;
    if (param_2 == 1) {
      FUN_00405374(&local_14,&DAT_007184d4);
    }
    else if (param_2 == 2) {
      FUN_00405374(&local_14,&DAT_007184e4);
    }
    local_88 = *(undefined4 *)(*(int *)(*(int *)(param_1 + 0xc0) + 0xc + local_8 * 0x40) + 4);
    local_84 = 0xb;
    local_80 = local_14;
    local_7c = 0xb;
    FUN_0040e878(&DAT_007184f4,&local_88,1,&local_78);
    FUN_006d28f8(PTR_DAT_006cc754,local_78,0xff);
  }
  puVar1 = puStack_a0;
  *in_FS_OFFSET = (int)puVar3;
  *in_FS_OFFSET = (int)puStack_a8;
  puStack_a0 = &LAB_00718454;
  puStack_a4 = (undefined1 *)0x71841c;
  FUN_004052dc(&local_78,puStack_a8,puVar1);
  puStack_a4 = (undefined1 *)0x718429;
  FUN_00405a00(&local_74,2);
  puStack_a4 = (undefined1 *)0x718437;
  FUN_00405f08(local_6c,PTR_DAT_006cc4e0);
  puStack_a4 = (undefined1 *)0x71843f;
  FUN_00407300(&local_18);
  puStack_a4 = (undefined1 *)0x71844c;
  FUN_00405300(&local_14,2);
  return;
}

