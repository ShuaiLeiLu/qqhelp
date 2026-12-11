// rea decompile_all
// name: FUN_005c38b8
// address: 0x5c38b8
// body: available
// range: 0x5c38b8-0x5c3d40 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5c38d9 (push 0x5c3d41 followed by fs-segment stack chaining); handler 0x5c3d41 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005c38b8(undefined4 *param_1,undefined4 param_2)

{
  undefined4 *****pppppuVar1;
  undefined4 ***pppuVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  undefined4 unaff_EBX;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined4 *****local_2c;
  undefined4 *****local_28;
  undefined4 ****local_24;
  undefined4 ****local_20;
  undefined4 ***local_1c;
  undefined4 ***local_c;
  undefined4 ***local_8;
  
  local_1c = (undefined4 ***)((int)register0x00000010 + -4);
  iVar5 = 5;
  do {
    local_8 = (undefined4 ***)0x0;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  local_20 = (undefined4 ****)&LAB_005c3d41;
  local_24 = (undefined4 ****)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_28 = (undefined4 *****)0x5c38e6;
  FUN_00405330(param_1 + 3,param_2);
  local_28 = (undefined4 *****)0x5c38f0;
  FUN_005c3810(*param_1,param_1 + 3);
  local_28 = (undefined4 *****)0x5c38fb;
  FUN_00405374(&local_c,param_1[3]);
  local_28 = (undefined4 *****)0x5c3903;
  FUN_004052dc(param_1 + 6);
  local_28 = (undefined4 *****)0x5c390b;
  FUN_004052dc(param_1 + 2);
  local_28 = (undefined4 *****)0x5c3913;
  FUN_004052dc(param_1 + 5);
  local_28 = (undefined4 *****)0x5c391b;
  FUN_004052dc(param_1 + 1);
  local_28 = (undefined4 *****)0x5c3923;
  FUN_004052dc(param_1 + 4);
  local_28 = (undefined4 *****)0x5c392b;
  FUN_004052dc(param_1 + 7);
  local_28 = (undefined4 *****)0x5c3933;
  FUN_004052dc(param_1 + 8);
  local_28 = (undefined4 *****)0x5c393b;
  FUN_004052dc(param_1 + 9);
  local_28 = (undefined4 *****)0x5c3943;
  FUN_004052dc(param_1 + 10);
  *(undefined1 *)(param_1 + 0xb) = 0;
  local_28 = (undefined4 *****)0x5c3959;
  iVar5 = (**(code **)PTR_DAT_0078665c)(&DAT_005c3d58,local_c);
  if (iVar5 == 0) {
    local_28 = (undefined4 *****)0x5c396c;
    cVar3 = FUN_0059a360(local_c,&DAT_005c3d64);
    if (cVar3 != '\0') {
      iVar5 = 1;
    }
  }
  if (iVar5 < 1) {
    local_28 = (undefined4 *****)0x5c3c30;
    iVar5 = (**(code **)PTR_DAT_0078665c)(&DAT_005c3d70,local_c);
    if (iVar5 < 1) {
      local_28 = (undefined4 *****)0x5c3cb5;
      iVar5 = (**(code **)PTR_DAT_0078665c)(&DAT_005c3d7c,local_c);
      if (0 < iVar5) {
        local_28 = (undefined4 *****)(param_1 + 7);
        local_2c = (undefined4 *****)0x5c3ccf;
        FUN_004057fc(local_c,iVar5 + 1,0x7fffffff);
        local_28 = (undefined4 *****)&local_c;
        local_2c = (undefined4 *****)0x5c3ce3;
        FUN_004057fc(local_c,1,iVar5 + -1);
      }
    }
    else {
      local_28 = (undefined4 *****)(param_1 + 10);
      local_2c = (undefined4 *****)0x5c3c4a;
      FUN_004057fc(local_c,iVar5 + 1,0x7fffffff);
      local_28 = (undefined4 *****)&local_c;
      local_2c = (undefined4 *****)0x5c3c5e;
      FUN_004057fc(local_c,1,iVar5 + -1);
      local_28 = (undefined4 *****)0x5c3c70;
      iVar5 = (**(code **)PTR_DAT_0078665c)(&DAT_005c3d7c,param_1[10]);
      if (0 < iVar5) {
        local_28 = (undefined4 *****)0x5c3c81;
        FUN_00405330(param_1 + 7,param_1[10]);
        local_28 = (undefined4 *****)0x1;
        local_2c = &local_2c;
        FUN_00597884(param_1 + 7,&DAT_005c3d7c,1);
        local_28 = (undefined4 *****)0x5c3ca1;
        FUN_00405330(param_1 + 10,local_2c);
      }
    }
    local_28 = (undefined4 *****)0x5c3cf3;
    iVar5 = FUN_005b6390(&DAT_005c3d88,local_c,0xffffffff);
    if (0 < iVar5) {
      local_28 = (undefined4 *****)(param_1 + 5);
      local_2c = (undefined4 *****)0x5c3d0c;
      FUN_004057fc(local_c,1,iVar5);
      local_28 = (undefined4 *****)0x5c3d1b;
      FUN_0040583c(&local_c,1,iVar5);
    }
    goto LAB_005c3d1b;
  }
  if (*(char *)((int)local_c + iVar5 + -1) == ':') {
    local_28 = (undefined4 *****)(param_1 + 2);
    local_2c = (undefined4 *****)0x5c399b;
    FUN_004057fc(local_c,1,iVar5 + -1);
    local_28 = (undefined4 *****)0x5c39ab;
    FUN_0040583c(&local_c,1,iVar5 + 2);
  }
  else {
    local_28 = (undefined4 *****)0x5c39bd;
    FUN_0040583c(&local_c,1,iVar5 + 1);
  }
  local_28 = (undefined4 *****)0x5c39cf;
  iVar5 = (**(code **)PTR_DAT_0078665c)(&DAT_005c3d70,local_c);
  if (iVar5 < 1) {
    local_28 = (undefined4 *****)0x5c3a54;
    iVar5 = (**(code **)PTR_DAT_0078665c)(&DAT_005c3d7c,local_c);
    if (0 < iVar5) {
      local_28 = (undefined4 *****)(param_1 + 7);
      local_2c = (undefined4 *****)0x5c3a6e;
      FUN_004057fc(local_c,iVar5 + 1,0x7fffffff);
      local_28 = (undefined4 *****)&local_c;
      local_2c = (undefined4 *****)0x5c3a82;
      FUN_004057fc(local_c,1,iVar5 + -1);
    }
  }
  else {
    local_28 = (undefined4 *****)(param_1 + 10);
    local_2c = (undefined4 *****)0x5c39e9;
    FUN_004057fc(local_c,iVar5 + 1,0x7fffffff);
    local_28 = (undefined4 *****)&local_c;
    local_2c = (undefined4 *****)0x5c39fd;
    FUN_004057fc(local_c,1,iVar5 + -1);
    local_28 = (undefined4 *****)0x5c3a0f;
    iVar5 = (**(code **)PTR_DAT_0078665c)(&DAT_005c3d7c,param_1[10]);
    if (0 < iVar5) {
      local_28 = (undefined4 *****)0x5c3a20;
      FUN_00405330(param_1 + 7,param_1[10]);
      local_28 = (undefined4 *****)0x1;
      local_2c = (undefined4 *****)((int)register0x00000010 + -0x10);
      FUN_00597884(param_1 + 7,&DAT_005c3d7c,1);
      local_28 = (undefined4 *****)0x5c3a40;
      FUN_00405330(param_1 + 10,unaff_EBX);
    }
  }
  local_28 = (undefined4 *****)0x1;
  local_2c = (undefined4 *****)&local_8;
  FUN_00597884(&local_c,&DAT_005c3d88,1);
  local_28 = (undefined4 *****)0x5c3aa7;
  iVar5 = FUN_005b6390(&DAT_005c3d94,local_8,0xffffffff);
  if (0 < iVar5) {
    local_28 = (undefined4 *****)(param_1 + 9);
    local_2c = (undefined4 *****)0x5c3ac1;
    FUN_004057fc(local_8,1,iVar5 + -1);
    local_28 = (undefined4 *****)0x5c3ad0;
    FUN_0040583c(&local_8,1,iVar5);
    local_28 = (undefined4 *****)0x1;
    local_2c = (undefined4 *****)((int)register0x00000010 + -0x14);
    FUN_00597884(param_1 + 9,&DAT_005c3da0,1);
    local_28 = (undefined4 *****)0x5c3af0;
    FUN_00405330(param_1 + 8,unaff_ESI);
    local_28 = (undefined4 *****)0x5c3af8;
    iVar5 = FUN_0040559c(param_1[8]);
    if (iVar5 == 0) {
      local_28 = (undefined4 *****)0x5c3b04;
      FUN_004052dc(param_1 + 9);
    }
  }
  local_28 = (undefined4 *****)0x5c3b16;
  iVar5 = (**(code **)PTR_DAT_0078665c)(&DAT_005c3dac,local_8);
  if (iVar5 < 1) {
LAB_005c3b94:
    local_28 = (undefined4 *****)0x1;
    local_2c = &local_24;
    FUN_00597884(&local_8,&DAT_005c3da0,1);
    local_28 = (undefined4 *****)0x5c3bb4;
    FUN_00405330(param_1 + 6,local_24);
  }
  else {
    local_28 = (undefined4 *****)0x5c3b2c;
    iVar5 = (**(code **)PTR_DAT_0078665c)(&DAT_005c3db8,local_8);
    local_28 = (undefined4 *****)0x5c3b40;
    iVar4 = (**(code **)PTR_DAT_0078665c)(&DAT_005c3dac,local_8);
    if (iVar5 <= iVar4) goto LAB_005c3b94;
    local_28 = (undefined4 *****)0x1;
    local_2c = (undefined4 *****)((int)register0x00000010 + -0x18);
    FUN_00597884(&local_8,&DAT_005c3db8,1);
    local_28 = (undefined4 *****)0x5c3b64;
    FUN_00405330(param_1 + 6,unaff_EDI);
    local_28 = (undefined4 *****)0x1;
    local_2c = (undefined4 *****)&local_1c;
    FUN_00597884(param_1 + 6,&DAT_005c3dac,1);
    local_28 = (undefined4 *****)0x1;
    local_2c = &local_20;
    FUN_00597884(&local_8,&DAT_005c3da0,1);
    *(undefined1 *)(param_1 + 0xb) = 1;
  }
  local_28 = (undefined4 *****)0x5c3bbf;
  FUN_00405330(param_1 + 4,local_8);
  local_28 = (undefined4 *****)0x5c3bcf;
  iVar5 = FUN_005b6390(&DAT_005c3d88,local_c,0xffffffff);
  if (iVar5 < 1) {
    local_28 = (undefined4 *****)0x5c3c19;
    FUN_00405330(param_1 + 5,&DAT_005c3d88);
  }
  else {
    local_28 = &local_28;
    local_2c = (undefined4 *****)0x5c3be8;
    FUN_004057fc(local_c,1,iVar5);
    pppppuVar1 = local_28;
    local_28 = (undefined4 *****)0x5c3bf8;
    FUN_004055e8(param_1 + 5,&DAT_005c3d88,pppppuVar1);
    local_28 = (undefined4 *****)0x5c3c07;
    FUN_0040583c(&local_c,1,iVar5);
  }
LAB_005c3d1b:
  local_28 = (undefined4 *****)0x5c3d26;
  FUN_00405330(param_1 + 1,local_c);
  pppuVar2 = local_1c;
  *in_FS_OFFSET = local_24;
  local_1c = (undefined4 ***)&LAB_005c3d48;
  local_20 = (undefined4 ****)0x5c3d40;
  FUN_00405300(&local_2c,10,pppuVar2);
  return;
}

