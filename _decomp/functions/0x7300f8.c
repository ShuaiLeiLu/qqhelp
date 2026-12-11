// rea decompile_all
// name: FUN_007300f8
// address: 0x7300f8
// body: available
// range: 0x7300f8-0x7302a2 inclusive
// range: 0x7302ad-0x730312 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x73013e (push 0x730313 followed by fs-segment stack chaining); handler 0x730313 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x73015d (push 0x7302a3 followed by fs-segment stack chaining); handler 0x7302a3 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_007300f8(int param_1,int param_2)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  undefined2 extraout_var;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar3;
  undefined4 *puVar4;
  undefined *puVar5;
  undefined4 uStack_a8;
  undefined1 *puStack_a4;
  undefined1 *puStack_a0;
  undefined4 uStack_9c;
  undefined1 *puStack_98;
  undefined1 *puStack_94;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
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
  undefined1 local_5;
  
  local_70 = 0;
  local_74 = 0;
  local_78 = 0;
  local_84 = 0;
  local_7c = 0;
  local_80 = 0;
  local_6c = 0;
  local_68 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_94 = (undefined1 *)0x730133;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_98 = &LAB_00730313;
  uStack_9c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_9c;
  local_5 = 0;
  puStack_94 = local_64 + 0x60;
  if (0 < *(int *)(param_1 + 0x338)) {
    uVar3 = 1;
    puStack_a4 = &LAB_007302a3;
    uStack_a8 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_a8;
    local_5c = 0;
    local_58 = 0;
    local_54 = 0;
    local_50 = 0;
    local_40 = param_2 >> 0x1f;
    puStack_a0 = local_64 + 0x60;
    puStack_94 = local_64 + 0x60;
    local_44 = param_2;
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCMPUseTool_00730370,
                 s_http___nc_qzone_qq_com_cgi_bin_m_0073032c);
    FUN_006ebda4(param_1,CONCAT22(extraout_var,0x83),local_64,&local_c,1);
    FUN_00405b74(&local_68,local_c);
    FUN_005e5b04(local_68,&local_10);
    (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_00730380,&local_6c);
    FUN_00405cb0(local_6c,&DAT_00730390);
    if ((bool)uVar3) {
      local_5 = 1;
      puVar5 = &DAT_0073039c;
      FUN_0040d0a8(param_2,&local_7c);
      (**(code **)(*local_10 + 0x34))
                (local_10,u_vt2537_007303d0,*local_10,*(int *)(param_1 + 0x338),
                 *(int *)(param_1 + 0x338) >> 0x1f,&LAB_007303b4,local_7c,puVar5);
      FUN_0040d194(&local_80);
      puVar5 = &DAT_007303e8;
      uVar2 = local_80;
      FUN_0040565c(&local_78,5);
      FUN_00405b74(&local_74,local_78);
      puVar4 = &local_74;
      (**(code **)(*local_10 + 0x4c))(local_10,u_vt2537_007303d0,&local_84,puVar4,puVar5,uVar2);
      FUN_00405ba0(puVar4,local_84);
      FUN_00405564(&local_70,local_74);
      FUN_006d28f8(PTR_DAT_006cc754,local_70,0xff);
      uVar2 = (**(code **)(*local_10 + 0x34))(local_10,u_vt2537_007303d0);
      *(undefined4 *)(param_1 + 0x338) = uVar2;
    }
    puVar1 = puStack_a0;
    *in_FS_OFFSET = uStack_a8;
    puStack_a0 = (undefined1 *)0x7302b5;
    FUN_00407300(&local_10,uStack_a8,puVar1);
  }
  puVar1 = puStack_94;
  *in_FS_OFFSET = uStack_9c;
  puStack_94 = &LAB_0073031a;
  puStack_98 = (undefined1 *)0x7302ca;
  FUN_004059e8(&local_84,uStack_9c,puVar1);
  puStack_98 = (undefined1 *)0x7302d7;
  FUN_00405300(&local_80,3);
  puStack_98 = (undefined1 *)0x7302df;
  FUN_004059e8(&local_74);
  puStack_98 = (undefined1 *)0x7302e7;
  FUN_004052dc(&local_70);
  puStack_98 = (undefined1 *)0x7302f4;
  FUN_00405a00(&local_6c,2);
  puStack_98 = (undefined1 *)0x730302;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_98 = (undefined1 *)0x73030a;
  FUN_00407300(&local_10);
  puStack_98 = (undefined1 *)0x730312;
  FUN_004052dc(&local_c);
  return;
}

