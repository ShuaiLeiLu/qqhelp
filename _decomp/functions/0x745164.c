// rea decompile_all
// name: FUN_00745164
// address: 0x745164
// body: available
// range: 0x745164-0x745402 inclusive
// range: 0x74540d-0x7454ce inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7451aa (push 0x7454cf followed by fs-segment stack chaining); handler 0x7454cf lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7451b8 (push 0x745403 followed by fs-segment stack chaining); handler 0x745403 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00745164(int param_1,int param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 extraout_EDX;
  int extraout_EDX_00;
  undefined4 unaff_EBX;
  undefined4 unaff_ESI;
  int *in_FS_OFFSET;
  undefined1 uVar4;
  float10 fVar5;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90;
  undefined1 local_8c [4];
  undefined1 local_88 [4];
  undefined4 local_84;
  undefined4 uStack_80;
  undefined4 local_7c;
  undefined1 *local_78;
  undefined4 local_74;
  undefined *puStack_70;
  undefined4 local_6c;
  undefined *local_68;
  undefined *local_64;
  undefined4 local_60;
  undefined4 uStack_5c;
  undefined *puStack_58;
  int local_54;
  undefined *local_50;
  undefined *puStack_4c;
  undefined2 uStack_48;
  undefined2 uStack_46;
  undefined *puStack_44;
  undefined4 uStack_40;
  undefined4 *puStack_3c;
  undefined4 uStack_38;
  int iStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined8 local_24;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  iVar3 = 0x15;
  do {
    local_c = 0;
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  LOCK();
  UNLOCK();
  local_8 = 0;
  local_24 = (double)CONCAT44(0x745189,(undefined4)local_24);
  FUN_0040578c(0);
  local_24 = (double)CONCAT44(0x745191,(undefined4)local_24);
  FUN_0040578c(param_5);
  local_24 = (double)CONCAT44(0x74519f,(undefined4)local_24);
  FUN_00405e38(&local_74,PTR_DAT_006cc4e0);
  local_24 = (double)CONCAT44((int)register0x00000010 + -4,&LAB_007454cf);
  puStack_28 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_28;
  uVar4 = 1;
  puStack_30 = &LAB_00745403;
  iStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_34;
  uStack_38 = 0x7451d1;
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCHBSkillLevelUp_00745528,
               s_http___nc__s_qq_com_cgi_bin_cgi__007454ec);
  local_6c = 0;
  local_68 = (undefined *)0x0;
  local_64 = (undefined *)0x0;
  local_60 = 0;
  local_50 = (undefined *)(param_2 >> 0x1f);
  uStack_38 = 1;
  puStack_3c = &local_c;
  uStack_40 = 0x74520a;
  local_54 = param_2;
  FUN_006ebda4(param_1,CONCAT22((short)(param_2 >> 0x1f),0x96),&local_74);
  uStack_40 = 0x745215;
  FUN_00405b74(&local_78,local_c);
  uStack_40 = 0x745220;
  FUN_005e5b04(local_78,&local_10);
  uStack_40 = 0x745230;
  (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_00745540,&local_7c);
  uStack_40 = 0x74523d;
  FUN_00405cb0(local_7c,&DAT_00745550);
  if ((bool)uVar4) {
    uStack_40 = 0x745250;
    uVar2 = (**(code **)(*local_10 + 0x34))(local_10,&PTR_DAT_00745558);
    *(undefined4 *)(param_1 + 0x240) = uVar2;
    uStack_40 = 0x745263;
    local_84 = (**(code **)(*local_10 + 0x34))(local_10,u_effectValue_00745574);
    local_24 = (double)CONCAT44(extraout_EDX,local_84);
    uStack_40 = 0x745284;
    iVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),&PTR_LAB_00420044_4_00745590);
    if (extraout_EDX_00 == 0 && iVar3 == 2) {
      uStack_40 = param_5;
      puStack_44 = &DAT_007455bc;
      fVar5 = (float10)local_24;
      local_50 = SUB104(fVar5,0);
      puStack_4c = (undefined *)((unkuint10)fVar5 >> 0x20);
      uStack_48 = (undefined2)((unkuint10)fVar5 >> 0x40);
      local_54 = 0x7452e9;
      uVar2 = FUN_0043d9d8();
      uStack_48 = 0x52f4;
      uStack_46 = 0x74;
      FUN_0040d0a8(uVar2,local_8c);
      uStack_48 = local_8c._0_2_;
      uStack_46 = local_8c._2_2_;
      puStack_4c = (undefined *)0x745307;
      FUN_0040565c(local_88 + 0x70,3);
    }
    else {
      local_24 = local_24 / (double)_DAT_007455b0;
      uStack_40 = param_5;
      puStack_44 = &DAT_007455bc;
      fVar5 = (float10)local_24;
      local_50 = SUB104(fVar5,0);
      puStack_4c = (undefined *)((unkuint10)fVar5 >> 0x20);
      uStack_48 = (undefined2)((unkuint10)fVar5 >> 0x40);
      local_54 = 0x7452b8;
      FUN_0040f778(local_88);
      uStack_48 = local_88._0_2_;
      uStack_46 = local_88._2_2_;
      puStack_4c = &DAT_007455c8;
      local_50 = (undefined *)0x7452d0;
      FUN_0040565c(local_88 + 0x70,4);
    }
    local_50 = &DAT_007455d4;
    local_54 = local_8;
    puStack_58 = &DAT_007455f0;
    uStack_5c = 0x745324;
    FUN_0040565c(&local_98,3);
    uStack_5c = 0x745335;
    FUN_00405b74(&local_94,local_98);
    uStack_5c = local_94;
    local_60 = 0x74534e;
    (**(code **)(*local_10 + 0x4c))(local_10,&PTR_LAB_00745600,&local_9c);
    local_60 = local_9c;
    local_64 = &DAT_0074560c;
    local_68 = &DAT_00745618;
    local_6c = 0x74536c;
    FUN_0040d0a8(param_4,&local_a4);
    local_6c = 0x74537d;
    FUN_00405b74(&local_a0,local_a4);
    local_6c = local_a0;
    puStack_70 = &DAT_0074562c;
    local_74 = 0x745399;
    FUN_0040d0a8(*(undefined4 *)(param_1 + 0x240),&local_ac);
    local_74 = 0x7453aa;
    FUN_00405b74(&local_a8,local_ac);
    local_74 = local_a8;
    local_78 = &LAB_00745640;
    local_7c = 0x7453c3;
    FUN_00405b74(&local_b0,unaff_ESI);
    local_7c = local_b0;
    uStack_80 = 0x7453d9;
    FUN_00405c68(&local_90,9);
    uStack_40 = 0x7453e7;
    FUN_00405564(local_88 + 0x74,local_90);
    uStack_40 = 0x7453f9;
    FUN_006d28f8(PTR_DAT_006cc754,unaff_EBX,0xff);
  }
  iVar3 = iStack_34;
  *in_FS_OFFSET = (int)puStack_3c;
  iStack_34 = 0x745415;
  FUN_00407300(&local_10,puStack_3c,iVar3);
  puVar1 = puStack_28;
  *in_FS_OFFSET = (int)puStack_30;
  puStack_28 = &LAB_007454d9;
  puStack_2c = (undefined1 *)0x74542d;
  FUN_004059e8(&local_b0,puStack_30,puVar1);
  puStack_2c = (undefined1 *)0x745438;
  FUN_004052dc(&local_ac);
  puStack_2c = (undefined1 *)0x745443;
  FUN_004059e8(&local_a8);
  puStack_2c = (undefined1 *)0x74544e;
  FUN_004052dc(&local_a4);
  puStack_2c = (undefined1 *)0x74545e;
  FUN_00405a00(&local_a0,2);
  puStack_2c = (undefined1 *)0x745469;
  FUN_004052dc(&local_98);
  puStack_2c = (undefined1 *)0x745479;
  FUN_00405a00(&local_94,2);
  puStack_2c = (undefined1 *)0x745489;
  FUN_00405300(local_8c,2);
  puStack_2c = (undefined1 *)0x745496;
  FUN_00405a00(&local_7c,2);
  puStack_2c = (undefined1 *)0x7454a4;
  FUN_00405f08(&local_74,PTR_DAT_006cc4e0);
  puStack_2c = (undefined1 *)0x7454b1;
  FUN_00405300(local_88 + 0x70,2);
  puStack_2c = (undefined1 *)0x7454b9;
  FUN_00407300(&local_10);
  puStack_2c = (undefined1 *)0x7454c6;
  FUN_00405300(&local_c,2);
  puStack_2c = (undefined1 *)0x7454ce;
  FUN_004052dc(&param_5);
  return;
}

