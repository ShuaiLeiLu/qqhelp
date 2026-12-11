// rea decompile_all
// name: FUN_006b09e4
// address: 0x6b09e4
// body: available
// range: 0x6b09e4-0x6b0c60 inclusive
// range: 0x6b0c6b-0x6b0cd1 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b0a1b (push 0x6b0cd2 followed by fs-segment stack chaining); handler 0x6b0cd2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6b0a3a (push 0x6b0c61 followed by fs-segment stack chaining); handler 0x6b0c61 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006b09e4(int param_1,undefined4 param_2)

{
  undefined4 *puVar1;
  undefined1 *puVar2;
  int iVar3;
  int extraout_EDX;
  int *unaff_ESI;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar4;
  undefined4 local_b4;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined4 local_a8 [2];
  undefined4 local_a0 [2];
  undefined4 local_98;
  undefined1 local_94;
  undefined4 local_90;
  undefined1 local_8c;
  undefined4 local_88;
  undefined1 local_84;
  undefined1 local_7c;
  undefined4 *local_78;
  undefined1 local_74;
  undefined4 *local_70;
  undefined1 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined1 local_54 [8];
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 *local_40;
  undefined4 *puStack_3c;
  undefined4 local_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined4 uStack_24;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 uStack_c;
  undefined4 local_8;
  
  local_14 = 0x15;
  do {
    uStack_c = 0;
    local_14 = local_14 + -1;
  } while (local_14 != 0);
  LOCK();
  UNLOCK();
  uStack_24 = (undefined1 *)0x6b0a10;
  local_8 = param_2;
  FUN_00405e38(local_54,PTR_DAT_006cc510);
  puStack_28 = &LAB_006b0cd2;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  uStack_c = uStack_c & 0xffffff;
  uStack_24 = local_54 + 0x50;
  if (*(char *)(param_1 + 0x144) != '\0') goto LAB_006b0c6b;
  uVar4 = 1;
  puStack_34 = &LAB_006b0c61;
  local_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_38;
  puStack_3c = (undefined4 *)0x6b0a53;
  puStack_30 = local_54 + 0x50;
  uStack_24 = local_54 + 0x50;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_BirdHarvest_006b0d30,
               s_http___mc_qzone_qq_com_cgi_bin_c_006b0cec);
  local_4c = 0;
  local_48 = 0;
  local_38 = local_8;
  puStack_3c = (undefined4 *)0x1;
  local_40 = &local_10;
  local_44 = 0x6b0a87;
  FUN_0069a0c4(param_1,0x26,local_54);
  local_44 = 0x6b0a92;
  FUN_00405b74(&local_58,local_10);
  local_44 = 0x6b0a9d;
  FUN_005e5b04(local_58,local_54 + 0x38);
  local_44 = 0x6b0aad;
  (**(code **)(*unaff_ESI + 0x4c))(unaff_ESI,u_ecode_006b0d40,&local_5c);
  puStack_3c = (undefined4 *)0x6b0aba;
  FUN_00405cb0(local_5c,&DAT_006b0d50);
  if ((bool)uVar4) {
    uStack_c = CONCAT13(1,(undefined3)uStack_c);
    puStack_3c = (undefined4 *)0x6b0acf;
    FUN_0040d0a8(local_8,&local_68);
    puStack_3c = (undefined4 *)0x6b0adc;
    FUN_004055a4(&local_68,s__oname_006b0d5c);
    puStack_3c = (undefined4 *)0x6b0ae7;
    FUN_00405b74(&local_64,local_68);
    puStack_3c = (undefined4 *)0x6b0af9;
    (**(code **)(**(int **)PTR_DAT_00787528 + 0x4c))(*(int **)PTR_DAT_00787528,local_64,&local_60);
    puStack_3c = (undefined4 *)0x6b0b04;
    FUN_00405564(local_54 + 0x3c,local_60);
    puStack_3c = &local_14;
    local_98 = *(undefined4 *)(*(int *)(param_1 + 300) + 0x10);
    local_94 = 0xb;
    local_90 = *(undefined4 *)(*(int *)(param_1 + 300) + 8);
    local_8c = 0xb;
    local_88 = *(undefined4 *)(*(int *)(param_1 + 300) + 4);
    local_84 = 0;
    local_7c = 0xb;
    local_40 = (undefined4 *)0x6b0b64;
    local_a0[0] = (**(code **)(*unaff_ESI + 0x34))(unaff_ESI,u_output_006b0d68);
    local_78 = local_a0;
    local_74 = 0x10;
    local_40 = (undefined4 *)0x6b0b8a;
    local_a8[0] = (**(code **)(*unaff_ESI + 0x34))(unaff_ESI,u_power_006b0d7c);
    local_70 = local_a8;
    local_6c = 0x10;
    local_40 = (undefined4 *)0x6b0bb8;
    FUN_0040e878(&DAT_006b0d90,&local_98,5);
    puStack_3c = (undefined4 *)0x6b0bc5;
    iVar3 = (**(code **)(*unaff_ESI + 0x34))(unaff_ESI,u_feather_006b0dc0);
    if (extraout_EDX == 0) {
      if (iVar3 != 0) {
LAB_006b0bd3:
        puStack_3c = (undefined4 *)0x6b0be6;
        FUN_004055e8(&local_b0,local_14,&LAB_006b0dd8);
        puStack_3c = (undefined4 *)0x6b0bf7;
        FUN_00405b74(&local_ac,local_b0);
        puStack_3c = &local_ac;
        local_40 = (undefined4 *)0x6b0c11;
        (**(code **)(*unaff_ESI + 0x4c))(unaff_ESI,u_feather_006b0dc0,&local_b4);
        puVar1 = puStack_3c;
        puStack_3c = (undefined4 *)0x6b0c1d;
        FUN_00405ba0(puVar1,local_b4);
        puStack_3c = (undefined4 *)0x6b0c2b;
        FUN_00405564(&local_14,local_ac);
      }
    }
    else if (0 < extraout_EDX) goto LAB_006b0bd3;
    puStack_3c = (undefined4 *)0x6b0c3d;
    FUN_006e23a0(PTR_DAT_006cc7a8,local_14,0xff);
  }
  else {
    puStack_3c = (undefined4 *)0x6b0c4c;
    iVar3 = FUN_004058e0(&DAT_006b0dec,local_10);
    if (0 < iVar3) {
      *(undefined1 *)(param_1 + 0x145) = 1;
    }
  }
  *in_FS_OFFSET = local_38;
LAB_006b0c6b:
  puVar2 = uStack_24;
  *in_FS_OFFSET = uStack_2c;
  uStack_24 = &LAB_006b0cd9;
  puStack_28 = (undefined1 *)0x6b0c83;
  FUN_004059e8(&local_b4,uStack_2c,puVar2);
  puStack_28 = (undefined1 *)0x6b0c8e;
  FUN_004052dc(&local_b0);
  puStack_28 = (undefined1 *)0x6b0c99;
  FUN_004059e8(&local_ac);
  puStack_28 = (undefined1 *)0x6b0ca1;
  FUN_004052dc(&local_68);
  puStack_28 = (undefined1 *)0x6b0cae;
  FUN_00405a00(&local_64,4);
  puStack_28 = (undefined1 *)0x6b0cbc;
  FUN_00405f08(local_54,PTR_DAT_006cc510);
  puStack_28 = (undefined1 *)0x6b0cc4;
  FUN_00407300(local_54 + 0x38);
  puStack_28 = (undefined1 *)0x6b0cd1;
  FUN_00405300(local_54 + 0x3c,3);
  return;
}

