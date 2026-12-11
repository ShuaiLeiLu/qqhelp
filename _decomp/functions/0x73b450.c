// rea decompile_all
// name: FUN_0073b450
// address: 0x73b450
// body: available
// range: 0x73b450-0x73b608 inclusive
// range: 0x73b613-0x73b65b inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x73b48a (push 0x73b65c followed by fs-segment stack chaining); handler 0x73b65c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x73b49d (push 0x73b609 followed by fs-segment stack chaining); handler 0x73b609 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0073b450(int param_1,int param_2)

{
  int iVar1;
  undefined1 *puVar2;
  undefined4 uVar3;
  undefined2 extraout_var;
  int *in_FS_OFFSET;
  undefined1 uVar4;
  undefined4 *puVar5;
  int iStack_c4;
  undefined1 *puStack_c0;
  undefined1 *puStack_bc;
  undefined1 *puStack_b8;
  undefined1 *puStack_b4;
  undefined1 *puStack_b0;
  int local_a0;
  undefined1 local_9c;
  undefined4 local_98;
  undefined1 local_94;
  undefined4 local_90;
  undefined1 local_8c;
  undefined4 local_88;
  undefined1 local_84;
  undefined4 local_80;
  undefined1 local_7c;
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
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_70 = 0;
  local_6c = 0;
  local_68 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_b0 = (undefined1 *)0x73b47f;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_b4 = &LAB_0073b65c;
  puStack_b8 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_b8;
  local_8 = 0;
  uVar4 = 1;
  puStack_c0 = &LAB_0073b609;
  iStack_c4 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_c4;
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  local_44 = param_2 + 1;
  local_40 = local_44 >> 0x1f;
  puStack_bc = local_64 + 0x60;
  puStack_b0 = local_64 + 0x60;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCQTGetOil_0073b6c0,
               s_http___nc_qzone_qq_com_cgi_bin_e_0073b678);
  puVar5 = &local_c;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0x61),local_64,puVar5,1);
  FUN_00405b74(&local_68,local_c);
  FUN_005e5b04(local_68,&local_10);
  (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_0073b6d0,&local_6c);
  FUN_00405cb0(local_6c,&DAT_0073b6e0);
  if ((bool)uVar4) {
    local_8 = (**(code **)(*local_10 + 0x34))(local_10,&DAT_0073b6e8);
    *(undefined1 *)(param_1 + 0x29c) = 0;
    *(int *)(param_1 + 0x2c8) = *(int *)(param_1 + 0x2c8) + local_8;
    *(int *)(param_1 + 0x2a0) = *(int *)(param_1 + 0x2a0) + local_8;
    uVar3 = (**(code **)(*local_10 + 0x34))(local_10,u_vt1579_0073b6f4);
    *(undefined4 *)(param_1 + 0x2cc) = uVar3;
    local_88 = (**(code **)(*local_10 + 0x34))(local_10,u_vt1580_0073b708);
    *(undefined4 *)(param_1 + 0x2d0) = local_88;
    local_a0 = local_8;
    local_9c = 0;
    local_98 = *(undefined4 *)(param_1 + 0x2a0);
    local_94 = 0;
    local_90 = *(undefined4 *)(param_1 + 0x2cc);
    local_8c = 0;
    local_84 = 0;
    local_80 = *(undefined4 *)(param_1 + 0x2c0);
    local_7c = 0;
    local_78 = *(undefined4 *)(param_1 + 0x2c8);
    local_74 = 0;
    FUN_0040e878(&LAB_0073b720,&local_a0,5,&local_70);
    FUN_006d28f8(PTR_DAT_006cc754,local_70,0xff0000);
  }
  iVar1 = iStack_c4;
  *in_FS_OFFSET = (int)puVar5;
  iStack_c4 = 0x73b61b;
  FUN_00407300(&local_10,puVar5,iVar1);
  puVar2 = puStack_b8;
  *in_FS_OFFSET = (int)puStack_c0;
  puStack_b8 = &LAB_0073b663;
  puStack_bc = (undefined1 *)0x73b630;
  FUN_004052dc(&local_70,puStack_c0,puVar2);
  puStack_bc = (undefined1 *)0x73b63d;
  FUN_00405a00(&local_6c,2);
  puStack_bc = (undefined1 *)0x73b64b;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_bc = (undefined1 *)0x73b653;
  FUN_00407300(&local_10);
  puStack_bc = (undefined1 *)0x73b65b;
  FUN_004052dc(&local_c);
  return;
}

