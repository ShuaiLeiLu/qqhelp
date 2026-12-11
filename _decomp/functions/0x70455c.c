// rea decompile_all
// name: FUN_0070455c
// address: 0x70455c
// body: available
// range: 0x70455c-0x70462c inclusive
// range: 0x704637-0x704672 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x70458b (push 0x704673 followed by fs-segment stack chaining); handler 0x704673 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x704599 (push 0x70462d followed by fs-segment stack chaining); handler 0x70462d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0070455c(undefined4 param_1)

{
  undefined1 *puVar1;
  int iVar2;
  undefined2 extraout_var;
  int extraout_EDX;
  int *in_FS_OFFSET;
  undefined4 *puVar3;
  int iStack_84;
  undefined1 *puStack_80;
  undefined1 *puStack_7c;
  undefined1 *puStack_78;
  undefined1 *puStack_74;
  undefined1 *puStack_70;
  undefined4 local_60;
  undefined1 local_5c [8];
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_c;
  undefined4 local_8;
  
  local_60 = 0;
  local_8 = (int *)0x0;
  local_c = 0;
  puStack_70 = (undefined1 *)0x704580;
  FUN_00405e38(local_5c,PTR_DAT_006cc4e0);
  puStack_74 = &LAB_00704673;
  puStack_78 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_78;
  puStack_80 = &LAB_0070462d;
  iStack_84 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_84;
  puStack_7c = local_5c + 0x58;
  puStack_70 = local_5c + 0x58;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_FishOpen_007046c8,
               s_http___farm_qzone_qq_com_cgi_bin_0070468c);
  local_54 = 0;
  local_50 = 0;
  local_4c = 0;
  local_48 = 0;
  puVar3 = &local_c;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0x100),local_5c,puVar3,1);
  FUN_00405b74(&local_60,local_c);
  FUN_005e5b04(local_60,&local_8);
  iVar2 = (**(code **)(*local_8 + 0x34))(local_8,u_code_007046d8);
  if ((extraout_EDX == 0) && (iVar2 == 1)) {
    FUN_006d28f8(PTR_DAT_006cc754,&DAT_007046ec,0xff);
  }
  iVar2 = iStack_84;
  *in_FS_OFFSET = (int)puVar3;
  iStack_84 = 0x70463f;
  FUN_00407300(&local_8,puVar3,iVar2);
  puVar1 = puStack_78;
  *in_FS_OFFSET = (int)puStack_80;
  puStack_78 = &LAB_0070467a;
  puStack_7c = (undefined1 *)0x704654;
  FUN_004059e8(&local_60,puStack_80,puVar1);
  puStack_7c = (undefined1 *)0x704662;
  FUN_00405f08(local_5c,PTR_DAT_006cc4e0);
  puStack_7c = (undefined1 *)0x70466a;
  FUN_004052dc(&local_c);
  puStack_7c = (undefined1 *)0x704672;
  FUN_00407300(&local_8);
  return;
}

