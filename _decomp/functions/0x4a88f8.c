// rea decompile_all
// name: FUN_004a88f8
// address: 0x4a88f8
// body: available
// range: 0x4a88f8-0x4a8cc7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4a89a0 (push 0x4a8cc8 followed by fs-segment stack chaining); handler 0x4a8cc8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a88f8(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,undefined4 param_7,undefined4 param_8)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar5;
  undefined4 uStack_7c;
  undefined1 *puStack_78;
  undefined1 *puStack_74;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined1 local_4c [8];
  undefined1 local_44 [8];
  undefined1 local_3c [8];
  undefined1 local_34 [8];
  undefined1 local_2c [8];
  undefined1 local_24 [8];
  undefined1 local_1c [8];
  undefined1 local_14 [8];
  undefined4 local_c;
  undefined4 local_8;
  
  local_64 = 0;
  local_60 = 0;
  local_5c = 0;
  local_50 = 0;
  local_54 = 0;
  local_58 = 0;
  puStack_74 = (undefined1 *)0x4a8925;
  local_c = param_3;
  local_8 = param_1;
  FUN_0040578c(param_1);
  puStack_74 = (undefined1 *)0x4a8933;
  FUN_00405e38(local_14,PTR_LAB_004a5d10);
  puStack_74 = (undefined1 *)0x4a8941;
  FUN_00405e38(local_1c,PTR_LAB_004a5d10);
  puStack_74 = (undefined1 *)0x4a894f;
  FUN_00405e38(local_24,PTR_LAB_004a5d10);
  puStack_74 = (undefined1 *)0x4a895d;
  FUN_00405e38(local_2c,PTR_LAB_004a5d10);
  puStack_74 = (undefined1 *)0x4a896b;
  FUN_00405e38(local_34,PTR_LAB_004a5d10);
  puStack_74 = (undefined1 *)0x4a8979;
  FUN_00405e38(local_3c,PTR_LAB_004a5d10);
  puStack_74 = (undefined1 *)0x4a8987;
  FUN_00405e38(local_44,PTR_LAB_004a5d10);
  puStack_74 = (undefined1 *)0x4a8995;
  FUN_00405e38(local_4c,PTR_LAB_004a5d10);
  uVar5 = 1;
  puStack_78 = &LAB_004a8cc8;
  uStack_7c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_7c;
  puStack_74 = local_14 + 0x10;
  FUN_004a7438(&DAT_004a8ce0,local_4c);
  FUN_004a7354(local_c,&local_50);
  iVar2 = FUN_0040559c(local_50);
  FUN_004a61fc(local_8,&local_50);
  while( true ) {
    FUN_004057fc(local_50,1,1,&local_5c);
    FUN_004056e8(local_5c,&DAT_004a8ce0);
    if (!(bool)uVar5) break;
    FUN_0040583c(&local_50,1,1);
  }
  while (iVar3 = FUN_0040559c(local_50), iVar3 % iVar2 != 0) {
    FUN_004055e8(&local_50,&DAT_004a8ce0,local_50);
  }
  if (*(int *)(param_2 + 4) == 0) {
    FUN_004a869c(param_5,param_6,local_24);
    FUN_004a6f5c(param_5,local_24,local_44);
    FUN_004a671c(local_24);
    FUN_004a869c(param_6,param_5,local_24);
    FUN_004a6f5c(param_6,local_24,local_3c);
    FUN_004a671c(local_24);
  }
  iVar3 = FUN_0040559c(local_50);
  iVar4 = iVar3 / iVar2;
  FUN_004052dc(&local_54,iVar3 % iVar2);
  uVar5 = iVar4 == 0;
  if (0 < iVar4) {
    do {
      FUN_004057fc(local_50,1,iVar2,&local_58);
      while( true ) {
        FUN_004057fc(local_58,1,1,&local_60);
        FUN_004056e8(local_60,&DAT_004a8ce0);
        if (!(bool)uVar5) break;
        iVar3 = FUN_0040559c(local_58);
        uVar5 = iVar3 == 1;
        if (iVar3 < 2) break;
        FUN_0040583c(&local_58,1,1);
      }
      FUN_004a7438(local_58,local_14);
      FUN_0040583c(&local_50,1,iVar2);
      FUN_004056e8(local_58,&DAT_004a8ce0);
      if ((bool)uVar5) {
        FUN_004a6d6c(local_4c,local_1c);
      }
      else if (*(int *)(param_2 + 4) == 0) {
        FUN_004a8280(local_14,param_8,param_6,local_24);
        FUN_004a6f5c(local_24,local_44,local_34);
        FUN_004a6d6c(local_34,local_24);
        FUN_004a8280(local_14,param_7,param_5,local_2c);
        FUN_004a6f5c(local_2c,local_3c,local_34);
        FUN_004a6d6c(local_34,local_2c);
        FUN_004a7d40(local_24,local_2c,local_c,local_1c);
        FUN_004a671c(local_24);
        FUN_004a671c(local_2c);
      }
      else {
        FUN_004a8280(local_14,param_2,local_c,local_1c);
      }
      FUN_004a671c(local_14);
      FUN_004052dc(&local_58);
      FUN_004a7354(local_1c,&local_58);
      while (iVar3 = FUN_0040559c(local_58), iVar3 % (iVar2 + -1) != 0) {
        FUN_004055e8(&local_58,&DAT_004a8ce0,local_58);
      }
      FUN_004055a4(&local_54,local_58);
      FUN_004a671c(local_1c);
      iVar4 = iVar4 + -1;
      uVar5 = iVar4 == 0;
    } while (!(bool)uVar5);
  }
  uVar5 = *(int *)(param_2 + 4) == 0;
  if ((bool)uVar5) {
    FUN_004a671c(local_3c);
    FUN_004a671c(local_44);
  }
  while( true ) {
    FUN_004057fc(local_54,1,3,&local_64);
    FUN_004056e8(local_64,&LAB_004a8cec);
    if ((bool)uVar5) break;
    iVar2 = FUN_0040559c(local_54);
    uVar5 = iVar2 == 3;
    if (iVar2 < 4) break;
    FUN_0040583c(&local_54,1,1);
  }
  FUN_0040583c(&local_54,1,3);
  FUN_004a62a8(local_54,param_4);
  FUN_004a671c(local_4c);
  puVar1 = puStack_74;
  *in_FS_OFFSET = uStack_7c;
  puStack_74 = &LAB_004a8ccf;
  puStack_78 = (undefined1 *)0x4a8cac;
  FUN_00405300(&local_64,6,puVar1);
  puStack_78 = (undefined1 *)0x4a8cbf;
  FUN_00405f54(local_4c,PTR_LAB_004a5d10,8);
  puStack_78 = (undefined1 *)0x4a8cc7;
  FUN_004052dc(&local_8);
  return;
}

