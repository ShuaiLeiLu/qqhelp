// rea decompile_all
// name: FUN_00704804
// address: 0x704804
// body: available
// range: 0x704804-0x704afa inclusive
// range: 0x704b05-0x704b6e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x704849 (push 0x704b6f followed by fs-segment stack chaining); handler 0x704b6f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x704857 (push 0x704afb followed by fs-segment stack chaining); handler 0x704afb lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00704804(int param_1)

{
  undefined1 uVar1;
  int iVar2;
  undefined4 uVar3;
  undefined2 extraout_var;
  int iVar4;
  int *in_FS_OFFSET;
  undefined4 *puVar5;
  int iStack_a8;
  undefined1 *puStack_a4;
  undefined1 *puStack_a0;
  int iStack_9c;
  undefined1 *puStack_98;
  undefined1 *puStack_94;
  int *local_84;
  int *local_80;
  int *local_7c;
  undefined4 local_78;
  int *local_74;
  int *local_70;
  int *local_6c;
  undefined4 local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_44;
  undefined4 local_40;
  int local_14;
  undefined4 local_10;
  int *local_c;
  undefined4 local_8;
  
  local_84 = (int *)0x0;
  local_80 = (int *)0x0;
  local_7c = (int *)0x0;
  local_78 = 0;
  local_74 = (int *)0x0;
  local_70 = (int *)0x0;
  local_6c = (int *)0x0;
  local_68 = 0;
  local_c = (int *)0x0;
  local_10 = 0;
  puStack_94 = (undefined1 *)0x70483e;
  local_8 = param_1;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_98 = &LAB_00704b6f;
  iStack_9c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_9c;
  puStack_a4 = &LAB_00704afb;
  iStack_a8 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_a8;
  puStack_a0 = local_64 + 0x60;
  puStack_94 = local_64 + 0x60;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_FishStore_00704bc4,
               s_http___farm_qzone_qq_com_cgi_bin_00704b88);
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  local_44 = 0;
  local_40 = 0;
  FUN_006ebda4(local_8,CONCAT22(extraout_var,0x101),local_64);
  FUN_00405b74(&local_68,local_10);
  FUN_005e5b04(local_68,&local_c);
  FUN_00406b60(local_8 + 0x644,PTR_DAT_006eb658);
  iVar2 = (**(code **)(*local_c + 0x90))();
  iVar2 = *(int *)(iVar2 + 8);
  FUN_00406a34(local_8 + 0x644,PTR_DAT_006eb658,1,iVar2);
  if (-1 < iVar2 + -1) {
    iVar4 = 0;
    local_14 = iVar2;
    do {
      uVar3 = (**(code **)(*local_c + 0x90))();
      FUN_005ecadc(uVar3,iVar4,&local_6c);
      uVar3 = (**(code **)(*local_6c + 0x34))(local_6c,&PTR_DAT_00704bd4);
      uVar3 = FUN_006c2724(*(undefined4 *)PTR_DAT_00787630,uVar3);
      *(undefined4 *)(*(int *)(local_8 + 0x644) + iVar4 * 0xc) = uVar3;
      uVar3 = (**(code **)(*local_c + 0x90))();
      FUN_005ecadc(uVar3,iVar4,&local_70);
      uVar1 = (**(code **)(*local_70 + 0x2c))(local_70,u_lock_00704be0);
      *(undefined1 *)(*(int *)(local_8 + 0x644) + 4 + iVar4 * 0xc) = uVar1;
      uVar3 = (**(code **)(*local_c + 0x90))();
      FUN_005ecadc(uVar3,iVar4,&local_74);
      uVar3 = (**(code **)(*local_74 + 0x34))(local_74,&PTR_LAB_00704bf0);
      *(undefined4 *)(*(int *)(local_8 + 0x644) + 8 + iVar4 * 0xc) = uVar3;
      iVar4 = iVar4 + 1;
      local_14 = local_14 + -1;
    } while (local_14 != 0);
  }
  local_44 = 1;
  local_40 = 0;
  puVar5 = &local_10;
  FUN_006ebda4(local_8,0x101,local_64,puVar5,1);
  FUN_00405b74(&local_78,local_10);
  FUN_005e5b04(local_78,&local_c);
  iVar2 = (**(code **)(*local_c + 0x90))();
  if (-1 < *(int *)(iVar2 + 8) + -1) {
    iVar4 = 0;
    local_14 = *(int *)(iVar2 + 8);
    do {
      iVar2 = FUN_00406858(*(undefined4 *)(local_8 + 0x644));
      FUN_00406a34(local_8 + 0x644,PTR_DAT_006eb658,1,iVar2 + 1);
      uVar3 = (**(code **)(*local_c + 0x90))();
      FUN_005ecadc(uVar3,iVar4,&local_7c);
      uVar3 = (**(code **)(*local_7c + 0x34))(local_7c,&PTR_DAT_00704bd4);
      uVar3 = FUN_006c2724(*(undefined4 *)PTR_DAT_00787630,uVar3);
      *(undefined4 *)(*(int *)(local_8 + 0x644) + iVar2 * 0xc) = uVar3;
      uVar3 = (**(code **)(*local_c + 0x90))();
      FUN_005ecadc(uVar3,iVar4,&local_80);
      uVar1 = (**(code **)(*local_80 + 0x2c))(local_80,u_lock_00704be0);
      *(undefined1 *)(*(int *)(local_8 + 0x644) + 4 + iVar2 * 0xc) = uVar1;
      uVar3 = (**(code **)(*local_c + 0x90))();
      FUN_005ecadc(uVar3,iVar4,&local_84);
      uVar3 = (**(code **)(*local_84 + 0x34))(local_84,&PTR_LAB_00704bf0);
      *(undefined4 *)(*(int *)(local_8 + 0x644) + 8 + iVar2 * 0xc) = uVar3;
      iVar4 = iVar4 + 1;
      local_14 = local_14 + -1;
    } while (local_14 != 0);
  }
  FUN_007046f8();
  *in_FS_OFFSET = (int)puVar5;
  FUN_00407300(&local_c,puVar5,&local_10);
  *in_FS_OFFSET = 1;
  puStack_a4 = &LAB_00704b76;
  iStack_a8 = 0x704b2d;
  FUN_00405f54(&local_84,PTR_DAT_005e53f8,3);
  iStack_a8 = 0x704b35;
  FUN_004059e8(&local_78);
  iStack_a8 = 0x704b48;
  FUN_00405f54(&local_74,PTR_DAT_005e53f8,3);
  iStack_a8 = 0x704b50;
  FUN_004059e8(&local_68);
  iStack_a8 = 0x704b5e;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  iStack_a8 = 0x704b66;
  FUN_004052dc(&local_10);
  iStack_a8 = 0x704b6e;
  FUN_00407300(&local_c);
  return;
}

