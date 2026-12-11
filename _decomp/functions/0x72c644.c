// rea decompile_all
// name: FUN_0072c644
// address: 0x72c644
// body: available
// range: 0x72c644-0x72c69c inclusive
// range: 0x72c6b9-0x72c7b9 inclusive
// range: 0x72c7c4-0x72c7fc inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72c677 (push 0x72c7fd followed by fs-segment stack chaining); handler 0x72c7fd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72c685 (push 0x72c7ba followed by fs-segment stack chaining); handler 0x72c7ba lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0072c644(int param_1)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar5;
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
  undefined4 local_8;
  
  local_6c = 0;
  local_68 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_7c = (undefined1 *)0x72c66c;
  local_8 = param_1;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_80 = &LAB_0072c7fd;
  uStack_84 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_84;
  puStack_8c = &LAB_0072c7ba;
  uStack_90 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_90;
  switch(*(undefined4 *)(local_8 + 0x158)) {
  default:
    iVar4 = 0;
    break;
  case 1:
    iVar4 = 2;
    break;
  case 2:
    iVar4 = 3;
    break;
  case 3:
    iVar4 = 5;
    break;
  case 4:
    iVar4 = 6;
    break;
  case 5:
    iVar4 = 7;
    break;
  case 6:
    iVar4 = 8;
  }
  puStack_88 = local_64 + 0x60;
  puStack_7c = local_64 + 0x60;
  iVar2 = FUN_00406858(*(undefined4 *)(local_8 + 0xa0));
  if (-1 < iVar2 + -1) {
    iVar3 = 0;
    do {
      if (*(char *)(*(int *)(local_8 + 0xa0) + 0x18 + iVar3 * 0x68) != '\0') {
        iVar4 = iVar4 + -1;
      }
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_OpenVIPLand_0072c850,
               s_http___nc_qzone_qq_com_cgi_bin_e_0072c814);
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  if (-1 < iVar4 + -1) {
    uVar5 = iVar4 == 0;
    do {
      FUN_006ebda4(local_8,8,local_64,&local_c,1);
      FUN_00405b74(&local_68,local_c);
      FUN_005e5b04(local_68,&local_10);
      (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_0072c860,&local_6c);
      FUN_00405cb0(local_6c,&DAT_0072c870);
      if ((bool)uVar5) {
        FUN_006d28f8(PTR_DAT_006cc754,&DAT_0072c87c,0xff);
      }
      iVar4 = iVar4 + -1;
      uVar5 = iVar4 == 0;
    } while (!(bool)uVar5);
  }
  puVar1 = puStack_7c;
  *in_FS_OFFSET = uStack_90;
  *in_FS_OFFSET = uStack_84;
  puStack_7c = &LAB_0072c804;
  puStack_80 = (undefined1 *)0x72c7de;
  FUN_00405a00(&local_6c,2,puVar1);
  puStack_80 = (undefined1 *)0x72c7ec;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_80 = (undefined1 *)0x72c7f4;
  FUN_00407300(&local_10);
  puStack_80 = (undefined1 *)0x72c7fc;
  FUN_004052dc(&local_c);
  return;
}

