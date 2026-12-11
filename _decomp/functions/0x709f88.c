// rea decompile_all
// name: FUN_00709f88
// address: 0x709f88
// body: available
// range: 0x709f88-0x70a161 inclusive
// range: 0x70a16c-0x70a1c7 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x709fb5 (push 0x70a1c8 followed by fs-segment stack chaining); handler 0x70a1c8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x709fc3 (push 0x70a162 followed by fs-segment stack chaining); handler 0x70a162 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00709f88(undefined4 param_1)

{
  undefined1 *puVar1;
  int iVar2;
  undefined2 extraout_var;
  int extraout_EDX;
  int *unaff_EBX;
  int *in_FS_OFFSET;
  undefined4 local_b4;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  undefined1 local_94;
  undefined4 local_90;
  undefined1 local_8c;
  undefined4 local_88;
  undefined1 local_84;
  undefined4 local_80;
  undefined1 local_7c;
  undefined4 local_78;
  undefined1 local_74;
  undefined4 local_70;
  undefined1 local_6c;
  undefined4 local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 uStack_40;
  undefined4 *puStack_3c;
  undefined4 *puStack_38;
  undefined4 uStack_34;
  int iStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  iVar2 = 0x16;
  do {
    local_8 = 0;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  puStack_1c = (undefined1 *)0x709faa;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_20 = &LAB_0070a1c8;
  puStack_24 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_24;
  puStack_2c = &LAB_0070a162;
  iStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_30;
  uStack_34 = 0x709fdc;
  puStack_28 = local_64 + 0x60;
  puStack_1c = local_64 + 0x60;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCScore_0070a224,
               s_http___nc_qzone_qq_com_cgi_bin_c_0070a1e0);
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  uStack_34 = 1;
  puStack_38 = &local_8;
  puStack_3c = (undefined4 *)0x70a00c;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0x2e),local_64);
  puStack_3c = (undefined4 *)0x70a017;
  FUN_00405b74(&local_68,local_8);
  puStack_3c = (undefined4 *)0x70a022;
  FUN_005e5b04(local_68,local_64 + 0x54);
  puStack_3c = (undefined4 *)0x70a02f;
  iVar2 = (**(code **)(*unaff_EBX + 0x34))(unaff_EBX,u_code_0070a230);
  if ((extraout_EDX == 0) && (iVar2 == 1)) {
    puStack_3c = &local_c;
    uStack_40 = 0x70a058;
    (**(code **)(*unaff_EBX + 0x4c))(unaff_EBX,u_land_0070a240,&local_9c);
    local_98 = local_9c;
    local_94 = 0xf;
    uStack_40 = 0x70a07e;
    (**(code **)(*unaff_EBX + 0x4c))(unaff_EBX,u_crop_0070a250,&local_a0);
    local_90 = local_a0;
    local_8c = 0xf;
    uStack_40 = 0x70a0a4;
    (**(code **)(*unaff_EBX + 0x4c))(unaff_EBX,u_fish_0070a260,&local_a4);
    local_88 = local_a4;
    local_84 = 0xf;
    uStack_40 = 0x70a0c7;
    (**(code **)(*unaff_EBX + 0x4c))(unaff_EBX,u_item_0070a270,&local_a8);
    local_80 = local_a8;
    local_7c = 0xf;
    uStack_40 = 0x70a0e7;
    (**(code **)(*unaff_EBX + 0x4c))(unaff_EBX,&DAT_0070a280,&local_ac);
    local_78 = local_ac;
    local_74 = 0xf;
    uStack_40 = 0x70a107;
    (**(code **)(*unaff_EBX + 0x4c))(unaff_EBX,u_score_0070a28c,&local_b0);
    local_70 = local_b0;
    local_6c = 0xf;
    uStack_40 = 0x70a129;
    FUN_0040e878(&DAT_0070a2a0,&local_98,5);
    puStack_3c = (undefined4 *)0x70a13c;
    FUN_004055e8(&local_b4,&LAB_0070a2ec,local_c);
    puStack_3c = (undefined4 *)0x70a151;
    FUN_006d28f8(PTR_DAT_006cc754,local_b4,0xff);
    puStack_3c = (undefined4 *)0x70a158;
    FUN_00709dc0(param_1);
  }
  iVar2 = iStack_30;
  *in_FS_OFFSET = (int)puStack_38;
  iStack_30 = 0x70a174;
  FUN_00407300(local_64 + 0x54,puStack_38,iVar2);
  puVar1 = puStack_24;
  *in_FS_OFFSET = (int)puStack_2c;
  puStack_24 = &LAB_0070a1cf;
  puStack_28 = (undefined1 *)0x70a18c;
  FUN_004052dc(&local_b4,puStack_2c,puVar1);
  puStack_28 = (undefined1 *)0x70a19c;
  FUN_00405a00(&local_b0,6);
  puStack_28 = (undefined1 *)0x70a1a4;
  FUN_004059e8(&local_68);
  puStack_28 = (undefined1 *)0x70a1b2;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_28 = (undefined1 *)0x70a1ba;
  FUN_00407300(local_64 + 0x54);
  puStack_28 = (undefined1 *)0x70a1c7;
  FUN_00405300(&local_c,2);
  return;
}

