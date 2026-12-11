// rea decompile_all
// name: FUN_0073501c
// address: 0x73501c
// body: available
// range: 0x73501c-0x735216 inclusive
// range: 0x735221-0x735273 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x735062 (push 0x735274 followed by fs-segment stack chaining); handler 0x735274 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x735070 (push 0x735217 followed by fs-segment stack chaining); handler 0x735217 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0073501c(int param_1,int param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  undefined2 extraout_var;
  int *in_FS_OFFSET;
  undefined1 uVar4;
  undefined1 uVar5;
  undefined4 *puVar6;
  int iStack_a0;
  undefined1 *puStack_9c;
  undefined1 *puStack_98;
  undefined1 *puStack_94;
  undefined1 *puStack_90;
  undefined1 *puStack_8c;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined1 local_6c [8];
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined1 local_54 [8];
  int local_4c;
  int local_48;
  int local_18;
  int *local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_7c = 0;
  local_78 = 0;
  local_74 = 0;
  local_70 = 0;
  local_10 = 0;
  local_14 = (int *)0x0;
  puStack_8c = (undefined1 *)0x735049;
  local_c = param_3;
  local_8 = param_2;
  FUN_0040578c(param_3);
  puStack_8c = (undefined1 *)0x735057;
  FUN_00405e38(local_6c,PTR_DAT_006cc4e0);
  puStack_90 = &LAB_00735274;
  puStack_94 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_94;
  uVar4 = 1;
  puStack_9c = &LAB_00735217;
  iStack_a0 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_a0;
  local_64 = 0;
  local_60 = 0;
  local_5c = 0;
  local_58 = 0;
  local_48 = local_8 >> 0x1f;
  local_4c = local_8;
  puStack_98 = local_54 + 0x50;
  puStack_8c = local_54 + 0x50;
  FUN_00405374(local_54,local_c);
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCMPTowerUD_007352d0,
               s_http___nc_qzone_qq_com_cgi_bin_m_0073528c);
  puVar6 = &local_10;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0xab),local_6c,puVar6,1);
  FUN_00405b74(&local_70,local_10);
  FUN_005e5b04(local_70,&local_14);
  (**(code **)(*local_14 + 0x4c))(local_14,u_ecode_007352e0,&local_74);
  FUN_00405cb0(local_74,&DAT_007352f0);
  if ((bool)uVar4) {
    FUN_004056e8(local_c,&DAT_007352fc);
    uVar5 = 0;
    if ((bool)uVar4) {
      iVar2 = FUN_00406858(*(undefined4 *)(param_1 + 0x5a4));
      if (-1 < iVar2 + -1) {
        iVar3 = 0;
        do {
          if (*(int *)(*(int *)(param_1 + 0x5a4) + iVar3 * 4) == local_8) {
            *(undefined4 *)(*(int *)(param_1 + 0x5a4) + iVar3 * 4) = 0;
            break;
          }
          iVar3 = iVar3 + 1;
          iVar2 = iVar2 + -1;
        } while (iVar2 != 0);
      }
      local_18 = FUN_00735650(param_1,local_8);
      uVar5 = local_18 == 0;
      if (!(bool)uVar5) {
        FUN_004055e8(&local_78,&LAB_0073530c,*(undefined4 *)(local_18 + 0x10));
        FUN_006d28f8(PTR_DAT_006cc754,local_78,0xff);
      }
    }
    FUN_004056e8(local_c,&DAT_00735324);
    if ((bool)uVar5) {
      iVar2 = FUN_00406858(*(undefined4 *)(param_1 + 0x5a4));
      if (-1 < iVar2 + -1) {
        iVar3 = 0;
        do {
          if (*(int *)(*(int *)(param_1 + 0x5a4) + iVar3 * 4) == 0) {
            *(int *)(*(int *)(param_1 + 0x5a4) + iVar3 * 4) = local_8;
            break;
          }
          iVar3 = iVar3 + 1;
          iVar2 = iVar2 + -1;
        } while (iVar2 != 0);
      }
      local_18 = FUN_00735650(param_1,local_8);
      if (local_18 != 0) {
        FUN_004055e8(&local_7c,&LAB_00735330,*(undefined4 *)(local_18 + 0x10));
        FUN_006d28f8(PTR_DAT_006cc754,local_7c,0xff);
      }
    }
  }
  else {
    FUN_006d28f8(PTR_DAT_006cc754,local_10,0);
  }
  iVar2 = iStack_a0;
  *in_FS_OFFSET = (int)puVar6;
  iStack_a0 = 0x735229;
  FUN_00407300(&local_14,puVar6,iVar2);
  puVar1 = puStack_94;
  *in_FS_OFFSET = (int)puStack_9c;
  puStack_94 = &LAB_0073527b;
  puStack_98 = (undefined1 *)0x735243;
  FUN_00405300(&local_7c,2,puVar1);
  puStack_98 = (undefined1 *)0x735250;
  FUN_00405a00(&local_74,2);
  puStack_98 = (undefined1 *)0x73525e;
  FUN_00405f08(local_6c,PTR_DAT_006cc4e0);
  puStack_98 = (undefined1 *)0x735266;
  FUN_00407300(&local_14);
  puStack_98 = (undefined1 *)0x735273;
  FUN_00405300(&local_10,2);
  return;
}

