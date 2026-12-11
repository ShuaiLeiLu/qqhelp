// rea decompile_all
// name: FUN_00726e58
// address: 0x726e58
// body: available
// range: 0x726e58-0x7270a4 inclusive
// range: 0x7270af-0x727125 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x726eac (push 0x727126 followed by fs-segment stack chaining); handler 0x727126 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x726ebe (push 0x7270a5 followed by fs-segment stack chaining); handler 0x7270a5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00726e58(undefined4 param_1,int param_2,int param_3)

{
  undefined1 *puVar1;
  char cVar2;
  ushort uVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar7;
  undefined4 uStack_bc;
  undefined1 *puStack_b8;
  undefined1 *puStack_b4;
  undefined4 local_b0;
  undefined1 *puStack_ac;
  undefined1 *puStack_a8;
  undefined4 local_98;
  undefined4 local_94 [2];
  int *local_8c;
  int *local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined1 local_7c;
  undefined4 *local_78;
  undefined1 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  int local_44;
  int local_40;
  int local_2c;
  int local_28;
  int *local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined1 local_5;
  
  local_98 = 0;
  local_70 = 0;
  local_84 = 0;
  local_8c = (int *)0x0;
  local_88 = (int *)0x0;
  local_6c = 0;
  local_68 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = (int *)0x0;
  puStack_a8 = (undefined1 *)0x726ea1;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_ac = &LAB_00727126;
  local_b0 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_b0;
  local_5 = 0;
  puStack_b8 = &LAB_007270a5;
  uStack_bc = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_bc;
  uVar7 = false;
  puStack_b4 = local_64 + 0x60;
  puStack_a8 = local_64 + 0x60;
  if (param_3 == 1) {
    puStack_b4 = local_64 + 0x60;
    puStack_a8 = local_64 + 0x60;
    FUN_006cdb5c(PTR_DAT_006cc700);
    FUN_006cee98(PTR_DAT_006cc754);
    cVar2 = FUN_004ad3b4();
    uVar7 = cVar2 == '\0';
    if (!(bool)uVar7) {
      FUN_006cee98(PTR_DAT_006cc754);
      uVar3 = FUN_004ad46c();
      uVar7 = uVar3 == 0x14;
      if (uVar3 < 0x14) {
        *in_FS_OFFSET = uStack_bc;
        goto LAB_007270b7;
      }
    }
  }
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCMPPickUp_00727184,
               s_http___nc_qzone_qq_com_cgi_bin_m_00727140);
  local_28 = param_3 >> 0x1f;
  local_44 = param_2;
  local_40 = param_2 >> 0x1f;
  local_2c = param_3;
  FUN_006ebda4(param_1,CONCAT22((short)(param_3 >> 0x1f),0x72),local_64,&local_c,1);
  FUN_00405b74(&local_68,local_c);
  FUN_005e5b04(local_68,&local_14);
  (**(code **)(*local_14 + 0x4c))(local_14,u_ecode_00727194,&local_6c);
  FUN_00405cb0(local_6c,&DAT_007271a4);
  if ((bool)uVar7) {
    local_5 = 1;
    iVar4 = (**(code **)(*local_14 + 0x5c))(local_14,&PTR_DAT_007271ac);
    iVar4 = *(int *)(iVar4 + 8);
    if (-1 < iVar4 + -1) {
      iVar6 = 0;
      do {
        uVar5 = (**(code **)(*local_14 + 0x5c))(local_14,&PTR_DAT_007271ac);
        FUN_005ecadc(uVar5,iVar6,&local_88);
        (**(code **)(*local_88 + 0x4c))(local_88,u_name_007271b8,&local_84);
        local_80 = local_84;
        local_7c = 0xf;
        uVar5 = (**(code **)(*local_14 + 0x5c))(local_14,&PTR_DAT_007271ac);
        FUN_005ecadc(uVar5,iVar6,&local_8c);
        local_94[0] = (**(code **)(*local_8c + 0x34))(local_8c,&DAT_007271c8);
        local_78 = local_94;
        local_74 = 0x10;
        FUN_0040e878(&DAT_007271d8,&local_80,1);
        FUN_004055a4(&local_10,local_70);
        iVar6 = iVar6 + 1;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
    }
    FUN_004055e8(&local_98,&LAB_007271e8,local_10);
    FUN_006d28f8(PTR_DAT_006cc754,local_98,0xff);
  }
  puVar1 = puStack_b4;
  *in_FS_OFFSET = uStack_bc;
  puStack_b4 = (undefined1 *)0x7270b7;
  FUN_00407300(&local_14,uStack_bc,puVar1);
LAB_007270b7:
  puVar1 = puStack_a8;
  *in_FS_OFFSET = local_b0;
  puStack_a8 = &LAB_0072712d;
  puStack_ac = (undefined1 *)0x7270cf;
  FUN_004052dc(&local_98,local_b0,puVar1);
  puStack_ac = (undefined1 *)0x7270e5;
  FUN_00405f54(&local_8c,PTR_DAT_005e53f8,2);
  puStack_ac = (undefined1 *)0x7270ed;
  FUN_004059e8(&local_84);
  puStack_ac = (undefined1 *)0x7270f5;
  FUN_004052dc(&local_70);
  puStack_ac = (undefined1 *)0x727102;
  FUN_00405a00(&local_6c,2);
  puStack_ac = (undefined1 *)0x727110;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_ac = (undefined1 *)0x727118;
  FUN_00407300(&local_14);
  puStack_ac = (undefined1 *)0x727125;
  FUN_00405300(&local_10,2);
  return;
}

