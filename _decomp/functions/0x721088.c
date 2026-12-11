// rea decompile_all
// name: FUN_00721088
// address: 0x721088
// body: available
// range: 0x721088-0x7211c4 inclusive
// range: 0x7211cf-0x72121c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7210c5 (push 0x72121d followed by fs-segment stack chaining); handler 0x72121d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7210d3 (push 0x7211c5 followed by fs-segment stack chaining); handler 0x7211c5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00721088(undefined4 param_1,int param_2)

{
  undefined1 *puVar1;
  undefined2 extraout_var;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar2;
  undefined4 uStack_94;
  undefined1 *puStack_90;
  undefined1 *puStack_8c;
  undefined4 local_88;
  undefined1 *puStack_84;
  undefined1 *puStack_80;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined1 local_5c [8];
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  int local_24;
  int local_20;
  int *local_c;
  undefined4 local_8;
  
  local_68 = 0;
  local_6c = 0;
  local_70 = 0;
  local_64 = 0;
  local_60 = 0;
  local_8 = 0;
  local_c = (int *)0x0;
  puStack_80 = (undefined1 *)0x7210ba;
  FUN_00405e38(local_5c,PTR_DAT_006cc4e0);
  puStack_84 = &LAB_0072121d;
  local_88 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_88;
  puStack_90 = &LAB_007211c5;
  uStack_94 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_94;
  uVar2 = param_2 == 0;
  if (param_2 < 1) {
    *in_FS_OFFSET = uStack_94;
    puStack_8c = local_5c + 0x58;
    puStack_80 = local_5c + 0x58;
  }
  else {
    local_54 = 0;
    local_50 = 0;
    local_4c = 0;
    local_48 = 0;
    local_20 = param_2 >> 0x1f;
    puStack_8c = local_5c + 0x58;
    puStack_80 = local_5c + 0x58;
    local_24 = param_2;
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCFuseSale_00721278,
                 s_http___nc_qzone_qq_com_cgi_bin_c_00721234);
    FUN_006ebda4(param_1,CONCAT22(extraout_var,0xd0),local_5c,&local_8,1);
    FUN_00405b74(&local_60,local_8);
    FUN_005e5b04(local_60,&local_c);
    (**(code **)(*local_c + 0x4c))(local_c,u_ecode_00721288,&local_64);
    FUN_00405cb0(local_64,&DAT_00721298);
    if ((bool)uVar2) {
      FUN_0040d0a8(param_2,&local_6c);
      FUN_0040d0a8(param_2 * 0x28,&local_70);
      FUN_0040565c(&local_68,4);
      FUN_006d28f8(PTR_DAT_006cc754,local_68,0xff);
      FUN_00715b10(param_1);
    }
    puVar1 = puStack_8c;
    *in_FS_OFFSET = uStack_94;
    puStack_8c = (undefined1 *)0x7211d7;
    FUN_00407300(&local_c,uStack_94,puVar1);
  }
  puVar1 = puStack_80;
  *in_FS_OFFSET = local_88;
  puStack_80 = &LAB_00721224;
  puStack_84 = (undefined1 *)0x7211f1;
  FUN_00405300(&local_70,3,puVar1);
  puStack_84 = (undefined1 *)0x7211fe;
  FUN_00405a00(&local_64,2);
  puStack_84 = (undefined1 *)0x72120c;
  FUN_00405f08(local_5c,PTR_DAT_006cc4e0);
  puStack_84 = (undefined1 *)0x721214;
  FUN_00407300(&local_c);
  puStack_84 = (undefined1 *)0x72121c;
  FUN_004052dc(&local_8);
  return;
}

