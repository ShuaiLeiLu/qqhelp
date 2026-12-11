// rea decompile_all
// name: FUN_007018e8
// address: 0x7018e8
// body: available
// range: 0x7018e8-0x701af4 inclusive
// range: 0x701b0d-0x701c88 inclusive
// range: 0x701ca1-0x701cb6 inclusive
// range: 0x701cc1-0x701d82 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x701916 (push 0x701d83 followed by fs-segment stack chaining); handler 0x701d83 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x701924 (push 0x701cb7 followed by fs-segment stack chaining); handler 0x701cb7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x701a14 (push 0x701af5 followed by fs-segment stack chaining); handler 0x701af5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x701b90 (push 0x701c89 followed by fs-segment stack chaining); handler 0x701c89 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_007018e8(undefined4 param_1)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 *puVar4;
  int iVar5;
  undefined2 extraout_var;
  int extraout_EDX;
  int extraout_EDX_00;
  int *in_FS_OFFSET;
  int *local_a8;
  undefined4 local_a4;
  int *local_a0;
  int *local_9c;
  undefined4 local_98;
  int *local_94;
  int *local_90;
  int *local_8c;
  undefined4 local_88;
  int *local_84;
  int *local_80;
  undefined4 local_7c;
  int *local_78;
  int *local_74;
  undefined4 local_70;
  undefined1 local_6c [32];
  undefined4 uStack_4c;
  int iStack_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  undefined4 *puStack_3c;
  undefined4 uStack_38;
  int iStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  int iVar6;
  int *local_c;
  undefined4 local_8;
  
  iVar5 = 0x14;
  do {
    local_8 = 0;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  puStack_20 = (undefined1 *)0x70190b;
  FUN_00405e38(local_6c,PTR_DAT_006cc4e0);
  puStack_24 = &LAB_00701d83;
  puStack_28 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_28;
  puStack_30 = &LAB_00701cb7;
  iStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_34;
  uStack_38 = 0x70193d;
  puStack_2c = local_6c + 0x68;
  puStack_20 = local_6c + 0x68;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_007876f0,s_NCTool_00701df0,
               s_http___farm__s_qq_com_cgi_bin_cg_00701d9c);
  uStack_38 = 1;
  puStack_3c = &local_8;
  puStack_40 = (undefined1 *)0x701951;
  FUN_006ebda4(param_1,CONCAT22(extraout_var,0xd2),local_6c);
  puStack_40 = (undefined1 *)0x70195c;
  FUN_00405b74(&local_70,local_8);
  puStack_40 = (undefined1 *)0x701967;
  FUN_005e5b04(local_70,&local_c);
  if (*(int *)PTR_DAT_00786758 == 0) {
    puStack_40 = (undefined1 *)0x70197d;
    uVar2 = FUN_0040437c(PTR_PTR_004260e0,1);
    *(undefined4 *)PTR_DAT_00786758 = uVar2;
  }
  if (*(int *)PTR_DAT_00787530 == 0) {
    puStack_40 = (undefined1 *)0x70199b;
    uVar2 = FUN_0040437c(PTR_PTR_004260e0,1);
    *(undefined4 *)PTR_DAT_00787530 = uVar2;
  }
  puStack_40 = (undefined1 *)0x7019ae;
  iVar5 = (**(code **)(*local_c + 0x90))();
  iVar5 = *(int *)(iVar5 + 8);
  if (-1 < iVar5 + -1) {
    iVar6 = 0;
    do {
      puStack_40 = (undefined1 *)0x7019d0;
      uVar2 = (**(code **)(*local_c + 0x90))();
      puStack_40 = (undefined1 *)0x7019db;
      FUN_005ecadc(uVar2,iVar6,&local_74);
      puStack_40 = (undefined1 *)0x7019e8;
      iVar3 = (**(code **)(*local_74 + 0x34))(local_74,u_type_00701dfc);
      if (extraout_EDX == 0 && iVar3 == 3) {
        puStack_40 = (undefined1 *)0x701a06;
        puVar4 = (undefined4 *)FUN_0040637c(0x10,PTR_DAT_006eb604);
        puStack_44 = &LAB_00701af5;
        iStack_48 = *in_FS_OFFSET;
        *in_FS_OFFSET = (int)&iStack_48;
        uStack_4c = 0x701a22;
        puStack_40 = local_6c + 0x68;
        uVar2 = (**(code **)(*local_c + 0x90))();
        uStack_4c = 0x701a2d;
        FUN_005ecadc(uVar2,iVar6,&local_78);
        uStack_4c = 0x701a3a;
        uVar2 = (**(code **)(*local_78 + 0x34))(local_78,&DAT_00701e0c);
        *puVar4 = uVar2;
        uStack_4c = 0x701a4a;
        uVar2 = (**(code **)(*local_c + 0x90))();
        uStack_4c = 0x701a55;
        FUN_005ecadc(uVar2,iVar6,&local_80);
        uStack_4c = 0x701a65;
        (**(code **)(*local_80 + 0x4c))(local_80,u_tName_00701e18,&local_7c);
        uStack_4c = 0x701a73;
        FUN_00405564(puVar4 + 1,local_7c);
        uStack_4c = 0x701a7e;
        uVar2 = (**(code **)(*local_c + 0x90))();
        uStack_4c = 0x701a89;
        FUN_005ecadc(uVar2,iVar6,&local_84);
        uStack_4c = 0x701a96;
        uVar2 = (**(code **)(*local_84 + 0x34))(local_84,u_effect_00701e28);
        puVar4[2] = uVar2;
        uStack_4c = 0x701aa7;
        uVar2 = (**(code **)(*local_c + 0x90))();
        uStack_4c = 0x701ab5;
        FUN_005ecadc(uVar2,iVar6,&local_8c);
        uStack_4c = 0x701acb;
        (**(code **)(*local_8c + 0x4c))(local_8c,u_depict_00701e3c,&local_88);
        uStack_4c = 0x701adc;
        FUN_00405564(puVar4 + 3,local_88);
        uStack_4c = 0x701aeb;
        FUN_00428b94(*(undefined4 *)PTR_DAT_00786758,puVar4);
        *in_FS_OFFSET = iStack_48;
      }
      iVar6 = iVar6 + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  puStack_40 = (undefined1 *)0x701b24;
  iVar5 = (**(code **)(*local_c + 0x90))();
  iVar5 = *(int *)(iVar5 + 8);
  if (-1 < iVar5 + -1) {
    iVar6 = 0;
    do {
      puStack_40 = (undefined1 *)0x701b46;
      uVar2 = (**(code **)(*local_c + 0x90))();
      puStack_40 = (undefined1 *)0x701b54;
      FUN_005ecadc(uVar2,iVar6,&local_90);
      puStack_40 = (undefined1 *)0x701b64;
      iVar3 = (**(code **)(*local_90 + 0x34))(local_90,u_type_00701dfc);
      if (extraout_EDX_00 == 0 && iVar3 == 0x18) {
        puStack_40 = (undefined1 *)0x701b82;
        puVar4 = (undefined4 *)FUN_0040637c(0x10,PTR_DAT_006eb684);
        puStack_44 = &LAB_00701c89;
        iStack_48 = *in_FS_OFFSET;
        *in_FS_OFFSET = (int)&iStack_48;
        uStack_4c = 0x701b9e;
        puStack_40 = local_6c + 0x68;
        uVar2 = (**(code **)(*local_c + 0x90))();
        uStack_4c = 0x701bac;
        FUN_005ecadc(uVar2,iVar6,&local_94);
        uStack_4c = 0x701bbc;
        uVar2 = (**(code **)(*local_94 + 0x34))(local_94,&DAT_00701e0c);
        *puVar4 = uVar2;
        uStack_4c = 0x701bcc;
        uVar2 = (**(code **)(*local_c + 0x90))();
        uStack_4c = 0x701bda;
        FUN_005ecadc(uVar2,iVar6,&local_9c);
        uStack_4c = 0x701bf0;
        (**(code **)(*local_9c + 0x4c))(local_9c,u_tName_00701e18,&local_98);
        uStack_4c = 0x701c01;
        FUN_00405564(puVar4 + 1,local_98);
        uStack_4c = 0x701c0c;
        uVar2 = (**(code **)(*local_c + 0x90))();
        uStack_4c = 0x701c1a;
        FUN_005ecadc(uVar2,iVar6,&local_a0);
        uStack_4c = 0x701c2a;
        uVar2 = (**(code **)(*local_a0 + 0x34))(local_a0,u_effect_00701e28);
        puVar4[2] = uVar2;
        uStack_4c = 0x701c3b;
        uVar2 = (**(code **)(*local_c + 0x90))();
        uStack_4c = 0x701c49;
        FUN_005ecadc(uVar2,iVar6,&local_a8);
        uStack_4c = 0x701c5f;
        (**(code **)(*local_a8 + 0x4c))(local_a8,u_depict_00701e3c,&local_a4);
        uStack_4c = 0x701c70;
        FUN_00405564(puVar4 + 3,local_a4);
        uStack_4c = 0x701c7f;
        FUN_00428b94(*(undefined4 *)PTR_DAT_00787530,puVar4);
        *in_FS_OFFSET = iStack_48;
      }
      iVar6 = iVar6 + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  iVar5 = iStack_34;
  *in_FS_OFFSET = (int)puStack_3c;
  iStack_34 = 0x701cc9;
  FUN_00407300(&local_c,puStack_3c,iVar5);
  puVar1 = puStack_28;
  *in_FS_OFFSET = (int)puStack_30;
  puStack_28 = &LAB_00701d8d;
  puStack_2c = (undefined1 *)0x701ce1;
  FUN_00407300(&local_a8,puStack_30,puVar1);
  puStack_2c = (undefined1 *)0x701cec;
  FUN_004059e8(&local_a4);
  puStack_2c = (undefined1 *)0x701d02;
  FUN_00405f54(&local_a0,PTR_DAT_005e53f8,2);
  puStack_2c = (undefined1 *)0x701d0d;
  FUN_004059e8(&local_98);
  puStack_2c = (undefined1 *)0x701d23;
  FUN_00405f54(&local_94,PTR_DAT_005e53f8,3);
  puStack_2c = (undefined1 *)0x701d2e;
  FUN_004059e8(&local_88);
  puStack_2c = (undefined1 *)0x701d41;
  FUN_00405f54(&local_84,PTR_DAT_005e53f8,2);
  puStack_2c = (undefined1 *)0x701d49;
  FUN_004059e8(&local_7c);
  puStack_2c = (undefined1 *)0x701d5c;
  FUN_00405f54(&local_78,PTR_DAT_005e53f8,2);
  puStack_2c = (undefined1 *)0x701d64;
  FUN_004059e8(&local_70);
  puStack_2c = (undefined1 *)0x701d72;
  FUN_00405f08(local_6c,PTR_DAT_006cc4e0);
  puStack_2c = (undefined1 *)0x701d7a;
  FUN_00407300(&local_c);
  puStack_2c = (undefined1 *)0x701d82;
  FUN_004052dc(&local_8);
  return;
}

