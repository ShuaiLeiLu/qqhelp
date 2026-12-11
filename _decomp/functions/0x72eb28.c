// rea decompile_all
// name: FUN_0072eb28
// address: 0x72eb28
// body: available
// range: 0x72eb28-0x72ed9c inclusive
// range: 0x72eda7-0x72ee2e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72eb56 (push 0x72ee2f followed by fs-segment stack chaining); handler 0x72ee2f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72eb68 (push 0x72ed9d followed by fs-segment stack chaining); handler 0x72ed9d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0072eb28(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  undefined2 extraout_var;
  int extraout_EDX;
  undefined4 unaff_EBX;
  int iVar4;
  int *unaff_EDI;
  int *in_FS_OFFSET;
  undefined1 uVar5;
  int *local_94;
  int *local_90;
  int *local_8c;
  undefined4 local_88;
  int *local_84;
  int *local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined1 local_74 [8];
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 uStack_48;
  undefined1 *puStack_40;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  int iStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined1 *local_20;
  undefined4 local_1c;
  undefined1 auStack_a [6];
  
  iVar3 = 0x12;
  do {
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  local_1c = (undefined1 *)0x72eb4b;
  FUN_00405e38(local_74,PTR_DAT_006cc4e0);
  local_20 = &LAB_0072ee2f;
  puStack_24 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_24;
  uVar5 = 1;
  puStack_2c = &LAB_0072ed9d;
  iStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_30;
  local_6c = 0;
  local_68 = 0;
  local_64 = 0;
  local_60 = 0;
  uStack_34 = 0x72eb9d;
  puStack_28 = auStack_a + 6;
  local_1c = auStack_a + 6;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCJZXBHome_0072ee94,
               s_http___nc_qzone_qq_com_cgi_bin_c_0072ee48);
  uStack_34 = 1;
  puStack_38 = auStack_a + -6;
  uStack_3c = 0x72ebb2;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0xa7),local_74);
  uStack_3c = 0x72ebbd;
  FUN_00405b74(&local_78,unaff_EBX);
  uStack_3c = 0x72ebc8;
  FUN_005e5b04(local_78,auStack_a + -0xe);
  uStack_3c = 0x72ebd8;
  (**(code **)(*unaff_EDI + 0x4c))(unaff_EDI,u_ecode_0072eea4,&local_7c);
  uStack_3c = 0x72ebe5;
  FUN_00405cb0(local_7c,&DAT_0072eeb4);
  if ((bool)uVar5) {
    uStack_3c = 0x72ebf8;
    uVar1 = (**(code **)(*unaff_EDI + 0x34))(unaff_EDI,u_xianbi_0072eebc);
    *(undefined4 *)(param_1 + 0x5b8) = uVar1;
    uStack_3c = 0x72ec0e;
    iVar3 = (**(code **)(*unaff_EDI + 0x5c))(unaff_EDI,u_pool_price_0072eed0);
    uStack_3c = *(undefined4 *)(iVar3 + 8);
    puStack_40 = (undefined1 *)0x72ec25;
    FUN_00406a34(&local_20,PTR_DAT_0072eb00,1);
    uStack_3c = 0x72ec35;
    iVar3 = (**(code **)(*unaff_EDI + 0x5c))(unaff_EDI,u_pool_price_0072eed0);
    iVar3 = *(int *)(iVar3 + 8);
    if (-1 < iVar3 + -1) {
      iVar4 = 0;
      do {
        uStack_3c = 0x72ec4d;
        uVar1 = (**(code **)(*unaff_EDI + 0x5c))(unaff_EDI,u_pool_price_0072eed0);
        uStack_3c = 0x72ec57;
        FUN_005ecadc(uVar1,iVar4,&local_80);
        uStack_3c = 0x72ec62;
        uVar1 = (**(code **)(*local_80 + 0x80))();
        *(undefined4 *)(local_20 + iVar4 * 4) = uVar1;
        iVar4 = iVar4 + 1;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
    }
    uStack_3c = 0x72ec79;
    iVar3 = (**(code **)(*unaff_EDI + 0x5c))(unaff_EDI,u_pool_gift_0072eeec);
    iVar3 = *(int *)(iVar3 + 8);
    if (-1 < iVar3 + -1) {
      iVar4 = 0;
      do {
        if (*(int *)(local_20 + iVar4 * 4) <= *(int *)(param_1 + 0x5b8)) {
          uStack_3c = 0x72ecaa;
          uVar1 = (**(code **)(*unaff_EDI + 0x5c))(unaff_EDI,&PTR_DAT_0072ef04);
          uStack_3c = 0x72ecb4;
          FUN_005ecadc(uVar1,iVar4,&local_84);
          uStack_3c = 0x72ecbf;
          iVar2 = (**(code **)(*local_84 + 0x80))();
          if (extraout_EDX == 0) {
            if (iVar2 == 0) {
LAB_0072ecd4:
              uStack_3c = 0x72ece1;
              uVar1 = (**(code **)(*unaff_EDI + 0x5c))(unaff_EDI,u_pool_gift_0072eeec);
              uStack_3c = 0x72ecee;
              FUN_005ecadc(uVar1,iVar4,&local_8c);
              uStack_3c = 0x72ed04;
              (**(code **)(*local_8c + 0x4c))(local_8c,u_name_0072ef10,&local_88);
              uStack_3c = 0x72ed12;
              FUN_00405564(auStack_a + -10,local_88);
              uStack_3c = 0x72ed1f;
              uVar1 = (**(code **)(*unaff_EDI + 0x5c))(unaff_EDI,u_pool_gift_0072eeec);
              uStack_3c = 0x72ed2c;
              FUN_005ecadc(uVar1,iVar4,&local_90);
              uStack_3c = 0x72ed3c;
              puStack_40 = (undefined1 *)(**(code **)(*local_90 + 0x34))(local_90,&DAT_0072ef20);
              uStack_3c = *(undefined4 *)(local_20 + iVar4 * 4);
              uStack_48 = 0x72ed5b;
              local_1c = puStack_40;
              uVar1 = (**(code **)(*unaff_EDI + 0x5c))(unaff_EDI,u_pool_gift_0072eeec);
              uStack_48 = 0x72ed68;
              FUN_005ecadc(uVar1,iVar4,&local_94);
              uStack_48 = 0x72ed78;
              uVar1 = (**(code **)(*local_94 + 0x34))(local_94,&DAT_0072ef2c);
              uStack_3c = 0x72ed85;
              FUN_0072ef34(param_1,uVar1,iVar4 + 1);
            }
          }
          else if (extraout_EDX < 1) goto LAB_0072ecd4;
        }
        iVar4 = iVar4 + 1;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
    }
  }
  iVar3 = iStack_30;
  *in_FS_OFFSET = (int)puStack_38;
  iStack_30 = 0x72edaf;
  FUN_00407300(auStack_a + -0xe,puStack_38,iVar3);
  *in_FS_OFFSET = (int)puStack_2c;
  puStack_24 = &LAB_0072ee36;
  puStack_28 = (undefined1 *)0x72edd2;
  FUN_00405f54(&local_94,PTR_DAT_005e53f8,3);
  puStack_28 = (undefined1 *)0x72eddd;
  FUN_004059e8(&local_88);
  puStack_28 = (undefined1 *)0x72edf0;
  FUN_00405f54(&local_84,PTR_DAT_005e53f8,2);
  puStack_28 = (undefined1 *)0x72edfd;
  FUN_00405a00(&local_7c,2);
  puStack_28 = (undefined1 *)0x72ee0b;
  FUN_00405f08(local_74,PTR_DAT_006cc4e0);
  puStack_28 = (undefined1 *)0x72ee19;
  FUN_00406b60(&local_20,PTR_DAT_0072eb00);
  puStack_28 = (undefined1 *)0x72ee21;
  FUN_00407300(auStack_a + -0xe);
  puStack_28 = (undefined1 *)0x72ee2e;
  FUN_00405300(auStack_a + -10,2);
  return;
}

