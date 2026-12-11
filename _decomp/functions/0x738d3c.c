// rea decompile_all
// name: FUN_00738d3c
// address: 0x738d3c
// body: available
// range: 0x738d3c-0x738fb8 inclusive
// range: 0x738fc3-0x73905a inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x738d69 (push 0x73905b followed by fs-segment stack chaining); handler 0x73905b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x738d77 (push 0x738fb9 followed by fs-segment stack chaining); handler 0x738fb9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00738d3c(int param_1)

{
  float10 fVar1;
  undefined4 uVar2;
  uint uVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  undefined2 extraout_var;
  undefined4 extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int iVar7;
  int *in_FS_OFFSET;
  undefined1 uVar8;
  float10 in_ST0;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  float10 in_ST7;
  float10 fVar9;
  float10 fVar10;
  int *local_94;
  int *local_90;
  undefined4 local_8c;
  undefined4 local_88;
  int *local_84;
  int *local_80;
  int *local_7c;
  undefined4 local_78;
  undefined4 local_74;
  int *local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 uStack_4c;
  undefined8 uStack_48;
  undefined8 uStack_40;
  undefined4 *puStack_38;
  undefined4 uStack_34;
  int iStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  int *local_c;
  undefined4 local_8;
  
  iVar6 = 0x12;
  do {
    local_8 = 0;
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  puStack_1c = (undefined1 *)0x738d5e;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_20 = &LAB_0073905b;
  puStack_24 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_24;
  uVar8 = 1;
  puStack_2c = &LAB_00738fb9;
  iStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_30;
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  uStack_34 = 0x738dac;
  puStack_28 = local_64 + 0x60;
  puStack_1c = local_64 + 0x60;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCJZMyJoin_007390b8,
               s_http___nc_qzone_qq_com_cgi_bin_c_00739074);
  uStack_34 = 1;
  puStack_38 = &local_8;
  uStack_40 = (double)CONCAT44(0x738dc0,(undefined4)uStack_40);
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0xa0),local_64);
  uStack_40 = (double)CONCAT44(0x738dcb,(undefined4)uStack_40);
  FUN_00405b74(&local_68,local_8);
  uStack_40 = (double)CONCAT44(0x738dd6,(undefined4)uStack_40);
  FUN_005e5b04(local_68,&local_c);
  uStack_40 = (double)CONCAT44(0x738de6,(undefined4)uStack_40);
  (**(code **)(*local_c + 0x4c))(local_c,u_ecode_007390c8,&local_6c);
  uStack_40 = (double)CONCAT44(0x738df3,(undefined4)uStack_40);
  FUN_00405cb0(local_6c,&DAT_007390d8);
  if ((bool)uVar8) {
    uStack_40 = (double)CONCAT44(0x738e06,(undefined4)uStack_40);
    iVar6 = (**(code **)(*local_c + 0x5c))(local_c,u_myrecord_007390e0);
    *(undefined4 *)(param_1 + 0x5c0) = *(undefined4 *)(iVar6 + 8);
    uStack_40 = (double)CONCAT44(0x738e1c,(undefined4)uStack_40);
    iVar6 = (**(code **)(*local_c + 0x5c))(local_c,u_myrecord_007390e0);
    iVar6 = *(int *)(iVar6 + 8);
    if (-1 < iVar6 + -1) {
      iVar7 = 0;
      do {
        uStack_40 = (double)CONCAT44(0x738e38,(undefined4)uStack_40);
        FUN_006cee98(PTR_DAT_006cc754);
        uStack_40 = (double)in_ST0;
        uStack_48 = (double)CONCAT44(0x738e4c,(undefined4)uStack_48);
        fVar9 = in_ST7;
        uVar2 = (**(code **)(*local_c + 0x5c))(local_c,u_myrecord_007390e0);
        uStack_48 = (double)CONCAT44(0x738e56,(undefined4)uStack_48);
        FUN_005ecadc(uVar2,iVar7,&local_70);
        uStack_48 = (double)CONCAT44(0x738e63,(undefined4)uStack_48);
        uVar2 = (**(code **)(*local_70 + 0x34))(local_70,u_apply_ts_007390f8);
        uStack_48 = (double)CONCAT44(extraout_EDX,uVar2);
        uStack_4c = 0x738e6f;
        in_ST0 = in_ST2;
        in_ST2 = in_ST4;
        in_ST4 = in_ST6;
        in_ST6 = fVar9;
        FUN_006cdb5c(PTR_DAT_006cc700);
        uStack_48 = (double)in_ST1;
        uStack_4c = 0x738e7b;
        fVar10 = in_ST6;
        uVar3 = FUN_004ad508();
        in_ST1 = in_ST3;
        fVar9 = in_ST5;
        fVar1 = in_ST7;
        if (extraout_EDX_00 == 0) {
          if (0x18 < uVar3) {
LAB_00738e89:
            uStack_40 = (double)CONCAT44(0x738e96,(undefined4)uStack_40);
            uVar2 = (**(code **)(*local_c + 0x5c))(local_c,u_myrecord_007390e0);
            uStack_40 = (double)CONCAT44(0x738ea0,(undefined4)uStack_40);
            FUN_005ecadc(uVar2,iVar7,&local_7c);
            uStack_40 = (double)CONCAT44(0x738eb0,(undefined4)uStack_40);
            (**(code **)(*local_7c + 0x4c))(local_7c,u_family_name_00739110,&local_78);
            uStack_40 = (double)CONCAT44(0x738ebb,(undefined4)uStack_40);
            FUN_00405564(&local_74,local_78);
            uStack_40._0_4_ = 0x738ecc;
            uStack_40._4_4_ = local_74;
            uVar2 = (**(code **)(*local_c + 0x5c))(local_c,u_myrecord_007390e0);
            uStack_40._0_4_ = 0x738ed6;
            FUN_005ecadc(uVar2,iVar7,&local_80);
            uStack_40._0_4_ = 0x738ee3;
            uVar4 = (**(code **)(*local_80 + 0x34))(local_80,&DAT_0073912c);
            uVar2 = uStack_40._4_4_;
            uStack_40 = (double)CONCAT44(0x738eed,(undefined4)uStack_40);
            FUN_00739bfc(param_1,uVar4,uVar2);
            in_ST1 = in_ST3;
            fVar9 = in_ST5;
            fVar1 = in_ST7;
          }
        }
        else if (0 < extraout_EDX_00) goto LAB_00738e89;
        in_ST7 = fVar10;
        in_ST5 = fVar1;
        in_ST3 = fVar9;
        uStack_40 = (double)CONCAT44(0x738efa,(undefined4)uStack_40);
        uVar2 = (**(code **)(*local_c + 0x5c))(local_c,u_myrecord_007390e0);
        uStack_40 = (double)CONCAT44(0x738f04,(undefined4)uStack_40);
        FUN_005ecadc(uVar2,iVar7,&local_84);
        uStack_40 = (double)CONCAT44(0x738f11,(undefined4)uStack_40);
        iVar5 = (**(code **)(*local_84 + 0x34))(local_84,u_status_00739138);
        if ((extraout_EDX_01 == 0) && (iVar5 == 2)) {
          uStack_40 = (double)CONCAT44(0x738f30,(undefined4)uStack_40);
          uVar2 = (**(code **)(*local_c + 0x5c))(local_c,u_myrecord_007390e0);
          uStack_40 = (double)CONCAT44(0x738f3d,(undefined4)uStack_40);
          FUN_005ecadc(uVar2,iVar7,&local_90);
          uStack_40 = (double)CONCAT44(0x738f53,(undefined4)uStack_40);
          (**(code **)(*local_90 + 0x4c))(local_90,u_family_name_00739110,&local_8c);
          uStack_40 = (double)CONCAT44(0x738f64,(undefined4)uStack_40);
          FUN_00405564(&local_88,local_8c);
          uStack_40._0_4_ = 0x738f78;
          uStack_40._4_4_ = local_88;
          uVar2 = (**(code **)(*local_c + 0x5c))(local_c,u_myrecord_007390e0);
          uStack_40._0_4_ = 0x738f85;
          FUN_005ecadc(uVar2,iVar7,&local_94);
          uStack_40._0_4_ = 0x738f95;
          uVar4 = (**(code **)(*local_94 + 0x34))(local_94,&DAT_0073912c);
          uVar2 = uStack_40._4_4_;
          uStack_40 = (double)CONCAT44(0x738f9f,(undefined4)uStack_40);
          FUN_00738b1c(param_1,uVar4,uVar2);
          *(int *)(param_1 + 0x5c0) = *(int *)(param_1 + 0x5c0) + -1;
        }
        iVar7 = iVar7 + 1;
        iVar6 = iVar6 + -1;
      } while (iVar6 != 0);
    }
  }
  iVar6 = iStack_30;
  *in_FS_OFFSET = (int)puStack_38;
  iStack_30 = 0x738fcb;
  FUN_00407300(&local_c,puStack_38,iVar6);
  *in_FS_OFFSET = (int)puStack_2c;
  puStack_24 = &LAB_00739065;
  puStack_28 = (undefined1 *)0x738fee;
  FUN_00405f54(&local_94,PTR_DAT_005e53f8,2);
  puStack_28 = (undefined1 *)0x738ff9;
  FUN_004059e8(&local_8c);
  puStack_28 = (undefined1 *)0x739004;
  FUN_004052dc(&local_88);
  puStack_28 = (undefined1 *)0x739017;
  FUN_00405f54(&local_84,PTR_DAT_005e53f8,3);
  puStack_28 = (undefined1 *)0x73901f;
  FUN_004059e8(&local_78);
  puStack_28 = (undefined1 *)0x739027;
  FUN_004052dc(&local_74);
  puStack_28 = (undefined1 *)0x73902f;
  FUN_00407300(&local_70);
  puStack_28 = (undefined1 *)0x73903c;
  FUN_00405a00(&local_6c,2);
  puStack_28 = (undefined1 *)0x73904a;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_28 = (undefined1 *)0x739052;
  FUN_00407300(&local_c);
  puStack_28 = (undefined1 *)0x73905a;
  FUN_004052dc(&local_8);
  return;
}

