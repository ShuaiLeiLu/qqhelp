// rea decompile_all
// name: FUN_00719ed4
// address: 0x719ed4
// body: available
// range: 0x719ed4-0x71a0fd inclusive
// range: 0x71a108-0x71a170 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x719f0d (push 0x71a171 followed by fs-segment stack chaining); handler 0x71a171 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x719f1f (push 0x71a0fe followed by fs-segment stack chaining); handler 0x71a0fe lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00719ed4(undefined4 param_1,int param_2,undefined4 param_3,int param_4)

{
  int *piVar1;
  int iVar2;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  int unaff_EBX;
  undefined4 *unaff_ESI;
  int *unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar3;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined1 local_74 [8];
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 uStack_58;
  int *local_54;
  undefined *local_50;
  int local_4c;
  undefined *local_48;
  undefined4 uStack_44;
  undefined *puStack_40;
  undefined4 *local_3c;
  undefined1 *local_38;
  undefined4 uStack_34;
  undefined1 *local_30;
  undefined1 *puStack_2c;
  undefined4 uStack_28;
  undefined1 *local_24;
  undefined4 local_20;
  undefined4 local_10;
  undefined4 uStack_c;
  undefined4 local_8;
  
  iVar2 = 0x11;
  do {
    uStack_c = 0;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  LOCK();
  UNLOCK();
  local_20 = (int *)0x719f02;
  local_8 = param_2;
  FUN_00405e38(local_74,PTR_DAT_006cc4e0);
  local_24 = &LAB_0071a171;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  uStack_c = uStack_c & 0xffffff;
  local_30 = &LAB_0071a0fe;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  if (param_4 < 1) {
    *in_FS_OFFSET = uStack_34;
    puStack_2c = local_74 + 0x70;
    local_20 = (int *)(local_74 + 0x70);
  }
  else {
    local_6c = 0;
    local_68 = 0;
    local_64 = 0;
    local_60 = 0;
    local_38 = (undefined1 *)0x719f58;
    puStack_2c = local_74 + 0x70;
    local_20 = (int *)(local_74 + 0x70);
    local_20 = (int *)FUN_007087d8(param_1,0);
    if (local_20 == (int *)0x0) {
      *in_FS_OFFSET = uStack_34;
    }
    else {
      local_24 = (undefined1 *)local_20[2];
      uVar3 = (undefined1 *)param_4 == local_24;
      if (param_4 <= (int)local_24) {
        local_24 = (undefined1 *)param_4;
      }
      local_38 = (undefined1 *)0x719f90;
      FUN_00405374(local_74 + 0x5c,*(undefined4 *)(*local_20 + 0x10));
      local_54 = (int *)0x0;
      local_50 = (undefined *)0x0;
      local_3c = (undefined4 *)local_24;
      local_48 = (undefined *)(local_8 >> 0x1f);
      local_4c = local_8;
      local_38 = (undefined1 *)0x719fc3;
      FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCXTSaleNPC_0071a1cc,
                   s_http___nc_qzone_qq_com_cgi_bin_c_0071a18c);
      local_38 = (undefined1 *)0x1;
      local_3c = &local_10;
      puStack_40 = (undefined *)0x719fd7;
      FUN_006ebda4(param_1,CONCAT22(extraout_var,0xb1),local_74);
      puStack_40 = (undefined *)0x719fe2;
      FUN_00405b74(&local_78,local_10);
      puStack_40 = (undefined *)0x719fed;
      FUN_005e5b04(local_78,local_74 + 0x58);
      puStack_40 = (undefined *)0x719ffd;
      (**(code **)(*unaff_EDI + 0x4c))(unaff_EDI,u_ecode_0071a1dc,&local_7c);
      local_38 = (undefined1 *)0x71a00a;
      FUN_00405cb0(local_7c,&DAT_0071a1ec);
      if ((bool)uVar3) {
        uStack_c = CONCAT13(1,(undefined3)uStack_c);
        local_38 = (undefined1 *)0x71a028;
        iVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoSaleNPCEdt_0071a1f4);
        if (iVar2 == 0) {
          local_38 = (undefined1 *)0x71a03e;
          FUN_00405374(local_74 + 0x60,&DAT_0071a21c);
        }
        else if (iVar2 == 1) {
          local_38 = (undefined1 *)0x71a04d;
          FUN_00405374(local_74 + 0x60,&DAT_0071a22c);
        }
        local_38 = &LAB_0071a23c;
        puStack_40 = &DAT_0071a24c;
        uStack_44 = 0x71a068;
        local_3c = unaff_ESI;
        FUN_0040d0a8(local_24,&local_8c);
        uStack_44 = local_8c;
        local_48 = &DAT_0071a258;
        local_50 = &DAT_0071a270;
        local_54 = (int *)0x71a08b;
        local_4c = unaff_EBX;
        FUN_0040565c(&local_88,7);
        local_54 = (int *)0x71a099;
        FUN_00405b74(&local_84,local_88);
        local_54 = &local_84;
        uStack_58 = 0x71a0b0;
        (**(code **)(*unaff_EDI + 0x4c))(unaff_EDI,u_money_0071a278,&local_90);
        piVar1 = local_54;
        local_54 = (int *)0x71a0bc;
        FUN_00405ba0(piVar1,local_90);
        local_54 = (int *)0x71a0c7;
        FUN_00405564(&local_80,local_84);
        local_54 = (int *)0x71a0d9;
        FUN_006d28f8(PTR_DAT_006cc754,local_80,0xff);
        uStack_58 = 0x71a0ee;
        local_54 = unaff_EDI;
        FUN_006d2aac(PTR_DAT_006cc754,CONCAT22(extraout_var_00,0xb1),local_74);
        local_20[2] = local_20[2] - param_4;
      }
      *in_FS_OFFSET = uStack_34;
    }
  }
  piVar1 = local_20;
  *in_FS_OFFSET = uStack_28;
  local_20 = (int *)&LAB_0071a178;
  local_24 = (undefined1 *)0x71a120;
  FUN_004059e8(&local_90,uStack_28,piVar1);
  local_24 = (undefined1 *)0x71a130;
  FUN_00405300(&local_8c,2);
  local_24 = (undefined1 *)0x71a138;
  FUN_004059e8(&local_84);
  local_24 = (undefined1 *)0x71a140;
  FUN_004052dc(&local_80);
  local_24 = (undefined1 *)0x71a14d;
  FUN_00405a00(&local_7c,2);
  local_24 = (undefined1 *)0x71a15b;
  FUN_00405f08(local_74,PTR_DAT_006cc4e0);
  local_24 = (undefined1 *)0x71a163;
  FUN_00407300(local_74 + 0x58);
  local_24 = (undefined1 *)0x71a170;
  FUN_00405300(local_74 + 0x5c,3);
  return;
}

