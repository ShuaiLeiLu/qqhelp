// rea decompile_all
// name: FUN_005a999c
// address: 0x5a999c
// body: available
// range: 0x5a999c-0x5a9b78 inclusive
// range: 0x5a9bbb-0x5a9c03 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a99d4 (push 0x5a9c04 followed by fs-segment stack chaining); handler 0x5a9c04 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a9a8b (push 0x5a9bb4 followed by fs-segment stack chaining); handler 0x5a9bb4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a9aa7 (push 0x5a9b95 followed by fs-segment stack chaining); handler 0x5a9b95 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005a999c(int *param_1,int *param_2,int *param_3,undefined4 param_4,undefined4 param_5,
                 char param_6,undefined4 param_7)

{
  undefined4 *puVar1;
  char cVar2;
  int *piVar3;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar4;
  undefined4 uStack_5c;
  undefined1 *puStack_58;
  undefined1 *puStack_54;
  undefined4 uStack_50;
  undefined1 *puStack_4c;
  undefined1 *puStack_48;
  undefined4 uStack_44;
  undefined4 *puStack_40;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_c = 0;
  local_10 = (int *)0x0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  local_20 = 0;
  local_24 = 0;
  puStack_34 = (undefined1 *)0x5a99c1;
  local_8 = param_1;
  FUN_00407374(param_5);
  puStack_34 = (undefined1 *)0x5a99c9;
  FUN_00407374(param_4);
  puStack_38 = &LAB_005a9c04;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  *param_3 = 0;
  puStack_40 = &local_14;
  uStack_44 = 0x5a99f2;
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00597ba0(param_5,local_8[0x33],3);
  puStack_40 = (undefined4 *)0x5a99fd;
  FUN_00407318(&param_5,local_14);
  puStack_40 = &local_18;
  uStack_44 = 0x5a9a14;
  FUN_00597ba0(param_4,local_8[0x34],1);
  puStack_40 = (undefined4 *)0x5a9a1f;
  FUN_00407318(&param_4,local_18);
  piVar3 = (int *)0x0;
  local_10 = (int *)0x0;
  puStack_40 = (undefined4 *)0x5a9a33;
  cVar2 = FUN_00404544(param_2,PTR_PTR_00426614);
  if (cVar2 == '\0') {
    puStack_40 = (undefined4 *)0x5a9a49;
    cVar2 = FUN_00404544(param_2,PTR_PTR_0042685c);
    if (cVar2 == '\0') {
      puStack_40 = (undefined4 *)0x5a9a5e;
      FUN_004077e0(PTR_PTR_0078655c,&local_1c);
      puStack_40 = (undefined4 *)0x5a9a6d;
      FUN_00594e4c(PTR_PTR_005a6c78,1,local_1c);
      puStack_40 = (undefined4 *)0x5a9a72;
      FUN_00404c50();
    }
    else {
      piVar3 = param_2;
    }
  }
  else {
    local_10 = param_2;
  }
  puStack_40 = (undefined4 *)0x0;
  uStack_44 = 0;
  puStack_48 = (undefined1 *)0x5a9a80;
  (**(code **)(*local_8 + 0x34))(local_8,0);
  puStack_4c = &LAB_005a9bb4;
  uStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50;
  puStack_48 = (undefined1 *)((int)register0x00000010 + -4);
  if (local_10 != (int *)0x0) {
    puStack_54 = (undefined1 *)0x5a9a9c;
    puStack_48 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0042a12c(local_10);
  }
  uVar4 = 1;
  puStack_58 = &LAB_005a9b95;
  uStack_5c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_5c;
  puStack_54 = (undefined1 *)((int)register0x00000010 + -4);
  while( true ) {
    FUN_005a8668(local_8,param_5,param_4,&local_c);
    FUN_004056e8(local_c,param_7);
    if ((bool)uVar4) break;
    if ((0 < local_8[0x28]) && (local_8[0x28] < *param_3)) {
      FUN_004077e0(PTR_PTR_00786db0,&local_20);
      FUN_00594e4c(PTR_PTR_005a76d0,1,local_20);
      FUN_00404c50();
    }
    if (param_6 != '\0') {
      cVar2 = FUN_0059a360(local_c,&DAT_005a9c1c);
      if (cVar2 != '\0') {
        FUN_0040583c(&local_c,1,1);
      }
    }
    *param_3 = *param_3 + 1;
    uVar4 = local_10 == (int *)0x0;
    if ((bool)uVar4) {
      uVar4 = piVar3 == (int *)0x0;
      if (!(bool)uVar4) {
        FUN_004055e8(&local_24,local_c,&LAB_005a9c28,param_4);
        FUN_00599dc4(piVar3,local_24,param_5);
      }
    }
    else {
      (**(code **)(*local_10 + 0x38))(local_10,local_c);
    }
  }
  FUN_00404cfc();
  puStack_58 = (undefined1 *)0x5a9ad3;
  FUN_00404cfc();
  puVar1 = puStack_40;
  *in_FS_OFFSET = puStack_48;
  puStack_40 = (undefined4 *)&LAB_005a9c0b;
  uStack_44 = 0x5a9bd5;
  FUN_00405300(&local_24,3,puVar1);
  uStack_44 = 0x5a9be8;
  FUN_00405f54(&local_18,PTR_DAT_00595348,2);
  uStack_44 = 0x5a9bf0;
  FUN_004052dc(&local_c);
  uStack_44 = 0x5a9c03;
  FUN_00405f54(&param_4,PTR_DAT_00595348,2);
  return;
}

