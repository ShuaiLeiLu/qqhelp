// rea decompile_all
// name: FUN_00745a1c
// address: 0x745a1c
// body: available
// range: 0x745a1c-0x745bbc inclusive
// range: 0x745bc7-0x745c27 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x745a4b (push 0x745c28 followed by fs-segment stack chaining); handler 0x745c28 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x745a5d (push 0x745bbd followed by fs-segment stack chaining); handler 0x745bbd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00745a1c(undefined4 param_1,undefined *param_2)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  int *unaff_EBX;
  int iVar4;
  undefined4 unaff_ESI;
  int *in_FS_OFFSET;
  undefined1 uVar5;
  int *local_84;
  undefined4 local_80;
  int *local_7c;
  int local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined *puStack_4c;
  undefined4 uStack_48;
  undefined *local_44;
  int local_40;
  undefined4 uStack_3c;
  undefined4 *puStack_38;
  undefined4 uStack_34;
  int iStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 uStack_1c;
  undefined4 local_c;
  undefined4 uStack_8;
  
  iVar3 = 0x10;
  do {
    uStack_8 = 0;
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  uStack_1c = (undefined1 *)0x745a40;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_20 = &LAB_00745c28;
  puStack_24 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_24;
  uStack_8 = uStack_8 & 0xffffff;
  uVar5 = 1;
  puStack_2c = &LAB_00745bbd;
  iStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_30;
  uStack_34 = 0x745a76;
  puStack_28 = local_64 + 0x60;
  uStack_1c = local_64 + 0x60;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCMPMissionGift_00745c80,
               s_http___nc__s_qq_com_cgi_bin_exch_00745c44);
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  local_40 = (int)param_2 >> 0x1f;
  uStack_34 = 1;
  puStack_38 = &local_c;
  uStack_3c = 0x745aaf;
  local_44 = param_2;
  FUN_006ebda4(param_1,CONCAT22((short)((int)param_2 >> 0x1f),0x85),local_64);
  uStack_3c = 0x745aba;
  FUN_00405b74(&local_68,local_c);
  uStack_3c = 0x745ac5;
  FUN_005e5b04(local_68,local_64 + 0x54);
  uStack_3c = 0x745ad5;
  (**(code **)(*unaff_EBX + 0x4c))(unaff_EBX,u_ecode_00745c94,&local_6c);
  uStack_3c = 0x745ae2;
  FUN_00405cb0(local_6c,&DAT_00745ca4);
  if ((bool)uVar5) {
    uStack_8 = CONCAT13(1,(undefined3)uStack_8);
    uStack_3c = 0x745af9;
    FUN_00405374(local_64 + 0x50,&LAB_00745cb0);
    uStack_3c = 0x745b06;
    iVar3 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,&PTR_DAT_00745cd0);
    iVar3 = *(int *)(iVar3 + 8);
    if (-1 < iVar3 + -1) {
      iVar4 = 0;
      do {
        uStack_3c = 0x745b20;
        FUN_00405b74(&local_74,unaff_ESI);
        uStack_3c = local_74;
        local_40 = 0x745b30;
        uVar2 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,&PTR_DAT_00745cd0);
        local_40 = 0x745b3a;
        FUN_005ecadc(uVar2,iVar4,&local_7c);
        local_40 = 0x745b4a;
        (**(code **)(*local_7c + 0x4c))(local_7c,u_name_00745cdc,&local_78);
        local_40 = local_78;
        local_44 = &DAT_00745cec;
        uStack_48 = 0x745b5f;
        uVar2 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,&PTR_DAT_00745cd0);
        uStack_48 = 0x745b69;
        FUN_005ecadc(uVar2,iVar4,&local_84);
        uStack_48 = 0x745b79;
        (**(code **)(*local_84 + 0x4c))(local_84,&DAT_00745cf4,&local_80);
        uStack_48 = local_80;
        puStack_4c = &DAT_00745d00;
        local_50 = 0x745b8e;
        FUN_00405c68(&local_70,5);
        uStack_3c = 0x745b99;
        FUN_00405564(local_64 + 0x50,local_70);
        iVar4 = iVar4 + 1;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
    }
    uStack_3c = 0x745bb3;
    FUN_006d28f8(PTR_DAT_006cc754,unaff_ESI,0xff);
  }
  iVar3 = iStack_30;
  *in_FS_OFFSET = (int)puStack_38;
  iStack_30 = 0x745bcf;
  FUN_00407300(local_64 + 0x54,puStack_38,iVar3);
  puVar1 = puStack_24;
  *in_FS_OFFSET = (int)puStack_2c;
  puStack_24 = &LAB_00745c2f;
  puStack_28 = (undefined1 *)0x745be4;
  FUN_00407300(&local_84,puStack_2c,puVar1);
  puStack_28 = (undefined1 *)0x745bec;
  FUN_004059e8(&local_80);
  puStack_28 = (undefined1 *)0x745bf4;
  FUN_00407300(&local_7c);
  puStack_28 = (undefined1 *)0x745c01;
  FUN_00405a00(&local_78,5);
  puStack_28 = (undefined1 *)0x745c0f;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_28 = (undefined1 *)0x745c17;
  FUN_004052dc(local_64 + 0x50);
  puStack_28 = (undefined1 *)0x745c1f;
  FUN_00407300(local_64 + 0x54);
  puStack_28 = (undefined1 *)0x745c27;
  FUN_004052dc(&local_c);
  return;
}

