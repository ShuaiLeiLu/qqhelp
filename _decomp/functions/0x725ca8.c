// rea decompile_all
// name: FUN_00725ca8
// address: 0x725ca8
// body: available
// range: 0x725ca8-0x725eb3 inclusive
// range: 0x725ebe-0x725f41 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x725cd6 (push 0x725f42 followed by fs-segment stack chaining); handler 0x725f42 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x725ce8 (push 0x725eb4 followed by fs-segment stack chaining); handler 0x725eb4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00725ca8(undefined4 param_1)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined2 extraout_var;
  int *unaff_EBX;
  int iVar4;
  int iVar5;
  int *in_FS_OFFSET;
  undefined1 uVar6;
  undefined4 local_a0;
  int local_9c;
  undefined4 local_98 [2];
  int *local_90;
  int *local_8c;
  undefined4 local_88;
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
  undefined4 uStack_40;
  int *piStack_3c;
  undefined4 *puStack_38;
  int iStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_10;
  int local_c;
  undefined4 uStack_8;
  
  local_10 = 0x13;
  do {
    uStack_8 = 0;
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  puStack_20 = (undefined1 *)0x725ccb;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_24 = &LAB_00725f42;
  puStack_28 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_28;
  uStack_8 = uStack_8 & 0xffffff;
  uVar6 = 1;
  puStack_30 = &LAB_00725eb4;
  iStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_34;
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  puStack_38 = (undefined4 *)0x725d1d;
  puStack_2c = local_64 + 0x60;
  puStack_20 = local_64 + 0x60;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCMPHarvest_00725fa0,
               s_http___nc_qzone_qq_com_cgi_bin_m_00725f5c);
  puStack_38 = (undefined4 *)0x1;
  piStack_3c = &local_c;
  uStack_40 = 0x725d31;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0x71),local_64);
  uStack_40 = 0x725d3c;
  FUN_00405b74(&local_68,local_c);
  uStack_40 = 0x725d47;
  FUN_005e5b04(local_68,local_64 + 0x50);
  uStack_40 = 0x725d57;
  (**(code **)(*unaff_EBX + 0x4c))(unaff_EBX,u_ecode_00725fb0,&local_6c);
  uStack_40 = 0x725d64;
  FUN_00405cb0(local_6c,&DAT_00725fc0);
  if ((bool)uVar6) {
    uStack_8 = CONCAT13(1,(undefined3)uStack_8);
    uStack_40 = 0x725d7b;
    iVar2 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_harvest_00725fc8);
    iVar5 = *(int *)(iVar2 + 8);
    if (-1 < iVar5 + -1) {
      iVar4 = 0;
      do {
        puStack_38 = &local_70;
        piStack_3c = (int *)0x725d9b;
        uVar3 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_harvest_00725fc8);
        piStack_3c = (int *)0x725da8;
        FUN_005ecadc(uVar3,iVar4,&local_8c);
        piStack_3c = (int *)0x725dbe;
        (**(code **)(*local_8c + 0x4c))(local_8c,u_crop_id_00725fdc,&local_88);
        piStack_3c = (int *)0x725dce;
        FUN_00405ba0(&local_88,u__name_00725ff0);
        piStack_3c = (int *)0x725de3;
        (**(code **)(**(int **)PTR_DAT_00786550 + 0x4c))
                  (*(int **)PTR_DAT_00786550,local_88,&local_84);
        local_80 = local_84;
        local_7c = 0xf;
        piStack_3c = (int *)0x725dfa;
        uVar3 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_harvest_00725fc8);
        piStack_3c = (int *)0x725e07;
        FUN_005ecadc(uVar3,iVar4,&local_90);
        piStack_3c = (int *)0x725e17;
        local_98[0] = (**(code **)(*local_90 + 0x34))(local_90,&DAT_00726000);
        local_78 = local_98;
        local_74 = 0x10;
        piStack_3c = (int *)0x725e42;
        FUN_0040e878(&DAT_00726010,&local_80,1);
        puStack_38 = (undefined4 *)0x725e4d;
        iVar2 = FUN_004055a4(&local_10,local_70);
        iVar4 = iVar4 + 1;
        iVar5 = iVar5 + -1;
      } while (iVar5 != 0);
    }
    puStack_38 = (undefined4 *)CONCAT31((int3)((uint)iVar2 >> 8),DAT_00726018);
    piStack_3c = &local_9c;
    uStack_40 = 0x725e74;
    FUN_00413aa4(local_10,&DAT_00726034,&DAT_00726024);
    uStack_40 = 0x725e82;
    FUN_00405374(&local_10,local_9c);
    uStack_40 = 0x725e95;
    FUN_004055e8(&local_a0,&LAB_00726044,local_10);
    uStack_40 = 0x725eaa;
    FUN_006d28f8(PTR_DAT_006cc754,local_a0,0xff);
  }
  iVar5 = iStack_34;
  *in_FS_OFFSET = (int)piStack_3c;
  iStack_34 = 0x725ec6;
  FUN_00407300(local_64 + 0x50,piStack_3c,iVar5);
  puVar1 = puStack_28;
  *in_FS_OFFSET = (int)puStack_30;
  puStack_28 = &LAB_00725f49;
  puStack_2c = (undefined1 *)0x725ee3;
  FUN_00405300(&local_a0,2,puVar1);
  puStack_2c = (undefined1 *)0x725ef9;
  FUN_00405f54(&local_90,PTR_DAT_005e53f8,2);
  puStack_2c = (undefined1 *)0x725f09;
  FUN_00405a00(&local_88,2);
  puStack_2c = (undefined1 *)0x725f11;
  FUN_004052dc(&local_70);
  puStack_2c = (undefined1 *)0x725f1e;
  FUN_00405a00(&local_6c,2);
  puStack_2c = (undefined1 *)0x725f2c;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_2c = (undefined1 *)0x725f34;
  FUN_00407300(local_64 + 0x50);
  puStack_2c = (undefined1 *)0x725f41;
  FUN_00405300(&local_10,2);
  return;
}

