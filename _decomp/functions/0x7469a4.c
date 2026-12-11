// rea decompile_all
// name: FUN_007469a4
// address: 0x7469a4
// body: available
// range: 0x7469a4-0x746afd inclusive
// range: 0x746b08-0x746b48 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7469e0 (push 0x746b49 followed by fs-segment stack chaining); handler 0x746b49 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7469f2 (push 0x746afe followed by fs-segment stack chaining); handler 0x746afe lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_007469a4(undefined4 param_1,undefined4 param_2,int param_3)

{
  undefined1 *puVar1;
  undefined2 extraout_var;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar2;
  int *piStackY_a4;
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
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  int local_44;
  int local_40;
  undefined4 local_30;
  int *local_10;
  undefined4 local_c;
  undefined1 local_5;
  
  local_74 = 0;
  local_70 = 0;
  local_6c = 0;
  local_68 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_84 = (undefined1 *)0x7469d5;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_88 = &LAB_00746b49;
  uStack_8c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_8c;
  local_5 = 0;
  uVar2 = 1;
  puStack_94 = &LAB_00746afe;
  uStack_98 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_98;
  puStack_90 = local_64 + 0x60;
  puStack_84 = local_64 + 0x60;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCTimePlant_00746ba8,
               s_https___nc__s_qq_com_cgi_bin_cgi_00746b64);
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  local_40 = param_3 >> 0x1f;
  local_44 = param_3;
  local_30 = param_2;
  FUN_006ebda4(param_1,CONCAT22((short)(param_3 >> 0x1f),0x52),local_64,&local_c);
  FUN_00405b74(&local_68,local_c);
  FUN_005e5b04(local_68,&local_10);
  (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_00746bb8,&local_6c);
  FUN_00405cb0(local_6c,&DAT_00746bc8);
  if ((bool)uVar2) {
    local_5 = 1;
    piStackY_a4 = local_10;
    FUN_006d2aac(PTR_DAT_006cc754,CONCAT22(extraout_var,0x52),local_64);
  }
  else {
    piStackY_a4 = (int *)0x746aa7;
    (**(code **)(*local_10 + 0x4c))(local_10,u_direction_00746bd0,&local_70);
    FUN_00405cb0(local_70,&DAT_00746be8);
    if ((bool)uVar2) {
      FUN_006fc5f0(param_1);
    }
    else {
      (**(code **)(*local_10 + 0x4c))(local_10,u_direction_00746bd0,&local_74);
      FUN_00405cb0(local_74,&DAT_00746bf8);
      if ((bool)uVar2) {
        (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x30))
                  (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_NCToday_FreshTimeExp_00746c0c,1);
      }
    }
  }
  *in_FS_OFFSET = piStackY_a4;
  FUN_00407300(&local_10,piStackY_a4,1);
  puVar1 = puStack_90;
  *in_FS_OFFSET = uStack_98;
  puStack_90 = &LAB_00746b50;
  puStack_94 = (undefined1 *)0x746b2a;
  FUN_00405a00(&local_74,4,puVar1);
  puStack_94 = (undefined1 *)0x746b38;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_94 = (undefined1 *)0x746b40;
  FUN_00407300(&local_10);
  puStack_94 = (undefined1 *)0x746b48;
  FUN_004052dc(&local_c);
  return;
}

