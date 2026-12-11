// rea decompile_all
// name: FUN_005b79d8
// address: 0x5b79d8
// body: available
// range: 0x5b79d8-0x5b7b7b inclusive
// range: 0x5b7b8e-0x5b7ba8 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5b79f4 (push 0x5b7ba9 followed by fs-segment stack chaining); handler 0x5b7ba9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5b7b08 (push 0x5b7b7c followed by fs-segment stack chaining); handler 0x5b7b7c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005b79d8(undefined4 param_1)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  undefined4 uVar6;
  undefined4 uStack_44;
  undefined4 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 local_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined8 local_c;
  
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  local_20 = 0;
  puStack_34 = &LAB_005b7ba9;
  local_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_38;
  local_c = 0.0;
  puStack_3c = (undefined1 *)0x5b7a09;
  FUN_0040ca88(param_1,&local_10);
  puStack_3c = (undefined1 *)0x1;
  puStack_40 = &local_14;
  uStack_44 = 0x5b7a1e;
  FUN_00597884(&local_10,&DAT_005b7bc4,1);
  puStack_3c = (undefined1 *)0x5b7a29;
  FUN_00405374(&local_10,local_14);
  puStack_3c = (undefined1 *)0x5b7a31;
  iVar3 = FUN_0040559c(local_10);
  if (iVar3 < 1) goto LAB_005b7b8e;
  puStack_3c = (undefined1 *)0x5b7a4b;
  cVar2 = FUN_0059a498(local_10,1,&DAT_005b7bd0);
  if (cVar2 == '\0') {
    puStack_3c = (undefined1 *)0x5b7a5a;
    FUN_005b7984(local_10,&local_18);
    puStack_3c = (undefined1 *)0x5b7a65;
    FUN_00405374(&local_10,local_18);
  }
  else {
    puStack_3c = (undefined1 *)0x5b7a72;
    iVar3 = FUN_0040559c(local_10);
    if (iVar3 == 6) {
      puStack_3c = (undefined1 *)0x5b7a86;
      cVar2 = FUN_0059a4b8(local_10,4,0x3a);
      if (cVar2 != '\0') {
        puStack_3c = (undefined1 *)0x5b7a9c;
        FUN_0059a340(&local_10,4,1);
      }
    }
    else {
      puStack_3c = (undefined1 *)0x5b7aa6;
      iVar3 = FUN_0040559c(local_10);
      if (iVar3 == 3) {
        puStack_3c = (undefined1 *)0x5b7ab8;
        FUN_004055a4(&local_10,&DAT_005b7bdc);
      }
    }
    puStack_3c = (undefined1 *)0x5b7ac0;
    iVar3 = FUN_0040559c(local_10);
    if (iVar3 != 5) goto LAB_005b7b8e;
    puStack_3c = (undefined1 *)0x5b7adb;
    cVar2 = FUN_00597ce4(local_10,2,2);
    if (cVar2 == '\0') goto LAB_005b7b8e;
    puStack_3c = (undefined1 *)0x5b7af5;
    cVar2 = FUN_00597ce4(local_10,2,4);
    if (cVar2 == '\0') goto LAB_005b7b8e;
  }
  puStack_40 = (undefined4 *)&LAB_005b7b7c;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  uVar6 = 0;
  puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_004057fc(local_10,4,2,&local_1c);
  uVar4 = FUN_00599554(local_1c);
  FUN_004057fc(local_10,2,2,&local_20);
  uVar5 = FUN_00599554(local_20);
  FUN_0040fbf0(uVar5,uVar4,0,uVar6);
  local_c = (double)in_ST0;
  cVar2 = FUN_0059a4b8(local_10,1,0x2d);
  if (cVar2 != '\0') {
    local_c = -local_c;
  }
  *in_FS_OFFSET = uStack_44;
LAB_005b7b8e:
  puVar1 = puStack_30;
  *in_FS_OFFSET = local_38;
  puStack_30 = &LAB_005b7bb0;
  puStack_34 = (undefined1 *)0x5b7ba8;
  FUN_00405300(&local_20,5,puVar1);
  return;
}

