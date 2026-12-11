// rea decompile_all
// name: FUN_0070fb3c
// address: 0x70fb3c
// body: available
// range: 0x70fb3c-0x70fe71 inclusive
// range: 0x70fe7c-0x70fecf inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x70fb7a (push 0x70fed0 followed by fs-segment stack chaining); handler 0x70fed0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x70fb88 (push 0x70fe72 followed by fs-segment stack chaining); handler 0x70fe72 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0070fb3c(int param_1)

{
  uint uVar1;
  undefined1 *puVar2;
  char cVar3;
  int iVar4;
  uint uVar5;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int *in_FS_OFFSET;
  undefined1 uVar6;
  float10 in_ST1;
  float10 in_ST2;
  undefined4 *puVar7;
  undefined4 *puVar8;
  int iStack_e0;
  undefined1 *puStack_dc;
  undefined1 *puStack_d8;
  undefined1 *puStack_d4;
  undefined1 *puStack_d0;
  undefined1 *puStack_cc;
  undefined4 local_bc;
  undefined1 local_b8;
  int local_b4;
  undefined1 local_b0;
  int local_ac;
  undefined1 local_a8;
  undefined4 local_a4;
  undefined4 local_a0 [2];
  undefined4 local_98 [2];
  int local_90;
  int local_8c;
  undefined4 local_88;
  undefined1 local_84;
  int *local_80;
  undefined1 local_7c;
  undefined4 *local_78;
  undefined1 local_74;
  undefined4 *local_70;
  undefined1 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined1 local_5c [8];
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  int *local_c;
  undefined4 local_8;
  
  local_a4 = 0;
  local_68 = 0;
  local_64 = 0;
  local_60 = 0;
  local_8 = 0;
  local_c = (int *)0x0;
  puStack_cc = (undefined1 *)0x70fb6f;
  FUN_00405e38(local_5c,PTR_DAT_006cc4e0);
  puStack_d0 = &LAB_0070fed0;
  puStack_d4 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_d4;
  puStack_dc = &LAB_0070fe72;
  iStack_e0 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_e0;
  if ((*(char *)(param_1 + 0x140) != '\0') || (*(char *)(param_1 + 0x196) == '\0')) {
    *in_FS_OFFSET = iStack_e0;
    puStack_cc = local_5c + 0x58;
    goto LAB_0070fe84;
  }
  puStack_d8 = local_5c + 0x58;
  puStack_cc = local_5c + 0x58;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCWorkHarvest_0070ff28,
               s_http___nc_qzone_qq_com_cgi_bin_c_0070fee8);
  local_54 = 0;
  local_50 = 0;
  local_4c = 0;
  local_48 = 0;
  puVar8 = &local_8;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0xe8),local_5c,puVar8,1);
  uVar6 = local_8 == 0;
  if ((bool)uVar6) {
    *in_FS_OFFSET = (int)puVar8;
    goto LAB_0070fe84;
  }
  FUN_00405b74(&local_60,local_8);
  FUN_005e5b04(local_60,&local_c);
  (**(code **)(*local_c + 0x4c))(local_c,u_ecode_0070ff3c,&local_64);
  FUN_00405cb0(local_64,&DAT_0070ff4c);
  if ((bool)uVar6) {
    *(undefined4 *)(param_1 + 0x1a0) = 4;
    FUN_006d2aac(PTR_DAT_006cc754,CONCAT22(extraout_var_00,0xe8),local_5c,local_c);
    FUN_006cee98(PTR_DAT_006cc754);
    FUN_004ad774();
    *(double *)(param_1 + 0x1b8) = (double)in_ST1;
    cVar3 = FUN_00724158(param_1);
    if ((cVar3 != '\0') && (4 < *(int *)(param_1 + 0x158))) {
      FUN_004ad71c();
      *(double *)(param_1 + 0x1b8) = (double)in_ST2;
    }
    iVar4 = (**(code **)(*local_c + 0x34))(local_c,&DAT_0070ff54);
    if (extraout_EDX == 0) {
      if (iVar4 == 0) goto LAB_0070fdc6;
LAB_0070fcdd:
      puVar7 = &local_68;
      local_88 = *(undefined4 *)(*(int *)(param_1 + 0x1b0) + 0x10);
      local_84 = 0xb;
      uVar5 = (**(code **)(*local_c + 0x34))(local_c,&DAT_0070ff54,*local_c,puVar7);
      uVar1 = *(uint *)(param_1 + 0x1b4);
      local_90 = uVar1 + uVar5;
      local_8c = ((int)uVar1 >> 0x1f) + extraout_EDX_00 + (uint)CARRY4(uVar1,uVar5);
      local_80 = &local_90;
      local_7c = 0x10;
      (**(code **)(*local_c + 0x34))(local_c,&DAT_0070ff54);
      iVar4 = *(int *)(*(int *)(param_1 + 0x1b0) + 8);
      local_98[0] = FUN_004063fc(iVar4,iVar4 >> 0x1f);
      local_78 = local_98;
      local_74 = 0x10;
      local_a0[0] = (**(code **)(*local_c + 0x34))(local_c,&DAT_0070ff54);
      local_70 = local_a0;
      local_6c = 0x10;
      FUN_0040e878(&DAT_0070ff64,&local_88,3,puVar7);
      FUN_006d28f8(PTR_DAT_006cc754,local_68,0xff);
    }
    else {
      if (0 < extraout_EDX) goto LAB_0070fcdd;
LAB_0070fdc6:
      local_bc = *(undefined4 *)(*(int *)(param_1 + 0x1b0) + 0x10);
      local_b8 = 0xb;
      local_b4 = *(int *)(param_1 + 0x1b4);
      local_b0 = 0;
      local_ac = *(int *)(*(int *)(param_1 + 0x1b0) + 8) * local_b4;
      local_a8 = 0;
      FUN_0040e878(&DAT_0070ff98,&local_bc,2,&local_a4);
      FUN_006d28f8(PTR_DAT_006cc754,local_a4,0xff);
    }
    *(undefined4 *)(param_1 + 0x1b0) = 0;
    FUN_00714080(param_1);
    FUN_0070dd54(param_1);
  }
  else {
    iVar4 = (**(code **)(*local_c + 0x34))(local_c,u_ecode_0070ff3c);
    if ((extraout_EDX_01 == -1) && (iVar4 == -0x67)) {
      FUN_0070ffb8(param_1);
    }
  }
  iVar4 = iStack_e0;
  *in_FS_OFFSET = (int)puVar8;
  iStack_e0 = 0x70fe84;
  FUN_00407300(&local_c,puVar8,iVar4);
LAB_0070fe84:
  puVar2 = puStack_d4;
  *in_FS_OFFSET = (int)puStack_dc;
  puStack_d4 = &LAB_0070fed7;
  puStack_d8 = (undefined1 *)0x70fe9c;
  FUN_004052dc(&local_a4,puStack_dc,puVar2);
  puStack_d8 = (undefined1 *)0x70fea4;
  FUN_004052dc(&local_68);
  puStack_d8 = (undefined1 *)0x70feb1;
  FUN_00405a00(&local_64,2);
  puStack_d8 = (undefined1 *)0x70febf;
  FUN_00405f08(local_5c,PTR_DAT_006cc4e0);
  puStack_d8 = (undefined1 *)0x70fec7;
  FUN_00407300(&local_c);
  puStack_d8 = (undefined1 *)0x70fecf;
  FUN_004052dc(&local_8);
  return;
}

