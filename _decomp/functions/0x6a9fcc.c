// rea decompile_all
// name: FUN_006a9fcc
// address: 0x6a9fcc
// body: available
// range: 0x6a9fcc-0x6aa1fd inclusive
// range: 0x6aa208-0x6aa276 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a9ffa (push 0x6aa277 followed by fs-segment stack chaining); handler 0x6aa277 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6aa008 (push 0x6aa1fe followed by fs-segment stack chaining); handler 0x6aa1fe lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006a9fcc(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  int *in_FS_OFFSET;
  int *local_70;
  int *local_6c;
  int *local_68;
  int *local_64;
  undefined4 local_60;
  int *local_5c;
  undefined4 local_58;
  int *local_54;
  undefined4 local_50;
  undefined1 local_4c [8];
  undefined4 local_44;
  int local_40;
  undefined4 *puStack_3c;
  undefined4 uStack_38;
  int iStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  int local_10;
  int *local_c;
  undefined4 local_8;
  
  iVar2 = 0xd;
  do {
    local_8 = 0;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  puStack_20 = (undefined1 *)0x6a9fef;
  FUN_00405e38(local_4c,PTR_DAT_006cc510);
  puStack_24 = &LAB_006aa277;
  puStack_28 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_28;
  puStack_30 = &LAB_006aa1fe;
  iStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_34;
  uStack_38 = 0x6aa021;
  puStack_2c = local_4c + 0x48;
  puStack_20 = local_4c + 0x48;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_MCItems_006aa2c8,
               s_http___mc_qzone_qq_com_cgi_bin_c_006aa290);
  local_44 = 0;
  uStack_38 = 1;
  puStack_3c = &local_8;
  local_40 = 0x6aa041;
  FUN_0069a0c4(param_1,0x4c,local_4c);
  local_40 = 0x6aa04c;
  FUN_00405b74(&local_50,local_8);
  local_40 = 0x6aa057;
  FUN_005e5b04(local_50,&local_c);
  local_40 = 0x6aa062;
  iVar2 = (**(code **)(*local_c + 0x90))();
  local_10 = *(int *)(iVar2 + 8);
  local_44 = 0x6aa07c;
  local_40 = local_10;
  FUN_00406a34(param_1 + 0x1d4,PTR_DAT_00699eac,1);
  if (-1 < local_10 + -1) {
    iVar2 = 0;
    do {
      local_40 = 0x6aa099;
      uVar1 = (**(code **)(*local_c + 0x90))();
      local_40 = 0x6aa0a3;
      FUN_005ecadc(uVar1,iVar2,&local_54);
      local_40 = 0x6aa0b0;
      uVar1 = (**(code **)(*local_54 + 0x34))(local_54,&DAT_006aa2d4);
      *(undefined4 *)(*(int *)(param_1 + 0x1d4) + iVar2 * 0x1c) = uVar1;
      local_40 = 0x6aa0cb;
      uVar1 = (**(code **)(*local_c + 0x90))();
      local_40 = 0x6aa0d5;
      FUN_005ecadc(uVar1,iVar2,&local_5c);
      local_40 = 0x6aa0e5;
      (**(code **)(*local_5c + 0x4c))(local_5c,u_itemDesc_006aa2e0,&local_58);
      local_40 = 0x6aa0fe;
      FUN_00405564(*(int *)(param_1 + 0x1d4) + 4 + iVar2 * 0x1c,local_58);
      local_40 = 0x6aa109;
      uVar1 = (**(code **)(*local_c + 0x90))();
      local_40 = 0x6aa113;
      FUN_005ecadc(uVar1,iVar2,&local_64);
      local_40 = 0x6aa123;
      (**(code **)(*local_64 + 0x4c))(local_64,u_itemName_006aa2f8,&local_60);
      local_40 = 0x6aa13c;
      FUN_00405564(*(int *)(param_1 + 0x1d4) + 8 + iVar2 * 0x1c,local_60);
      local_40 = 0x6aa147;
      uVar1 = (**(code **)(*local_c + 0x90))();
      local_40 = 0x6aa151;
      FUN_005ecadc(uVar1,iVar2,&local_68);
      local_40 = 0x6aa15e;
      uVar1 = (**(code **)(*local_68 + 0x34))(local_68,u_itemType_006aa310);
      *(undefined4 *)(*(int *)(param_1 + 0x1d4) + 0xc + iVar2 * 0x1c) = uVar1;
      local_40 = 0x6aa17a;
      uVar1 = (**(code **)(*local_c + 0x90))();
      local_40 = 0x6aa184;
      FUN_005ecadc(uVar1,iVar2,&local_6c);
      local_40 = 0x6aa191;
      uVar1 = (**(code **)(*local_6c + 0x34))(local_6c,u_price_006aa328);
      *(undefined4 *)(*(int *)(param_1 + 0x1d4) + 0x10 + iVar2 * 0x1c) = uVar1;
      local_40 = 0x6aa1ad;
      uVar1 = (**(code **)(*local_c + 0x90))();
      local_40 = 0x6aa1b7;
      FUN_005ecadc(uVar1,iVar2,&local_70);
      local_40 = 0x6aa1c4;
      uVar1 = (**(code **)(*local_70 + 0x34))(local_70,u_itemId_006aa338);
      *(undefined4 *)(*(int *)(param_1 + 0x1d4) + 0x14 + iVar2 * 0x1c) = uVar1;
      *(undefined4 *)(*(int *)(param_1 + 0x1d4) + 0x18 + iVar2 * 0x1c) = 0xffffffff;
      iVar2 = iVar2 + 1;
      local_10 = local_10 + -1;
    } while (local_10 != 0);
  }
  iVar2 = iStack_34;
  *in_FS_OFFSET = (int)puStack_3c;
  iStack_34 = 0x6aa210;
  FUN_00407300(&local_c,puStack_3c,iVar2);
  *in_FS_OFFSET = (int)puStack_30;
  puStack_28 = &LAB_006aa27e;
  puStack_2c = (undefined1 *)0x6aa230;
  FUN_00405f54(&local_70,PTR_DAT_005e53f8,4);
  puStack_2c = (undefined1 *)0x6aa238;
  FUN_004059e8(&local_60);
  puStack_2c = (undefined1 *)0x6aa240;
  FUN_00407300(&local_5c);
  puStack_2c = (undefined1 *)0x6aa248;
  FUN_004059e8(&local_58);
  puStack_2c = (undefined1 *)0x6aa250;
  FUN_00407300(&local_54);
  puStack_2c = (undefined1 *)0x6aa258;
  FUN_004059e8(&local_50);
  puStack_2c = (undefined1 *)0x6aa266;
  FUN_00405f08(local_4c,PTR_DAT_006cc510);
  puStack_2c = (undefined1 *)0x6aa26e;
  FUN_00407300(&local_c);
  puStack_2c = (undefined1 *)0x6aa276;
  FUN_004052dc(&local_8);
  return;
}

