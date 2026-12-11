// rea decompile_all
// name: FUN_00722ba4
// address: 0x722ba4
// body: available
// range: 0x722ba4-0x722ce1 inclusive
// range: 0x722cec-0x722d2c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x722bd6 (push 0x722d2d followed by fs-segment stack chaining); handler 0x722d2d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x722bfa (push 0x722ce2 followed by fs-segment stack chaining); handler 0x722ce2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00722ba4(undefined4 *param_1)

{
  undefined1 *puVar1;
  undefined2 extraout_var;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar2;
  undefined4 uStack_90;
  undefined1 *puStack_8c;
  undefined1 *puStack_88;
  undefined4 uStack_84;
  undefined1 *puStack_80;
  undefined1 *puStack_7c;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  int *local_10;
  undefined4 local_c;
  undefined1 local_5;
  
  local_6c = 0;
  local_68 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_7c = (undefined1 *)0x722bcb;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_80 = &LAB_00722d2d;
  uStack_84 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_84;
  local_5 = 0;
  if (0 < (int)param_1[0x17c]) {
    local_5 = 1;
    puStack_7c = local_64 + 0x60;
    goto LAB_00722cf4;
  }
  uVar2 = 1;
  puStack_8c = &LAB_00722ce2;
  uStack_90 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_90;
  puStack_88 = local_64 + 0x60;
  puStack_7c = local_64 + 0x60;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCMussleBuy_00722d8c,
               s_http___nc_qzone_qq_com_cgi_bin_c_00722d48);
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,200),local_64,&local_c,1);
  FUN_00405b74(&local_68,local_c);
  FUN_005e5b04(local_68,&local_10);
  (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_00722d9c,&local_6c);
  FUN_00405cb0(local_6c,&DAT_00722dac);
  if ((bool)uVar2) {
    local_5 = 1;
    param_1[0x17c] = param_1[0x17c] + 1;
    param_1[0x17e] = 0x11d;
    FUN_006d28f8(PTR_DAT_006cc754,&DAT_00722db8,0xff);
  }
  else {
    (**(code **)*param_1)(param_1,0);
    if (param_1[0x11] == 0) {
      if ((uint)param_1[0x10] < 300) {
LAB_00722cbd:
        *(undefined1 *)((int)param_1 + 0x621) = 1;
        FUN_006d28f8(PTR_DAT_006cc754,&DAT_00722de0,0xff);
      }
    }
    else if ((int)param_1[0x11] < 0) goto LAB_00722cbd;
  }
  puVar1 = puStack_88;
  *in_FS_OFFSET = uStack_90;
  puStack_88 = (undefined1 *)0x722cf4;
  FUN_00407300(&local_10,uStack_90,puVar1);
LAB_00722cf4:
  puVar1 = puStack_7c;
  *in_FS_OFFSET = uStack_84;
  puStack_7c = &LAB_00722d34;
  puStack_80 = (undefined1 *)0x722d0e;
  FUN_00405a00(&local_6c,2,puVar1);
  puStack_80 = (undefined1 *)0x722d1c;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_80 = (undefined1 *)0x722d24;
  FUN_00407300(&local_10);
  puStack_80 = (undefined1 *)0x722d2c;
  FUN_004052dc(&local_c);
  return;
}

