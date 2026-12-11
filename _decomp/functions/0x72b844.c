// rea decompile_all
// name: FUN_0072b844
// address: 0x72b844
// body: available
// range: 0x72b844-0x72ba72 inclusive
// range: 0x72ba7d-0x72bac8 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72b886 (push 0x72bac9 followed by fs-segment stack chaining); handler 0x72bac9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72b898 (push 0x72ba73 followed by fs-segment stack chaining); handler 0x72ba73 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0072b844(undefined4 param_1)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  undefined2 extraout_var;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int iVar5;
  int *in_FS_OFFSET;
  undefined1 uVar6;
  undefined4 *puVar7;
  int iStack_a4;
  undefined1 *puStack_a0;
  undefined1 *puStack_9c;
  undefined1 *puStack_98;
  undefined1 *puStack_94;
  undefined1 *puStack_90;
  int *local_80;
  int *local_7c;
  int *local_78;
  int *local_74;
  int *local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_44;
  undefined4 local_40;
  int *local_14;
  undefined4 local_10;
  byte local_9;
  undefined4 local_8;
  
  local_80 = (int *)0x0;
  local_7c = (int *)0x0;
  local_78 = (int *)0x0;
  local_74 = (int *)0x0;
  local_70 = (int *)0x0;
  local_6c = 0;
  local_68 = 0;
  local_10 = 0;
  local_14 = (int *)0x0;
  puStack_90 = (undefined1 *)0x72b87b;
  local_8 = param_1;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_94 = &LAB_0072bac9;
  puStack_98 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_98;
  local_9 = 0;
  uVar6 = 1;
  puStack_a0 = &LAB_0072ba73;
  iStack_a4 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_a4;
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  local_44 = 0;
  local_40 = 0;
  puStack_9c = local_64 + 0x60;
  puStack_90 = local_64 + 0x60;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCMPHistory_0072bb24,
               s_http___nc_qzone_qq_com_cgi_bin_m_0072bae4);
  puVar7 = &local_10;
  FUN_006ebda4(local_8,CONCAT22(extraout_var,0x7f),local_64,puVar7,1);
  FUN_00405b74(&local_68,local_10);
  FUN_005e5b04(local_68,&local_14);
  (**(code **)(*local_14 + 0x4c))(local_14,u_ecode_0072bb34,&local_6c);
  FUN_00405cb0(local_6c,&DAT_0072bb44);
  if ((bool)uVar6) {
    iVar2 = (**(code **)(*local_14 + 0x5c))(local_14,u_history_0072bb4c);
    iVar2 = *(int *)(iVar2 + 8);
    if (-1 < iVar2 + -1) {
      iVar5 = 0;
      do {
        uVar3 = (**(code **)(*local_14 + 0x5c))(local_14,u_history_0072bb4c);
        FUN_005ecadc(uVar3,iVar5,&local_70);
        iVar4 = (**(code **)(*local_70 + 0x34))(local_70,u_limit_0072bb60);
        if ((extraout_EDX == 0) && (iVar4 == 0)) {
          uVar3 = (**(code **)(*local_14 + 0x5c))(local_14,u_history_0072bb4c);
          FUN_005ecadc(uVar3,iVar5,&local_74);
          iVar4 = (**(code **)(*local_74 + 0x34))(local_74,&PTR_s_pbuy_0073002c_0x3d_0072bb70);
          if ((extraout_EDX_00 == 0) && (iVar4 == 1)) {
            uVar3 = (**(code **)(*local_14 + 0x5c))(local_14,u_history_0072bb4c);
            FUN_005ecadc(uVar3,iVar5,&local_78);
            uVar3 = (**(code **)(*local_78 + 0x34))(local_78,u_stamp_0072bb88);
            bVar1 = FUN_00726e58(local_8,uVar3,2);
            local_9 = bVar1 | local_9;
          }
        }
        iVar5 = iVar5 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
    iVar2 = (**(code **)(*local_14 + 0x5c))(local_14,u_mDay_0072bb98);
    iVar2 = *(int *)(iVar2 + 8);
    if (-1 < iVar2 + -1) {
      iVar5 = 0;
      do {
        uVar3 = (**(code **)(*local_14 + 0x5c))(local_14,u_mDay_0072bb98);
        FUN_005ecadc(uVar3,iVar5,&local_7c);
        iVar4 = (**(code **)(*local_7c + 0x34))(local_7c,u_leftTool_0072bba8);
        if (extraout_EDX_01 == 0) {
          if (iVar4 != 0) {
LAB_0072ba2c:
            uVar3 = (**(code **)(*local_14 + 0x5c))(local_14,u_mDay_0072bb98);
            FUN_005ecadc(uVar3,iVar5,&local_80);
            uVar3 = (**(code **)(*local_80 + 0x34))(local_80,u_stamp_0072bb88);
            bVar1 = FUN_00726e58(local_8,uVar3,1);
            local_9 = bVar1 | local_9;
          }
        }
        else if (0 < extraout_EDX_01) goto LAB_0072ba2c;
        iVar5 = iVar5 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
  }
  *in_FS_OFFSET = (int)puVar7;
  *in_FS_OFFSET = (int)puStack_a0;
  puStack_98 = &LAB_0072bad0;
  puStack_9c = (undefined1 *)0x72ba9d;
  FUN_00405f54(&local_80,PTR_DAT_005e53f8,5);
  puStack_9c = (undefined1 *)0x72baaa;
  FUN_00405a00(&local_6c,2);
  puStack_9c = (undefined1 *)0x72bab8;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_9c = (undefined1 *)0x72bac0;
  FUN_00407300(&local_14);
  puStack_9c = (undefined1 *)0x72bac8;
  FUN_004052dc(&local_10);
  return;
}

