// rea decompile_all
// name: FUN_006f6634
// address: 0x6f6634
// body: available
// range: 0x6f6634-0x6f69ca inclusive
// range: 0x6f69d5-0x6f6a1a inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f666e (push 0x6f6a1b followed by fs-segment stack chaining); handler 0x6f6a1b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f6691 (push 0x6f69cb followed by fs-segment stack chaining); handler 0x6f69cb lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006f6634(int param_1,char param_2)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  int *in_FS_OFFSET;
  undefined1 uVar4;
  undefined4 *puVar5;
  int *piVar6;
  int iStack_e0;
  undefined1 *puStack_dc;
  undefined1 *puStack_d8;
  undefined1 *local_d4;
  undefined1 *puStack_d0;
  undefined1 *puStack_cc;
  undefined4 local_bc;
  undefined1 local_b8;
  undefined4 local_b4;
  undefined1 local_b0;
  int local_ac;
  undefined1 local_a8;
  int local_a4;
  undefined1 local_a0;
  undefined4 local_9c [2];
  undefined4 local_94;
  undefined1 local_90;
  undefined4 *local_8c;
  undefined1 local_88;
  undefined4 local_84;
  undefined1 local_80;
  int local_7c;
  undefined1 local_78;
  int local_74;
  undefined1 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 local_64 [8];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  int *local_14;
  undefined4 local_10;
  int local_c;
  undefined1 local_5;
  
  local_6c = 0;
  local_68 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = (int *)0x0;
  puStack_cc = (undefined1 *)0x6f6663;
  FUN_00405e38(local_64,PTR_DAT_006cc4e0);
  puStack_d0 = &LAB_006f6a1b;
  local_d4 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_d4;
  puStack_d8 = (undefined1 *)0x6f6682;
  puStack_cc = local_64 + 0x60;
  FUN_006d28f8(PTR_DAT_006cc754,s_PreGiveAWish_006f6a34,0);
  local_5 = 0;
  puStack_dc = &LAB_006f69cb;
  iStack_e0 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_e0;
  if ((param_2 == '\0') && (*(char *)(DAT_0078dc08 + 0x169) != '\0')) {
    *in_FS_OFFSET = iStack_e0;
  }
  else {
    puStack_d8 = local_64 + 0x60;
    FUN_006d28f8(PTR_DAT_006cc754,s_DoGiveAWish_006f6a4c,0);
    FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCHelpWish_006f6a98,
                 s_http___nc__s_qq_com_cgi_bin_cgi__006f6a60);
    local_5c = *(undefined4 *)(param_1 + 0x20);
    local_58 = *(undefined4 *)(param_1 + 0x24);
    local_54 = *(undefined4 *)(param_1 + 0x28);
    local_50 = *(undefined4 *)(param_1 + 0x2c);
    piVar6 = &local_c;
    FUN_006ebda4(param_1,CONCAT22(extraout_var,0xd8),local_64,piVar6,1);
    uVar4 = local_c == 0;
    if ((bool)uVar4) {
      *in_FS_OFFSET = (int)piVar6;
    }
    else {
      FUN_00405b74(&local_68,local_c);
      FUN_005e5b04(local_68,&local_14);
      FUN_006d2aac(PTR_DAT_006cc754,CONCAT22(extraout_var_00,0xd8),local_64,local_14);
      (**(code **)(*local_14 + 0x4c))(local_14,u_ecode_006f6aa8,&local_6c);
      FUN_00405cb0(local_6c,&DAT_006f6ab8);
      if ((bool)uVar4) {
        local_5 = 1;
        uVar2 = (**(code **)(*local_14 + 0x34))(local_14,u_self_lv_006f6ac0);
        *(undefined4 *)(DAT_0078dc08 + 0x104) = uVar2;
        uVar2 = (**(code **)(*local_14 + 0x34))(local_14,u_self_grow_006f6ad4);
        iVar3 = DAT_0078dc08;
        *(undefined4 *)(DAT_0078dc08 + 0xf8) = uVar2;
        *(undefined4 *)(iVar3 + 0xfc) = extraout_EDX;
        uVar2 = (**(code **)(*local_14 + 0x34))(local_14,u_self_next_lv_006f6aec);
        iVar3 = DAT_0078dc08;
        *(undefined4 *)(DAT_0078dc08 + 0xe8) = uVar2;
        *(undefined4 *)(iVar3 + 0xec) = extraout_EDX_00;
        iVar3 = (**(code **)(*local_14 + 0x34))(local_14,u_gift_type_006f6b0c);
        if (iVar3 == 6) {
          puVar5 = &local_10;
          local_94 = *(undefined4 *)(param_1 + 0x18);
          local_90 = 0xb;
          local_9c[0] = (**(code **)(*local_14 + 0x34))
                                  (local_14,u_gift_num_006f6b24,*local_14,puVar5);
          local_8c = local_9c;
          local_88 = 0x10;
          local_84 = *(undefined4 *)(DAT_0078dc08 + 0x104);
          local_80 = 0;
          local_7c = DAT_0078dc08 + 0xf8;
          local_78 = 0x10;
          local_74 = DAT_0078dc08 + 0xe8;
          local_70 = 0x10;
          FUN_0040e878(&LAB_006f6b40,&local_94,4,puVar5);
        }
        else if (iVar3 == 0x1e) {
          puVar5 = &local_10;
          local_94 = *(undefined4 *)(param_1 + 0x18);
          local_90 = 0xb;
          local_9c[0] = (**(code **)(*local_14 + 0x34))
                                  (local_14,u_gift_num_006f6b24,*local_14,puVar5);
          local_8c = local_9c;
          local_88 = 0x10;
          local_84 = *(undefined4 *)(DAT_0078dc08 + 0x104);
          local_80 = 0;
          local_7c = DAT_0078dc08 + 0xf8;
          local_78 = 0x10;
          local_74 = DAT_0078dc08 + 0xe8;
          local_70 = 0x10;
          FUN_0040e878(&LAB_006f6b88,&local_94,4,puVar5);
        }
        else {
          local_bc = *(undefined4 *)(param_1 + 0x18);
          local_b8 = 0xb;
          local_b4 = *(undefined4 *)(DAT_0078dc08 + 0x104);
          local_b0 = 0;
          local_ac = DAT_0078dc08 + 0xf8;
          local_a8 = 0x10;
          local_a4 = DAT_0078dc08 + 0xe8;
          local_a0 = 0x10;
          FUN_0040e878(&LAB_006f6bd0,&local_bc,3,&local_10);
        }
        FUN_006d28f8(PTR_DAT_006cc754,local_10,0xff);
        iVar3 = (**(code **)(*local_14 + 0x34))(local_14,u_self_status_006f6c0c);
        if ((extraout_EDX_01 == 0) && (iVar3 == 4)) {
          FUN_006f6e64(param_1);
        }
      }
      else {
        iVar3 = (**(code **)(*local_14 + 0x34))(local_14,u_ecode_006f6aa8);
        if ((extraout_EDX_02 == -1) && (iVar3 == -400)) {
          *(undefined1 *)(DAT_0078dc08 + 0x169) = 1;
        }
      }
      iVar3 = iStack_e0;
      *in_FS_OFFSET = (int)piVar6;
      iStack_e0 = 0x6f69dd;
      FUN_00407300(&local_14,piVar6,iVar3);
    }
  }
  puVar1 = local_d4;
  *in_FS_OFFSET = (int)puStack_dc;
  local_d4 = &LAB_006f6a22;
  puStack_d8 = (undefined1 *)0x6f69f7;
  FUN_00405a00(&local_6c,2,puVar1);
  puStack_d8 = (undefined1 *)0x6f6a05;
  FUN_00405f08(local_64,PTR_DAT_006cc4e0);
  puStack_d8 = (undefined1 *)0x6f6a0d;
  FUN_00407300(&local_14);
  puStack_d8 = (undefined1 *)0x6f6a1a;
  FUN_00405300(&local_10,2);
  return;
}

