// rea decompile_all
// name: FUN_007400f4
// address: 0x7400f4
// body: available
// range: 0x7400f4-0x7402f0 inclusive
// range: 0x7402fb-0x74034e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x740133 (push 0x74034f followed by fs-segment stack chaining); handler 0x74034f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x740141 (push 0x7402f1 followed by fs-segment stack chaining); handler 0x7402f1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_007400f4(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  undefined2 extraout_var;
  int extraout_EDX;
  int extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined1 *extraout_EDX_02;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar7;
  undefined4 uStack_a0;
  undefined1 *puStack_9c;
  undefined1 *puStack_98;
  undefined4 uStack_94;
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
  puStack_8c = (undefined1 *)0x740128;
  local_8 = param_1;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_90 = &LAB_0074034f;
  uStack_94 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_94;
  puStack_9c = &LAB_007402f1;
  uStack_a0 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_a0;
  puStack_98 = local_64 + 0x60;
  puStack_8c = local_64 + 0x60;
  cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoAcceptFriends_00740364);
  if (cVar2 == '\0') {
    *in_FS_OFFSET = uStack_a0;
  }
  else {
    iVar3 = FUN_00406858(*(undefined4 *)(local_8 + 0x134));
    uVar7 = iVar3 == 0x5dc;
    if (iVar3 < 0x5dc) {
      local_5c = 0;
      local_58 = 0;
      local_54 = 0;
      local_50 = 0;
      FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCInvitList_007403d8,
                   s_http___nc_qzone_qq_com_cgi_bin_c_00740390);
      FUN_006ebda4(local_8,CONCAT22(extraout_var,0x5c),local_64,&local_c,1);
      FUN_00405b74(&local_68,local_c);
      FUN_005e5b04(local_68,&local_10);
      (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_007403e8,&local_6c);
      FUN_00405cb0(local_6c,&DAT_007403f8);
      if ((bool)uVar7) {
        iVar3 = (**(code **)(*local_10 + 0x5c))(local_10,u_list_00740400);
        iVar3 = *(int *)(iVar3 + 8);
        if (-1 < iVar3 + -1) {
          iVar6 = 0;
          do {
            uVar4 = (**(code **)(*local_10 + 0x5c))(local_10,u_list_00740400);
            FUN_005ecadc(uVar4,iVar6,&local_70);
            iVar5 = (**(code **)(*local_70 + 0x34))(local_70,u_owner_00740410);
            if ((extraout_EDX == 0) && (iVar5 == 2)) {
              uVar4 = (**(code **)(*local_10 + 0x5c))(local_10,u_list_00740400);
              FUN_005ecadc(uVar4,iVar6,&local_74);
              iVar5 = (**(code **)(*local_74 + 0x34))(local_74,u_status_00740420);
              if ((extraout_EDX_00 == 0) && (iVar5 == 0)) {
                uVar4 = (**(code **)(*local_10 + 0x5c))(local_10,u_list_00740400);
                FUN_005ecadc(uVar4,iVar6,&local_78);
                uVar4 = (**(code **)(*local_78 + 0x34))(local_78,&PTR_DAT_00740434);
                uVar4 = (**(code **)(*local_10 + 0x5c))
                                  (local_10,u_list_00740400,*local_10,uVar4,extraout_EDX_01);
                FUN_005ecadc(uVar4,iVar6,&local_7c);
                uStack_a0 = (**(code **)(*local_7c + 0x34))(local_7c,&DAT_00740440);
                puStack_9c = extraout_EDX_02;
                FUN_00740444(local_8);
              }
            }
            iVar6 = iVar6 + 1;
            iVar3 = iVar3 + -1;
          } while (iVar3 != 0);
        }
      }
      puVar1 = puStack_98;
      *in_FS_OFFSET = uStack_a0;
      puStack_98 = (undefined1 *)0x740303;
      FUN_00407300(&local_10,uStack_a0,puVar1);
    }
    else {
      *in_FS_OFFSET = uStack_a0;
    }
  }
  *in_FS_OFFSET = uStack_94;
  puStack_8c = &LAB_00740356;
  puStack_90 = (undefined1 *)0x740323;
  FUN_00405f54(&local_7c,PTR_DAT_005e53f8,4);
  puStack_90 = (undefined1 *)0x740330;
  FUN_00405a00(&local_6c,2);
  puStack_90 = (undefined1 *)0x74033e;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_90 = (undefined1 *)0x740346;
  FUN_00407300(&local_10);
  puStack_90 = (undefined1 *)0x74034e;
  FUN_004052dc(&local_c);
  return;
}

