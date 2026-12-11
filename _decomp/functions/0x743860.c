// rea decompile_all
// name: FUN_00743860
// address: 0x743860
// body: available
// range: 0x743860-0x743a1c inclusive
// range: 0x743a39-0x743b2c inclusive
// range: 0x743b37-0x743bb4 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74388f (push 0x743bb5 followed by fs-segment stack chaining); handler 0x743bb5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74389d (push 0x743b2d followed by fs-segment stack chaining); handler 0x743b2d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00743860(int param_1,int param_2)

{
  double dVar1;
  undefined1 *puVar2;
  char cVar3;
  short sVar4;
  int iVar5;
  int iVar6;
  int *unaff_EBX;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar7;
  float10 in_ST0;
  float10 fVar8;
  float10 fVar9;
  float10 in_ST1;
  float10 in_ST2;
  undefined4 local_8c;
  undefined4 local_88;
  int local_84;
  undefined4 local_80;
  undefined1 local_7c [4];
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  int local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 uStack_4c;
  undefined *puStack_48;
  int local_44;
  short local_40;
  short sStack_3e;
  undefined *puStack_3c;
  undefined4 *puStack_38;
  undefined2 uStack_34;
  undefined2 uStack_32;
  undefined4 uStack_30;
  undefined1 *local_2c;
  undefined1 *puStack_28;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  iVar6 = 0x11;
  do {
    local_8 = 0;
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  puStack_1c = (undefined1 *)0x743884;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_20 = &LAB_00743bb5;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  local_2c = &LAB_00743b2d;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  if (*(char *)(DAT_0078dc08 + 0x140) == '\0') {
    uStack_34 = 0x38cf;
    uStack_32 = 0x74;
    puStack_28 = local_64 + 0x60;
    puStack_1c = local_64 + 0x60;
    cVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_HBOnlyWedGift_00743bc8);
    fVar9 = in_ST0;
    if (cVar3 != '\0') {
      uStack_34 = 0x38dd;
      uStack_32 = 0x74;
      fVar9 = in_ST1;
      in_ST1 = in_ST2;
      FUN_006cee98(PTR_DAT_006cc754);
      dVar1 = (double)in_ST0;
      puStack_38 = SUB84(dVar1,0);
      uStack_34 = (undefined2)((ulonglong)dVar1 >> 0x20);
      uStack_32 = (undefined2)((ulonglong)dVar1 >> 0x30);
      puStack_3c = (undefined *)0x7438e9;
      sVar4 = FUN_004ad4bc();
      if (sVar4 != 3) {
        *in_FS_OFFSET = uStack_30;
        goto LAB_00743b3f;
      }
    }
    uStack_34 = 0x4002;
    uStack_32 = 0;
    puStack_38 = (undefined4 *)0xa0000000;
    puStack_3c = (undefined *)0x0;
    fVar8 = (float10)param_2;
    puStack_48 = SUB104(fVar8,0);
    local_44 = (int)((unkuint10)fVar8 >> 0x20);
    local_40 = (short)((unkuint10)fVar8 >> 0x40);
    uStack_4c = 0x74391a;
    local_68 = param_2;
    FUN_0043da08();
    puStack_3c = SUB104(fVar9,0);
    puStack_38 = (undefined4 *)((unkuint10)fVar9 >> 0x20);
    uStack_34 = (undefined2)((unkuint10)fVar9 >> 0x40);
    local_40 = 0x3926;
    sStack_3e = 0x74;
    iVar6 = FUN_0043d9d8();
    uStack_34 = 0x4002;
    uStack_32 = 0;
    puStack_38 = (undefined4 *)0xa0000000;
    puStack_3c = (undefined *)0x0;
    local_68 = param_2 + -1;
    fVar9 = (float10)local_68;
    puStack_48 = SUB104(fVar9,0);
    local_44 = (int)((unkuint10)fVar9 >> 0x20);
    local_40 = (short)((unkuint10)fVar9 >> 0x40);
    uStack_4c = 0x743949;
    FUN_0043da08();
    puStack_3c = SUB104(in_ST1,0);
    puStack_38 = (undefined4 *)((unkuint10)in_ST1 >> 0x20);
    uStack_34 = (undefined2)((unkuint10)in_ST1 >> 0x40);
    local_40 = 0x3955;
    sStack_3e = 0x74;
    iVar5 = FUN_0043d9d8();
    local_68 = *(int *)(param_1 + 0x248) % iVar6;
    fVar9 = (float10)local_68 / (float10)iVar5;
    puStack_3c = SUB104(fVar9,0);
    puStack_38 = (undefined4 *)((unkuint10)fVar9 >> 0x20);
    uStack_34 = (undefined2)((unkuint10)fVar9 >> 0x40);
    local_40 = 0x3978;
    sStack_3e = 0x74;
    iVar6 = FUN_0043d9d8(*(int *)(param_1 + 0x248) / iVar6);
    uVar7 = iVar6 == 0;
    if (iVar6 < 1) {
      uStack_34 = 0x399f;
      uStack_32 = 0x74;
      FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCHBSunGift_00743c28,
                   s_http___nc__s_qq_com_cgi_bin_cgi__00743bec);
      local_5c = 0;
      local_58 = 0;
      local_54 = 0;
      local_50 = 0;
      local_40 = (short)(param_2 >> 0x1f);
      uStack_34 = 1;
      uStack_32 = 0;
      puStack_38 = &local_8;
      puStack_3c = (undefined *)0x7439d8;
      local_44 = param_2;
      sStack_3e = local_40;
      FUN_006ebda4(param_1,CONCAT22(local_40,0x94),local_64);
      puStack_3c = (undefined *)0x7439e3;
      FUN_00405b74(&local_6c,local_8);
      puStack_3c = (undefined *)0x7439ee;
      FUN_005e5b04(local_6c,local_64 + 0x54);
      puStack_3c = (undefined *)0x7439fe;
      (**(code **)(*unaff_EBX + 0x4c))(unaff_EBX,u_ecode_00743c38,&local_70);
      uStack_34 = 0x3a0b;
      uStack_32 = 0x74;
      FUN_00405cb0(local_70,&DAT_00743c48);
      if ((bool)uVar7) {
        switch(param_2) {
        case 1:
          uStack_34 = 0x3a46;
          uStack_32 = 0x74;
          FUN_00405374(&local_c,&DAT_00743c54);
          break;
        case 2:
          uStack_34 = 0x3a55;
          uStack_32 = 0x74;
          FUN_00405374(&local_c,&DAT_00743c60);
          break;
        case 3:
          uStack_34 = 0x3a64;
          uStack_32 = 0x74;
          FUN_00405374(&local_c,&DAT_00743c6c);
          break;
        case 4:
          uStack_34 = 0x3a73;
          uStack_32 = 0x74;
          FUN_00405374(&local_c,&DAT_00743c7c);
          break;
        case 5:
          uStack_34 = 0x3a82;
          uStack_32 = 0x74;
          FUN_00405374(&local_c,&DAT_00743c8c);
          break;
        case 6:
          uStack_34 = 0x3a91;
          uStack_32 = 0x74;
          FUN_00405374(&local_c,&DAT_00743c9c);
        }
        uStack_34 = 0x3cac;
        uStack_32 = 0x74;
        puStack_38 = local_c;
        puStack_3c = &DAT_00743cc4;
        local_40 = 0x3aab;
        sStack_3e = 0x74;
        FUN_0040565c(&local_80,3);
        local_40 = 0x3ab6;
        sStack_3e = 0x74;
        FUN_00405b74(local_7c,local_80);
        local_40 = local_7c._0_2_;
        sStack_3e = local_7c._2_2_;
        local_44 = 0x743ac9;
        (**(code **)(*unaff_EBX + 0x4c))(unaff_EBX,u_itemTip_00743cd4,&local_84);
        local_44 = local_84;
        puStack_48 = &DAT_00743ce8;
        uStack_4c = 0x743ae2;
        FUN_0040d0a8(*(undefined4 *)(param_1 + 0x244),&local_8c);
        uStack_4c = 0x743af3;
        FUN_00405b74(&local_88,local_8c);
        uStack_4c = local_88;
        local_50 = 0x743b06;
        FUN_00405c68(&local_78,4);
        uStack_34 = 0x3b11;
        uStack_32 = 0x74;
        FUN_00405564(&local_74,local_78);
        uStack_34 = 0x3b23;
        uStack_32 = 0x74;
        FUN_006d28f8(PTR_DAT_006cc754,local_74,0xff);
      }
      puVar2 = puStack_28;
      *in_FS_OFFSET = uStack_30;
      puStack_28 = (undefined1 *)0x743b3f;
      FUN_00407300(local_64 + 0x54,uStack_30,puVar2);
    }
    else {
      *in_FS_OFFSET = uStack_30;
    }
  }
  else {
    *in_FS_OFFSET = uStack_30;
    puStack_28 = local_64 + 0x60;
    puStack_1c = local_64 + 0x60;
  }
LAB_00743b3f:
  puVar2 = puStack_1c;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_00743bbc;
  puStack_20 = (undefined1 *)0x743b57;
  FUN_004052dc(&local_8c,uStack_24,puVar2);
  puStack_20 = (undefined1 *)0x743b67;
  FUN_00405a00(&local_88,2);
  puStack_20 = (undefined1 *)0x743b6f;
  FUN_004052dc(&local_80);
  puStack_20 = (undefined1 *)0x743b7c;
  FUN_00405a00(local_7c,2);
  puStack_20 = (undefined1 *)0x743b84;
  FUN_004052dc(&local_74);
  puStack_20 = (undefined1 *)0x743b91;
  FUN_00405a00(&local_70,2);
  puStack_20 = (undefined1 *)0x743b9f;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_20 = (undefined1 *)0x743ba7;
  FUN_00407300(local_64 + 0x54);
  puStack_20 = (undefined1 *)0x743bb4;
  FUN_00405300(&local_c,2);
  return;
}

