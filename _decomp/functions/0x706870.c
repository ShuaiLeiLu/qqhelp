// rea decompile_all
// name: FUN_00706870
// address: 0x706870
// body: available
// range: 0x706870-0x706972 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7068b6 (push 0x706a8f followed by fs-segment stack chaining); handler 0x706a8f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7068c9 (push 0x706a2f followed by fs-segment stack chaining); handler 0x706a2f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00706870(int param_1,undefined4 param_2)

{
  uint uVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined2 extraout_var;
  int extraout_EDX;
  int *in_FS_OFFSET;
  undefined1 uVar5;
  undefined4 *puVar6;
  int iStack_9c;
  undefined1 *puStack_98;
  undefined1 *puStack_94;
  int iStack_90;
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
  undefined1 local_4c [8];
  undefined4 local_44;
  undefined4 local_40;
  int *local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_78 = 0;
  local_74 = 0;
  local_70 = 0;
  local_6c = 0;
  local_68 = 0;
  local_10 = 0;
  local_14 = (int *)0x0;
  puStack_88 = (undefined1 *)0x70689d;
  local_8 = param_2;
  FUN_0040578c(param_2);
  puStack_88 = (undefined1 *)0x7068ab;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_8c = &LAB_00706a8f;
  iStack_90 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_90;
  local_c = 0;
  puStack_98 = &LAB_00706a2f;
  iStack_9c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_9c;
  puStack_94 = local_4c + 0x48;
  puStack_88 = local_4c + 0x48;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCRecvNewGifts_00706aec,
               s_https___hydra_qzone_qq_com_cgi_b_00706aa8);
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  local_44 = 1;
  local_40 = 0;
  FUN_00405374(local_4c,local_8);
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0x3a),local_64,&local_10,1);
  uVar1 = (uint)DAT_00706afc;
  FUN_00413aa4(local_10,&DAT_00706b08,0,&local_68);
  uVar2 = FUN_00405374(&local_10,local_68);
  iVar3 = CONCAT31((int3)((uint)uVar2 >> 8),DAT_00706afc);
  uVar5 = 1;
  FUN_00413aa4(local_10,&DAT_00706b14);
  FUN_00405374(&local_10,local_6c);
  puVar6 = &local_70;
  FUN_00582b5c(local_10,s_callback__00706b2c,0x706b20,puVar6,1);
  FUN_00405374(&local_10,local_70);
  FUN_00405b74(&local_74,local_10);
  FUN_005e5b04(local_74,&local_14);
  (**(code **)(*local_14 + 0x4c))(local_14,u_ecode_00706b3c,&local_78);
  FUN_00405cb0(local_78,&DAT_00706b4c);
  if ((bool)uVar5) {
    FUN_006d28f8(PTR_DAT_006cc754,&LAB_00706b58,0xff0000);
  }
  else {
    iVar4 = (**(code **)(*local_14 + 0x34))(local_14,u_ecode_00706b3c);
    if ((extraout_EDX == 0) && (iVar4 == 0xfb4)) {
      *(undefined1 *)(param_1 + 0x62d) = 1;
      FUN_006d28f8(PTR_DAT_006cc754,&DAT_00706b74,0xff);
    }
  }
  local_c = (**(code **)(*local_14 + 0x34))(local_14,u_ecode_00706b3c);
  *in_FS_OFFSET = (int)puVar6;
  FUN_00407300(&local_14,puVar6,&local_6c);
  *in_FS_OFFSET = iVar3;
  FUN_00405a00(&local_78,2,uVar1,&LAB_00706a96);
  FUN_00405300(&local_70,3);
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  FUN_00407300(&local_14);
  FUN_004052dc(&local_10);
  FUN_004052dc(&local_8);
  return;
}

