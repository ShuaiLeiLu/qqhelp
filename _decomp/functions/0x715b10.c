// rea decompile_all
// name: FUN_00715b10
// address: 0x715b10
// body: available
// range: 0x715b10-0x715ee9 inclusive
// range: 0x715ef4-0x715f4a inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x715b3e (push 0x715f4b followed by fs-segment stack chaining); handler 0x715f4b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x715b4c (push 0x715eea followed by fs-segment stack chaining); handler 0x715eea lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00715b10(int param_1)

{
  bool bVar1;
  char cVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  undefined2 extraout_var;
  int extraout_EDX;
  int extraout_EDX_00;
  int *in_FS_OFFSET;
  undefined1 uVar6;
  float10 in_ST0;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 fVar7;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  float10 in_ST7;
  int *local_90;
  int *local_8c;
  int *local_88;
  int *local_84;
  int *local_80;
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
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  undefined4 *puStack_3c;
  undefined4 uStack_38;
  int iStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  int local_10;
  int *local_c;
  undefined4 local_8;
  
  iVar5 = 0x11;
  do {
    local_8 = 0;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  puStack_20 = (undefined1 *)0x715b33;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_24 = &LAB_00715f4b;
  puStack_28 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_28;
  uVar6 = 1;
  puStack_30 = &LAB_00715eea;
  iStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_34;
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  uStack_38 = 0x715b81;
  puStack_2c = local_64 + 0x60;
  puStack_20 = local_64 + 0x60;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCFuseHome_00715fa8,
               s_http___nc_qzone_qq_com_cgi_bin_c_00715f64);
  uStack_38 = 1;
  puStack_3c = &local_8;
  uStack_40 = 0x715b95;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0xcb),local_64);
  uStack_40 = 0x715ba0;
  FUN_00405b74(&local_68,local_8);
  uStack_40 = 0x715bab;
  FUN_005e5b04(local_68,&local_c);
  uStack_40 = 0x715bbb;
  (**(code **)(*local_c + 0x4c))(local_c,u_ecode_00715fb8,&local_6c);
  uStack_40 = 0x715bc8;
  FUN_00405cb0(local_6c,&DAT_00715fc8);
  if (!(bool)uVar6) goto LAB_00715ee0;
  uStack_40 = 0x715bdb;
  uVar3 = (**(code **)(*local_c + 0x34))(local_c,&DAT_00715fd0);
  *(undefined4 *)(param_1 + 0x2f8) = uVar3;
  uStack_40 = 0x715bee;
  iVar5 = (**(code **)(*local_c + 0x34))(local_c,u_helperWorkTime_00715fdc);
  fVar7 = in_ST3;
  if (extraout_EDX == 0) {
    if (iVar5 == 0) goto LAB_00715c2b;
LAB_00715bfc:
    uStack_40 = 0x715c09;
    uStack_44 = (**(code **)(*local_c + 0x34))(local_c,u_helperVailTime_00716000);
    uStack_48 = 0x715c15;
    fVar7 = in_ST5;
    in_ST5 = in_ST7;
    FUN_006cdb5c(PTR_DAT_006cc700);
    local_74 = (double)in_ST0;
    uStack_40 = 0x715c23;
    in_ST0 = in_ST2;
    in_ST2 = in_ST4;
    in_ST4 = in_ST6;
    in_ST6 = in_ST5;
    FUN_006cee98(PTR_DAT_006cc754);
    bVar1 = (float10)local_74 <= in_ST1;
    in_ST1 = in_ST3;
    in_ST7 = in_ST6;
    if (bVar1) goto LAB_00715c2b;
    uVar6 = 1;
  }
  else {
    if (0 < extraout_EDX) goto LAB_00715bfc;
LAB_00715c2b:
    uVar6 = 0;
    in_ST3 = in_ST1;
  }
  *(undefined1 *)(param_1 + 0x304) = uVar6;
  uStack_40 = 0x715c48;
  FUN_00406b60(param_1 + 0x2fc,PTR_DAT_006eba48);
  uStack_40 = 0x715c55;
  iVar5 = (**(code **)(*local_c + 0x5c))(local_c,u_crop_list_00716024);
  uStack_40 = *(undefined4 *)(iVar5 + 8);
  uStack_44 = 0x715c6f;
  FUN_00406a34(param_1 + 0x2fc,PTR_DAT_006eba48,1);
  uStack_40 = 0x715c7d;
  local_10 = FUN_00406858(*(undefined4 *)(param_1 + 0x2fc));
  if (-1 < local_10 + -1) {
    iVar5 = 0;
    do {
      uStack_40 = 0x715c95;
      uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_crop_list_00716024);
      uStack_40 = 0x715c9f;
      FUN_005ecadc(uVar3,iVar5,&local_78);
      uStack_40 = 0x715cac;
      uVar3 = (**(code **)(*local_78 + 0x34))(local_78,&DAT_0071603c);
      uStack_40 = 0x715cba;
      uVar3 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,uVar3);
      *(undefined4 *)(*(int *)(param_1 + 0x2fc) + iVar5 * 8) = uVar3;
      uStack_40 = 0x715cd0;
      uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_crop_list_00716024);
      uStack_40 = 0x715cda;
      FUN_005ecadc(uVar3,iVar5,&local_7c);
      uStack_40 = 0x715ce7;
      uVar3 = (**(code **)(*local_7c + 0x34))(local_7c,u_price_00716048);
      *(undefined4 *)(*(int *)(param_1 + 0x2fc) + 4 + iVar5 * 8) = uVar3;
      iVar5 = iVar5 + 1;
      local_10 = local_10 + -1;
    } while (local_10 != 0);
  }
  uStack_40 = 0x715d08;
  FUN_00406b60(param_1 + 0x300,PTR_DAT_006eba70);
  uStack_40 = 0x715d15;
  iVar5 = (**(code **)(*local_c + 0x5c))(local_c,u_list_00716058);
  uStack_40 = *(undefined4 *)(iVar5 + 8);
  uStack_44 = 0x715d2f;
  FUN_00406a34(param_1 + 0x300,PTR_DAT_006eba70,1);
  uStack_40 = 0x715d3d;
  local_10 = FUN_00406858(*(undefined4 *)(param_1 + 0x300));
  if (-1 < local_10 + -1) {
    iVar5 = 0;
    do {
      uStack_40 = 0x715d59;
      uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_list_00716058);
      uStack_40 = 0x715d63;
      FUN_005ecadc(uVar3,iVar5,&local_80);
      uStack_40 = 0x715d70;
      uVar3 = (**(code **)(*local_80 + 0x34))(local_80,&PTR_LAB_006f005f_3_00716068);
      *(undefined4 *)(*(int *)(param_1 + 0x300) + iVar5 * 0x18) = uVar3;
      uStack_40 = 0x715d89;
      uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_list_00716058);
      uStack_40 = 0x715d93;
      FUN_005ecadc(uVar3,iVar5,&local_84);
      uStack_40 = 0x715da0;
      uVar3 = (**(code **)(*local_84 + 0x34))(local_84,&DAT_0071603c);
      *(undefined4 *)(*(int *)(param_1 + 0x300) + 4 + iVar5 * 0x18) = uVar3;
      uStack_40 = 0x715dba;
      uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_list_00716058);
      uStack_40 = 0x715dc7;
      FUN_005ecadc(uVar3,iVar5,&local_88);
      uStack_40 = 0x715dd7;
      uVar3 = (**(code **)(*local_88 + 0x34))(local_88,u_output_00716074);
      *(undefined4 *)(*(int *)(param_1 + 0x300) + 8 + iVar5 * 0x18) = uVar3;
      uStack_40 = 0x715df1;
      uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_list_00716058);
      uStack_40 = 0x715dfe;
      FUN_005ecadc(uVar3,iVar5,&local_8c);
      uStack_40 = 0x715e0e;
      iVar4 = (**(code **)(*local_8c + 0x34))(local_8c,u_plant_time_00716088);
      if (extraout_EDX_00 == 0) {
        if (iVar4 == 0) goto LAB_00715e62;
LAB_00715e1c:
        uStack_40 = 0x715e29;
        uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_list_00716058);
        uStack_40 = 0x715e36;
        FUN_005ecadc(uVar3,iVar5,&local_90);
        uStack_40 = 0x715e46;
        uStack_44 = (**(code **)(*local_90 + 0x34))(local_90,u_plant_time_00716088);
        uStack_48 = 0x715e52;
        FUN_006cdb5c(PTR_DAT_006cc700);
        *(double *)(*(int *)(param_1 + 0x300) + 0x10 + iVar5 * 0x18) = (double)in_ST0;
        in_ST0 = in_ST3;
        in_ST3 = in_ST2;
        in_ST2 = fVar7;
        fVar7 = in_ST4;
        in_ST4 = in_ST5;
        in_ST5 = in_ST6;
        in_ST6 = in_ST7;
      }
      else {
        if (0 < extraout_EDX_00) goto LAB_00715e1c;
LAB_00715e62:
        iVar4 = *(int *)(param_1 + 0x300);
        *(undefined4 *)(iVar4 + 0x10 + iVar5 * 0x18) = 0;
        *(undefined4 *)(iVar4 + 0x14 + iVar5 * 0x18) = 0;
      }
      iVar5 = iVar5 + 1;
      local_10 = local_10 + -1;
    } while (local_10 != 0);
  }
  uStack_40 = 0x715e93;
  cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoFuse_007160a4);
  if (cVar2 != '\0') {
    uStack_40 = 0x715e9e;
    FUN_007164d0(param_1);
  }
  uStack_40 = 0x715eb2;
  cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoSaleFuse_007160bc);
  if (cVar2 != '\0') {
    uStack_40 = 0x715eca;
    iVar5 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoSaleFuseEdt_007160dc);
    uStack_40 = 0x715ed9;
    FUN_00721088(param_1,*(int *)(param_1 + 0x2f8) - iVar5);
  }
  uStack_40 = 0x715ee0;
  FUN_00716a38(param_1);
LAB_00715ee0:
  iVar5 = iStack_34;
  *in_FS_OFFSET = (int)puStack_3c;
  iStack_34 = 0x715efc;
  FUN_00407300(&local_c,puStack_3c,iVar5);
  *in_FS_OFFSET = (int)puStack_30;
  puStack_28 = &LAB_00715f52;
  puStack_2c = (undefined1 *)0x715f1f;
  FUN_00405f54(&local_90,PTR_DAT_005e53f8,7);
  puStack_2c = (undefined1 *)0x715f2c;
  FUN_00405a00(&local_6c,2);
  puStack_2c = (undefined1 *)0x715f3a;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_2c = (undefined1 *)0x715f42;
  FUN_00407300(&local_c);
  puStack_2c = (undefined1 *)0x715f4a;
  FUN_004052dc(&local_8);
  return;
}

