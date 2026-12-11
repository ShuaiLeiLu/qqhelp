// rea decompile_all
// name: FUN_0074d00c
// address: 0x74d00c
// body: available
// range: 0x74d00c-0x74d1b5 inclusive
// range: 0x74d1c0-0x74d24e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74d03c (push 0x74d24f followed by fs-segment stack chaining); handler 0x74d24f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74d04e (push 0x74d1b6 followed by fs-segment stack chaining); handler 0x74d1b6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0074d00c(int param_1,int param_2)

{
  int iVar1;
  undefined1 *puVar2;
  int unaff_EBX;
  int *unaff_ESI;
  int *in_FS_OFFSET;
  undefined1 uVar3;
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90;
  int *local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  int *local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined1 local_6c [8];
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 uStack_50;
  int local_4c;
  undefined *local_48;
  int iStack_44;
  undefined *puStack_40;
  int *piStack_3c;
  undefined4 uStack_38;
  int iStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 uStack_20;
  undefined4 local_10;
  int local_c;
  undefined4 uStack_8;
  
  local_10 = 0x12;
  do {
    uStack_8 = 0;
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  uStack_20 = (undefined1 *)0x74d031;
  FUN_00405e38(local_6c,PTR_DAT_006cc4e0);
  puStack_24 = &LAB_0074d24f;
  puStack_28 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_28;
  uStack_8 = uStack_8 & 0xffffff;
  uVar3 = 1;
  puStack_30 = &LAB_0074d1b6;
  iStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_34;
  uStack_38 = 0x74d067;
  puStack_2c = local_6c + 0x68;
  uStack_20 = local_6c + 0x68;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCTimeTaskCancel_0074d2b4,
               s_https___nc_qzone_qq_com_cgi_bin__0074d26c);
  local_64 = 0;
  local_60 = 0;
  local_5c = 0;
  local_58 = 0;
  local_48 = (undefined *)(param_2 >> 0x1f);
  uStack_38 = 1;
  piStack_3c = &local_c;
  puStack_40 = (undefined *)0x74d0a0;
  local_4c = param_2;
  FUN_006ebda4(param_1,CONCAT22((short)(param_2 >> 0x1f),0x3e),local_6c);
  puStack_40 = (undefined *)0x74d0ab;
  FUN_00405b74(&local_70,local_c);
  puStack_40 = (undefined *)0x74d0b6;
  FUN_005e5b04(local_70,local_6c + 0x54);
  puStack_40 = (undefined *)0x74d0c6;
  (**(code **)(*unaff_ESI + 0x4c))(unaff_ESI,u_ecode_0074d2cc,&local_74);
  puStack_40 = (undefined *)0x74d0d3;
  FUN_00405cb0(local_74,&DAT_0074d2dc);
  if ((bool)uVar3) {
    puStack_40 = (undefined *)0x74d0e3;
    FUN_0040d0a8(param_2,&local_84);
    puStack_40 = (undefined *)0x74d0ee;
    FUN_00405b74(&local_80,local_84);
    puStack_40 = (undefined *)0x74d0ff;
    (**(code **)(**(int **)(param_1 + 0x690) + 0x24))(*(int **)(param_1 + 0x690),local_80,&local_7c)
    ;
    puStack_40 = (undefined *)0x74d10f;
    (**(code **)(*local_7c + 0x4c))(local_7c,u_name_0074d2e4,&local_78);
    puStack_40 = (undefined *)0x74d11a;
    FUN_00405564(&local_10,local_78);
    puStack_40 = (undefined *)0x74d127;
    FUN_0040d0a8(param_2,&local_94);
    puStack_40 = (undefined *)0x74d138;
    FUN_00405b74(&local_90,local_94);
    puStack_40 = (undefined *)0x74d14f;
    (**(code **)(**(int **)(param_1 + 0x690) + 0x24))(*(int **)(param_1 + 0x690),local_90,&local_8c)
    ;
    puStack_40 = (undefined *)0x74d165;
    (**(code **)(*local_8c + 0x4c))(local_8c,u_desc_0074d2f4,&local_88);
    puStack_40 = (undefined *)0x74d173;
    FUN_00405564(local_6c + 0x58,local_88);
    puStack_40 = &DAT_0074d308;
    iStack_44 = local_10;
    local_48 = &DAT_0074d328;
    uStack_50 = 0x74d193;
    local_4c = unaff_EBX;
    FUN_0040565c(&local_98,4);
    puStack_40 = (undefined *)0x74d1a8;
    FUN_006d28f8(PTR_DAT_006cc754,local_98,0xff);
    uStack_8 = CONCAT13(1,(undefined3)uStack_8);
  }
  iVar1 = iStack_34;
  *in_FS_OFFSET = (int)piStack_3c;
  iStack_34 = 0x74d1c8;
  FUN_00407300(local_6c + 0x54,piStack_3c,iVar1);
  puVar2 = puStack_28;
  *in_FS_OFFSET = (int)puStack_30;
  puStack_28 = &LAB_0074d259;
  puStack_2c = (undefined1 *)0x74d1e5;
  FUN_00405300(&local_98,2,puVar2);
  puStack_2c = (undefined1 *)0x74d1f0;
  FUN_004059e8(&local_90);
  puStack_2c = (undefined1 *)0x74d1fb;
  FUN_00407300(&local_8c);
  puStack_2c = (undefined1 *)0x74d206;
  FUN_004059e8(&local_88);
  puStack_2c = (undefined1 *)0x74d20e;
  FUN_004052dc(&local_84);
  puStack_2c = (undefined1 *)0x74d216;
  FUN_004059e8(&local_80);
  puStack_2c = (undefined1 *)0x74d21e;
  FUN_00407300(&local_7c);
  puStack_2c = (undefined1 *)0x74d22b;
  FUN_00405a00(&local_78,3);
  puStack_2c = (undefined1 *)0x74d239;
  FUN_00405f08(local_6c,PTR_DAT_006cc4e0);
  puStack_2c = (undefined1 *)0x74d241;
  FUN_00407300(local_6c + 0x54);
  puStack_2c = (undefined1 *)0x74d24e;
  FUN_00405300(local_6c + 0x58,3);
  return;
}

