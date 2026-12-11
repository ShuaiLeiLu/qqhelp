// rea decompile_all
// name: FUN_0070a300
// address: 0x70a300
// body: available
// range: 0x70a300-0x70a5b3 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x70a321 (push 0x70a677 followed by fs-segment stack chaining); handler 0x70a677 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x70a32f (push 0x70a5e2 followed by fs-segment stack chaining); handler 0x70a5e2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x70a34c (push 0x70a5d1 followed by fs-segment stack chaining); handler 0x70a5d1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x70a362 (push 0x70a5b4 followed by fs-segment stack chaining); handler 0x70a5b4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0070a300(undefined4 param_1,undefined4 param_2)

{
  uint uVar1;
  undefined *puVar2;
  int *piVar3;
  undefined1 *puVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  int *unaff_EBX;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar8;
  int *local_4c;
  int *local_48;
  int *local_44;
  undefined1 *local_40;
  undefined4 local_3c;
  undefined1 *local_38;
  int *local_34;
  undefined4 local_30;
  undefined4 *local_2c;
  undefined1 *local_28;
  int *local_24;
  undefined1 *local_20;
  undefined4 local_1c;
  undefined1 auStack_a [6];
  
  local_1c = auStack_a + 6;
  local_28 = auStack_a + 6;
  iVar7 = 9;
  do {
    iVar7 = iVar7 + -1;
  } while (iVar7 != 0);
  local_20 = &LAB_0070a677;
  local_24 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_2c = &DAT_0070a5e2;
  local_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_30;
  local_34 = (int *)0x70a33e;
  uVar5 = FUN_0040437c(PTR_PTR_00426744,1);
  local_38 = &LAB_0070a5d1;
  local_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_3c;
  local_40 = (undefined1 *)0x70a354;
  local_34 = (int *)(auStack_a + 6);
  iVar7 = FUN_0061d548();
  local_44 = &DAT_0070a5b4;
  local_48 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_48;
  local_4c = (int *)0x70a37d;
  local_40 = auStack_a + 6;
  FUN_004055e8(iVar7 + 0x38,s_https___hydra_qzone_qq_com_cgi_b_0070a690,
               *(undefined4 *)PTR_DAT_00787348);
  local_4c = (int *)0x70a390;
  FUN_00405330(iVar7 + 0x4c,*(undefined4 *)PTR_DAT_00787388);
  *(undefined4 *)(iVar7 + 0x50) = *(undefined4 *)PTR_DAT_0078681c;
  *(undefined4 *)(iVar7 + 0x3c) = *(undefined4 *)PTR_DAT_00786504;
  local_4c = (int *)0x70a3b4;
  FUN_0040d0a8(param_2,auStack_a + -10);
  local_4c = (int *)0x70a3c4;
  FUN_0042afa4(uVar5,s_packid_0070a6d4,unaff_ESI);
  local_4c = (int *)0x70a3d6;
  FUN_0042afa4(uVar5,s_appid_0070a6f0,&DAT_0070a6e4);
  local_4c = (int *)0x70a3e8;
  FUN_0042afa4(uVar5,s_actid_0070a710,&DAT_0070a700);
  uVar8 = 1;
  local_4c = (int *)0x70a3f7;
  FUN_0042afa4(uVar5,s_appext_0070a720);
  local_4c = (int *)0x70a405;
  (**(code **)(**(int **)(iVar7 + 0x30) + 8))(*(int **)(iVar7 + 0x30),uVar5);
  local_4c = (int *)0x70a40d;
  FUN_0061e39c(iVar7);
  local_4c = (int *)0x70a418;
  FUN_0061d6b4(iVar7,&local_1c);
  local_4c = (int *)0x70a423;
  FUN_00405b74(auStack_a + -0xe,local_1c);
  local_4c = (int *)0x70a42e;
  FUN_005e5b04(unaff_EDI,auStack_a + -6);
  local_4c = (int *)0x70a43e;
  (**(code **)(*unaff_EBX + 0x4c))(unaff_EBX,u_ecode_0070a72c,&local_20);
  local_4c = (int *)0x70a44b;
  FUN_00405cb0(local_20,&DAT_0070a73c);
  if ((bool)uVar8) {
    local_4c = (int *)0x70a45e;
    uVar5 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_item_0070a744);
    local_4c = (int *)0x70a468;
    FUN_005ecadc(uVar5,0,&local_24);
    local_4c = (int *)0x70a475;
    iVar6 = (**(code **)(*local_24 + 0x34))(local_24,&DAT_0070a754);
    if (iVar6 == 1000) {
      local_4c = (int *)0x70a489;
      uVar5 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_item_0070a744);
      local_4c = (int *)0x70a493;
      FUN_005ecadc(uVar5,0,&local_34);
      local_4c = (int *)0x70a4a3;
      (**(code **)(*local_34 + 0x4c))(local_34,&DAT_0070a754,&local_30);
      local_4c = (int *)0x70a4b3;
      FUN_00405c00(&local_2c,&DAT_0070a760,local_30);
      local_4c = (int *)0x70a4be;
      FUN_00405564(&local_28,local_2c);
      local_4c = (int *)0x70a4d0;
      FUN_006d28f8(PTR_DAT_006cc754,local_28,0xff);
      puVar2 = PTR_DAT_00786598;
      uVar1 = *(uint *)PTR_DAT_00786598;
      *(int *)PTR_DAT_00786598 = *(int *)PTR_DAT_00786598 + 1000;
      *(uint *)(puVar2 + 4) = *(int *)(puVar2 + 4) + (uint)(0xfffffc17 < uVar1);
    }
    else {
      local_4c = (int *)0x70a4f1;
      uVar5 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_item_0070a744);
      local_4c = (int *)0x70a4fb;
      FUN_005ecadc(uVar5,0,&local_44);
      local_4c = (int *)0x70a50b;
      (**(code **)(*local_44 + 0x4c))(local_44,&DAT_0070a754,&local_40);
      local_4c = (int *)0x70a51b;
      FUN_00405c00(&local_3c,&DAT_0070a77c,local_40);
      local_4c = (int *)0x70a526;
      FUN_00405564(&local_38,local_3c);
      local_4c = (int *)0x70a538;
      FUN_006d28f8(PTR_DAT_006cc754,local_38,0xff);
      local_4c = (int *)0x70a545;
      uVar5 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_item_0070a744);
      local_4c = (int *)0x70a54f;
      FUN_005ecadc(uVar5,0,&local_48);
      local_4c = (int *)0x70a55c;
      uVar5 = (**(code **)(*local_48 + 0x34))(local_48,&DAT_0070a754);
      local_4c = (int *)0x70a565;
      FUN_0070045c(param_1,uVar5);
      local_4c = (int *)0x70a56c;
      FUN_006f1008(param_1);
      local_4c = (int *)0x70a579;
      uVar5 = (**(code **)(*unaff_EBX + 0x5c))(unaff_EBX,u_item_0070a744);
      local_4c = (int *)0x70a583;
      FUN_005ecadc(uVar5,0,&local_4c);
      piVar3 = local_4c;
      iVar6 = *local_4c;
      local_4c = (int *)0x70a590;
      uVar5 = (**(code **)(iVar6 + 0x34))(piVar3,&DAT_0070a754);
      local_4c = (int *)0x70a59e;
      FUN_0075fcb8(*(undefined4 *)PTR_DAT_00786710,uVar5);
    }
  }
  puVar4 = local_40;
  *in_FS_OFFSET = local_48;
  local_40 = &LAB_0070a5bb;
  local_44 = (int *)0x70a5b3;
  FUN_0061d554(iVar7,local_48,puVar4);
  return;
}

