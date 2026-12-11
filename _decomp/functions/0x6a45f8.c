// rea decompile_all
// name: FUN_006a45f8
// address: 0x6a45f8
// body: available
// range: 0x6a45f8-0x6a46fb inclusive
// range: 0x6a4706-0x6a4734 inclusive
// range: 0x6a4744-0x6a477f inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a462b (push 0x6a4780 followed by fs-segment stack chaining); handler 0x6a4780 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a4696 (push 0x6a4735 followed by fs-segment stack chaining); handler 0x6a4735 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6a46a4 (push 0x6a46fc followed by fs-segment stack chaining); handler 0x6a46fc lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006a45f8(undefined4 param_1)

{
  undefined1 *puVar1;
  char cVar2;
  DWORD DVar3;
  int *in_FS_OFFSET;
  undefined4 *puVar4;
  int iStack_84;
  undefined1 *puStack_80;
  undefined1 *puStack_7c;
  undefined *puStack_78;
  undefined1 *puStack_74;
  undefined1 *puStack_70;
  int iStack_6c;
  undefined1 *puStack_68;
  undefined1 *puStack_64;
  undefined4 local_54;
  undefined4 local_50;
  undefined1 local_4c [36];
  undefined4 local_28;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_54 = 0;
  local_50 = 0;
  local_10 = 0;
  local_8 = (int *)0x0;
  puStack_64 = (undefined1 *)0x6a4620;
  local_c = param_1;
  FUN_00405e38(local_4c,PTR_DAT_006cc510);
  puStack_68 = &LAB_006a4780;
  iStack_6c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_6c;
  puStack_70 = (undefined1 *)0x6a4640;
  puStack_64 = local_4c + 0x48;
  cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786710 + 0x484) + 0x50))();
  puVar1 = puStack_64;
  if (cVar2 == '\0') {
    *in_FS_OFFSET = iStack_6c;
    puStack_64 = &LAB_006a4787;
    puStack_68 = (undefined1 *)0x6a4759;
    FUN_00407300(&local_54,iStack_6c,puVar1);
    puStack_68 = (undefined1 *)0x6a4761;
    FUN_004059e8(&local_50);
    puStack_68 = (undefined1 *)0x6a476f;
    FUN_00405f08(local_4c,PTR_DAT_006cc510);
    puStack_68 = (undefined1 *)0x6a4777;
    FUN_004052dc(&local_10);
    puStack_68 = (undefined1 *)0x6a477f;
    FUN_00407300(&local_8);
    return;
  }
  puStack_70 = (undefined1 *)0x6a465e;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_GetMCHelp_006a47c8,
               s_http___mc__s_qq_com_cgi_bin_cgi__006a4798);
  puStack_70 = (undefined1 *)0x6a4672;
  (**(code **)(**(int **)(*(int *)PTR_DAT_00786710 + 0x484) + 100))
            (*(int **)(*(int *)PTR_DAT_00786710 + 0x484),0);
  *(undefined4 *)(*(int *)(*(int *)PTR_DAT_00786710 + 0x450) + 0xc) = 0;
  local_28 = 1;
  puStack_74 = &LAB_006a4735;
  puStack_78 = (undefined *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_78;
  puStack_80 = &LAB_006a46fc;
  iStack_84 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_84;
  puVar4 = &local_10;
  puStack_7c = local_4c + 0x48;
  puStack_70 = local_4c + 0x48;
  FUN_0069a0c4(local_c,0x2f,local_4c,puVar4,1);
  FUN_00405b74(&local_50,local_10);
  FUN_005e5b04(local_50,&local_8);
  (**(code **)(*local_8 + 0x24))(local_8,&PTR_DAT_006a47d8,&local_54);
  FUN_00407318(&local_8,local_54);
  func_0x006a40e0();
  *in_FS_OFFSET = (int)puVar4;
  *in_FS_OFFSET = (int)puStack_80;
  puStack_78 = &DAT_006a473c;
  puStack_7c = (undefined1 *)0x6a4727;
  (**(code **)(**(int **)(*(int *)PTR_DAT_00786710 + 0x484) + 100))
            (*(int **)(*(int *)PTR_DAT_00786710 + 0x484),1);
  puStack_7c = (undefined1 *)0x6a472c;
  DVar3 = GetTickCount();
  *(DWORD *)PTR_DAT_00786f3c = DVar3;
  return;
}

