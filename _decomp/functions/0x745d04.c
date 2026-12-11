// rea decompile_all
// name: FUN_00745d04
// address: 0x745d04
// body: available
// range: 0x745d04-0x745f40 inclusive
// range: 0x745f4b-0x745fb7 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x745d3b (push 0x745fb8 followed by fs-segment stack chaining); handler 0x745fb8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x745d4d (push 0x745f41 followed by fs-segment stack chaining); handler 0x745f41 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00745d04(undefined4 param_1,int param_2)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined2 extraout_var;
  undefined4 unaff_EBX;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar5;
  float10 fVar6;
  int *local_94;
  undefined1 local_90 [4];
  int *local_8c;
  undefined4 *local_88;
  undefined1 local_84 [4];
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  int local_74;
  int local_70;
  undefined1 local_6c [8];
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 uStack_54;
  undefined4 uStack_50;
  undefined *local_4c;
  undefined2 uStack_48;
  short sStack_46;
  undefined *puStack_44;
  undefined4 *puStack_40;
  undefined2 uStack_3c;
  undefined2 uStack_3a;
  undefined4 uStack_38;
  undefined1 *local_34;
  undefined1 *puStack_30;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 uStack_c;
  undefined4 local_8;
  
  local_14 = (int *)&DAT_00000011;
  do {
    uStack_c = 0;
    local_14 = (int *)((int)local_14 + -1);
  } while (local_14 != (int *)0x0);
  LOCK();
  UNLOCK();
  local_8 = 0;
  puStack_24 = (undefined1 *)0x745d30;
  FUN_00405e38(local_6c,PTR_DAT_006cc4e0);
  puStack_28 = &LAB_00745fb8;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  uStack_c = uStack_c & 0xffffff;
  local_34 = &LAB_00745f41;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  uStack_3c = 0x5d66;
  uStack_3a = 0x74;
  puStack_30 = local_6c + 0x68;
  puStack_24 = local_6c + 0x68;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCMPMissionBox_00746010,
               s_http___nc__s_qq_com_cgi_bin_exch_00745fd4);
  local_64 = 0;
  local_60 = 0;
  local_5c = 0;
  local_58 = 0;
  sStack_46 = (short)(param_2 >> 0x1f);
  uStack_3c = 0x4002;
  uStack_3a = 0;
  puStack_40 = (undefined4 *)0xa0000000;
  puStack_44 = (undefined *)0x0;
  fVar6 = (float10)param_2;
  uStack_50 = SUB104(fVar6,0);
  local_4c = (undefined *)((unkuint10)fVar6 >> 0x20);
  uStack_48 = (undefined2)((unkuint10)fVar6 >> 0x40);
  uStack_54 = 0x745da9;
  local_70 = param_2;
  FUN_0043da08();
  uStack_3c = 0x5dae;
  uStack_3a = 0x74;
  iVar2 = FUN_004034f4();
  uStack_3c = 0x4002;
  uStack_3a = 0;
  puStack_40 = (undefined4 *)0xa0000000;
  puStack_44 = (undefined *)0x0;
  local_70 = param_2 + -1;
  fVar6 = (float10)local_70;
  uStack_50 = SUB104(fVar6,0);
  local_4c = (undefined *)((unkuint10)fVar6 >> 0x20);
  uStack_48 = (undefined2)((unkuint10)fVar6 >> 0x40);
  uStack_54 = 0x745dcf;
  FUN_0043da08();
  uStack_3c = 0x5dd4;
  uStack_3a = 0x74;
  local_74 = FUN_004034f4();
  local_70 = local_8 % iVar2;
  fVar6 = (float10)local_70 / (float10)local_74;
  puStack_44 = SUB104(fVar6,0);
  puStack_40 = (undefined4 *)((unkuint10)fVar6 >> 0x20);
  uStack_3c = (undefined2)((unkuint10)fVar6 >> 0x40);
  uStack_48 = 0x5df6;
  sStack_46 = 0x74;
  iVar2 = FUN_0043d9d8(local_8 / iVar2);
  uVar5 = iVar2 == 0;
  if (iVar2 < 1) {
    uStack_3c = 1;
    uStack_3a = 0;
    puStack_40 = &local_10;
    puStack_44 = (undefined *)0x745e1b;
    FUN_006ebda4(param_1,CONCAT22(extraout_var,0x86),local_6c);
    puStack_44 = (undefined *)0x745e26;
    FUN_00405b74(&local_78,local_10);
    puStack_44 = (undefined *)0x745e31;
    FUN_005e5b04(local_78,&local_14);
    puStack_44 = (undefined *)0x745e41;
    (**(code **)(*local_14 + 0x4c))(local_14,u_ecode_00746024,&local_7c);
    uStack_3c = 0x5e4e;
    uStack_3a = 0x74;
    FUN_00405cb0(local_7c,&DAT_00746034);
    if ((bool)uVar5) {
      uStack_c = CONCAT13(1,(undefined3)uStack_c);
      uStack_3c = 0x5e65;
      uStack_3a = 0x74;
      FUN_00405374(local_6c + 0x54,&LAB_00746040);
      uStack_3c = 0x5e72;
      uStack_3a = 0x74;
      iVar2 = (**(code **)(*local_14 + 0x5c))(local_14,&PTR_DAT_00746060);
      iVar2 = *(int *)(iVar2 + 8);
      if (-1 < iVar2 + -1) {
        iVar4 = 0;
        do {
          uStack_3c = 0x5e8c;
          uStack_3a = 0x74;
          FUN_00405b74(local_84,unaff_EBX);
          uStack_3c = local_84._0_2_;
          uStack_3a = local_84._2_2_;
          puStack_40 = (undefined4 *)0x745e9c;
          uVar3 = (**(code **)(*local_14 + 0x5c))(local_14,&PTR_DAT_00746060);
          puStack_40 = (undefined4 *)0x745ea9;
          FUN_005ecadc(uVar3,iVar4,&local_8c);
          puStack_40 = (undefined4 *)0x745ebf;
          (**(code **)(*local_8c + 0x4c))(local_8c,u_name_0074606c,&local_88);
          puStack_40 = local_88;
          puStack_44 = &DAT_0074607c;
          uStack_48 = 0x5ed7;
          sStack_46 = 0x74;
          uVar3 = (**(code **)(*local_14 + 0x5c))(local_14,&PTR_DAT_00746060);
          uStack_48 = 0x5ee4;
          sStack_46 = 0x74;
          FUN_005ecadc(uVar3,iVar4,&local_94);
          uStack_48 = 0x5efa;
          sStack_46 = 0x74;
          (**(code **)(*local_94 + 0x4c))(local_94,&DAT_00746084,local_90);
          uStack_48 = local_90._0_2_;
          sStack_46 = local_90._2_2_;
          local_4c = &DAT_00746090;
          uStack_50 = 0x745f12;
          FUN_00405c68(&local_80,5);
          uStack_3c = 0x5f1d;
          uStack_3a = 0x74;
          FUN_00405564(local_6c + 0x54,local_80);
          iVar4 = iVar4 + 1;
          iVar2 = iVar2 + -1;
        } while (iVar2 != 0);
      }
      uStack_3c = 0x5f37;
      uStack_3a = 0x74;
      FUN_006d28f8(PTR_DAT_006cc754,unaff_EBX,0xff);
    }
    puVar1 = puStack_30;
    *in_FS_OFFSET = uStack_38;
    puStack_30 = (undefined1 *)0x745f53;
    FUN_00407300(&local_14,uStack_38,puVar1);
  }
  else {
    *in_FS_OFFSET = uStack_38;
  }
  puVar1 = puStack_24;
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_00745fbf;
  puStack_28 = (undefined1 *)0x745f6b;
  FUN_00407300(&local_94,uStack_2c,puVar1);
  puStack_28 = (undefined1 *)0x745f76;
  FUN_004059e8(local_90);
  puStack_28 = (undefined1 *)0x745f81;
  FUN_00407300(&local_8c);
  puStack_28 = (undefined1 *)0x745f91;
  FUN_00405a00(&local_88,5);
  puStack_28 = (undefined1 *)0x745f9f;
  FUN_00405f08(local_6c,PTR_DAT_006cc4e0);
  puStack_28 = (undefined1 *)0x745fa7;
  FUN_004052dc(local_6c + 0x54);
  puStack_28 = (undefined1 *)0x745faf;
  FUN_00407300(&local_14);
  puStack_28 = (undefined1 *)0x745fb7;
  FUN_004052dc(&local_10);
  return;
}

