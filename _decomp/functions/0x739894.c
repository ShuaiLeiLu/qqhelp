// rea decompile_all
// name: FUN_00739894
// address: 0x739894
// body: available
// range: 0x739894-0x739a84 inclusive
// range: 0x739a8f-0x739af2 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7398d6 (push 0x739af3 followed by fs-segment stack chaining); handler 0x739af3 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7398e4 (push 0x739a85 followed by fs-segment stack chaining); handler 0x739a85 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00739894(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined2 extraout_var;
  int extraout_EDX;
  int iVar5;
  int *in_FS_OFFSET;
  undefined1 uVar6;
  float10 in_ST0;
  float10 in_ST2;
  float10 in_ST4;
  float10 in_ST6;
  float10 in_ST7;
  int iStack_a4;
  undefined1 *puStack_a0;
  undefined1 *puStack_9c;
  undefined1 *puStack_98;
  undefined1 *puStack_94;
  undefined1 *puStack_90;
  int *local_80;
  int *local_7c;
  int *local_78;
  undefined4 local_74;
  int *local_70;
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
  
  local_80 = (int *)0x0;
  local_7c = (int *)0x0;
  local_74 = 0;
  local_78 = (int *)0x0;
  local_70 = (int *)0x0;
  local_6c = 0;
  local_68 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_90 = (undefined1 *)0x7398cb;
  local_8 = param_1;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_94 = &LAB_00739af3;
  puStack_98 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_98;
  uVar6 = 1;
  puStack_a0 = &LAB_00739a85;
  iStack_a4 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_a4;
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  puStack_9c = local_64 + 0x60;
  puStack_90 = local_64 + 0x60;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCJZMemberList_00739b64,
               s_http___nc_qzone_qq_com_cgi_bin_c_00739b0c);
  puVar4 = &local_c;
  FUN_006ebda4(local_8,CONCAT22(extraout_var,0xa3),local_64,puVar4,1);
  FUN_00405b74(&local_68,local_c);
  FUN_005e5b04(local_68,&local_10);
  (**(code **)(*local_10 + 0x4c))(local_10,u_ecode_00739b78,&local_6c);
  FUN_00405cb0(local_6c,&DAT_00739b88);
  if ((bool)uVar6) {
    iVar1 = (**(code **)(*local_10 + 0x5c))(local_10,u_member_00739b90);
    iVar1 = *(int *)(iVar1 + 8);
    if (-1 < iVar1 + -1) {
      iVar5 = 0;
      do {
        uVar2 = (**(code **)(*local_10 + 0x5c))(local_10,u_member_00739b90);
        FUN_005ecadc(uVar2,iVar5,&local_70);
        iVar3 = (**(code **)(*local_70 + 0x34))(local_70,u_level_00739ba4);
        if ((extraout_EDX == 0) && (uVar6 = iVar3 == 5, (bool)uVar6)) {
          uVar2 = (**(code **)(*local_10 + 0x5c))(local_10,u_member_00739b90);
          FUN_005ecadc(uVar2,iVar5,&local_78);
          (**(code **)(*local_78 + 0x4c))(local_78,u_status_00739bb4,&local_74);
          FUN_00405cb0(local_74,&DAT_00739b88);
          if ((bool)uVar6) {
            FUN_006cee98(PTR_DAT_006cc754);
            uVar2 = (**(code **)(*local_10 + 0x5c))
                              (local_10,u_member_00739b90,*local_10,(double)in_ST0);
            FUN_005ecadc(uVar2,iVar5,&local_7c);
            (**(code **)(*local_7c + 0x34))(local_7c,u_day_contribution_ts_00739bc8);
            in_ST0 = in_ST2;
            in_ST2 = in_ST4;
            in_ST4 = in_ST6;
            in_ST6 = in_ST7;
            FUN_006cdb5c(PTR_DAT_006cc700);
            in_ST7 = in_ST6;
            iVar3 = FUN_004ad4e8();
            if (2 < iVar3) {
              uVar2 = (**(code **)(*local_10 + 0x5c))(local_10,u_member_00739b90);
              FUN_005ecadc(uVar2,iVar5,&local_80);
              puVar4 = (undefined4 *)(**(code **)(*local_80 + 0x34))(local_80,&PTR_DAT_00739bf4);
              FUN_007396ac(local_8);
            }
          }
        }
        iVar5 = iVar5 + 1;
        iVar1 = iVar1 + -1;
      } while (iVar1 != 0);
    }
  }
  iVar1 = iStack_a4;
  *in_FS_OFFSET = (int)puVar4;
  iStack_a4 = 0x739a97;
  FUN_00407300(&local_10,puVar4,iVar1);
  *in_FS_OFFSET = (int)puStack_a0;
  puStack_98 = &LAB_00739afa;
  puStack_9c = (undefined1 *)0x739ab7;
  FUN_00405f54(&local_80,PTR_DAT_005e53f8,3);
  puStack_9c = (undefined1 *)0x739abf;
  FUN_004059e8(&local_74);
  puStack_9c = (undefined1 *)0x739ac7;
  FUN_00407300(&local_70);
  puStack_9c = (undefined1 *)0x739ad4;
  FUN_00405a00(&local_6c,2);
  puStack_9c = (undefined1 *)0x739ae2;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_9c = (undefined1 *)0x739aea;
  FUN_00407300(&local_10);
  puStack_9c = (undefined1 *)0x739af2;
  FUN_004052dc(&local_c);
  return;
}

