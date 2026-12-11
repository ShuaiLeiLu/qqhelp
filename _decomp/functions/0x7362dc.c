// rea decompile_all
// name: FUN_007362dc
// address: 0x7362dc
// body: available
// range: 0x7362dc-0x736496 inclusive
// range: 0x7364a1-0x7364ee inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x73631a (push 0x7364ef followed by fs-segment stack chaining); handler 0x7364ef lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x736328 (push 0x736497 followed by fs-segment stack chaining); handler 0x736497 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_007362dc(int param_1)

{
  int iVar1;
  undefined1 *puVar2;
  undefined2 extraout_var;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar3;
  undefined4 in_stack_ffffff58;
  undefined4 uVar4;
  undefined4 *puVar5;
  undefined4 uStack_9c;
  undefined4 uStack_98;
  undefined1 *puStack_94;
  undefined1 *puStack_90;
  undefined4 uStack_8c;
  undefined1 *puStack_88;
  undefined1 *puStack_84;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined1 local_5c [8];
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  int *local_c;
  undefined4 local_8;
  
  local_68 = 0;
  local_6c = 0;
  local_70 = 0;
  local_74 = 0;
  local_64 = 0;
  local_60 = 0;
  local_8 = 0;
  local_c = (int *)0x0;
  puStack_84 = (undefined1 *)0x73630f;
  FUN_00405e38(local_5c,PTR_DAT_006cc4e0);
  puStack_88 = &LAB_007364ef;
  uStack_8c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_8c;
  puStack_94 = &LAB_00736497;
  uStack_98 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_98;
  uVar3 = *(int *)(param_1 + 0x358) == 5;
  if (*(int *)(param_1 + 0x358) < 5) {
    uStack_9c = 0;
    iVar1 = **(int **)(*(int *)PTR_DAT_00786530 + 4);
    puStack_90 = local_5c + 0x58;
    puStack_84 = local_5c + 0x58;
    (**(code **)(iVar1 + 0x38))
              (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoDown5Edt_00736504,iVar1,999);
    (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x30))
              (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoDown5_00736524,1);
    (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x30))
              (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoDown5Blood_0073653c,1);
    uVar4 = 10;
    iVar1 = **(int **)(*(int *)PTR_DAT_00786530 + 4);
    (**(code **)(iVar1 + 0x38))
              (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoDown5BloodEdt_00736560,iVar1,10,0);
    *in_FS_OFFSET = uVar4;
  }
  else {
    local_54 = 0;
    local_50 = 0;
    local_4c = 0;
    local_48 = 0;
    puStack_90 = local_5c + 0x58;
    puStack_84 = local_5c + 0x58;
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCMPTowerDown_007365d0,
                 s_http___nc_qzone_qq_com_cgi_bin_m_0073658c);
    uStack_9c = 1;
    puVar5 = &local_8;
    FUN_006ebda4(param_1,CONCAT22(extraout_var,0xae),local_5c);
    FUN_00405b74(&local_60,local_8);
    FUN_005e5b04(local_60,&local_c);
    (**(code **)(*local_c + 0x4c))(local_c,u_ecode_007365e4,&local_64);
    FUN_00405cb0(local_64,&DAT_007365f4);
    if ((bool)uVar3) {
      *(int *)(param_1 + 0x358) = *(int *)(param_1 + 0x358) + -5;
      FUN_0040d0a8(*(undefined4 *)(param_1 + 0x358),&local_6c);
      FUN_0040d0a8(*(undefined4 *)(param_1 + 0x35c),&local_70);
      FUN_0040d0a8(*(undefined4 *)(param_1 + 0x358),&local_74);
      FUN_0040565c(&local_68,8);
      FUN_006d28f8(PTR_DAT_006cc754,local_68,0xff);
    }
    *in_FS_OFFSET = in_stack_ffffff58;
    FUN_00407300(&local_c,in_stack_ffffff58,puVar5);
  }
  puVar2 = puStack_94;
  *in_FS_OFFSET = uStack_9c;
  puStack_94 = &LAB_007364f6;
  uStack_98 = 0x7364c3;
  FUN_00405300(&local_74,4,puVar2);
  uStack_98 = 0x7364d0;
  FUN_00405a00(&local_64,2);
  uStack_98 = 0x7364de;
  FUN_00405f08(local_5c,PTR_DAT_006cc4e0);
  uStack_98 = 0x7364e6;
  FUN_00407300(&local_c);
  uStack_98 = 0x7364ee;
  FUN_004052dc(&local_8);
  return;
}

