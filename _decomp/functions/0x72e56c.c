// rea decompile_all
// name: FUN_0072e56c
// address: 0x72e56c
// body: available
// range: 0x72e56c-0x72e6c5 inclusive
// range: 0x72e6d0-0x72e722 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72e5a7 (push 0x72e723 followed by fs-segment stack chaining); handler 0x72e723 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72e5b9 (push 0x72e6c6 followed by fs-segment stack chaining); handler 0x72e6c6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0072e56c(int param_1)

{
  int iVar1;
  undefined1 *puVar2;
  char cVar3;
  undefined2 extraout_var;
  int *in_FS_OFFSET;
  undefined1 uVar4;
  undefined4 *puVar5;
  int iStack_98;
  undefined1 *puStack_94;
  undefined1 *puStack_90;
  undefined1 *puStack_8c;
  undefined1 *puStack_88;
  undefined1 *puStack_84;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  int *local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined1 local_5;
  
  local_70 = 0;
  local_74 = 0;
  local_6c = 0;
  local_68 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = (int *)0x0;
  puStack_84 = (undefined1 *)0x72e59c;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_88 = &LAB_0072e723;
  puStack_8c = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_8c;
  local_5 = 0;
  uVar4 = 1;
  puStack_94 = &LAB_0072e6c6;
  iStack_98 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_98;
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  puStack_90 = local_64 + 0x60;
  puStack_84 = local_64 + 0x60;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCMPPKDoPK_0072e780,
               s_http___nc_qzone_qq_com_cgi_bin_m_0072e73c);
  puVar5 = &local_c;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0x7c),local_64,puVar5,1);
  FUN_00405b74(&local_68,local_c);
  FUN_005e5b04(local_68,&local_14);
  (**(code **)(*local_14 + 0x4c))(local_14,u_ecode_0072e790,&local_6c);
  FUN_00405cb0(local_6c,&DAT_0072e7a0);
  if ((bool)uVar4) {
    *(int *)(param_1 + 0x324) = *(int *)(param_1 + 0x324) + -1;
    local_5 = 1;
    cVar3 = (**(code **)(*local_14 + 0x2c))(local_14,u_isSucc_0072e7a8);
    if (cVar3 == '\0') {
      FUN_00405374(&local_10,&DAT_0072e7d0);
    }
    else {
      FUN_00405374(&local_10,&DAT_0072e7c0);
    }
    FUN_0040d0a8(*(undefined4 *)(param_1 + 0x324),&local_74);
    FUN_0040565c(&local_70,4);
    FUN_006d28f8(PTR_DAT_006cc754,local_70,0xff);
  }
  else {
    cVar3 = FUN_0072e80c(param_1);
    if (cVar3 != '\0') {
      local_5 = 1;
    }
  }
  iVar1 = iStack_98;
  *in_FS_OFFSET = (int)puVar5;
  iStack_98 = 0x72e6d8;
  FUN_00407300(&local_14,puVar5,iVar1);
  puVar2 = puStack_8c;
  *in_FS_OFFSET = (int)puStack_94;
  puStack_8c = &LAB_0072e72a;
  puStack_90 = (undefined1 *)0x72e6f2;
  FUN_00405300(&local_74,2,puVar2);
  puStack_90 = (undefined1 *)0x72e6ff;
  FUN_00405a00(&local_6c,2);
  puStack_90 = (undefined1 *)0x72e70d;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_90 = (undefined1 *)0x72e715;
  FUN_00407300(&local_14);
  puStack_90 = (undefined1 *)0x72e722;
  FUN_00405300(&local_10,2);
  return;
}

