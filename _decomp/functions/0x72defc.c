// rea decompile_all
// name: FUN_0072defc
// address: 0x72defc
// body: available
// range: 0x72defc-0x72e09b inclusive
// range: 0x72e0a6-0x72e10e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72df2a (push 0x72e10f followed by fs-segment stack chaining); handler 0x72e10f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72df3c (push 0x72e09c followed by fs-segment stack chaining); handler 0x72e09c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0072defc(undefined4 param_1)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined2 extraout_var;
  int *unaff_EBX;
  int iVar4;
  int *in_FS_OFFSET;
  undefined1 uVar5;
  undefined4 local_88;
  int *local_84;
  undefined4 local_80;
  int *local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined *local_50;
  undefined4 uStack_4c;
  undefined *puStack_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  int *piStack_3c;
  undefined4 uStack_38;
  int iStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_10;
  int local_c;
  undefined4 uStack_8;
  
  local_10 = 0x10;
  do {
    uStack_8 = 0;
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  puStack_20 = (undefined1 *)0x72df1f;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_24 = &LAB_0072e10f;
  puStack_28 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_28;
  uStack_8 = uStack_8 & 0xffffff;
  uVar5 = 1;
  puStack_30 = &LAB_0072e09c;
  iStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_34;
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = (undefined *)0x0;
  uStack_38 = 0x72df71;
  puStack_2c = local_64 + 0x60;
  puStack_20 = local_64 + 0x60;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCMPPKMonthGift_0072e170,
               s_http___nc_qzone_qq_com_cgi_bin_m_0072e128);
  uStack_38 = 1;
  piStack_3c = &local_c;
  uStack_40 = 0x72df85;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0x79),local_64);
  uStack_40 = 0x72df90;
  FUN_00405b74(&local_68,local_c);
  uStack_40 = 0x72df9b;
  FUN_005e5b04(local_68,local_64 + 0x50);
  uStack_40 = 0x72dfab;
  (**(code **)(*unaff_EBX + 0x4c))(unaff_EBX,u_ecode_0072e184,&local_6c);
  uStack_40 = 0x72dfb8;
  FUN_00405cb0(local_6c,&DAT_0072e194);
  if ((bool)uVar5) {
    uStack_8 = CONCAT13(1,(undefined3)uStack_8);
    uStack_40 = 0x72dfcf;
    iVar2 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,&PTR_DAT_0072e19c);
    iVar2 = *(int *)(iVar2 + 8);
    if (-1 < iVar2 + -1) {
      iVar4 = 0;
      do {
        uStack_40 = 0x72dfe9;
        FUN_00405b74(&local_74,local_10);
        uStack_40 = local_74;
        uStack_44 = 0x72dff9;
        uVar3 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,&PTR_DAT_0072e19c);
        uStack_44 = 0x72e003;
        FUN_005ecadc(uVar3,iVar4,&local_7c);
        uStack_44 = 0x72e013;
        (**(code **)(*local_7c + 0x4c))(local_7c,u_name_0072e1a8,&local_78);
        uStack_44 = local_78;
        puStack_48 = &DAT_0072e1b8;
        uStack_4c = 0x72e028;
        uVar3 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,&PTR_DAT_0072e19c);
        uStack_4c = 0x72e032;
        FUN_005ecadc(uVar3,iVar4,&local_84);
        uStack_4c = 0x72e042;
        (**(code **)(*local_84 + 0x4c))(local_84,&DAT_0072e1c0,&local_80);
        uStack_4c = local_80;
        local_50 = &DAT_0072e1cc;
        local_54 = 0x72e057;
        FUN_00405c68(&local_70,5);
        uStack_40 = 0x72e062;
        FUN_00405564(&local_10,local_70);
        iVar4 = iVar4 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
    uStack_40 = 0x72e07d;
    FUN_004055e8(&local_88,&LAB_0072e1d8,local_10);
    uStack_40 = 0x72e092;
    FUN_006d28f8(PTR_DAT_006cc754,local_88,0xff);
  }
  iVar2 = iStack_34;
  *in_FS_OFFSET = (int)piStack_3c;
  iStack_34 = 0x72e0ae;
  FUN_00407300(local_64 + 0x50,piStack_3c,iVar2);
  puVar1 = puStack_28;
  *in_FS_OFFSET = (int)puStack_30;
  puStack_28 = &LAB_0072e116;
  puStack_2c = (undefined1 *)0x72e0c6;
  FUN_004052dc(&local_88,puStack_30,puVar1);
  puStack_2c = (undefined1 *)0x72e0ce;
  FUN_00407300(&local_84);
  puStack_2c = (undefined1 *)0x72e0d6;
  FUN_004059e8(&local_80);
  puStack_2c = (undefined1 *)0x72e0de;
  FUN_00407300(&local_7c);
  puStack_2c = (undefined1 *)0x72e0eb;
  FUN_00405a00(&local_78,5);
  puStack_2c = (undefined1 *)0x72e0f9;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_2c = (undefined1 *)0x72e101;
  FUN_00407300(local_64 + 0x50);
  puStack_2c = (undefined1 *)0x72e10e;
  FUN_00405300(&local_10,2);
  return;
}

