// rea decompile_all
// name: FUN_005acde4
// address: 0x5acde4
// body: available
// range: 0x5acde4-0x5acf20 inclusive
// range: 0x5acf4c-0x5acf62 inclusive
// range: 0x5acf8c-0x5ad222 inclusive
// range: 0x5ad24e-0x5ad265 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5ace0c (push 0x5ad2b3 followed by fs-segment stack chaining); handler 0x5ad2b3 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5ace2b (push 0x5ad283 followed by fs-segment stack chaining); handler 0x5ad283 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5ace6e (push 0x5ad266 followed by fs-segment stack chaining); handler 0x5ad266 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5aceff (push 0x5acf21 followed by fs-segment stack chaining); handler 0x5acf21 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5ad114 (push 0x5ad223 followed by fs-segment stack chaining); handler 0x5ad223 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005acde4(int param_1,int *param_2,undefined4 param_3,undefined4 param_4,undefined2 param_5)

{
  char cVar1;
  undefined1 *puVar2;
  int *piVar3;
  int *piVar4;
  undefined2 extraout_var;
  int iVar5;
  undefined2 extraout_var_00;
  undefined4 *in_FS_OFFSET;
  undefined1 **ppuVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uStack_64;
  undefined1 *puStack_60;
  undefined1 *local_5c;
  undefined1 *local_58;
  undefined1 *local_54;
  int *local_50;
  int *local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined1 *local_3c;
  undefined1 *local_38;
  undefined4 local_34;
  undefined1 *local_30;
  undefined1 *local_2c;
  undefined4 uStack_28;
  undefined1 *local_24;
  undefined1 *puStack_20;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  iVar5 = 0xb;
  do {
    local_c = 0;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  LOCK();
  UNLOCK();
  local_24 = &LAB_005ad2b3;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  local_2c = (undefined1 *)0x5ace1d;
  local_8 = param_2;
  piVar4 = (int *)FUN_005a3ee8(PTR_PTR_005ab094,1,0);
  local_30 = &LAB_005ad283;
  local_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_34;
  local_38 = (undefined1 *)0xff;
  local_3c = (undefined1 *)0x5ace46;
  local_2c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00406a34(&local_10,PTR_DAT_005952f4,1);
  piVar3 = local_8;
  local_38 = (undefined1 *)0x5ace58;
  (**(code **)(*local_8 + 0xe8))(local_8,0);
  local_38 = (undefined1 *)0x5ace63;
  (**(code **)(*piVar4 + 0x50))(piVar4,local_8);
  local_3c = &LAB_005ad266;
  local_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_40;
  local_44 = 0x5ace82;
  local_38 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(*piVar4 + 0x90))(piVar4,*(undefined4 *)(param_1 + 0x88));
  local_44 = 0x5ace93;
  (**(code **)(*piVar4 + 0x98))(piVar4,*(undefined1 *)(param_1 + 0x92));
  local_44 = 0x5acea5;
  (**(code **)(*piVar4 + 0x94))(piVar4,CONCAT22(extraout_var_00,*(undefined2 *)(param_1 + 0x90)));
  local_44 = 0x5aceb0;
  (**(code **)(*piVar4 + 0x9c))();
  local_44 = 0x5acebc;
  (**(code **)(*piVar3 + 0xe8))(piVar3,param_1);
  local_44 = 0x5acec6;
  FUN_005acb14(param_1,local_8);
  local_44 = CONCAT22(extraout_var,param_5);
  local_48 = 2;
  local_4c = &local_10;
  local_50 = &local_c;
  local_54 = (undefined1 *)0x5acee1;
  FUN_005ac34c(param_1,local_8,0);
  local_54 = (undefined1 *)0x0;
  local_58 = (undefined1 *)0x5acef4;
  (**(code **)(*local_8 + 0x84))(local_8,local_10,local_c);
  local_5c = &LAB_005acf21;
  puStack_60 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_60;
  uStack_64 = 0;
  iVar5 = *local_8;
  local_58 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(iVar5 + 0xb0))(local_8,&local_10,4);
  puVar2 = local_5c;
  *in_FS_OFFSET = uStack_64;
  switch(*(undefined1 *)(local_10 + 1)) {
  case 0:
    break;
  case 1:
    local_5c = (undefined1 *)0x5acf99;
    FUN_004077e0(PTR_PTR_00786ac4,&local_2c,puVar2);
    local_5c = (undefined1 *)0x5acfa8;
    FUN_00594e4c(PTR_PTR_005a734c,1,local_2c);
    local_5c = (undefined1 *)0x5acfad;
    FUN_00404c50();
    break;
  case 2:
    local_5c = (undefined1 *)0x5acfbf;
    FUN_004077e0(PTR_PTR_007865ac,&local_30,puVar2);
    local_5c = (undefined1 *)0x5acfce;
    FUN_00594e4c(PTR_PTR_005a73b8,1,local_30);
    local_5c = (undefined1 *)0x5acfd3;
    FUN_00404c50();
    break;
  case 3:
    local_5c = (undefined1 *)0x5acfe5;
    FUN_004077e0(PTR_PTR_00786744,&local_34,puVar2);
    local_5c = (undefined1 *)0x5acff4;
    FUN_00594e4c(PTR_PTR_005a7428,1,local_34);
    local_5c = (undefined1 *)0x5acff9;
    FUN_00404c50();
    break;
  case 4:
    local_5c = (undefined1 *)0x5ad00b;
    FUN_004077e0(PTR_PTR_00787194,&local_38,puVar2);
    local_5c = (undefined1 *)0x5ad01a;
    FUN_00594e4c(PTR_PTR_005a749c,1,local_38);
    local_5c = (undefined1 *)0x5ad01f;
    FUN_00404c50();
    break;
  case 5:
    local_5c = (undefined1 *)0x5ad031;
    FUN_004077e0(PTR_PTR_00786b1c,&local_3c,puVar2);
    local_5c = (undefined1 *)0x5ad040;
    FUN_00594e4c(PTR_PTR_005a7510,1,local_3c);
    local_5c = (undefined1 *)0x5ad045;
    FUN_00404c50();
    break;
  case 6:
    local_5c = (undefined1 *)0x5ad057;
    FUN_004077e0(PTR_PTR_00786c70,&local_40,puVar2);
    local_5c = (undefined1 *)0x5ad066;
    FUN_00594e4c(PTR_PTR_005a7588,1,local_40);
    local_5c = (undefined1 *)0x5ad06b;
    FUN_00404c50();
    break;
  case 7:
    local_5c = (undefined1 *)0x5ad07a;
    FUN_004077e0(PTR_PTR_007868d4,&local_44,puVar2);
    local_5c = (undefined1 *)0x5ad089;
    FUN_00594e4c(PTR_PTR_005a75f8,1,local_44);
    local_5c = (undefined1 *)0x5ad08e;
    FUN_00404c50();
    break;
  case 8:
    local_5c = (undefined1 *)0x5ad09d;
    FUN_004077e0(PTR_PTR_00787578,&local_48,puVar2);
    local_5c = (undefined1 *)0x5ad0ac;
    FUN_00594e4c(PTR_PTR_005a7664,1,local_48);
    local_5c = (undefined1 *)0x5ad0b1;
    FUN_00404c50();
    break;
  default:
    local_5c = (undefined1 *)0x5ad0c0;
    FUN_004077e0(PTR_PTR_00787104,&local_4c,puVar2);
    local_5c = (undefined1 *)0x5ad0cf;
    FUN_00594e4c(PTR_PTR_005a71ac,1,local_4c);
    local_5c = (undefined1 *)0x5ad0d4;
    FUN_00404c50();
  }
  cVar1 = *(char *)(local_10 + 3);
  if (cVar1 == '\x01') {
    local_c = 6;
  }
  else if (cVar1 == '\x03') {
    local_c = *(byte *)(local_10 + 4) + 2;
  }
  else if (cVar1 == '\x04') {
    local_c = 0x12;
  }
  puStack_60 = &LAB_005ad223;
  uStack_64 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_64;
  local_5c = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(*local_8 + 0xb0))(local_8,&local_10,local_c);
  piVar3 = local_8;
  if (cVar1 == '\x01') {
    uVar8 = 0;
    FUN_00599a34(local_10,0,&local_50,0);
    FUN_005a4e10(local_8[0x36],local_50,
                 CONCAT11(*(undefined1 *)(local_10 + 4),*(undefined1 *)(local_10 + 5)),uVar8);
  }
  else if (cVar1 == '\x03') {
    uVar8 = CONCAT31((int3)((uint)iVar5 >> 8),*(undefined1 *)((int)local_8 + 0x107));
    uVar7 = 0;
    ppuVar6 = &local_58;
    FUN_00599b78(local_10,0,local_c + -2,ppuVar6,0,0,&local_54,uVar8);
    FUN_005a3160(*(undefined4 *)PTR_DAT_007874fc,local_58,uVar8,ppuVar6);
    FUN_005a4e10(piVar3[0x36],local_54,
                 CONCAT11(*(undefined1 *)(local_10 + 4),*(undefined1 *)(local_10 + 5)),uVar7);
  }
  else if (cVar1 == '\x04') {
    FUN_00599aec(local_10,&local_24,0);
    uVar8 = 1;
    FUN_00597f04(&local_24,&local_5c);
    FUN_005a4e10(local_8[0x36],local_5c,
                 CONCAT11(*(undefined1 *)(local_10 + 0x10),*(undefined1 *)(local_10 + 0x11)),uVar8);
  }
  *in_FS_OFFSET = 0;
  *in_FS_OFFSET = local_5c;
  local_54 = &LAB_005ad26d;
  local_58 = (undefined1 *)0x5ad265;
  (**(code **)(*piVar4 + 0x50))(piVar4,0);
  return;
}

