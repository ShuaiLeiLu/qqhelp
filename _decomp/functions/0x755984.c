// rea decompile_all
// name: FUN_00755984
// address: 0x755984
// body: available
// range: 0x755984-0x755bb3 inclusive
// range: 0x755bbe-0x755bef inclusive
// range: 0x755bfa-0x755c65 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7559b3 (push 0x755c66 followed by fs-segment stack chaining); handler 0x755c66 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7559c1 (push 0x755bf0 followed by fs-segment stack chaining); handler 0x755bf0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x755ae4 (push 0x755bb4 followed by fs-segment stack chaining); handler 0x755bb4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00755984(int param_1,int param_2)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int *unaff_EBX;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar5;
  unkbyte10 in_ST0;
  float10 fVar6;
  unkbyte10 in_ST1;
  undefined4 local_8c;
  int *local_88;
  undefined4 local_84;
  int *local_80;
  int local_7c;
  undefined1 local_78 [4];
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  int local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined *local_50;
  undefined4 uStack_4c;
  undefined *puStack_48;
  int local_44;
  short sStack_40;
  short sStack_3e;
  undefined4 uStack_3c;
  undefined4 *puStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined1 *local_2c;
  undefined1 *puStack_28;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  iVar4 = 0x11;
  do {
    local_8 = 0;
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  puStack_1c = (undefined1 *)0x7559a8;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_20 = &LAB_00755c66;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  local_2c = &LAB_00755bf0;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  uStack_34._0_2_ = 0x4002;
  uStack_34._2_2_ = 0;
  puStack_38 = (undefined4 *)0xa0000000;
  uStack_3c = 0;
  fVar6 = (float10)param_2;
  puStack_48 = SUB104(fVar6,0);
  local_44 = (int)((unkuint10)fVar6 >> 0x20);
  sStack_40 = (short)((unkuint10)fVar6 >> 0x40);
  uStack_4c = 0x7559e2;
  local_68 = param_2;
  puStack_28 = local_64 + 0x60;
  puStack_1c = local_64 + 0x60;
  FUN_0043da08();
  uStack_3c = (undefined4)in_ST0;
  puStack_38 = (undefined4 *)((unkuint10)in_ST0 >> 0x20);
  uStack_34._0_2_ = (undefined2)((unkuint10)in_ST0 >> 0x40);
  sStack_40 = 0x59ee;
  sStack_3e = 0x75;
  iVar4 = FUN_0043d9d8();
  uStack_34._0_2_ = 0x4002;
  uStack_34._2_2_ = 0;
  puStack_38 = (undefined4 *)0xa0000000;
  uStack_3c = 0;
  local_68 = param_2 + -1;
  fVar6 = (float10)local_68;
  puStack_48 = SUB104(fVar6,0);
  local_44 = (int)((unkuint10)fVar6 >> 0x20);
  sStack_40 = (short)((unkuint10)fVar6 >> 0x40);
  uStack_4c = 0x755a11;
  FUN_0043da08();
  uStack_3c = (undefined4)in_ST1;
  puStack_38 = (undefined4 *)((unkuint10)in_ST1 >> 0x20);
  uStack_34._0_2_ = (undefined2)((unkuint10)in_ST1 >> 0x40);
  sStack_40 = 0x5a1d;
  sStack_3e = 0x75;
  iVar2 = FUN_0043d9d8();
  local_68 = *(int *)(param_1 + 0x344) % iVar4;
  fVar6 = (float10)local_68 / (float10)iVar2;
  uStack_3c = SUB104(fVar6,0);
  puStack_38 = (undefined4 *)((unkuint10)fVar6 >> 0x20);
  uStack_34._0_2_ = (undefined2)((unkuint10)fVar6 >> 0x40);
  sStack_40 = 0x5a40;
  sStack_3e = 0x75;
  iVar4 = FUN_0043d9d8(*(int *)(param_1 + 0x344) / iVar4);
  uVar5 = iVar4 == 0;
  if (iVar4 < 1) {
    local_5c = 0;
    local_58 = 0;
    local_54 = 0;
    local_50 = (undefined *)0x0;
    uStack_34._0_2_ = 0x5a83;
    uStack_34._2_2_ = 0x75;
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCMPXYGetDailyGift_00755cc0,
                 s_https___nc_qzone_qq_com_cgi_bin__00755c7c);
    sStack_40 = (short)(param_2 >> 0x1f);
    uStack_34._0_2_ = 1;
    uStack_34._2_2_ = 0;
    puStack_38 = &local_8;
    uStack_3c = 0x755aa0;
    local_44 = param_2;
    sStack_3e = sStack_40;
    FUN_006ebda4(param_1,CONCAT22(sStack_40,0x8a),local_64);
    uStack_3c = 0x755aab;
    FUN_00405b74(&local_6c,local_8);
    uStack_3c = 0x755ab6;
    FUN_005e5b04(local_6c,local_64 + 0x54);
    uStack_3c = 0x755ac6;
    (**(code **)(*unaff_EBX + 0x4c))(unaff_EBX,u_ecode_00755cd8,&local_70);
    uStack_34._0_2_ = 0x5ad3;
    uStack_34._2_2_ = 0x75;
    FUN_00405cb0(local_70,&DAT_00755ce8);
    if ((bool)uVar5) {
      puStack_38 = (undefined4 *)&LAB_00755bb4;
      uStack_3c = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_3c;
      sStack_40 = 0x5af4;
      sStack_3e = 0x75;
      uStack_34 = local_64 + 0x60;
      iVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,&PTR_DAT_00755cf0);
      if (iVar4 != 0) {
        sStack_40 = 0x5b09;
        sStack_3e = 0x75;
        iVar4 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,&PTR_DAT_00755cf0);
        iVar4 = *(int *)(iVar4 + 8);
        if (-1 < iVar4 + -1) {
          iVar2 = 0;
          do {
            sStack_40 = 0x5b23;
            sStack_3e = 0x75;
            FUN_00405b74(local_78,local_c);
            sStack_40 = local_78._0_2_;
            sStack_3e = local_78._2_2_;
            local_44 = 0x755b33;
            uVar3 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,&PTR_DAT_00755cf0);
            local_44 = 0x755b3d;
            FUN_005ecadc(uVar3,iVar2,&local_80);
            local_44 = 0x755b4d;
            (**(code **)(*local_80 + 0x4c))(local_80,u_name_00755cfc,&local_7c);
            local_44 = local_7c;
            puStack_48 = &DAT_00755d0c;
            uStack_4c = 0x755b62;
            uVar3 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,&PTR_DAT_00755cf0);
            uStack_4c = 0x755b6f;
            FUN_005ecadc(uVar3,iVar2,&local_88);
            uStack_4c = 0x755b82;
            (**(code **)(*local_88 + 0x4c))(local_88,&DAT_00755d14,&local_84);
            uStack_4c = local_84;
            local_50 = &DAT_00755d20;
            local_54 = 0x755b97;
            FUN_00405c68(&local_74,5);
            sStack_40 = 0x5ba2;
            sStack_3e = 0x75;
            FUN_00405564(&local_c,local_74);
            iVar2 = iVar2 + 1;
            iVar4 = iVar4 + -1;
          } while (iVar4 != 0);
        }
      }
      *in_FS_OFFSET = uStack_3c;
      uStack_34._0_2_ = 0x5bd1;
      uStack_34._2_2_ = 0x75;
      FUN_004055e8(&local_8c,&DAT_00755d2c,local_c);
      uStack_34._0_2_ = 0x5be6;
      uStack_34._2_2_ = 0x75;
      FUN_006d28f8(PTR_DAT_006cc754,local_8c,0xff);
    }
    puVar1 = puStack_28;
    *in_FS_OFFSET = uStack_30;
    puStack_28 = (undefined1 *)0x755c02;
    FUN_00407300(local_64 + 0x54,uStack_30,puVar1);
  }
  else {
    *in_FS_OFFSET = uStack_30;
  }
  puVar1 = puStack_1c;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_00755c6d;
  puStack_20 = (undefined1 *)0x755c1a;
  FUN_004052dc(&local_8c,uStack_24,puVar1);
  puStack_20 = (undefined1 *)0x755c25;
  FUN_00407300(&local_88);
  puStack_20 = (undefined1 *)0x755c2d;
  FUN_004059e8(&local_84);
  puStack_20 = (undefined1 *)0x755c35;
  FUN_00407300(&local_80);
  puStack_20 = (undefined1 *)0x755c42;
  FUN_00405a00(&local_7c,5);
  puStack_20 = (undefined1 *)0x755c50;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_20 = (undefined1 *)0x755c58;
  FUN_00407300(local_64 + 0x54);
  puStack_20 = (undefined1 *)0x755c65;
  FUN_00405300(&local_c,2);
  return;
}

