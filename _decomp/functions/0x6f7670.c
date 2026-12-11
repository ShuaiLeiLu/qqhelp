// rea decompile_all
// name: FUN_006f7670
// address: 0x6f7670
// body: available
// range: 0x6f7670-0x6f77c6 inclusive
// range: 0x6f77d1-0x6f781e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f76a8 (push 0x6f781f followed by fs-segment stack chaining); handler 0x6f781f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f76ba (push 0x6f77c7 followed by fs-segment stack chaining); handler 0x6f77c7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006f7670(int param_1)

{
  int iVar1;
  undefined1 *puVar2;
  undefined2 extraout_var;
  int *in_FS_OFFSET;
  undefined1 uVar3;
  int *piVar4;
  int iStack_98;
  undefined1 *puStack_94;
  undefined1 *puStack_90;
  undefined1 *local_8c;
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
  int *local_10;
  int local_c;
  undefined1 local_5;
  
  local_70 = 0;
  local_74 = 0;
  local_6c = 0;
  local_68 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_84 = (undefined1 *)0x6f769d;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_88 = &LAB_006f781f;
  local_8c = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_8c;
  local_5 = 0;
  puStack_94 = &LAB_006f77c7;
  iStack_98 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_98;
  if (*(int *)(DAT_0078dc08 + 0x18c) < *(int *)(param_1 + 0x108)) {
    *in_FS_OFFSET = iStack_98;
    puStack_84 = local_64 + 0x60;
  }
  else {
    puStack_90 = local_64 + 0x60;
    puStack_84 = local_64 + 0x60;
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCWishPool_006f7880,
                 s_http___nc_qzone_qq_com_cgi_bin_c_006f7838);
    local_5c = 0;
    local_58 = 0;
    local_54 = 0;
    local_50 = 0;
    piVar4 = &local_c;
    FUN_006ebda4(param_1,CONCAT22(extraout_var,0xdc),local_64,piVar4,1);
    uVar3 = local_c == 0;
    if ((bool)uVar3) {
      *in_FS_OFFSET = (int)piVar4;
    }
    else {
      FUN_00405b74(&local_68,local_c);
      FUN_005e5b04(local_68,&local_10);
      (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_006f7890,&local_6c);
      FUN_00405cb0(local_6c,&DAT_006f78a0);
      if ((bool)uVar3) {
        local_5 = 1;
        *(int *)(DAT_0078dc08 + 0x18c) = *(int *)(DAT_0078dc08 + 0x18c) - *(int *)(param_1 + 0x108);
        FUN_0040d0a8(*(undefined4 *)(param_1 + 0x108),&local_74);
        FUN_004055e8(&local_70,&LAB_006f78ac,local_74);
        FUN_006d28f8(PTR_DAT_006cc754,local_70,0xff);
        FUN_006f568c(param_1,10);
      }
      iVar1 = iStack_98;
      *in_FS_OFFSET = (int)piVar4;
      iStack_98 = 0x6f77d9;
      FUN_00407300(&local_10,piVar4,iVar1);
    }
  }
  puVar2 = local_8c;
  *in_FS_OFFSET = (int)puStack_94;
  local_8c = &LAB_006f7826;
  puStack_90 = (undefined1 *)0x6f77f3;
  FUN_00405300(&local_74,2,puVar2);
  puStack_90 = (undefined1 *)0x6f7800;
  FUN_00405a00(&local_6c,2);
  puStack_90 = (undefined1 *)0x6f780e;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_90 = (undefined1 *)0x6f7816;
  FUN_00407300(&local_10);
  puStack_90 = (undefined1 *)0x6f781e;
  FUN_004052dc(&local_c);
  return;
}

