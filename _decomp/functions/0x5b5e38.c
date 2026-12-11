// rea decompile_all
// name: FUN_005b5e38
// address: 0x5b5e38
// body: available
// range: 0x5b5e38-0x5b6270 inclusive
// range: 0x5b6287-0x5b62b6 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5b5e5e (push 0x5b62b7 followed by fs-segment stack chaining); handler 0x5b62b7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5b5e9b (push 0x5b6271 followed by fs-segment stack chaining); handler 0x5b6271 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_005b5e38(undefined4 *param_1)

{
  bool bVar1;
  undefined4 *****pppppuVar2;
  undefined1 *puVar3;
  char cVar4;
  short sVar5;
  undefined2 uVar6;
  ushort uVar7;
  undefined2 uVar8;
  int iVar9;
  ushort extraout_var;
  int iVar10;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  undefined2 extraout_var_02;
  undefined2 extraout_var_03;
  undefined2 extraout_var_04;
  undefined2 extraout_var_05;
  undefined4 unaff_EBX;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  float10 in_ST1;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 ***local_5c;
  undefined4 ***local_58;
  undefined4 ***local_54;
  undefined4 ***local_50;
  undefined4 ***local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 ***local_40;
  undefined4 local_3c;
  undefined4 *****local_38;
  undefined4 *****local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 ****local_28;
  undefined4 ***local_24;
  double *local_20;
  undefined4 uStack_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  uStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  iVar10 = 0xc;
  do {
    iVar10 = iVar10 + -1;
  } while (iVar10 != 0);
  local_20 = (double *)&LAB_005b62b7;
  local_24 = (undefined4 ***)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  _LAB_005b62b7 = 0;
  uRam005b62bb = 0;
  local_28 = (undefined4 ****)0x5b5e77;
  local_8 = param_1;
  FUN_0040ca88(*param_1,&local_30);
  local_28 = (undefined4 ****)0x5b5e81;
  FUN_00405330(param_1,local_30);
  local_28 = (undefined4 ****)0x5b5e88;
  iVar10 = FUN_0040559c(*param_1);
  if (iVar10 == 0) goto LAB_005b6287;
  local_2c = &LAB_005b6271;
  local_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_30;
  local_38 = (undefined4 *****)0x5b5ea4;
  local_34 = (undefined4 *****)((int)register0x00000010 + -4);
  local_28 = (undefined4 ****)((int)register0x00000010 + -4);
  cVar4 = FUN_005b5ac8();
  if (cVar4 != '\0') {
    *in_FS_OFFSET = local_30;
    goto LAB_005b6287;
  }
  local_34 = &local_34;
  local_38 = (undefined4 *****)0x5b5ecd;
  FUN_004057fc(*param_1,1,3);
  pppppuVar2 = local_34;
  local_34 = (undefined4 *****)0x5b5ed5;
  cVar4 = FUN_005b6444(pppppuVar2);
  if (cVar4 != '\0') {
    local_34 = (undefined4 *****)0x5b5ee7;
    cVar4 = FUN_0059a4b8(*param_1,4,0x2c);
    if (cVar4 != '\0') {
      local_34 = (undefined4 *****)0x5b5ef9;
      cVar4 = FUN_0059a4b8(*param_1,5,0x20);
      if (cVar4 == '\0') {
        local_34 = (undefined4 *****)0x5b5f0e;
        FUN_00405884(&DAT_005b62d0,param_1,5);
      }
    }
    local_34 = (undefined4 *****)0x1;
    local_38 = &local_38;
    local_3c = 0x5b5f22;
    FUN_00597884(param_1,&DAT_005b62d0,1);
    local_34 = (undefined4 *****)0x5b5f2c;
    FUN_0040cb28(*param_1,&local_3c);
    local_34 = (undefined4 *****)0x5b5f36;
    FUN_00405330(param_1,local_3c);
  }
  local_34 = (undefined4 *****)0x5b5f47;
  iVar10 = (**(code **)PTR_DAT_0078665c)(&DAT_005b62dc,*param_1);
  if (iVar10 < 2) {
LAB_005b5f72:
    local_34 = (undefined4 *****)0x5b5f7f;
    FUN_00405374(&local_c,&DAT_005b62d0);
  }
  else {
    local_34 = (undefined4 *****)0x5b5f5f;
    iVar9 = (**(code **)PTR_DAT_0078665c)(&DAT_005b62d0,*param_1);
    if (iVar9 <= iVar10) goto LAB_005b5f72;
    local_34 = (undefined4 *****)0x5b5f70;
    FUN_00405374(&local_c,&DAT_005b62dc);
  }
  local_34 = (undefined4 *****)0x1;
  local_38 = (undefined4 *****)&local_40;
  local_3c = 0x5b5f91;
  FUN_00597884(param_1,local_c,0);
  local_34 = (undefined4 *****)0x5b5f99;
  cVar4 = FUN_005b6a5c(local_40);
  if (cVar4 == '\0') {
    local_38 = (undefined4 *****)0x5b5fb3;
    local_34 = (undefined4 *****)((int)register0x00000010 + -4);
    FUN_005b59b8();
    local_38 = (undefined4 *****)0x5b5fba;
    local_34 = (undefined4 *****)((int)register0x00000010 + -4);
    FUN_005b5a40();
  }
  else {
    local_38 = (undefined4 *****)0x5b5fa3;
    local_34 = (undefined4 *****)((int)register0x00000010 + -4);
    FUN_005b5a40();
    local_38 = (undefined4 *****)0x5b5faa;
    local_34 = (undefined4 *****)((int)register0x00000010 + -4);
    FUN_005b59b8();
  }
  local_34 = (undefined4 *****)0x1;
  local_38 = (undefined4 *****)&local_24;
  local_3c = 0x5b5fcf;
  FUN_00597884(param_1,&DAT_005b62d0,1);
  local_34 = (undefined4 *****)0x5b5fdc;
  sVar5 = FUN_005995a4(local_24,0xffff);
  uStack_1c = (undefined1 *)CONCAT22(sVar5,(undefined2)uStack_1c);
  if (sVar5 == -1) {
    local_34 = (undefined4 *****)0x5b5ff3;
    FUN_00405374(&local_28,local_24);
    local_34 = (undefined4 *****)0x1;
    local_38 = (undefined4 *****)&local_24;
    local_3c = 0x5b6007;
    FUN_00597884(param_1,&DAT_005b62d0,1);
    local_34 = (undefined4 *****)local_28;
    local_38 = (undefined4 *****)&DAT_005b62d0;
    local_3c = *param_1;
    local_40 = (undefined4 ***)0x5b601e;
    FUN_0040565c(&local_48,3);
    local_34 = (undefined4 *****)0x5b6029;
    FUN_0040cb5c(local_48,&local_44);
    local_34 = (undefined4 *****)0x5b6033;
    FUN_00405330(param_1,local_44);
    local_34 = (undefined4 *****)0x5b603b;
    uVar6 = FUN_00599554(local_24);
    uStack_1c = (undefined1 *)CONCAT22(uVar6,(undefined2)uStack_1c);
  }
  local_34 = (undefined4 *****)0x5b6047;
  iVar10 = FUN_0040559c(local_24);
  if (iVar10 == 2) {
    uVar6 = extraout_var_00;
    uVar8 = extraout_var_03;
    if (uStack_1c._2_2_ < 0x32) {
      uStack_1c = (undefined1 *)CONCAT22(uStack_1c._2_2_ + 2000,(undefined2)uStack_1c);
    }
    else if ((0x31 < uStack_1c._2_2_) && (uStack_1c._2_2_ < 100)) {
      uStack_1c = (undefined1 *)CONCAT22(uStack_1c._2_2_ + 0x76c,(undefined2)uStack_1c);
    }
  }
  else {
    local_34 = (undefined4 *****)0x5b6079;
    iVar10 = FUN_0040559c(local_24);
    uVar6 = extraout_var_01;
    uVar8 = extraout_var_04;
    if (iVar10 == 3) {
      uStack_1c = (undefined1 *)CONCAT22(uStack_1c._2_2_ + 0x76c,(undefined2)uStack_1c);
    }
  }
  local_34 = (undefined4 *****)0x5b6095;
  FUN_0040fd98((uint)uStack_1c >> 0x10,CONCAT22(uVar8,(short)unaff_EBX),
               CONCAT22(uVar6,(short)((uint)unaff_EBX >> 0x10)));
  *local_20 = (double)in_ST0;
  local_34 = (undefined4 *****)0x5b60ac;
  iVar10 = (**(code **)PTR_DAT_0078665c)(&DAT_005b62e8,*param_1);
  if (iVar10 < 1) {
    local_34 = (undefined4 *****)0x5b60e7;
    iVar10 = (**(code **)PTR_DAT_0078665c)(&DAT_005b62f4,*param_1);
    if (iVar10 < 1) {
      bVar1 = false;
      local_2c = (undefined1 *)((uint)local_2c & 0xffffff);
    }
    else {
      bVar1 = false;
      local_2c = (undefined1 *)CONCAT13(1,(undefined3)local_2c);
      local_34 = (undefined4 *****)0x1;
      local_38 = (undefined4 *****)&local_50;
      local_3c = 0x5b6105;
      FUN_00597884(param_1,&DAT_005b62f4,1);
      local_34 = (undefined4 *****)0x5b610f;
      FUN_00405330(param_1,local_50);
    }
  }
  else {
    bVar1 = true;
    local_2c = (undefined1 *)((uint)local_2c & 0xffffff);
    local_34 = (undefined4 *****)0x1;
    local_38 = (undefined4 *****)&local_4c;
    local_3c = 0x5b60ca;
    FUN_00597884(param_1,&DAT_005b62e8,1);
    local_34 = (undefined4 *****)0x5b60d4;
    FUN_00405330(param_1,local_4c);
  }
  local_34 = (undefined4 *****)0x5b6128;
  iVar10 = (**(code **)PTR_DAT_0078665c)(&DAT_005b6300,*param_1);
  if (iVar10 < 1) {
LAB_005b6152:
    local_34 = (undefined4 *****)0x5b615f;
    FUN_00405374(&local_c,&LAB_005b630c);
  }
  else {
    local_34 = (undefined4 *****)0x5b613f;
    iVar9 = (**(code **)PTR_DAT_0078665c)(&DAT_005b62d0,*param_1);
    if (iVar9 <= iVar10) goto LAB_005b6152;
    local_34 = (undefined4 *****)0x5b6150;
    FUN_00405374(&local_c,&DAT_005b6300);
  }
  local_34 = (undefined4 *****)0x5b616e;
  iVar10 = (**(code **)PTR_DAT_0078665c)(local_c,*param_1);
  if (0 < iVar10) {
    local_34 = (undefined4 *****)0x1;
    local_38 = &local_28;
    local_3c = 0x5b618c;
    FUN_00597884(param_1,&DAT_005b62d0,1);
    local_34 = (undefined4 *****)0x1;
    local_38 = (undefined4 *****)&local_54;
    local_3c = 0x5b619f;
    FUN_00597884(&local_28,local_c,1);
    local_34 = (undefined4 *****)0x5b61a9;
    uVar7 = FUN_005995a4(local_54,0);
    local_34 = (undefined4 *****)0x1;
    local_38 = (undefined4 *****)&local_58;
    local_3c = 0x5b61c0;
    FUN_00597884(&local_28,local_c,1);
    local_34 = (undefined4 *****)0x5b61ca;
    uVar6 = FUN_005995a4(local_58,0);
    local_34 = (undefined4 *****)0x1;
    local_38 = (undefined4 *****)&local_5c;
    local_3c = 0x5b61e3;
    FUN_00597884(&local_28,&DAT_005b62d0,1);
    local_34 = (undefined4 *****)0x5b61ed;
    uVar8 = FUN_005995a4(local_5c,0);
    local_34 = (undefined4 *****)0x5b6201;
    FUN_0040cb28(*param_1,&local_60);
    local_34 = (undefined4 *****)0x5b620b;
    FUN_00405330(param_1,local_60);
    if (bVar1) {
      if (uVar7 == 0xc) {
        uVar7 = 0;
      }
    }
    else if ((local_2c._3_1_ != '\0') && (uVar7 < 0xc)) {
      uVar7 = uVar7 + 0xc;
    }
    local_34 = (undefined4 *****)((uint)extraout_var << 0x10);
    local_38 = (undefined4 *****)0x5b6246;
    FUN_0040fbf0(CONCAT22(extraout_var,uVar7),CONCAT22(extraout_var_05,uVar6),
                 CONCAT22(extraout_var_02,uVar8));
    *local_20 = (double)(in_ST1 + (float10)*local_20);
  }
  local_34 = (undefined4 *****)0x5b625b;
  FUN_0040cb28(*param_1,&local_64);
  local_34 = (undefined4 *****)0x5b6265;
  FUN_00405330(param_1,local_64);
  *in_FS_OFFSET = local_30;
LAB_005b6287:
  puVar3 = uStack_1c;
  *in_FS_OFFSET = local_24;
  uStack_1c = &LAB_005b62be;
  local_20 = (double *)0x5b62a1;
  FUN_00405300(&local_64,0xe,puVar3);
  local_20 = (double *)0x5b62ae;
  FUN_00405300(&local_28,2);
  local_20 = (double *)0x5b62b6;
  FUN_004052dc(&local_c);
  return;
}

