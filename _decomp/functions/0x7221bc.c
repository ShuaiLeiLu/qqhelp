// rea decompile_all
// name: FUN_007221bc
// address: 0x7221bc
// body: available
// range: 0x7221bc-0x7222ef inclusive
// range: 0x7222fa-0x722347 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7221f8 (push 0x722348 followed by fs-segment stack chaining); handler 0x722348 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x722206 (push 0x7222f0 followed by fs-segment stack chaining); handler 0x7222f0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_007221bc(undefined4 param_1,int param_2,int param_3)

{
  int iVar1;
  undefined1 *puVar2;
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
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_70 = 0;
  local_6c = 0;
  local_68 = 0;
  local_8 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_80 = (undefined1 *)0x7221ed;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_84 = &LAB_00722348;
  puStack_88 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_88;
  uVar3 = 1;
  puStack_90 = &LAB_007222f0;
  iStack_94 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_94;
  puStack_8c = local_64 + 0x60;
  puStack_80 = local_64 + 0x60;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCNewLandTask_0072239c,
               s_http___nc_qzone_qq_com_cgi_bin_e_00722360);
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  local_40 = param_3 >> 0x1f;
  local_38 = param_2 >> 0x1f;
  puVar4 = &local_8;
  local_44 = param_3;
  local_3c = param_2;
  FUN_006ebda4(param_1,CONCAT22((short)(param_2 >> 0x1f),0xbc),local_64,puVar4,1);
  FUN_00405b74(&local_68,local_8);
  FUN_005e5b04(local_68,&local_10);
  (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_007223b0,&local_6c);
  FUN_00405cb0(local_6c,&DAT_007223c0);
  if ((bool)uVar3) {
    if (param_2 == 1) {
      FUN_00405374(&local_c,&DAT_007223cc);
    }
    else if (param_2 == 2) {
      FUN_00405374(&local_c,&DAT_007223e0);
    }
    FUN_0040565c(&local_70,3);
    FUN_006d28f8(PTR_DAT_006cc754,local_70,0xff);
  }
  iVar1 = iStack_94;
  *in_FS_OFFSET = (int)puVar4;
  iStack_94 = 0x722302;
  FUN_00407300(&local_10,puVar4,iVar1);
  puVar2 = puStack_88;
  *in_FS_OFFSET = (int)puStack_90;
  puStack_88 = &LAB_0072234f;
  puStack_8c = (undefined1 *)0x722317;
  FUN_004052dc(&local_70,puStack_90,puVar2);
  puStack_8c = (undefined1 *)0x722324;
  FUN_00405a00(&local_6c,2);
  puStack_8c = (undefined1 *)0x722332;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_8c = (undefined1 *)0x72233a;
  FUN_00407300(&local_10);
  puStack_8c = (undefined1 *)0x722347;
  FUN_00405300(&local_c,2);
  return;
}

