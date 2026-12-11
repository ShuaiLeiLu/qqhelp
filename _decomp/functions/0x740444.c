// rea decompile_all
// name: FUN_00740444
// address: 0x740444
// body: available
// range: 0x740444-0x740588 inclusive
// range: 0x740593-0x7405e0 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74047f (push 0x7405e1 followed by fs-segment stack chaining); handler 0x7405e1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x74048d (push 0x740589 followed by fs-segment stack chaining); handler 0x740589 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00740444(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,undefined4 param_7)

{
  int iVar1;
  undefined1 *puVar2;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  int *in_FS_OFFSET;
  undefined1 uVar3;
  undefined4 *puVar4;
  int iStack_94;
  undefined1 *puStack_90;
  undefined1 *puStack_8c;
  undefined1 *puStack_88;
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
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_24;
  undefined4 local_20;
  int *local_c;
  undefined4 local_8;
  
  local_70 = 0;
  local_68 = 0;
  local_6c = 0;
  local_64 = 0;
  local_60 = 0;
  local_8 = 0;
  local_c = (int *)0x0;
  puStack_80 = (undefined1 *)0x740474;
  FUN_00405e38(local_5c,PTR_DAT_006cc4e0);
  puStack_84 = &LAB_007405e1;
  puStack_88 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_88;
  uVar3 = 1;
  puStack_90 = &LAB_00740589;
  iStack_94 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_94;
  local_54 = 0;
  local_50 = 0;
  local_4c = 0;
  local_48 = 0;
  local_3c = param_6;
  local_38 = param_7;
  local_24 = param_4;
  local_20 = param_5;
  puStack_8c = local_5c + 0x58;
  puStack_80 = local_5c + 0x58;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCAcceptFri_00740644,
               s_http___nc_qzone_qq_com_cgi_bin_c_007405fc);
  puVar4 = &local_8;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0x5d),local_5c,puVar4,1);
  FUN_00405b74(&local_60,local_8);
  FUN_005e5b04(local_60,&local_c);
  (**(code **)(*local_c + 0x4c))(local_c,u_ecode_00740654,&local_64);
  FUN_00405cb0(local_64,&DAT_00740664);
  if ((bool)uVar3) {
    FUN_0040d194(&local_6c);
    FUN_004055e8(&local_68,&DAT_00740670,local_6c);
    FUN_006d28f8(PTR_DAT_006cc754,local_68,0xff0000);
  }
  else {
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCAcceptFri_00740644,
                 s_http___nc_qzone_qq_com_cgi_bin_c_00740690);
    FUN_006ebda4(param_1,CONCAT22(extraout_var_00,0x5d),local_5c,&local_70,1);
  }
  iVar1 = iStack_94;
  *in_FS_OFFSET = (int)puVar4;
  iStack_94 = 0x74059b;
  FUN_00407300(&local_c,puVar4,iVar1);
  puVar2 = puStack_88;
  *in_FS_OFFSET = (int)puStack_90;
  puStack_88 = &LAB_007405e8;
  puStack_8c = (undefined1 *)0x7405b5;
  FUN_00405300(&local_70,3,puVar2);
  puStack_8c = (undefined1 *)0x7405c2;
  FUN_00405a00(&local_64,2);
  puStack_8c = (undefined1 *)0x7405d0;
  FUN_00405f08(local_5c,PTR_DAT_006cc4e0);
  puStack_8c = (undefined1 *)0x7405d8;
  FUN_00407300(&local_c);
  puStack_8c = (undefined1 *)0x7405e0;
  FUN_004052dc(&local_8);
  return;
}

