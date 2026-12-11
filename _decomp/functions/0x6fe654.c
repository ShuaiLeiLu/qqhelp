// rea decompile_all
// name: FUN_006fe654
// address: 0x6fe654
// body: available
// range: 0x6fe654-0x6fe74e inclusive
// range: 0x6fe759-0x6fe799 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6fe68e (push 0x6fe79a followed by fs-segment stack chaining); handler 0x6fe79a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6fe69c (push 0x6fe74f followed by fs-segment stack chaining); handler 0x6fe74f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006fe654(undefined4 param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  undefined2 extraout_var;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_8c;
  undefined1 *puStack_88;
  undefined1 *puStack_84;
  undefined4 uStack_80;
  undefined1 *puStack_7c;
  undefined1 *puStack_78;
  undefined4 local_68;
  undefined1 local_64 [24];
  undefined1 local_4c [8];
  int local_44;
  int local_40;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_68 = 0;
  local_c = 0;
  local_10 = 0;
  puStack_78 = (undefined1 *)0x6fe675;
  local_8 = param_2;
  FUN_0040578c(param_2);
  puStack_78 = (undefined1 *)0x6fe683;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_7c = &LAB_006fe79a;
  uStack_80 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_80;
  puStack_88 = &LAB_006fe74f;
  uStack_8c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_8c;
  puStack_84 = local_4c + 0x48;
  puStack_78 = local_4c + 0x48;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_Scarify_006fe804,
               s_http___nc__s_qq_com_cgi_bin_cgi__006fe7b0);
  FUN_00405374(local_4c,local_8);
  iVar3 = FUN_004058e0(&DAT_006fe814,local_8);
  if (iVar3 == 0) {
    iVar3 = FUN_0040d250(local_8,0xffffffff);
    local_44 = *(int *)(*(int *)(DAT_0078dc08 + 0xa0) + 0x2c + iVar3 * 0x68);
    local_40 = local_44 >> 0x1f;
  }
  else {
    local_44 = 7;
    local_40 = 0;
  }
  FUN_006ebda4(param_1,3,local_64,&local_c);
  FUN_00405b74(&local_68,local_c);
  FUN_005e5b04(local_68,&local_10);
  uVar2 = local_10;
  FUN_006d2aac(PTR_DAT_006cc754,CONCAT22(extraout_var,3),local_64);
  *in_FS_OFFSET = uVar2;
  FUN_00407300(&local_10,uVar2,1);
  puVar1 = puStack_84;
  *in_FS_OFFSET = uStack_8c;
  puStack_84 = &LAB_006fe7a1;
  puStack_88 = (undefined1 *)0x6fe776;
  FUN_004059e8(&local_68,uStack_8c,puVar1);
  puStack_88 = (undefined1 *)0x6fe784;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_88 = (undefined1 *)0x6fe78c;
  FUN_00407300(&local_10);
  puStack_88 = (undefined1 *)0x6fe799;
  FUN_00405300(&local_c,2);
  return;
}

