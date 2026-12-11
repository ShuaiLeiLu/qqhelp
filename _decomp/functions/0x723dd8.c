// rea decompile_all
// name: FUN_00723dd8
// address: 0x723dd8
// body: available
// range: 0x723dd8-0x72400e inclusive
// range: 0x724019-0x724066 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x723e16 (push 0x724067 followed by fs-segment stack chaining); handler 0x724067 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x723e24 (push 0x72400f followed by fs-segment stack chaining); handler 0x72400f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00723dd8(int param_1)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  int extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar4;
  undefined4 uStack_a8;
  undefined1 *puStack_a4;
  undefined1 *puStack_a0;
  undefined4 uStack_9c;
  undefined1 *puStack_98;
  undefined1 *puStack_94;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined1 local_6c [8];
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  int local_4c;
  int local_48;
  uint local_18;
  int local_14;
  int local_10;
  int *local_c;
  undefined4 local_8;
  
  local_78 = 0;
  local_7c = 0;
  local_80 = 0;
  local_84 = 0;
  local_74 = 0;
  local_70 = 0;
  local_8 = 0;
  local_c = (int *)0x0;
  puStack_94 = (undefined1 *)0x723e0b;
  FUN_00405e38(local_6c,PTR_DAT_006cc4e0);
  puStack_98 = &LAB_00724067;
  uStack_9c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_9c;
  puStack_a4 = &LAB_0072400f;
  uStack_a8 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_a8;
  puStack_a0 = local_6c + 0x68;
  puStack_94 = local_6c + 0x68;
  iVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoSellHoneyBox_0072407c);
  if (extraout_EDX != 0 || iVar2 != 2) {
    *in_FS_OFFSET = uStack_a8;
    goto LAB_00724021;
  }
  local_10 = 0;
  local_18 = 0x7fffffff;
  if (((*(char *)(param_1 + 0x140) != '\0') || (*(char *)(param_1 + 0x196) == '\0')) ||
     (*(char *)(param_1 + 0x1ec) != '\0')) {
    *in_FS_OFFSET = uStack_a8;
    goto LAB_00724021;
  }
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCBeeUpgrade_007240f0,
               s_http___nc_qzone_qq_com_cgi_bin_c_007240a8);
  local_64 = 0;
  local_60 = 0;
  local_5c = 0;
  local_58 = 0;
  local_14 = 0x7fffffff;
  iVar2 = FUN_00406858(*(undefined4 *)(param_1 + 0x1cc));
  if (-1 < iVar2 + -1) {
    iVar3 = 0;
    do {
      if (*(int *)(*(int *)(param_1 + 0x1cc) + 8 + iVar3 * 0x10) < local_14) {
        local_10 = *(int *)(*(int *)(param_1 + 0x1cc) + iVar3 * 0x10);
        local_14 = *(int *)(*(int *)(param_1 + 0x1cc) + 8 + iVar3 * 0x10);
        local_18 = *(uint *)(*(int *)(*(int *)(param_1 + 0x1cc) + 0xc + iVar3 * 0x10) + 8);
      }
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  uVar4 = -1 < (int)local_18;
  if ((bool)uVar4) {
    uVar4 = local_18 == *(uint *)(param_1 + 0x200);
    if (local_18 <= *(uint *)(param_1 + 0x200)) {
LAB_00723f46:
      local_48 = local_10 >> 0x1f;
      local_4c = local_10;
      FUN_006ebda4(param_1,CONCAT22((short)(local_10 >> 0x1f),0xe2),local_6c,&local_8,1);
      FUN_00405b74(&local_70,local_8);
      FUN_005e5b04(local_70,&local_c);
      (**(code **)(*local_c + 0x4c))(local_c,u_ecode_00724104,&local_74);
      FUN_00405cb0(local_74,&DAT_00724114);
      if ((bool)uVar4) {
        *(int *)(param_1 + 0x200) = *(int *)(param_1 + 0x200) - local_18;
        FUN_0040d0a8(local_10,&local_7c);
        FUN_0040d0a8(local_14 + 1,&local_80);
        FUN_0040d0a8(local_18,&local_84);
        FUN_0040565c(&local_78,6);
        FUN_006d28f8(PTR_DAT_006cc754,local_78,0xff);
        FUN_0070cbac(param_1,0xffffffff);
      }
      puVar1 = puStack_a0;
      *in_FS_OFFSET = uStack_a8;
      puStack_a0 = (undefined1 *)0x724021;
      FUN_00407300(&local_c,uStack_a8,puVar1);
      goto LAB_00724021;
    }
  }
  else if ((int)local_18 >> 0x1f < 1) goto LAB_00723f46;
  *in_FS_OFFSET = uStack_a8;
LAB_00724021:
  puVar1 = puStack_94;
  *in_FS_OFFSET = uStack_9c;
  puStack_94 = &LAB_0072406e;
  puStack_98 = (undefined1 *)0x72403b;
  FUN_00405300(&local_84,4,puVar1);
  puStack_98 = (undefined1 *)0x724048;
  FUN_00405a00(&local_74,2);
  puStack_98 = (undefined1 *)0x724056;
  FUN_00405f08(local_6c,PTR_DAT_006cc4e0);
  puStack_98 = (undefined1 *)0x72405e;
  FUN_00407300(&local_c);
  puStack_98 = (undefined1 *)0x724066;
  FUN_004052dc(&local_8);
  return;
}

