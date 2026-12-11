// rea decompile_all
// name: FUN_00746094
// address: 0x746094
// body: available
// range: 0x746094-0x7463d6 inclusive
// range: 0x7463fa-0x746448 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7460c3 (push 0x746449 followed by fs-segment stack chaining); handler 0x746449 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7460da (push 0x7463e8 followed by fs-segment stack chaining); handler 0x7463e8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74614f (push 0x7463d7 followed by fs-segment stack chaining); handler 0x7463d7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00746094(int param_1)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  undefined2 extraout_var;
  int extraout_EDX;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar6;
  int *local_90;
  int *local_8c;
  int *local_88;
  int *local_84;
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
  undefined4 uStack_4c;
  undefined4 *puStack_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  undefined1 *local_30;
  undefined1 *puStack_2c;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  int iVar7;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_10 = (int *)&DAT_00000011;
  do {
    local_10 = (int *)((int)local_10 + -1);
  } while (local_10 != (int *)0x0);
  puStack_20 = (undefined1 *)0x7460b8;
  local_8 = param_1;
  FUN_00405e38(local_6c,PTR_DAT_006cc4e0);
  puStack_24 = &LAB_00746449;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  iVar7 = 0;
  local_30 = &LAB_007463e8;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_2c = local_6c + 0x68;
  puStack_20 = local_6c + 0x68;
  if (*(char *)(local_8 + 0x671) == '\0') {
    while( true ) {
      puStack_38 = (undefined1 *)0x746140;
      cVar1 = FUN_004ae1f4(*(undefined4 *)(local_8 + 0x14c));
      if (cVar1 != '\0') break;
      iVar7 = iVar7 + 1;
      if (0x3b < iVar7) {
        puStack_38 = (undefined1 *)0x746121;
        FUN_006d28f8(PTR_DAT_006cc754,&LAB_00746478,0);
        break;
      }
      puStack_38 = (undefined1 *)0x746132;
      FUN_006ccbd0(PTR_DAT_006cc700,100);
    }
    uVar6 = 1;
    puStack_3c = &LAB_007463d7;
    uStack_40 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_40;
    uStack_44 = 0x746168;
    puStack_38 = local_6c + 0x68;
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCGetTimeFarm_007464d4,
                 s_https___nc__s_qq_com_cgi_bin_cgi_00746490);
    local_64 = 0;
    local_60 = 0;
    local_5c = 0;
    local_58 = 0;
    uStack_44 = 1;
    puStack_48 = &local_c;
    uStack_4c = 0x746199;
    FUN_006ebda4(local_8,CONCAT22(extraout_var,0x4d),local_6c);
    uStack_4c = 0x7461a4;
    FUN_00405b74(&local_70,local_c);
    uStack_4c = 0x7461af;
    FUN_005e5b04(local_70,&local_10);
    uStack_4c = 0x7461bf;
    (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_007464e8,&local_74);
    uStack_44 = 0x7461cc;
    FUN_00405cb0(local_74,&DAT_007464f8);
    if (!(bool)uVar6) {
LAB_007463a2:
      *in_FS_OFFSET = uStack_40;
      puStack_38 = &DAT_007463de;
      if (iVar7 < 0x3c) {
        puStack_3c = (undefined1 *)0x7463d6;
        FUN_004ae1e8(*(undefined4 *)(local_8 + 0x14c));
      }
      else {
        puStack_3c = (undefined1 *)0x7463c6;
        FUN_006d28f8(PTR_DAT_006cc754,&DAT_0074658c,0);
      }
      return;
    }
    uStack_44 = 0x7461e2;
    (**(code **)(*local_10 + 0x24))(local_10,&DAT_00746500,&local_78);
    uStack_44 = 0x7461ed;
    FUN_00407318(&local_10,local_78);
    uStack_44 = 0x7461fd;
    (**(code **)(*local_10 + 0x24))(local_10,&PTR_DAT_0074650c,&local_7c);
    uStack_44 = 0x746208;
    FUN_0074a58c(local_8,local_7c);
    uStack_44 = 0x746210;
    cVar1 = FUN_0074a6d0(local_8);
    if (cVar1 == '\0') {
      uStack_44 = 0x746236;
      cVar1 = FUN_00753e94(local_8);
      if (cVar1 == '\0') {
        uStack_44 = 0x746264;
        (**(code **)(*local_10 + 0x24))(local_10,u_farmlandstatus_00746524,&local_80);
        uStack_44 = 0x74626f;
        FUN_006f8b00(local_8,local_80);
        uStack_44 = 0x74627c;
        iVar2 = (**(code **)(*local_10 + 0x5c))(local_10,u_tasks_00746548);
        iVar2 = *(int *)(iVar2 + 8);
        if (-1 < iVar2 + -1) {
          iVar5 = 0;
          do {
            uStack_44 = 0x746298;
            uVar3 = (**(code **)(*local_10 + 0x5c))(local_10,u_tasks_00746548);
            uStack_44 = 0x7462a2;
            FUN_005ecadc(uVar3,iVar5,&local_84);
            uStack_44 = 0x7462af;
            iVar4 = (**(code **)(*local_84 + 0x34))(local_84,u_status_00746558);
            if (iVar4 == 1) {
              uStack_44 = 0x7462c7;
              uVar3 = (**(code **)(*local_10 + 0x5c))(local_10,u_tasks_00746548);
              uStack_44 = 0x7462d4;
              FUN_005ecadc(uVar3,iVar5,&local_88);
              uStack_44 = 0x7462e4;
              iVar4 = (**(code **)(*local_88 + 0x34))(local_88,&DAT_0074656c);
              if ((extraout_EDX == 0) && (iVar4 == 7)) {
                uStack_44 = 0x7462fb;
                uVar3 = (**(code **)(*local_10 + 0x5c))(local_10,u_tasks_00746548);
                uStack_44 = 0x746308;
                FUN_005ecadc(uVar3,iVar5,&local_8c);
                uStack_44 = 0x746318;
                uVar3 = (**(code **)(*local_8c + 0x34))(local_8c,u_count_00746578);
                uStack_44 = 0x746322;
                FUN_0074bbc0(local_8,uVar3);
              }
            }
            else if (iVar4 == 2) {
              uStack_44 = 0x746331;
              uVar3 = (**(code **)(*local_10 + 0x5c))(local_10,u_tasks_00746548);
              uStack_44 = 0x74633e;
              FUN_005ecadc(uVar3,iVar5,&local_90);
              uStack_44 = 0x74634e;
              uVar3 = (**(code **)(*local_90 + 0x34))(local_90,&DAT_0074656c);
              uStack_44 = 0x746358;
              FUN_007476d0(local_8,uVar3);
            }
            iVar5 = iVar5 + 1;
            iVar2 = iVar2 + -1;
          } while (iVar2 != 0);
        }
        uStack_44 = 0x746368;
        cVar1 = FUN_00748d70(local_8);
        if (cVar1 == '\0') {
          uStack_44 = 0x746393;
          FUN_0074fa64(local_8);
          uStack_44 = 0x7463a2;
          FUN_0075ef50(*(undefined4 *)PTR_DAT_00786710,local_8);
          goto LAB_007463a2;
        }
        uStack_44 = 0x74637c;
        FUN_00746094(local_8);
        uStack_44 = 0x746381;
        FUN_00404cfc();
        *in_FS_OFFSET = uStack_34;
      }
      else {
        uStack_44 = 0x746242;
        FUN_00746094(local_8);
        uStack_44 = 0x746247;
        FUN_00404cfc();
        *in_FS_OFFSET = uStack_34;
      }
    }
    else {
      uStack_44 = 0x74621c;
      FUN_00746094(local_8);
      uStack_44 = 0x746221;
      FUN_00404cfc();
      *in_FS_OFFSET = uStack_34;
    }
  }
  else {
    puStack_38 = (undefined1 *)0x7460fa;
    puStack_2c = local_6c + 0x68;
    puStack_20 = local_6c + 0x68;
    FUN_006d28f8(PTR_DAT_006cc754,s_TimeLockMe_Exit_00746460,0);
    *in_FS_OFFSET = uStack_34;
  }
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_00746450;
  puStack_24 = (undefined1 *)0x74641d;
  FUN_00405f54(&local_90,PTR_DAT_005e53f8,7);
  puStack_24 = (undefined1 *)0x74642a;
  FUN_00405a00(&local_74,2);
  puStack_24 = (undefined1 *)0x746438;
  FUN_00405f08(local_6c,PTR_DAT_006cc4e0);
  puStack_24 = (undefined1 *)0x746440;
  FUN_00407300(&local_10);
  puStack_24 = (undefined1 *)0x746448;
  FUN_004052dc(&local_c);
  return;
}

