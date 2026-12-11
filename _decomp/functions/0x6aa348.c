// rea decompile_all
// name: FUN_006aa348
// address: 0x6aa348
// body: available
// range: 0x6aa348-0x6aa45e inclusive
// range: 0x6aa469-0x6aa4b7 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6aa37e (push 0x6aa4b8 followed by fs-segment stack chaining); handler 0x6aa4b8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6aa38c (push 0x6aa45f followed by fs-segment stack chaining); handler 0x6aa45f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006aa348(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int *in_FS_OFFSET;
  undefined4 *puVar4;
  int iStack_7c;
  undefined1 *puStack_78;
  undefined1 *puStack_74;
  undefined1 *puStack_70;
  undefined1 *puStack_6c;
  undefined1 *puStack_68;
  int *local_58;
  int *local_54;
  undefined4 local_50;
  undefined1 local_4c [8];
  undefined4 local_44;
  undefined4 local_40;
  int local_14;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_58 = (int *)0x0;
  local_54 = (int *)0x0;
  local_50 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_68 = (undefined1 *)0x6aa373;
  local_8 = param_1;
  FUN_00405e38(local_4c,PTR_DAT_006cc510);
  puStack_6c = &LAB_006aa4b8;
  puStack_70 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_70;
  puStack_78 = &LAB_006aa45f;
  iStack_7c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_7c;
  puStack_74 = local_4c + 0x48;
  puStack_68 = local_4c + 0x48;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_MyMCItems_006aa508,
               s_http___mc_qzone_qq_com_cgi_bin_c_006aa4d0);
  local_44 = 0;
  local_40 = 0;
  puVar4 = &local_c;
  FUN_0069a0c4(local_8,0x4d,local_4c,puVar4,1);
  FUN_00405b74(&local_50,local_c);
  FUN_005e5b04(local_50,&local_10);
  iVar1 = (**(code **)(*local_10 + 0x90))();
  iVar1 = *(int *)(iVar1 + 8);
  if (-1 < iVar1 + -1) {
    iVar3 = 0;
    do {
      uVar2 = (**(code **)(*local_10 + 0x90))();
      FUN_005ecadc(uVar2,iVar3,&local_54);
      uVar2 = (**(code **)(*local_54 + 0x34))(local_54,u_itemId_006aa518);
      local_14 = FUN_006a9f50(local_8,uVar2);
      if (local_14 != 0) {
        uVar2 = (**(code **)(*local_10 + 0x90))();
        FUN_005ecadc(uVar2,iVar3,&local_58);
        uVar2 = (**(code **)(*local_58 + 0x34))(local_58,u_itemValidTime_006aa52c);
        *(undefined4 *)(local_14 + 0x18) = uVar2;
      }
      iVar3 = iVar3 + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  iVar1 = iStack_7c;
  *in_FS_OFFSET = (int)puVar4;
  iStack_7c = 0x6aa471;
  FUN_00407300(&local_10,puVar4,iVar1);
  *in_FS_OFFSET = (int)puStack_78;
  puStack_70 = &LAB_006aa4bf;
  puStack_74 = (undefined1 *)0x6aa491;
  FUN_00405f54(&local_58,PTR_DAT_005e53f8,2);
  puStack_74 = (undefined1 *)0x6aa499;
  FUN_004059e8(&local_50);
  puStack_74 = (undefined1 *)0x6aa4a7;
  FUN_00405f08(local_4c,PTR_DAT_006cc510);
  puStack_74 = (undefined1 *)0x6aa4af;
  FUN_00407300(&local_10);
  puStack_74 = (undefined1 *)0x6aa4b7;
  FUN_004052dc(&local_c);
  return;
}

