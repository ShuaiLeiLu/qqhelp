// rea decompile_all
// name: FUN_005e28f4
// address: 0x5e28f4
// body: available
// range: 0x5e28f4-0x5e2d73 inclusive
// range: 0x5e2e16-0x5e2e1f inclusive
// range: 0x5e2e2f-0x5e2e44 inclusive
// range: 0x5e2e4c-0x5e2eb0 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e291b (push 0x5e2eb1 followed by fs-segment stack chaining); handler 0x5e2eb1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e2bb3 (push 0x5e2e45 followed by fs-segment stack chaining); handler 0x5e2e45 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e2c5e (push 0x5e2e20 followed by fs-segment stack chaining); handler 0x5e2e20 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005e28f4(int *param_1,int param_2,undefined4 param_3)

{
  byte bVar1;
  undefined1 *puVar2;
  undefined1 uVar3;
  char cVar4;
  byte bVar5;
  int iVar6;
  uint uVar7;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_5c;
  undefined1 *puStack_58;
  undefined1 *puStack_54;
  undefined4 uStack_50;
  undefined1 *puStack_4c;
  undefined1 *puStack_48;
  undefined4 uStack_44;
  undefined *puStack_40;
  undefined1 *puStack_3c;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  local_20 = 0;
  puStack_34 = &LAB_005e2eb1;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  puVar2 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = param_2;
  local_8 = param_1;
  if (param_1[0x24] != 0) {
    puStack_3c = (undefined1 *)0x5e2936;
    FUN_005a5cbc(*(undefined4 *)(param_1[0x24] + 0x98));
    puVar2 = puStack_30;
  }
  puStack_30 = puVar2;
  puStack_3c = *(undefined1 **)(local_8[0x4f] + 0x18);
  puStack_40 = &DAT_005e2ec8;
  uStack_44 = *(undefined4 *)(local_8[0x4f] + 0x10);
  puStack_48 = (undefined1 *)0x5e2957;
  FUN_0040565c(&local_14,3);
  cVar4 = *(char *)(local_c + 0xd8);
  puStack_48 = (undefined1 *)0x5e2968;
  uVar3 = FUN_005e0e74(local_8);
  *(undefined1 *)(local_c + 0xd8) = uVar3;
  if (cVar4 == *(char *)(local_c + 0xd8)) {
    if (*(char *)(local_c + 0xd8) == '\x03') {
      puStack_48 = (undefined1 *)0x5e29af;
      cVar4 = FUN_0059a348(*(undefined4 *)(local_c + 0xdc),local_14);
      if (cVar4 == '\0') {
        puStack_48 = (undefined1 *)0x5e29bb;
        cVar4 = (**(code **)(*local_8 + 100))();
        if (cVar4 != '\0') {
          puStack_48 = (undefined1 *)0x5e29c7;
          FUN_005afdf8(local_8);
        }
      }
    }
  }
  else {
    puStack_48 = (undefined1 *)0x5e2984;
    cVar4 = (**(code **)(*local_8 + 100))();
    if (cVar4 != '\0') {
      puStack_48 = (undefined1 *)0x5e2990;
      FUN_005afdf8(local_8);
    }
  }
  puStack_48 = (undefined1 *)0x5e29d7;
  FUN_00405330(local_c + 0xdc,local_14);
  bVar5 = 0;
  bVar1 = *(byte *)(local_c + 0xd8);
  if (bVar1 < 2) {
    if ((char)local_8[0x4b] == '\0') {
      puStack_48 = (undefined1 *)0x5e2a0c;
      iVar6 = FUN_0040559c(*(undefined4 *)(local_c + 0x14));
      if (iVar6 == 0) {
        puStack_48 = (undefined1 *)0x5e2a24;
        FUN_00405330(local_c + 0x14,s_keep_alive_005e2ed4);
      }
    }
  }
  else if (bVar1 == 2) {
    puStack_48 = (undefined1 *)0x5e2a46;
    FUN_005c3dbc(local_8[0x4f],&local_18);
    puStack_48 = (undefined1 *)0x5e2a56;
    FUN_00405330(local_c + 0xcc,local_18);
    if ((char)local_8[0x4b] == '\0') {
      puStack_48 = (undefined1 *)0x5e2a6d;
      iVar6 = FUN_0040559c(*(undefined4 *)(local_c + 0x14));
      if (iVar6 == 0) {
        puStack_48 = (undefined1 *)0x5e2a83;
        FUN_00405330(local_c + 0xb4,s_keep_alive_005e2ed4);
      }
    }
    if ((*(byte *)((int)local_8 + 0x139) & 8) != 0) {
      puStack_48 = (undefined1 *)0x5e2a97;
      bVar5 = (**(code **)(*local_8 + 100))();
      bVar5 = bVar5 ^ 1;
    }
  }
  else if (bVar1 == 3) {
    puStack_48 = (undefined1 *)0x5e2a2e;
    bVar5 = (**(code **)(*local_8 + 100))();
    bVar5 = bVar5 ^ 1;
  }
  if ((int *)local_8[0x45] != (int *)0x0) {
    puStack_48 = (undefined1 *)0x5e2ab4;
    cVar4 = (**(code **)(*(int *)local_8[0x45] + 0x34))();
    if (cVar4 != '\0') {
      puStack_48 = (undefined1 *)0x5e2ad4;
      iVar6 = (**(code **)PTR_DAT_0078665c)(s_deflate_005e2ee8,*(undefined4 *)(local_c + 0x90));
      if (iVar6 == 0) {
        if (*(int *)(local_c + 0x90) == 0) {
          puStack_48 = (undefined1 *)0x5e2b0a;
          FUN_00405330(local_c + 0x90,s_deflate_005e2ee8);
        }
        else {
          puStack_48 = (undefined1 *)0x5e2af6;
          FUN_004055a4(local_c + 0x90,s___deflate_005e2ef8);
        }
      }
      puStack_48 = (undefined1 *)0x5e2b22;
      iVar6 = (**(code **)PTR_DAT_0078665c)(&DAT_005e2f0c,*(undefined4 *)(local_c + 0x90));
      if (iVar6 == 0) {
        if (*(int *)(local_c + 0x90) == 0) {
          puStack_48 = (undefined1 *)0x5e2b58;
          FUN_00405330(local_c + 0x90,&DAT_005e2f0c);
        }
        else {
          puStack_48 = (undefined1 *)0x5e2b44;
          FUN_004055a4(local_c + 0x90,s___gzip_005e2f1c);
        }
      }
    }
  }
  if (*(int *)(local_c + 0x90) != 0) {
    puStack_48 = (undefined1 *)0x5e2b7c;
    iVar6 = (**(code **)PTR_DAT_0078665c)(s_identity_005e2f2c,*(undefined4 *)(local_c + 0x90));
    if (iVar6 == 0) {
      puStack_48 = (undefined1 *)0x5e2b92;
      FUN_004055a4(local_c + 0x90,s___identity_005e2f40);
    }
  }
  if (bVar5 == 0) {
    puStack_48 = (undefined1 *)0x5e2e59;
    FUN_005e26a0(local_8,local_c,param_3);
    puStack_48 = (undefined1 *)0x5e2e70;
    FUN_005e3d00(local_8[0x50],local_8[0x4f]);
    if (*(int *)(local_c + 0xd4) != 0) {
      puStack_48 = (undefined1 *)0x0;
      puStack_4c = (undefined1 *)0x0;
      uStack_50 = 0x5e2e96;
      (**(code **)(*(int *)local_8[0x24] + 0xa0))((int *)local_8[0x24],*(int *)(local_c + 0xd4),0);
    }
    puVar2 = puStack_3c;
    *in_FS_OFFSET = uStack_44;
    puStack_3c = &LAB_005e2eb8;
    puStack_40 = (undefined *)0x5e2eb0;
    FUN_00405300(&local_20,4,puVar2);
    return;
  }
  puStack_48 = (undefined1 *)0x5e2ba5;
  local_10 = (**(code **)(*local_8 + 0xa8))();
  puStack_4c = &LAB_005e2e45;
  uStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50;
  puStack_54 = (undefined1 *)0x5e2bcf;
  puStack_48 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00405330(*(int *)(local_10 + 8) + 0xa8,*(undefined4 *)(local_c + 0xa8));
  puStack_54 = (undefined1 *)0x5e2be8;
  FUN_00405330(*(int *)(local_10 + 8) + 0xb0,*(undefined4 *)(local_c + 0xb0));
  puStack_54 = (undefined1 *)0x5e2bfb;
  FUN_00405330(*(int *)(local_10 + 8) + 0x78,s_no_cache_005e2f54);
  puStack_54 = (undefined1 *)0x5e2c14;
  FUN_00405330(*(int *)(local_10 + 8) + 0xcc,*(undefined4 *)(local_c + 0xdc));
  puStack_54 = (undefined1 *)0x5e2c29;
  FUN_00405330(*(int *)(local_10 + 8) + 0xd0,s_CONNECT_005e2f68);
  puStack_54 = (undefined1 *)0x5e2c3e;
  FUN_00405330(*(int *)(local_10 + 8) + 0xb4,s_keep_alive_005e2ed4);
  *(undefined1 *)(*(int *)(local_10 + 8) + 0xd8) = *(undefined1 *)(local_c + 0xd8);
  puStack_58 = &LAB_005e2e20;
  uStack_5c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_5c;
  puStack_54 = (undefined1 *)((int)register0x00000010 + -4);
  while( true ) {
    FUN_005e26a0(local_8,*(undefined4 *)(local_10 + 8),*(undefined4 *)(local_10 + 0xc));
    FUN_005e3d00(local_10,0);
    FUN_005e47e0(local_8,&local_1c);
    FUN_005e3b70(*(undefined4 *)(local_10 + 0xc),local_1c);
    iVar6 = FUN_0040559c(*(undefined4 *)(*(int *)(local_10 + 0xc) + 0xb0));
    if (iVar6 == 0) {
      FUN_005e3b70(*(undefined4 *)(local_10 + 0xc),s_HTTP_1_0_200_OK_005e2f78);
      FUN_00405330(*(int *)(local_10 + 0xc) + 0x14,s_close_005e2f90);
    }
    else {
      FUN_005e3f28(local_10,local_8[0x48]);
      FUN_005e2fa0(local_8,*(undefined4 *)(local_10 + 8),*(undefined4 *)(local_10 + 0xc));
    }
    iVar6 = FUN_005e3a90(*(undefined4 *)(local_10 + 0xc));
    if (iVar6 / 100 == 2) break;
    uVar7 = FUN_005e4368(local_10,&local_1c,0xffffffff);
    switch(uVar7 & 0x7f) {
    case 0:
      local_8[0x42] = 0;
      local_8[0x43] = 0;
      break;
    case 1:
LAB_005e2e16:
      puVar2 = puStack_48;
      *in_FS_OFFSET = uStack_5c;
      *in_FS_OFFSET = uStack_50;
      puStack_48 = (undefined1 *)0x5e2e59;
      puStack_4c = (undefined1 *)0x5e2e44;
      FUN_00414340(&local_10,uStack_50,puVar2);
      return;
    case 2:
      FUN_004077e0(PTR_PTR_007875f0,&local_20);
      FUN_00594e4c(PTR_PTR_00594a40,1,local_20);
      FUN_00404c50();
      break;
    case 3:
      FUN_005e1d20(local_8,*(undefined4 *)(local_10 + 8),*(undefined4 *)(local_10 + 0xc));
      local_8[0x42] = 0;
      local_8[0x43] = 0;
      break;
    case 4:
      FUN_00405330(*(int *)(local_10 + 8) + 0xcc,*(undefined4 *)(local_c + 0xdc));
    }
  }
  if ((*(char *)(local_c + 0xd8) == '\x03') &&
     (cVar4 = FUN_00404544(local_8[0x24],PTR_PTR_005c878c), cVar4 != '\0')) {
    (**(code **)(*(int *)local_8[0x24] + 0xf4))((int *)local_8[0x24],0);
  }
  goto LAB_005e2e16;
}

