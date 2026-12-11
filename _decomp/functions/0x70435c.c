// rea decompile_all
// name: FUN_0070435c
// address: 0x70435c
// body: available
// range: 0x70435c-0x70448c inclusive
// range: 0x704497-0x7044e4 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7043a4 (push 0x7044e5 followed by fs-segment stack chaining); handler 0x7044e5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7043b2 (push 0x70448d followed by fs-segment stack chaining); handler 0x70448d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0070435c(undefined4 param_1,int param_2,undefined4 param_3,char param_4)

{
  undefined1 *puVar1;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_90;
  undefined1 *puStack_8c;
  undefined1 *puStack_88;
  undefined4 local_84;
  undefined1 *puStack_80;
  undefined1 *puStack_7c;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined1 local_4c [8];
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_14;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_6c = 0;
  local_68 = 0;
  local_10 = (int *)0x0;
  local_14 = 0;
  puStack_7c = (undefined1 *)0x704383;
  local_c = param_3;
  local_8 = param_2;
  FUN_0040578c(param_2);
  puStack_7c = (undefined1 *)0x70438b;
  FUN_0040578c(local_c);
  puStack_7c = (undefined1 *)0x704399;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_80 = &LAB_007044e5;
  local_84 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_84;
  puStack_8c = &LAB_0070448d;
  uStack_90 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_90;
  if (local_8 == 0) {
    *in_FS_OFFSET = uStack_90;
    puStack_88 = local_4c + 0x48;
    puStack_7c = local_4c + 0x48;
  }
  else {
    puStack_88 = local_4c + 0x48;
    puStack_7c = local_4c + 0x48;
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_FishHarvest_00704538,
                 s_http___nc_qzone_qq_com_cgi_bin_c_00704500);
    local_5c = 0;
    local_58 = 0;
    local_54 = 0;
    local_50 = 0;
    FUN_00405374(local_4c,local_8);
    if (param_4 == '\0') {
      local_44 = 2;
    }
    else {
      local_44 = 1;
    }
    local_40 = 0;
    FUN_006ebda4(param_1,CONCAT22(extraout_var,0xf5),local_64,&local_14,1);
    FUN_00405b74(&local_68,local_14);
    FUN_005e5b04(local_68,&local_10);
    FUN_00405b74(&local_6c,local_c);
    (**(code **)(*local_10 + 0x50))(local_10,u_fishName_00704548,local_6c);
    FUN_006d2aac(PTR_DAT_006cc754,CONCAT22(extraout_var_00,0xf5),local_64,local_10);
    puVar1 = puStack_88;
    *in_FS_OFFSET = uStack_90;
    puStack_88 = (undefined1 *)0x70449f;
    FUN_00407300(&local_10,uStack_90,puVar1);
  }
  puVar1 = puStack_7c;
  *in_FS_OFFSET = local_84;
  puStack_7c = &LAB_007044ec;
  puStack_80 = (undefined1 *)0x7044b9;
  FUN_00405a00(&local_6c,2,puVar1);
  puStack_80 = (undefined1 *)0x7044c7;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_80 = (undefined1 *)0x7044cf;
  FUN_004052dc(&local_14);
  puStack_80 = (undefined1 *)0x7044d7;
  FUN_00407300(&local_10);
  puStack_80 = (undefined1 *)0x7044e4;
  FUN_00405300(&local_c,2);
  return;
}

