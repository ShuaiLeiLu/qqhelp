// rea decompile_all
// name: FUN_0070d36c
// address: 0x70d36c
// body: available
// range: 0x70d36c-0x70d586 inclusive
// range: 0x70d591-0x70d5de inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x70d3ad (push 0x70d5df followed by fs-segment stack chaining); handler 0x70d5df lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x70d3bb (push 0x70d587 followed by fs-segment stack chaining); handler 0x70d587 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0070d36c(int param_1,int param_2,int param_3)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int extraout_EDX;
  undefined2 extraout_var;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar5;
  undefined4 uVar6;
  undefined *puVar7;
  undefined4 uVar8;
  undefined1 *puVar9;
  undefined4 uStack_a4;
  undefined1 *puStack_a0;
  undefined1 *puStack_9c;
  undefined4 local_98;
  undefined1 *puStack_94;
  undefined1 *puStack_90;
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
  int local_34;
  int local_30;
  int local_18;
  int *local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  local_78 = 0;
  local_7c = 0;
  local_80 = 0;
  local_74 = 0;
  local_70 = 0;
  local_10 = 0;
  local_14 = (int *)0x0;
  puStack_90 = (undefined1 *)0x70d3a2;
  local_c = param_3;
  local_8 = param_2;
  FUN_00405e38(local_6c,PTR_DAT_006cc4e0);
  puStack_94 = &LAB_0070d5df;
  local_98 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_98;
  puStack_a0 = &LAB_0070d587;
  uStack_a4 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_a4;
  local_18 = 0;
  if (((*(char *)(param_1 + 0x140) == '\0') && (*(char *)(param_1 + 0x196) != '\0')) &&
     (*(char *)(param_1 + 0x1ec) == '\0')) {
    if (local_8 < 1) {
      *in_FS_OFFSET = uStack_a4;
      puStack_9c = local_6c + 0x68;
      puStack_90 = local_6c + 0x68;
    }
    else {
      puStack_9c = local_6c + 0x68;
      puStack_90 = local_6c + 0x68;
      if ((local_c < 0) &&
         (puStack_9c = local_6c + 0x68, puStack_90 = local_6c + 0x68,
         iVar4 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x34))
                           (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoSellHoneyBox_0070d5f4),
         extraout_EDX != 0 || iVar4 != 1)) {
        *in_FS_OFFSET = uStack_a4;
      }
      else {
        uVar5 = local_8 == 10000;
        if (local_8 < 0x2711) {
          iVar4 = local_8;
        }
        else {
          local_18 = local_8 + -10000;
          uVar5 = local_18 == 0;
          iVar4 = 10000;
        }
        FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCHiveSale_0070d65c,
                     s_http___nc_qzone_qq_com_cgi_bin_c_0070d620);
        local_64 = 0;
        local_60 = 0;
        local_5c = 0;
        local_58 = 0;
        local_48 = local_c >> 0x1f;
        local_4c = local_c;
        local_30 = iVar4 >> 0x1f;
        local_34 = iVar4;
        FUN_006ebda4(param_1,CONCAT22((short)(iVar4 >> 0x1f),0xe4),local_6c,&local_10,1);
        FUN_00405b74(&local_70,local_10);
        FUN_005e5b04(local_70,&local_14);
        (**(code **)(*local_14 + 0x4c))(local_14,u_ecode_0070d66c,&local_74);
        FUN_00405cb0(local_74,&DAT_0070d67c);
        if ((bool)uVar5) {
          *(int *)(param_1 + 0x200) = *(int *)(param_1 + 0x200) - iVar4;
          uVar3 = iVar4 * 0x28;
          puVar1 = (uint *)(param_1 + 0x40);
          uVar2 = *puVar1;
          *puVar1 = *puVar1 + uVar3;
          *(int *)(param_1 + 0x44) =
               *(int *)(param_1 + 0x44) + ((int)uVar3 >> 0x1f) + (uint)CARRY4(uVar2,uVar3);
          puVar9 = &LAB_0070d688;
          FUN_0040d0a8(iVar4,&local_7c);
          puVar7 = &DAT_0070d6a0;
          uVar8 = local_7c;
          FUN_0040d0a8(uVar3,&local_80);
          uVar6 = local_80;
          FUN_0040565c(&local_78,4);
          FUN_006d28f8(PTR_DAT_006cc754,local_78,0xff,uVar6,puVar7,uVar8,puVar9);
          FUN_006d2aac(PTR_DAT_006cc754,CONCAT22(extraout_var,0xe4),local_6c,local_14);
          FUN_0070dd54(param_1);
          if (10000 < local_8) {
            FUN_0070d36c(param_1,local_18,0xffffffff);
          }
        }
        else if (local_c < 0) {
          FUN_0070cbac(param_1,0xffffffff);
        }
        puVar9 = puStack_9c;
        *in_FS_OFFSET = uStack_a4;
        puStack_9c = (undefined1 *)0x70d599;
        FUN_00407300(&local_14,uStack_a4,puVar9);
      }
    }
  }
  else {
    *in_FS_OFFSET = uStack_a4;
    puStack_9c = local_6c + 0x68;
    puStack_90 = local_6c + 0x68;
  }
  puVar9 = puStack_90;
  *in_FS_OFFSET = local_98;
  puStack_90 = &LAB_0070d5e6;
  puStack_94 = (undefined1 *)0x70d5b3;
  FUN_00405300(&local_80,3,puVar9);
  puStack_94 = (undefined1 *)0x70d5c0;
  FUN_00405a00(&local_74,2);
  puStack_94 = (undefined1 *)0x70d5ce;
  FUN_00405f08(local_6c,PTR_DAT_006cc4e0);
  puStack_94 = (undefined1 *)0x70d5d6;
  FUN_00407300(&local_14);
  puStack_94 = (undefined1 *)0x70d5de;
  FUN_004052dc(&local_10);
  return;
}

