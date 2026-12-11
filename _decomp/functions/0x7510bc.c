// rea decompile_all
// name: FUN_007510bc
// address: 0x7510bc
// body: available
// range: 0x7510bc-0x751328 inclusive
// range: 0x751333-0x7513cf inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7510f4 (push 0x7513d0 followed by fs-segment stack chaining); handler 0x7513d0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x751106 (push 0x751329 followed by fs-segment stack chaining); handler 0x751329 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_007510bc(undefined4 param_1,undefined *param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  int *piVar2;
  undefined1 *puVar3;
  int iVar4;
  int unaff_EBX;
  undefined4 unaff_ESI;
  int *unaff_EDI;
  int *in_FS_OFFSET;
  undefined1 uVar5;
  undefined4 local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  int *local_98;
  int *local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  int *local_7c;
  int *local_78;
  undefined1 local_74 [8];
  undefined4 local_6c;
  undefined4 local_68;
  undefined *local_64;
  undefined4 local_60;
  undefined *puStack_5c;
  undefined4 uStack_58;
  undefined *local_54;
  int local_50;
  undefined *local_4c;
  undefined4 local_48;
  int *local_44;
  undefined4 *puStack_40;
  undefined4 local_3c;
  int local_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 uStack_24;
  undefined4 local_14;
  undefined1 local_d;
  undefined *local_c;
  undefined4 local_8;
  
  local_14 = 0x14;
  do {
    local_14 = local_14 + -1;
  } while (local_14 != 0);
  LOCK();
  UNLOCK();
  uStack_24 = (undefined1 *)0x7510e9;
  local_c = param_2;
  local_8 = param_1;
  FUN_00405e38(local_74,PTR_DAT_006cc4e0);
  puStack_28 = &LAB_007513d0;
  puStack_2c = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_2c;
  local_d = 0;
  puStack_34 = &LAB_00751329;
  local_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_38;
  local_3c = 0x75111f;
  puStack_30 = local_74 + 0x70;
  uStack_24 = local_74 + 0x70;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCTimeXTUp_00751438,
               s_https___nc_qzone_qq_com_cgi_bin__007513f0);
  local_6c = 0;
  local_68 = 0;
  local_64 = (undefined *)0x0;
  local_60 = 0;
  local_50 = (int)local_c >> 0x1f;
  local_54 = local_c;
  local_4c = (undefined *)0x0;
  local_48 = 0;
  local_3c = 0;
  puStack_40 = (undefined4 *)0x3;
  local_44 = (int *)0x751166;
  (**(code **)(**(int **)PTR_DAT_00786944 + 0x24))
            (*(int **)PTR_DAT_00786944,u_product_00751448,&local_7c);
  local_44 = local_7c;
  local_48 = 0x751174;
  FUN_0040d0a8(0,&local_84);
  local_48 = 0x75117f;
  FUN_00405b74(&local_80,local_84);
  piVar2 = local_44;
  iVar4 = *local_44;
  local_44 = (int *)0x75118b;
  (**(code **)(iVar4 + 0x24))(piVar2,local_80,&local_78);
  local_44 = (int *)0x751198;
  (**(code **)(*local_78 + 0x34))(local_78,u_type_0075145c);
  local_44 = (int *)0x75119d;
  iVar4 = FUN_0040649c();
  uVar5 = iVar4 == -1;
  local_38 = param_4 >> 0x1f;
  local_3c = 1;
  puStack_40 = &local_14;
  local_44 = (int *)0x7511c2;
  FUN_006ebda4(local_8,CONCAT22((short)(param_4 >> 0x1f),0x45),local_74);
  local_44 = (int *)0x7511d0;
  FUN_00405b74(&local_88,local_14);
  local_44 = (int *)0x7511de;
  FUN_005e5b04(local_88,local_74 + 0x54);
  local_44 = (int *)0x7511f1;
  (**(code **)(*unaff_EDI + 0x4c))(unaff_EDI,u_ecode_0075146c,&local_8c);
  local_44 = (int *)0x751201;
  FUN_00405cb0(local_8c,&DAT_0075147c);
  if ((bool)uVar5) {
    local_d = 1;
    local_44 = (int *)0x751222;
    (**(code **)(**(int **)PTR_DAT_00786944 + 0x24))
              (*(int **)PTR_DAT_00786944,u_product_00751448,&local_98);
    local_44 = local_98;
    local_48 = 0x751236;
    FUN_0040d0a8(0,&local_a0);
    local_48 = 0x751247;
    FUN_00405b74(&local_9c,local_a0);
    piVar2 = local_44;
    iVar1 = *local_44;
    local_44 = (int *)0x751259;
    (**(code **)(iVar1 + 0x24))(piVar2,local_9c,&local_94);
    local_44 = (int *)0x75126f;
    (**(code **)(*local_94 + 0x4c))(local_94,u_name_00751484,&local_90);
    local_44 = (int *)0x75127d;
    FUN_00405564(local_74 + 0x5c,local_90);
    if (iVar4 == 0) {
      local_44 = (int *)0x751295;
      FUN_00405374(local_74 + 0x58,&DAT_00751498);
    }
    else if (iVar4 == 1) {
      local_44 = (int *)0x7512a4;
      FUN_00405374(local_74 + 0x58,&DAT_007514a4);
    }
    else if (iVar4 == 2) {
      local_44 = (int *)0x7512b3;
      FUN_00405374(local_74 + 0x58,&DAT_007514b4);
    }
    local_44 = (int *)&DAT_007514c0;
    local_48 = 0x7512c6;
    FUN_0040d0a8(local_c,&local_a8);
    local_48 = local_a8;
    local_4c = &DAT_007514e0;
    local_54 = &DAT_007514f4;
    uStack_58 = 0x7512e7;
    local_50 = unaff_EBX;
    FUN_0040d0a8(param_4,&local_ac);
    uStack_58 = local_ac;
    puStack_5c = &DAT_00751500;
    local_64 = &DAT_00751514;
    local_68 = 0x75130a;
    local_60 = unaff_ESI;
    FUN_0040565c(&local_a4,9);
    local_44 = (int *)0x75131f;
    FUN_006d28f8(PTR_DAT_006cc754,local_a4,0xff);
  }
  iVar4 = local_38;
  *in_FS_OFFSET = (int)puStack_40;
  local_38 = 0x75133b;
  FUN_00407300(local_74 + 0x54,puStack_40,iVar4);
  puVar3 = puStack_2c;
  *in_FS_OFFSET = (int)puStack_34;
  puStack_2c = &LAB_007513da;
  puStack_30 = (undefined1 *)0x751358;
  FUN_00405300(&local_ac,4,puVar3);
  puStack_30 = (undefined1 *)0x751363;
  FUN_004059e8(&local_9c);
  puStack_30 = (undefined1 *)0x751379;
  FUN_00405f54(&local_98,PTR_DAT_005e53f8,2);
  puStack_30 = (undefined1 *)0x751389;
  FUN_00405a00(&local_90,3);
  puStack_30 = (undefined1 *)0x751391;
  FUN_004052dc(&local_84);
  puStack_30 = (undefined1 *)0x751399;
  FUN_004059e8(&local_80);
  puStack_30 = (undefined1 *)0x7513ac;
  FUN_00405f54(&local_7c,PTR_DAT_005e53f8,2);
  puStack_30 = (undefined1 *)0x7513ba;
  FUN_00405f08(local_74,PTR_DAT_006cc4e0);
  puStack_30 = (undefined1 *)0x7513c2;
  FUN_00407300(local_74 + 0x54);
  puStack_30 = (undefined1 *)0x7513cf;
  FUN_00405300(local_74 + 0x58,3);
  return;
}

