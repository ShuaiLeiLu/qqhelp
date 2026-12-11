// rea decompile_all
// name: FUN_00710bb0
// address: 0x710bb0
// body: available
// range: 0x710bb0-0x710f38 inclusive
// range: 0x710f43-0x710f93 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x710bfc (push 0x710f94 followed by fs-segment stack chaining); handler 0x710f94 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x710c0a (push 0x710f39 followed by fs-segment stack chaining); handler 0x710f39 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00710bb0(int param_1,int param_2,int *param_3)

{
  undefined1 *puVar1;
  int iVar2;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  int extraout_EDX_03;
  int iVar3;
  int *in_FS_OFFSET;
  undefined1 uVar4;
  float10 in_ST0;
  undefined *puVar5;
  undefined4 uVar6;
  undefined *puVar7;
  int *piStack_ac;
  undefined1 *puStack_a8;
  undefined1 *puStack_a4;
  int local_a0;
  undefined1 *puStack_9c;
  undefined1 *puStack_98;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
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
  int *local_34;
  int local_30;
  int local_1c;
  int local_18;
  int local_14;
  int *local_10;
  int local_c;
  undefined4 local_8;
  
  local_84 = 0;
  local_88 = 0;
  local_78 = 0;
  local_7c = 0;
  local_80 = 0;
  local_74 = 0;
  local_70 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_98 = (undefined1 *)0x710bf1;
  local_8 = param_2;
  FUN_00405e38(local_6c,PTR_DAT_006cc4e0);
  puStack_9c = &LAB_00710f94;
  local_a0 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_a0;
  puStack_a8 = &LAB_00710f39;
  piStack_ac = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&piStack_ac;
  if ((*(char *)(param_1 + 0x140) != '\0') || (*(char *)(param_1 + 0x196) == '\0')) {
    *in_FS_OFFSET = (int)piStack_ac;
    puStack_a4 = local_6c + 0x68;
    puStack_98 = local_6c + 0x68;
    goto LAB_00710f4b;
  }
  puStack_a4 = local_6c + 0x68;
  puStack_98 = local_6c + 0x68;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCWorkPlant_00710fe4,
               s_http___nc_qzone_qq_com_cgi_bin_c_00710fac);
  local_64 = 0;
  local_60 = 0;
  local_5c = 0;
  local_58 = 0;
  local_48 = local_8 >> 0x1f;
  local_4c = local_8;
  iVar2 = FUN_0071057c(param_1,local_8);
  if (iVar2 == 0) {
    FUN_007105ec(param_1,local_8);
  }
  iVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),&PTR_LAB_0075003f_2_00710ff4);
  if (extraout_EDX == 0) {
    if (iVar2 == 0) {
LAB_00710ca2:
      iVar2 = **(int **)(*(int *)PTR_DAT_00786530 + 4);
      (**(code **)(iVar2 + 0x38))
                (*(int **)(*(int *)PTR_DAT_00786530 + 4),&PTR_LAB_0075003f_2_00710ff4,iVar2,1,0);
      FUN_006c0e10(*(undefined4 *)PTR_DAT_00786530);
    }
  }
  else if (extraout_EDX < 0) goto LAB_00710ca2;
  piStack_ac = (int *)(**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                                (*(int **)(*(int *)PTR_DAT_00786530 + 4),
                                 &PTR_LAB_0075003f_2_00710ff4);
  if ((int)param_3 >> 0x1f == extraout_EDX_00) {
    if (piStack_ac < param_3) {
LAB_00710cf2:
      puStack_a8 = (undefined1 *)0x710d06;
      param_3 = (int *)(**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                                 (*(int **)(*(int *)PTR_DAT_00786530 + 4),
                                  &PTR_LAB_0075003f_2_00710ff4);
    }
  }
  else if (extraout_EDX_00 < (int)param_3 >> 0x1f) goto LAB_00710cf2;
  local_30 = (int)param_3 >> 0x1f;
  puStack_a8 = (undefined1 *)0x1;
  piStack_ac = &local_c;
  local_34 = param_3;
  FUN_006ebda4(param_1,CONCAT22((short)((int)param_3 >> 0x1f),0xe7),local_6c);
  uVar4 = local_c == 0;
  if ((bool)uVar4) {
    *in_FS_OFFSET = (int)piStack_ac;
  }
  else {
    FUN_00405b74(&local_70,local_c);
    FUN_005e5b04(local_70,&local_10);
    (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_0071101c,&local_74);
    FUN_00405cb0(local_74,&DAT_0071102c);
    if ((bool)uVar4) {
      *(undefined4 *)(param_1 + 0x1a0) = 3;
      *(int *)(param_1 + 0x198) = *(int *)(param_1 + 0x198) - (int)param_3;
      local_14 = FUN_0070c0e4(param_1,local_8);
      *(int *)(param_1 + 0x1b0) = local_14;
      *(int **)(param_1 + 0x1b4) = param_3;
      FUN_006cee98(PTR_DAT_006cc754);
      *(double *)(param_1 + 0x1b8) = (double)in_ST0;
      puVar7 = &DAT_00711038;
      uVar6 = *(undefined4 *)(local_14 + 0x10);
      puVar5 = &DAT_00711050;
      FUN_0040d0a8(param_3,&local_7c);
      FUN_0040d0a8((*(int *)(local_14 + 0x20) * (int)param_3) / 0x3c,&local_80,0x3c,&DAT_0071105c,
                   local_7c,puVar5,uVar6,puVar7);
      FUN_0040565c(&local_78,7);
      FUN_006d28f8(PTR_DAT_006cc754,local_78,0xff);
      iVar2 = FUN_00406858(*(undefined4 *)(local_14 + 0x30));
      if (-1 < iVar2 + -1) {
        iVar3 = 0;
        local_1c = iVar2;
        do {
          local_18 = FUN_007087d8(param_1,*(undefined4 *)(*(int *)(local_14 + 0x30) + iVar3 * 0xc));
          if (local_18 != 0) {
            *(int *)(local_18 + 8) =
                 *(int *)(local_18 + 8) -
                 *(int *)(*(int *)(local_14 + 0x30) + 4 + iVar3 * 0xc) * (int)param_3;
          }
          iVar3 = iVar3 + 1;
          local_1c = local_1c + -1;
        } while (local_1c != 0);
      }
      FUN_0070dd54(param_1);
    }
    else {
      iVar2 = (**(code **)(*local_10 + 0x34))(local_10,u_ecode_0071101c);
      if ((extraout_EDX_01 == -1) && (iVar2 == -0x68)) {
        FUN_0040d0a8(*(undefined4 *)(param_1 + 0x1a0),&local_88);
        FUN_004055e8(&local_84,s_status__00711080,local_88);
        FUN_006d28f8(PTR_DAT_006cc754,local_84,0);
        FUN_006cee98(PTR_DAT_006cc754);
        if ((float10)*(double *)(param_1 + 0x1b8) <= in_ST0) {
          FUN_004ad71c();
        }
        *(undefined4 *)(param_1 + 0x1a0) = 4;
        FUN_0070ffb8(param_1);
      }
      else {
        iVar2 = (**(code **)(*local_10 + 0x34))(local_10,u_ecode_0071101c);
        if ((extraout_EDX_02 == -1) && (iVar2 == -0x66)) {
          FUN_006ff420(param_1);
        }
        else {
          iVar2 = (**(code **)(*local_10 + 0x34))(local_10,u_ecode_0071101c);
          if ((extraout_EDX_03 == -1) && (iVar2 == -0x67)) {
            FUN_0070ffb8(param_1);
          }
        }
      }
    }
    puVar1 = puStack_a4;
    *in_FS_OFFSET = (int)piStack_ac;
    puStack_a4 = (undefined1 *)0x710f4b;
    FUN_00407300(&local_10,piStack_ac,puVar1);
  }
LAB_00710f4b:
  puVar1 = puStack_98;
  *in_FS_OFFSET = local_a0;
  puStack_98 = &LAB_00710f9b;
  puStack_9c = (undefined1 *)0x710f68;
  FUN_00405300(&local_88,5,puVar1);
  puStack_9c = (undefined1 *)0x710f75;
  FUN_00405a00(&local_74,2);
  puStack_9c = (undefined1 *)0x710f83;
  FUN_00405f08(local_6c,PTR_DAT_006cc4e0);
  puStack_9c = (undefined1 *)0x710f8b;
  FUN_00407300(&local_10);
  puStack_9c = (undefined1 *)0x710f93;
  FUN_004052dc(&local_c);
  return;
}

