// rea decompile_all
// name: FUN_00755d54
// address: 0x755d54
// body: available
// range: 0x755d54-0x755ef1 inclusive
// range: 0x755efc-0x755f2d inclusive
// range: 0x755f38-0x755fa0 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x755d84 (push 0x755fa1 followed by fs-segment stack chaining); handler 0x755fa1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x755d92 (push 0x755f2e followed by fs-segment stack chaining); handler 0x755f2e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x755e28 (push 0x755ef2 followed by fs-segment stack chaining); handler 0x755ef2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00755d54(undefined4 param_1,undefined1 *param_2)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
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
  undefined1 local_64 [4];
  undefined4 uStack_60;
  undefined *local_5c;
  undefined4 local_58;
  undefined *local_54;
  undefined4 local_50;
  undefined4 uStack_4c;
  int iStack_48;
  undefined1 *local_44;
  undefined1 *local_40;
  undefined4 *puStack_3c;
  undefined4 uStack_38;
  int iStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_10 = (int *)&DAT_00000010;
  do {
    local_8 = 0;
    local_10 = (int *)((int)local_10 + -1);
  } while (local_10 != (int *)0x0);
  puStack_20 = (undefined1 *)0x755d79;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_24 = &LAB_00755fa1;
  puStack_28 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_28;
  uVar5 = 1;
  puStack_30 = &LAB_00755f2e;
  iStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_34;
  local_5c = (undefined *)0x0;
  local_58 = 0;
  local_54 = (undefined *)0x0;
  local_50 = 0;
  uStack_38 = 0x755dc7;
  puStack_2c = local_64 + 0x60;
  puStack_20 = local_64 + 0x60;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCMPXYGetWeeklyGift_00755ffc,
               s_https___nc_qzone_qq_com_cgi_bin__00755fb8);
  uStack_38 = 1;
  puStack_3c = &local_8;
  local_40 = (undefined1 *)0x755de4;
  local_44 = param_2;
  FUN_006ebda4(param_1,CONCAT22((short)((int)param_2 >> 0x1f),0x8b),local_64);
  local_40 = (undefined1 *)0x755def;
  FUN_00405b74(&local_68,local_8);
  local_40 = (undefined1 *)0x755dfa;
  FUN_005e5b04(local_68,&local_10);
  local_40 = (undefined1 *)0x755e0a;
  (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_00756014,&local_6c);
  local_40 = (undefined1 *)0x755e17;
  FUN_00405cb0(local_6c,&DAT_00756024);
  if ((bool)uVar5) {
    local_44 = &LAB_00755ef2;
    iStack_48 = *in_FS_OFFSET;
    *in_FS_OFFSET = (int)&iStack_48;
    uStack_4c = 0x755e38;
    local_40 = local_64 + 0x60;
    iVar2 = (**(code **)(*local_10 + 0x5c))(local_10,&PTR_DAT_0075602c);
    if (iVar2 != 0) {
      uStack_4c = 0x755e4d;
      iVar2 = (**(code **)(*local_10 + 0x5c))(local_10,&PTR_DAT_0075602c);
      iVar2 = *(int *)(iVar2 + 8);
      if (-1 < iVar2 + -1) {
        iVar4 = 0;
        do {
          uStack_4c = 0x755e67;
          FUN_00405b74(&local_74,local_c);
          uStack_4c = local_74;
          local_50 = 0x755e77;
          uVar3 = (**(code **)(*local_10 + 0x5c))(local_10,&PTR_DAT_0075602c);
          local_50 = 0x755e81;
          FUN_005ecadc(uVar3,iVar4,&local_7c);
          local_50 = 0x755e91;
          (**(code **)(*local_7c + 0x4c))(local_7c,u_name_00756038,&local_78);
          local_50 = local_78;
          local_54 = &DAT_00756048;
          local_58 = 0x755ea6;
          uVar3 = (**(code **)(*local_10 + 0x5c))(local_10,&PTR_DAT_0075602c);
          local_58 = 0x755eb0;
          FUN_005ecadc(uVar3,iVar4,&local_84);
          local_58 = 0x755ec0;
          (**(code **)(*local_84 + 0x4c))(local_84,&DAT_00756050,&local_80);
          local_58 = local_80;
          local_5c = &DAT_0075605c;
          uStack_60 = 0x755ed5;
          FUN_00405c68(&local_70,5);
          uStack_4c = 0x755ee0;
          FUN_00405564(&local_c,local_70);
          iVar4 = iVar4 + 1;
          iVar2 = iVar2 + -1;
        } while (iVar2 != 0);
      }
    }
    *in_FS_OFFSET = iStack_48;
    local_40 = (undefined1 *)0x755f0f;
    FUN_004055e8(&local_88,&DAT_00756068,local_c);
    local_40 = (undefined1 *)0x755f24;
    FUN_006d28f8(PTR_DAT_006cc754,local_88,0xff);
  }
  iVar2 = iStack_34;
  *in_FS_OFFSET = (int)puStack_3c;
  iStack_34 = 0x755f40;
  FUN_00407300(&local_10,puStack_3c,iVar2);
  puVar1 = puStack_28;
  *in_FS_OFFSET = (int)puStack_30;
  puStack_28 = &LAB_00755fa8;
  puStack_2c = (undefined1 *)0x755f58;
  FUN_004052dc(&local_88,puStack_30,puVar1);
  puStack_2c = (undefined1 *)0x755f60;
  FUN_00407300(&local_84);
  puStack_2c = (undefined1 *)0x755f68;
  FUN_004059e8(&local_80);
  puStack_2c = (undefined1 *)0x755f70;
  FUN_00407300(&local_7c);
  puStack_2c = (undefined1 *)0x755f7d;
  FUN_00405a00(&local_78,5);
  puStack_2c = (undefined1 *)0x755f8b;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_2c = (undefined1 *)0x755f93;
  FUN_00407300(&local_10);
  puStack_2c = (undefined1 *)0x755fa0;
  FUN_00405300(&local_c,2);
  return;
}

