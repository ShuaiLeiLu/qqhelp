// rea decompile_all
// name: FUN_006fddb0
// address: 0x6fddb0
// body: available
// range: 0x6fddb0-0x6fde90 inclusive
// range: 0x6fde9b-0x6fdee0 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6fdded (push 0x6fdee1 followed by fs-segment stack chaining); handler 0x6fdee1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6fddfb (push 0x6fde91 followed by fs-segment stack chaining); handler 0x6fde91 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006fddb0(undefined4 param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  int *piVar4;
  undefined4 uStack_90;
  undefined1 *puStack_8c;
  undefined1 *puStack_88;
  undefined4 uStack_84;
  undefined1 *puStack_80;
  undefined1 *puStack_7c;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [24];
  undefined1 local_4c [60];
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_6c = 0;
  local_68 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_7c = (undefined1 *)0x6fddd4;
  local_8 = param_2;
  FUN_0040578c(param_2);
  puStack_7c = (undefined1 *)0x6fdde2;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_80 = &LAB_006fdee1;
  uStack_84 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_84;
  puStack_8c = &LAB_006fde91;
  uStack_90 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_90;
  puStack_88 = local_4c + 0x48;
  puStack_7c = local_4c + 0x48;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_Harvest_006fdf4c,
               s_http___nc__s_qq_com_cgi_bin_cgi__006fdef8);
  FUN_00405374(local_4c,local_8);
  iVar3 = 3;
  do {
    FUN_006ebda4(param_1,4,local_64,&local_c,1);
    FUN_00405b74(&local_68,local_c);
    FUN_005e5b04(local_68,&local_10);
    (**(code **)(*local_10 + 0x4c))(local_10,u_direction_006fdf58,&local_6c);
    iVar2 = FUN_00405d80(&DAT_006fdf70,local_6c);
    if (iVar2 == 0) break;
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  piVar4 = local_10;
  FUN_006d2aac(PTR_DAT_006cc754,4,local_64);
  puVar1 = puStack_8c;
  *in_FS_OFFSET = piVar4;
  puStack_8c = (undefined1 *)0x6fdea3;
  FUN_00407300(&local_10,piVar4,puVar1);
  puVar1 = puStack_80;
  *in_FS_OFFSET = puStack_88;
  puStack_80 = &LAB_006fdee8;
  uStack_84 = 0x6fdebd;
  FUN_00405a00(&local_6c,2,puVar1);
  uStack_84 = 0x6fdecb;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  uStack_84 = 0x6fded3;
  FUN_00407300(&local_10);
  uStack_84 = 0x6fdee0;
  FUN_00405300(&local_c,2);
  return;
}

