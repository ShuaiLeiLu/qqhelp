// rea decompile_all
// name: FUN_00717624
// address: 0x717624
// body: available
// range: 0x717624-0x71780e inclusive
// range: 0x717819-0x71788e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x717652 (push 0x71788f followed by fs-segment stack chaining); handler 0x71788f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x717660 (push 0x71780f followed by fs-segment stack chaining); handler 0x71780f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00717624(int param_1)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined2 extraout_var;
  int iVar5;
  int *in_FS_OFFSET;
  undefined1 uVar6;
  undefined4 local_90;
  undefined1 local_8c;
  undefined4 local_88;
  int *local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  int *local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined *local_54;
  undefined4 local_50;
  undefined4 uStack_4c;
  undefined *puStack_48;
  undefined4 uStack_44;
  undefined4 *puStack_40;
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
  
  local_10 = (int *)&DAT_00000011;
  do {
    local_8 = 0;
    local_10 = (int *)((int)local_10 + -1);
  } while (local_10 != (int *)0x0);
  puStack_20 = (undefined1 *)0x717647;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_24 = &LAB_0071788f;
  puStack_28 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_28;
  uVar6 = 1;
  puStack_30 = &LAB_0071780f;
  iStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_34;
  local_5c = 0;
  local_58 = 0;
  local_54 = (undefined *)0x0;
  local_50 = 0;
  uStack_38 = 0x717695;
  puStack_2c = local_64 + 0x60;
  puStack_20 = local_64 + 0x60;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCLevelUpPool_007178e0,
               s_http___nc_qzone_qq_com_cgi_bin_c_007178a8);
  uStack_38 = 1;
  puStack_3c = &local_8;
  puStack_40 = (undefined4 *)0x7176a9;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0xbf),local_64);
  puStack_40 = (undefined4 *)0x7176b4;
  FUN_00405b74(&local_68,local_8);
  puStack_40 = (undefined4 *)0x7176bf;
  FUN_005e5b04(local_68,&local_10);
  puStack_40 = (undefined4 *)0x7176cf;
  (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_007178f4,&local_6c);
  puStack_40 = (undefined4 *)0x7176dc;
  FUN_00405cb0(local_6c,&DAT_00717904);
  if ((bool)uVar6) {
    puStack_40 = (undefined4 *)0x7176f2;
    uVar2 = func_0x00719d48(param_1,**(int **)(param_1 + 0x118) + 1);
    *(undefined4 *)(param_1 + 0x118) = uVar2;
    puStack_40 = (undefined4 *)0x717705;
    iVar3 = (**(code **)(*local_10 + 0x5c))(local_10,&PTR_DAT_0071790c);
    iVar3 = *(int *)(iVar3 + 8);
    if (-1 < iVar3 + -1) {
      iVar5 = 0;
      do {
        puStack_40 = (undefined4 *)0x717721;
        uVar2 = (**(code **)(*local_10 + 0x5c))(local_10,&PTR_DAT_0071790c);
        puStack_40 = (undefined4 *)0x71772b;
        FUN_005ecadc(uVar2,iVar5,&local_70);
        puStack_40 = (undefined4 *)0x717738;
        uVar2 = (**(code **)(*local_70 + 0x34))(local_70,&PTR_DAT_00717918);
        puStack_40 = (undefined4 *)0x717746;
        iVar4 = FUN_006c2724(*(undefined4 *)PTR_DAT_00787630,uVar2);
        if (iVar4 != 0) {
          puStack_40 = (undefined4 *)local_c;
          uStack_44 = *(undefined4 *)(iVar4 + 4);
          puStack_48 = &DAT_00717928;
          uStack_4c = 0x71776a;
          FUN_0040565c(&local_7c,3);
          uStack_4c = 0x717775;
          FUN_00405b74(&local_78,local_7c);
          uStack_4c = local_78;
          local_50 = 0x717785;
          uVar2 = (**(code **)(*local_10 + 0x5c))(local_10,&PTR_DAT_0071790c);
          local_50 = 0x71778f;
          FUN_005ecadc(uVar2,iVar5,&local_84);
          local_50 = 0x71779f;
          (**(code **)(*local_84 + 0x4c))(local_84,u_need_00717930,&local_80);
          local_50 = local_80;
          local_54 = &DAT_00717940;
          local_58 = 0x7177b4;
          FUN_00405c68(&local_74,3);
          puStack_40 = (undefined4 *)0x7177bf;
          FUN_00405564(&local_c,local_74);
        }
        iVar5 = iVar5 + 1;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
    }
    puStack_40 = &local_88;
    local_90 = local_c;
    local_8c = 0xb;
    uStack_44 = 0x7177f0;
    FUN_0040e878(&LAB_0071794c,&local_90,0);
    puStack_40 = (undefined4 *)0x717805;
    FUN_006d28f8(PTR_DAT_006cc754,local_88,0xff);
  }
  puVar1 = puStack_28;
  *in_FS_OFFSET = (int)puStack_3c;
  *in_FS_OFFSET = (int)puStack_30;
  puStack_28 = &LAB_00717896;
  puStack_2c = (undefined1 *)0x717831;
  FUN_004052dc(&local_88,puStack_30,puVar1);
  puStack_2c = (undefined1 *)0x717839;
  FUN_00407300(&local_84);
  puStack_2c = (undefined1 *)0x717841;
  FUN_004059e8(&local_80);
  puStack_2c = (undefined1 *)0x717849;
  FUN_004052dc(&local_7c);
  puStack_2c = (undefined1 *)0x717856;
  FUN_00405a00(&local_78,2);
  puStack_2c = (undefined1 *)0x71785e;
  FUN_00407300(&local_70);
  puStack_2c = (undefined1 *)0x71786b;
  FUN_00405a00(&local_6c,2);
  puStack_2c = (undefined1 *)0x717879;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_2c = (undefined1 *)0x717881;
  FUN_00407300(&local_10);
  puStack_2c = (undefined1 *)0x71788e;
  FUN_00405300(&local_c,2);
  return;
}

