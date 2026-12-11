// rea decompile_all
// name: FUN_006dcdbc
// address: 0x6dcdbc
// body: available
// range: 0x6dcdbc-0x6dcec4 inclusive
// range: 0x6dcecf-0x6dcf17 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6dcde2 (push 0x6dcf18 followed by fs-segment stack chaining); handler 0x6dcf18 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6dcdf0 (push 0x6dcec5 followed by fs-segment stack chaining); handler 0x6dcec5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006dcdbc(undefined4 param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 extraout_EDX;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  int *local_24;
  undefined4 local_20;
  int *local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  int *local_c;
  undefined4 local_8;
  
  local_c = (int *)0x0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = (int *)0x0;
  local_20 = 0;
  local_24 = (int *)0x0;
  puStack_34 = (undefined1 *)0x6dcdd7;
  local_8 = param_2;
  FUN_0040578c(param_2);
  puStack_38 = &LAB_006dcf18;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  puStack_44 = &LAB_006dcec5;
  uStack_48 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_48;
  puStack_40 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00405b74(&local_10,local_8);
  FUN_005e5b04(local_10,&local_c);
  (**(code **)(*local_c + 0x24))(local_c,u_manaPoolConfig_006dcf2c,&local_14);
  FUN_00407318(&local_c,local_14);
  FUN_005e5b04(&DAT_006dcf50,&local_18);
  FUN_00407318(&DAT_0078dbcc,local_18);
  iVar2 = (**(code **)(*local_c + 0x90))();
  iVar2 = *(int *)(iVar2 + 8);
  if (-1 < iVar2 + -1) {
    iVar6 = 0;
    do {
      uVar3 = (**(code **)(*local_c + 0x90))();
      FUN_005ecadc(uVar3,iVar6,&local_1c);
      uVar4 = (**(code **)(*local_1c + 0x34))(local_1c,u_landNum_006dcf5c);
      uVar3 = extraout_EDX;
      uVar5 = (**(code **)(*local_c + 0x90))();
      FUN_005ecadc(uVar5,iVar6,&local_24,uVar4,uVar3);
      (**(code **)(*local_24 + 0x4c))(local_24,&DAT_006dcf70,&local_20);
      FUN_00405ba0(&local_20,u__landNum_006dcf7c);
      (**(code **)(*DAT_0078dbcc + 0x38))(DAT_0078dbcc,local_20);
      iVar6 = iVar6 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  puVar1 = puStack_34;
  *in_FS_OFFSET = uStack_48;
  *in_FS_OFFSET = uStack_3c;
  puStack_34 = &LAB_006dcf1f;
  puStack_38 = (undefined1 *)0x6dcee4;
  FUN_00407300(&local_24,uStack_3c,puVar1);
  puStack_38 = (undefined1 *)0x6dceec;
  FUN_004059e8(&local_20);
  puStack_38 = (undefined1 *)0x6dceff;
  FUN_00405f54(&local_1c,PTR_DAT_005e53f8,3);
  puStack_38 = (undefined1 *)0x6dcf07;
  FUN_004059e8(&local_10);
  puStack_38 = (undefined1 *)0x6dcf0f;
  FUN_00407300(&local_c);
  puStack_38 = (undefined1 *)0x6dcf17;
  FUN_004052dc(&local_8);
  return;
}

