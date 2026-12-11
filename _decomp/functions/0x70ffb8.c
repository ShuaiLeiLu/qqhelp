// rea decompile_all
// name: FUN_0070ffb8
// address: 0x70ffb8
// body: available
// range: 0x70ffb8-0x71033e inclusive
// range: 0x710349-0x71039c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x70fff0 (push 0x71039d followed by fs-segment stack chaining); handler 0x71039d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x70fffe (push 0x71033f followed by fs-segment stack chaining); handler 0x71033f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0070ffb8(int param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  undefined2 extraout_var;
  undefined4 extraout_EDX;
  int extraout_EDX_00;
  int *in_FS_OFFSET;
  undefined1 uVar4;
  float10 in_ST0;
  float10 in_ST1;
  float10 in_ST2;
  undefined4 *puVar5;
  int iStack_a0;
  undefined1 *puStack_9c;
  undefined1 *puStack_98;
  undefined1 *puStack_94;
  undefined1 *puStack_90;
  undefined1 *puStack_8c;
  int *local_7c;
  int *local_78;
  double local_74;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  int local_10;
  int *local_c;
  undefined4 local_8;
  
  local_7c = (int *)0x0;
  local_78 = (int *)0x0;
  local_6c = 0;
  local_68 = 0;
  local_8 = 0;
  local_c = (int *)0x0;
  puStack_8c = (undefined1 *)0x70ffe5;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_90 = &LAB_0071039d;
  puStack_94 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_94;
  puStack_9c = &LAB_0071033f;
  iStack_a0 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_a0;
  puStack_98 = local_64 + 0x60;
  puStack_8c = local_64 + 0x60;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCWorkHome_007103f0,
               s_http___nc_qzone_qq_com_cgi_bin_c_007103b4);
  local_5c = *(undefined4 *)(param_1 + 0x20);
  local_58 = *(undefined4 *)(param_1 + 0x24);
  local_54 = *(undefined4 *)(param_1 + 0x28);
  local_50 = *(undefined4 *)(param_1 + 0x2c);
  puVar5 = &local_8;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0xe6),local_64,puVar5,1);
  if (local_8 == 0) {
    *in_FS_OFFSET = (int)puVar5;
  }
  else {
    FUN_00405b74(&local_68,local_8);
    FUN_005e5b04(local_68,&local_c);
    uVar4 = 1;
    *(undefined4 *)(param_1 + 0x1a0) = 0;
    (**(code **)(*local_c + 0x4c))(local_c,u_ecode_00710400,&local_6c);
    FUN_00405cb0(local_6c,&DAT_00710410);
    if ((bool)uVar4) {
      *(undefined1 *)(param_1 + 0x16b) = 0;
      iVar1 = (**(code **)(*local_c + 0x34))(local_c,u_free_work_00710418);
      iVar2 = (**(code **)(*local_c + 0x34))(local_c,u_work_00710430);
      *(int *)(param_1 + 0x198) = iVar1 + iVar2;
      uVar3 = (**(code **)(*local_c + 0x34))(local_c,u_level_00710440);
      *(undefined4 *)(param_1 + 0x19c) = uVar3;
      uVar3 = FUN_006db148(PTR_DAT_006cc754,uVar3);
      *(undefined4 *)(param_1 + 0x1a4) = uVar3;
      uVar3 = (**(code **)(*local_c + 0x34))(local_c,u_workdata_workRecipe_00710450);
      uVar3 = FUN_0070c0e4(param_1,uVar3);
      *(undefined4 *)(param_1 + 0x1b0) = uVar3;
      uVar3 = (**(code **)(*local_c + 0x34))(local_c,u_workdata_num_0071047c);
      *(undefined4 *)(param_1 + 0x1b4) = uVar3;
      uVar3 = (**(code **)(*local_c + 0x34))(local_c,u_freeCDTimes_0071049c);
      *(undefined4 *)(param_1 + 0x1a8) = uVar3;
      uVar3 = (**(code **)(*local_c + 0x34))(local_c,u_cdtool_007104b8);
      *(undefined4 *)(param_1 + 0x1ac) = uVar3;
      if (*(int *)(param_1 + 0x1b0) == 0) {
        (**(code **)(*local_c + 0x34))(local_c,u_workdata_canNextWorkTime_007104f4);
        FUN_006cdb5c(PTR_DAT_006cc700);
        local_74 = (double)in_ST0;
        FUN_006cee98(PTR_DAT_006cc754);
        if (in_ST1 < (float10)local_74) {
          (**(code **)(*local_c + 0x34))(local_c,u_workdata_canNextWorkTime_007104f4);
          FUN_006cdb5c(PTR_DAT_006cc700);
          *(double *)(param_1 + 0x1b8) = (double)in_ST2;
          *(undefined4 *)(param_1 + 0x1a0) = 4;
        }
        else {
          *(undefined4 *)(param_1 + 0x1a0) = 1;
        }
      }
      else {
        (**(code **)(*local_c + 0x34))(local_c,u_workdata_worktime_007104cc);
        FUN_006cdb5c(PTR_DAT_006cc700);
        *(double *)(param_1 + 0x1b8) = (double)in_ST0;
        FUN_006cee98(PTR_DAT_006cc754);
        if (in_ST1 < (float10)*(double *)(param_1 + 0x1b8)) {
          *(undefined4 *)(param_1 + 0x1a0) = 2;
        }
        else {
          *(undefined4 *)(param_1 + 0x1a0) = 3;
        }
      }
      iVar1 = (**(code **)(*local_c + 0x5c))(local_c,u_recipeList_0071052c);
      FUN_00406a34(param_1 + 0x1c0,PTR_DAT_006eb438,1,*(undefined4 *)(iVar1 + 8));
      iVar1 = (**(code **)(*local_c + 0x5c))(local_c,u_recipeList_0071052c);
      if (-1 < *(int *)(iVar1 + 8) + -1) {
        iVar2 = 0;
        local_10 = *(int *)(iVar1 + 8);
        do {
          uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_recipeList_0071052c);
          uVar3 = FUN_005ecb04(uVar3,iVar2);
          uVar3 = FUN_0070c0e4(param_1,uVar3);
          *(undefined4 *)(*(int *)(param_1 + 0x1c0) + iVar2 * 4) = uVar3;
          iVar2 = iVar2 + 1;
          local_10 = local_10 + -1;
        } while (local_10 != 0);
      }
      iVar1 = (**(code **)(*local_c + 0x5c))(local_c,u_presentList_00710548);
      if (-1 < *(int *)(iVar1 + 8) + -1) {
        iVar2 = 0;
        local_10 = *(int *)(iVar1 + 8);
        do {
          uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_presentList_00710548);
          FUN_005ecadc(uVar3,iVar2,&local_78);
          uVar3 = (**(code **)(*local_78 + 0x34))(local_78,&PTR_DAT_00710564);
          uVar3 = (**(code **)(*local_c + 0x5c))
                            (local_c,u_presentList_00710548,*local_c,uVar3,extraout_EDX);
          FUN_005ecadc(uVar3,iVar2,&local_7c);
          uVar3 = (**(code **)(*local_7c + 0x34))(local_7c,u_index_00710570);
          FUN_00710928(param_1,uVar3,1);
          iVar2 = iVar2 + 1;
          local_10 = local_10 + -1;
        } while (local_10 != 0);
      }
      FUN_007114fc(param_1);
      FUN_0070dd54(param_1);
    }
    else {
      iVar1 = (**(code **)(*local_c + 0x34))(local_c,u_ecode_00710400);
      if ((extraout_EDX_00 == -1) && (iVar1 == -0x6d)) {
        *(undefined4 *)(param_1 + 0x1b0) = 0;
        *(undefined1 *)(param_1 + 0x16b) = 1;
      }
    }
    iVar1 = iStack_a0;
    *in_FS_OFFSET = (int)puVar5;
    iStack_a0 = 0x710351;
    FUN_00407300(&local_c,puVar5,iVar1);
  }
  *in_FS_OFFSET = (int)puStack_9c;
  puStack_94 = &LAB_007103a4;
  puStack_98 = (undefined1 *)0x710371;
  FUN_00405f54(&local_7c,PTR_DAT_005e53f8,2);
  puStack_98 = (undefined1 *)0x71037e;
  FUN_00405a00(&local_6c,2);
  puStack_98 = (undefined1 *)0x71038c;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_98 = (undefined1 *)0x710394;
  FUN_00407300(&local_c);
  puStack_98 = (undefined1 *)0x71039c;
  FUN_004052dc(&local_8);
  return;
}

