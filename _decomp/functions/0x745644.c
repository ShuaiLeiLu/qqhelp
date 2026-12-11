// rea decompile_all
// name: FUN_00745644
// address: 0x745644
// body: available
// range: 0x745644-0x7458a8 inclusive
// range: 0x7458b3-0x745906 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x745683 (push 0x745907 followed by fs-segment stack chaining); handler 0x745907 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x745691 (push 0x7458a9 followed by fs-segment stack chaining); handler 0x7458a9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00745644(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  undefined2 extraout_var;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  int extraout_EDX_03;
  int iVar6;
  int *in_FS_OFFSET;
  undefined1 uVar7;
  undefined4 *puVar8;
  int iStack_a0;
  undefined1 *puStack_9c;
  undefined1 *puStack_98;
  undefined1 *puStack_94;
  undefined1 *puStack_90;
  undefined1 *puStack_8c;
  int *local_7c;
  int *local_78;
  int *local_74;
  int *local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  int local_14;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_7c = (int *)0x0;
  local_78 = (int *)0x0;
  local_74 = (int *)0x0;
  local_70 = (int *)0x0;
  local_6c = 0;
  local_68 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_8c = (undefined1 *)0x745678;
  local_8 = param_1;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_90 = &LAB_00745907;
  puStack_94 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_94;
  uVar7 = 1;
  puStack_9c = &LAB_007458a9;
  iStack_a0 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_a0;
  puStack_98 = local_64 + 0x60;
  puStack_8c = local_64 + 0x60;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCMPMissionHome_00745958,
               s_http___nc__s_qq_com_cgi_bin_quer_00745920);
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  puVar8 = &local_c;
  FUN_006ebda4(local_8,CONCAT22(extraout_var,0x84),local_64,puVar8,1);
  FUN_00405b74(&local_68,local_c);
  FUN_005e5b04(local_68,&local_10);
  (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_0074596c,&local_6c);
  FUN_00405cb0(local_6c,&DAT_0074597c);
  if (!(bool)uVar7) goto LAB_0074589f;
  iVar1 = (**(code **)(*local_10 + 0x5c))(local_10,u_mission_complete_times_list_00745984);
  if (-1 < *(int *)(iVar1 + 8) + -1) {
    iVar6 = 0;
    local_14 = *(int *)(iVar1 + 8);
    do {
      uVar2 = (**(code **)(*local_10 + 0x5c))(local_10,u_mission_complete_times_list_00745984);
      FUN_005ecadc(uVar2,iVar6,&local_70);
      uVar3 = (**(code **)(*local_70 + 0x80))();
      uVar2 = (**(code **)(*local_10 + 0x5c))(local_10,u_mission_ex_times_list_007459c0);
      FUN_005ecadc(uVar2,iVar6,&local_74);
      uVar4 = (**(code **)(*local_74 + 0x80))();
      if (extraout_EDX_00 == extraout_EDX) {
        if (uVar4 < uVar3) {
LAB_0074578c:
          uVar2 = (**(code **)(*local_10 + 0x5c))(local_10,u_mission_ex_times_list_007459c0);
          FUN_005ecadc(uVar2,iVar6,&local_78);
          iVar1 = (**(code **)(*local_78 + 0x80))();
          uVar2 = (**(code **)(*local_10 + 0x5c))(local_10,u_mission_complete_times_list_00745984);
          FUN_005ecadc(uVar2,iVar6,&local_7c);
          iVar5 = (**(code **)(*local_7c + 0x80))();
          if (iVar1 <= iVar5 + -1) {
            iVar5 = ((iVar5 + -1) - iVar1) + 1;
            do {
              FUN_00745a1c(local_8,iVar6 * 10 + iVar1 + 1);
              iVar1 = iVar1 + 1;
              iVar5 = iVar5 + -1;
            } while (iVar5 != 0);
          }
        }
      }
      else if (extraout_EDX_00 < extraout_EDX) goto LAB_0074578c;
      iVar6 = iVar6 + 1;
      local_14 = local_14 + -1;
    } while (local_14 != 0);
  }
  uVar3 = (**(code **)(*local_10 + 0x34))(local_10,u_score_007459f0);
  if (extraout_EDX_01 == 0) {
    if (3 < uVar3) {
LAB_00745815:
      uVar2 = (**(code **)(*local_10 + 0x34))(local_10,u_score_ex_flag_00745a00);
      FUN_00745d04(local_8,1,uVar2);
    }
  }
  else if (-1 < extraout_EDX_01) goto LAB_00745815;
  uVar3 = (**(code **)(*local_10 + 0x34))(local_10,u_score_007459f0);
  if (extraout_EDX_02 == 0) {
    if (7 < uVar3) {
LAB_0074584c:
      uVar2 = (**(code **)(*local_10 + 0x34))(local_10,u_score_ex_flag_00745a00);
      FUN_00745d04(local_8,2,uVar2);
    }
  }
  else if (-1 < extraout_EDX_02) goto LAB_0074584c;
  uVar3 = (**(code **)(*local_10 + 0x34))(local_10,u_score_007459f0);
  if (extraout_EDX_03 == 0) {
    if (uVar3 < 0xc) goto LAB_0074589f;
  }
  else if (extraout_EDX_03 < 0) goto LAB_0074589f;
  uVar2 = (**(code **)(*local_10 + 0x34))(local_10,u_score_ex_flag_00745a00);
  FUN_00745d04(local_8,3,uVar2);
LAB_0074589f:
  iVar1 = iStack_a0;
  *in_FS_OFFSET = (int)puVar8;
  iStack_a0 = 0x7458bb;
  FUN_00407300(&local_10,puVar8,iVar1);
  *in_FS_OFFSET = (int)puStack_9c;
  puStack_94 = &LAB_0074590e;
  puStack_98 = (undefined1 *)0x7458db;
  FUN_00405f54(&local_7c,PTR_DAT_005e53f8,4);
  puStack_98 = (undefined1 *)0x7458e8;
  FUN_00405a00(&local_6c,2);
  puStack_98 = (undefined1 *)0x7458f6;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_98 = (undefined1 *)0x7458fe;
  FUN_00407300(&local_10);
  puStack_98 = (undefined1 *)0x745906;
  FUN_004052dc(&local_c);
  return;
}

