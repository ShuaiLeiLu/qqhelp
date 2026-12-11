// rea decompile_all
// name: FUN_0072c0c0
// address: 0x72c0c0
// body: available
// range: 0x72c0c0-0x72c1d3 inclusive
// range: 0x72c1de-0x72c221 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72c0f6 (push 0x72c222 followed by fs-segment stack chaining); handler 0x72c222 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72c104 (push 0x72c1d4 followed by fs-segment stack chaining); handler 0x72c1d4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0072c0c0(undefined4 param_1,int param_2,int param_3)

{
  undefined1 *puVar1;
  int iVar2;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_88;
  undefined1 *puStack_84;
  undefined1 *puStack_80;
  undefined4 local_7c;
  undefined1 *puStack_78;
  undefined1 *puStack_74;
  undefined4 local_64;
  undefined4 local_60;
  undefined1 local_5c [8];
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined1 local_44 [8];
  int local_3c;
  int local_38;
  undefined4 local_c;
  undefined4 local_8;
  
  local_64 = 0;
  local_60 = 0;
  local_8 = 0;
  local_c = 0;
  puStack_74 = (undefined1 *)0x72c0eb;
  FUN_00405e38(local_5c,PTR_DAT_006cc4e0);
  puStack_78 = &LAB_0072c222;
  local_7c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_7c;
  puStack_84 = &LAB_0072c1d4;
  uStack_88 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_88;
  if (param_2 < 1) {
    *in_FS_OFFSET = uStack_88;
    puStack_80 = local_44 + 0x40;
    puStack_74 = local_44 + 0x40;
  }
  else {
    puStack_80 = local_44 + 0x40;
    puStack_74 = local_44 + 0x40;
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_PlantingVIP_0072c274,
                 s_http___nc_qzone_qq_com_cgi_bin_e_0072c238);
    local_54 = 0;
    local_50 = 0;
    local_4c = 0;
    local_48 = 0;
    local_38 = param_2 >> 0x1f;
    local_3c = param_2;
    FUN_0040d0a8((param_3 - *(int *)PTR_DAT_00787210) + 1,&local_60);
    FUN_00405374(local_44,local_60);
    FUN_006ebda4(param_1,CONCAT22(extraout_var,7),local_5c,&local_8,1);
    iVar2 = FUN_004058e0(&DAT_0072c288,local_8);
    if (0 < iVar2) {
      (&DAT_0078dc1c)[param_3] = 1;
    }
    FUN_00405b74(&local_64,local_8);
    FUN_005e5b04(local_64,&local_c);
    FUN_006d2aac(PTR_DAT_006cc754,CONCAT22(extraout_var_00,7),local_5c,local_c);
    puVar1 = puStack_80;
    *in_FS_OFFSET = uStack_88;
    puStack_80 = (undefined1 *)0x72c1e6;
    FUN_00407300(&local_c,uStack_88,puVar1);
  }
  puVar1 = puStack_74;
  *in_FS_OFFSET = local_7c;
  puStack_74 = &LAB_0072c229;
  puStack_78 = (undefined1 *)0x72c1fb;
  FUN_004059e8(&local_64,local_7c,puVar1);
  puStack_78 = (undefined1 *)0x72c203;
  FUN_004052dc(&local_60);
  puStack_78 = (undefined1 *)0x72c211;
  FUN_00405f08(local_5c,PTR_DAT_006cc4e0);
  puStack_78 = (undefined1 *)0x72c219;
  FUN_00407300(&local_c);
  puStack_78 = (undefined1 *)0x72c221;
  FUN_004052dc(&local_8);
  return;
}

