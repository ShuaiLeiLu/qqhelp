// rea decompile_all
// name: FUN_0072e310
// address: 0x72e310
// body: available
// range: 0x72e310-0x72e46e inclusive
// range: 0x72e479-0x72e4c6 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72e349 (push 0x72e4c7 followed by fs-segment stack chaining); handler 0x72e4c7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72e357 (push 0x72e46f followed by fs-segment stack chaining); handler 0x72e46f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0072e310(int param_1)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar4;
  undefined4 uStack_94;
  undefined1 *puStack_90;
  undefined1 *puStack_8c;
  undefined4 local_88;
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
  int *local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_70 = 0;
  local_6c = 0;
  local_68 = 0;
  local_10 = 0;
  local_c = 0;
  local_14 = (int *)0x0;
  puStack_80 = (undefined1 *)0x72e33e;
  local_8 = param_1;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_84 = &LAB_0072e4c7;
  local_88 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_88;
  puStack_90 = &LAB_0072e46f;
  uStack_94 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_94;
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  puStack_8c = local_64 + 0x60;
  puStack_80 = local_64 + 0x60;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCMPPKPutOnHeros_0072e524,
               s_http___nc_qzone_qq_com_cgi_bin_m_0072e4e0);
  iVar2 = FUN_00406858(*(undefined4 *)(local_8 + 0x32c));
  if (-1 < iVar2 + -1) {
    iVar3 = 0;
    do {
      if (*(int *)(*(int *)(local_8 + 0x32c) + iVar3 * 4) == 0) {
        local_44 = FUN_0072e234();
        local_40 = local_44 >> 0x1f;
        if ((local_44 < 0) && (local_44 == -1)) {
          *in_FS_OFFSET = uStack_94;
          goto LAB_0072e481;
        }
        uVar4 = 0;
        FUN_006ebda4(local_8,CONCAT22((short)(local_44 >> 0x1f),0x7a),local_64,&local_10,1);
        FUN_00405b74(&local_68,local_10);
        FUN_005e5b04(local_68,&local_14);
        (**(code **)(*local_14 + 0x4c))(local_14,u_ecode_0072e53c,&local_6c);
        FUN_00405cb0(local_6c,&DAT_0072e54c);
        if ((bool)uVar4) {
          FUN_004055e8(&local_70,&LAB_0072e558,local_c);
          FUN_006d28f8(PTR_DAT_006cc754,local_70,0xff);
          *(int *)(*(int *)(local_8 + 0x32c) + iVar3 * 4) = local_44;
        }
      }
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  puVar1 = puStack_8c;
  *in_FS_OFFSET = uStack_94;
  puStack_8c = (undefined1 *)0x72e481;
  FUN_00407300(&local_14,uStack_94,puVar1);
LAB_0072e481:
  puVar1 = puStack_80;
  *in_FS_OFFSET = local_88;
  puStack_80 = &LAB_0072e4ce;
  puStack_84 = (undefined1 *)0x72e496;
  FUN_004052dc(&local_70,local_88,puVar1);
  puStack_84 = (undefined1 *)0x72e4a3;
  FUN_00405a00(&local_6c,2);
  puStack_84 = (undefined1 *)0x72e4b1;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_84 = (undefined1 *)0x72e4b9;
  FUN_00407300(&local_14);
  puStack_84 = (undefined1 *)0x72e4c6;
  FUN_00405300(&local_10,2);
  return;
}

