// rea decompile_all
// name: FUN_006a811c
// address: 0x6a811c
// body: available
// range: 0x6a811c-0x6a830d inclusive
// range: 0x6a8326-0x6a833b inclusive
// range: 0x6a8346-0x6a83bf inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a8160 (push 0x6a83c0 followed by fs-segment stack chaining); handler 0x6a83c0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a816e (push 0x6a833c followed by fs-segment stack chaining); handler 0x6a833c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a8239 (push 0x6a830e followed by fs-segment stack chaining); handler 0x6a830e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006a811c(undefined4 param_1)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  int *in_FS_OFFSET;
  int iStack_ac;
  undefined1 *puStack_a8;
  undefined1 *puStack_a4;
  undefined4 *puStack_a0;
  undefined4 uStack_9c;
  int iStack_98;
  undefined1 *puStack_94;
  undefined1 *puStack_90;
  undefined1 *puStack_8c;
  undefined1 *puStack_88;
  undefined1 *puStack_84;
  int *local_74;
  undefined4 local_70;
  int *local_6c;
  int *local_68;
  undefined4 local_64;
  int *local_60;
  int *local_5c;
  undefined4 local_58;
  undefined1 local_54 [60];
  int local_18;
  undefined4 *local_14;
  int local_10;
  int *local_c;
  undefined4 local_8;
  
  local_70 = 0;
  local_74 = (int *)0x0;
  local_6c = (int *)0x0;
  local_64 = 0;
  local_68 = (int *)0x0;
  local_60 = (int *)0x0;
  local_5c = (int *)0x0;
  local_58 = 0;
  local_8 = 0;
  local_c = (int *)0x0;
  puStack_84 = (undefined1 *)0x6a8155;
  FUN_00405e38(local_54,PTR_DAT_006cc510);
  puStack_88 = &LAB_006a83c0;
  puStack_8c = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_8c;
  puStack_94 = &LAB_006a833c;
  iStack_98 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_98;
  puStack_90 = local_54 + 0x50;
  puStack_84 = local_54 + 0x50;
  if (*(int *)PTR_DAT_007864e8 == 0) {
    uStack_9c = 0x6a8187;
    puStack_90 = local_54 + 0x50;
    puStack_84 = local_54 + 0x50;
    uVar2 = FUN_0040437c(PTR_PTR_004260e0,1);
    *(undefined4 *)PTR_DAT_007864e8 = uVar2;
  }
  uStack_9c = 0x6a81a5;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_MCTool_006a8410,
               s_http___mc_qzone_qq_com_cgi_bin_c_006a83d8);
  uStack_9c = 1;
  puStack_a0 = &local_8;
  puStack_a4 = (undefined1 *)0x6a81b7;
  FUN_0069a0c4(param_1,0x5d,local_54);
  puStack_a4 = (undefined1 *)0x6a81c2;
  FUN_00405b74(&local_58,local_8);
  puStack_a4 = (undefined1 *)0x6a81cd;
  FUN_005e5b04(local_58,&local_c);
  puStack_a4 = (undefined1 *)0x6a81d8;
  iVar3 = (**(code **)(*local_c + 0x90))();
  if (-1 < *(int *)(iVar3 + 8) + -1) {
    local_10 = 0;
    local_18 = *(int *)(iVar3 + 8);
    do {
      puStack_a4 = (undefined1 *)0x6a81fa;
      uVar2 = (**(code **)(*local_c + 0x90))();
      puStack_a4 = (undefined1 *)0x6a8205;
      FUN_005ecadc(uVar2,local_10,&local_5c);
      puStack_a4 = (undefined1 *)0x6a8212;
      iVar3 = (**(code **)(*local_5c + 0x34))(local_5c,u_type_006a841c);
      if (iVar3 == 7) {
        puStack_a4 = (undefined1 *)0x6a822b;
        local_14 = (undefined4 *)FUN_0040637c(0x10,PTR_DAT_00699e30);
        puStack_a8 = &LAB_006a830e;
        iStack_ac = *in_FS_OFFSET;
        *in_FS_OFFSET = (int)&iStack_ac;
        puStack_a4 = local_54 + 0x50;
        uVar2 = (**(code **)(*local_c + 0x90))();
        FUN_005ecadc(uVar2,local_10,&local_60);
        uVar2 = (**(code **)(*local_60 + 0x34))(local_60,&DAT_006a842c);
        *local_14 = uVar2;
        uVar2 = (**(code **)(*local_c + 0x90))();
        FUN_005ecadc(uVar2,local_10,&local_68);
        (**(code **)(*local_68 + 0x4c))(local_68,u_name_006a8438,&local_64);
        FUN_00405564(local_14 + 1,local_64);
        uVar2 = (**(code **)(*local_c + 0x90))();
        FUN_005ecadc(uVar2,local_10,&local_6c);
        uVar2 = (**(code **)(*local_6c + 0x34))(local_6c,u_effect_006a8448);
        local_14[2] = uVar2;
        uVar2 = (**(code **)(*local_c + 0x90))();
        FUN_005ecadc(uVar2,local_10,&local_74);
        (**(code **)(*local_74 + 0x4c))(local_74,u_description_006a845c,&local_70);
        FUN_00405564(local_14 + 3,local_70);
        FUN_00428b94(*(undefined4 *)PTR_DAT_007864e8,local_14);
        *in_FS_OFFSET = iStack_ac;
      }
      local_10 = local_10 + 1;
      local_18 = local_18 + -1;
    } while (local_18 != 0);
  }
  iVar3 = iStack_98;
  *in_FS_OFFSET = (int)puStack_a0;
  iStack_98 = 0x6a834e;
  FUN_00407300(&local_c,puStack_a0,iVar3);
  puVar1 = puStack_8c;
  *in_FS_OFFSET = (int)puStack_94;
  puStack_8c = &LAB_006a83c7;
  puStack_90 = (undefined1 *)0x6a8363;
  FUN_00407300(&local_74,puStack_94,puVar1);
  puStack_90 = (undefined1 *)0x6a836b;
  FUN_004059e8(&local_70);
  puStack_90 = (undefined1 *)0x6a837e;
  FUN_00405f54(&local_6c,PTR_DAT_005e53f8,2);
  puStack_90 = (undefined1 *)0x6a8386;
  FUN_004059e8(&local_64);
  puStack_90 = (undefined1 *)0x6a8399;
  FUN_00405f54(&local_60,PTR_DAT_005e53f8,2);
  puStack_90 = (undefined1 *)0x6a83a1;
  FUN_004059e8(&local_58);
  puStack_90 = (undefined1 *)0x6a83af;
  FUN_00405f08(local_54,PTR_DAT_006cc510);
  puStack_90 = (undefined1 *)0x6a83b7;
  FUN_00407300(&local_c);
  puStack_90 = (undefined1 *)0x6a83bf;
  FUN_004052dc(&local_8);
  return;
}

