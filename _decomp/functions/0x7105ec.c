// rea decompile_all
// name: FUN_007105ec
// address: 0x7105ec
// body: available
// range: 0x7105ec-0x7107f2 inclusive
// range: 0x7107fd-0x710852 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x710629 (push 0x710853 followed by fs-segment stack chaining); handler 0x710853 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x710637 (push 0x7107f3 followed by fs-segment stack chaining); handler 0x7107f3 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_007105ec(undefined4 *param_1,int param_2)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  undefined1 *puVar4;
  int iVar5;
  int *in_FS_OFFSET;
  undefined1 uVar6;
  undefined4 *puVar7;
  int iStack_9c;
  undefined1 *puStack_98;
  undefined1 *puStack_94;
  undefined1 *puStack_90;
  undefined1 *puStack_8c;
  undefined1 *puStack_88;
  undefined4 local_78;
  undefined4 local_74;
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
  int local_10;
  int *local_c;
  undefined4 local_8;
  
  local_78 = 0;
  local_70 = 0;
  local_74 = 0;
  local_6c = 0;
  local_68 = 0;
  local_8 = 0;
  local_c = (int *)0x0;
  puStack_88 = (undefined1 *)0x71061e;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_8c = &LAB_00710853;
  puStack_90 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_90;
  puStack_98 = &LAB_007107f3;
  iStack_9c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_9c;
  if ((*(char *)(param_1 + 0x50) != '\0') || (*(char *)((int)param_1 + 0x196) == '\0')) {
    *in_FS_OFFSET = iStack_9c;
    puStack_88 = local_64 + 0x60;
    goto LAB_00710805;
  }
  puStack_94 = local_64 + 0x60;
  puStack_88 = local_64 + 0x60;
  local_10 = FUN_0070c0e4(param_1,param_2);
  if (local_10 == 0) {
    *in_FS_OFFSET = iStack_9c;
    goto LAB_00710805;
  }
  iVar5 = (int)*(uint *)(local_10 + 4) >> 0x1f;
  if (iVar5 == param_1[0x11]) {
    if (*(uint *)(local_10 + 4) <= (uint)param_1[0x10]) {
LAB_0071069a:
      FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCWorkBuy_007108a8,
                   s_http___nc_qzone_qq_com_cgi_bin_c_0071086c);
      local_5c = 0;
      local_58 = 0;
      local_54 = 0;
      local_50 = 0;
      local_40 = param_2 >> 0x1f;
      puVar7 = &local_8;
      local_44 = param_2;
      FUN_006ebda4(param_1,CONCAT22((short)(param_2 >> 0x1f),0xea),local_64,puVar7,1);
      uVar6 = local_8 == 0;
      if ((bool)uVar6) {
        *in_FS_OFFSET = (int)puVar7;
      }
      else {
        FUN_00405b74(&local_68,local_8);
        FUN_005e5b04(local_68,&local_c);
        (**(code **)(*local_c + 0x4c))(local_c,u_ecode_007108b8,&local_6c);
        FUN_00405cb0(local_6c,&DAT_007108c8);
        if ((bool)uVar6) {
          FUN_0070c0e4(param_1,param_2);
          FUN_0040d0a8(*(undefined4 *)(local_10 + 4),&local_74);
          FUN_0040565c(&local_70,4);
          FUN_006d28f8(PTR_DAT_006cc754,local_70,0xff);
          uVar3 = *(uint *)(local_10 + 4);
          puVar1 = param_1 + 0x10;
          uVar2 = *puVar1;
          *puVar1 = *puVar1 - uVar3;
          param_1[0x11] = (param_1[0x11] - ((int)uVar3 >> 0x1f)) - (uint)(uVar2 < uVar3);
          iVar5 = FUN_00406858(param_1[0x70]);
          FUN_00406a34(param_1 + 0x70,PTR_DAT_006eb438,1,iVar5 + 1);
          *(int *)(param_1[0x70] + iVar5 * 4) = local_10;
        }
        else {
          (**(code **)(*local_c + 0x4c))(local_c,u_direction_00710904,&local_78);
          iVar5 = FUN_00405d80(&DAT_0071091c,local_78);
          if (0 < iVar5) {
            (**(code **)*param_1)(param_1,0);
          }
        }
        iVar5 = iStack_9c;
        *in_FS_OFFSET = (int)puVar7;
        iStack_9c = 0x710805;
        FUN_00407300(&local_c,puVar7,iVar5);
      }
      goto LAB_00710805;
    }
  }
  else if (iVar5 <= (int)param_1[0x11]) goto LAB_0071069a;
  *in_FS_OFFSET = iStack_9c;
LAB_00710805:
  puVar4 = puStack_90;
  *in_FS_OFFSET = (int)puStack_98;
  puStack_90 = &LAB_0071085a;
  puStack_94 = (undefined1 *)0x71081a;
  FUN_004059e8(&local_78,puStack_98,puVar4);
  puStack_94 = (undefined1 *)0x710827;
  FUN_00405300(&local_74,2);
  puStack_94 = (undefined1 *)0x710834;
  FUN_00405a00(&local_6c,2);
  puStack_94 = (undefined1 *)0x710842;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_94 = (undefined1 *)0x71084a;
  FUN_00407300(&local_c);
  puStack_94 = (undefined1 *)0x710852;
  FUN_004052dc(&local_8);
  return;
}

