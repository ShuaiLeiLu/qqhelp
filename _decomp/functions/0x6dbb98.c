// rea decompile_all
// name: FUN_006dbb98
// address: 0x6dbb98
// body: available
// range: 0x6dbb98-0x6dbd1a inclusive
// range: 0x6dbd25-0x6dbd9d inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6dbbc1 (push 0x6dbd9e followed by fs-segment stack chaining); handler 0x6dbd9e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6dbbcf (push 0x6dbd1b followed by fs-segment stack chaining); handler 0x6dbd1b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006dbb98(undefined4 param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 unaff_EBX;
  int iVar4;
  undefined4 unaff_ESI;
  int *unaff_EDI;
  undefined4 *in_FS_OFFSET;
  int *local_38;
  undefined4 local_34;
  int *local_30;
  int *local_2c;
  int *local_28;
  undefined1 *local_24;
  undefined4 local_20;
  undefined4 local_10;
  int *local_c;
  int local_8;
  
  local_10 = 6;
  do {
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_20 = (int *)0x6dbbb6;
  local_8 = param_2;
  FUN_0040578c(param_2);
  local_24 = &LAB_006dbd9e;
  local_28 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_30 = &DAT_006dbd1b;
  local_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_34;
  local_38 = (int *)0x6dbbdd;
  local_2c = (int *)((int)register0x00000010 + -4);
  local_20 = (int *)((int)register0x00000010 + -4);
  FUN_00405b74(&local_10,local_8);
  local_38 = (int *)0x6dbbe8;
  FUN_005e5b04(local_10,&local_c);
  local_38 = (int *)0x6dbbf8;
  (**(code **)(*local_c + 0x24))(local_c,u_happyweekendAct_006dbdb0,(int)register0x00000010 + -0x14)
  ;
  local_38 = (int *)0x6dbc03;
  FUN_00407318(&local_c,unaff_EBX);
  local_38 = (int *)0x6dbc10;
  FUN_005e5b04(&DAT_006dbdd4,(int)register0x00000010 + -0x18);
  local_38 = (int *)0x6dbc1d;
  FUN_00407318(&DAT_0078dbec,unaff_ESI);
  local_38 = (int *)0x6dbc28;
  iVar2 = (**(code **)(*local_c + 0x90))();
  iVar2 = *(int *)(iVar2 + 8);
  if (-1 < iVar2 + -1) {
    iVar4 = 0;
    do {
      local_38 = (int *)0x6dbc42;
      uVar3 = (**(code **)(*local_c + 0x90))();
      local_38 = (int *)0x6dbc4c;
      FUN_005ecadc(uVar3,iVar4,&local_20);
      local_38 = (int *)0x6dbc5c;
      (**(code **)(*local_20 + 0x4c))(local_20,u_start_006dbde0,(int)register0x00000010 + -0x1c);
      local_38 = unaff_EDI;
      uVar3 = (**(code **)(*local_c + 0x90))();
      FUN_005ecadc(uVar3,iVar4,&local_28);
      (**(code **)(*local_28 + 0x4c))(local_28,&DAT_006dbdf0,&local_24);
      FUN_00405ba0(&local_24,u__start_006dbdfc);
      piVar1 = local_38;
      local_38 = (int *)0x6dbca0;
      (**(code **)(*DAT_0078dbec + 0x50))(DAT_0078dbec,local_24,piVar1);
      local_38 = (int *)0x6dbcab;
      uVar3 = (**(code **)(*local_c + 0x90))();
      local_38 = (int *)0x6dbcb5;
      FUN_005ecadc(uVar3,iVar4,&local_30);
      local_38 = (int *)0x6dbcc5;
      (**(code **)(*local_30 + 0x4c))(local_30,&PTR_PTR_006dbe10,&local_2c);
      local_38 = local_2c;
      uVar3 = (**(code **)(*local_c + 0x90))();
      FUN_005ecadc(uVar3,iVar4,&local_38);
      (**(code **)(*local_38 + 0x4c))(local_38,&DAT_006dbdf0,&local_34);
      FUN_00405ba0(&local_34,u__end_006dbe1c);
      piVar1 = local_38;
      local_38 = (int *)0x6dbd09;
      (**(code **)(*DAT_0078dbec + 0x50))(DAT_0078dbec,local_34,piVar1);
      iVar4 = iVar4 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  piVar1 = local_20;
  *in_FS_OFFSET = local_34;
  *in_FS_OFFSET = local_28;
  local_20 = (int *)&LAB_006dbda5;
  local_24 = (undefined1 *)0x6dbd3a;
  FUN_00407300(&local_38,local_28,piVar1);
  local_24 = (undefined1 *)0x6dbd42;
  FUN_004059e8(&local_34);
  local_24 = (undefined1 *)0x6dbd4a;
  FUN_00407300(&local_30);
  local_24 = (undefined1 *)0x6dbd52;
  FUN_004059e8(&local_2c);
  local_24 = (undefined1 *)0x6dbd5a;
  FUN_00407300(&local_28);
  local_24 = (undefined1 *)0x6dbd62;
  FUN_004059e8(&local_24);
  local_24 = (undefined1 *)0x6dbd6a;
  FUN_00407300(&local_20);
  local_24 = (undefined1 *)0x6dbd72;
  FUN_004059e8((int)register0x00000010 + -0x1c);
  local_24 = (undefined1 *)0x6dbd85;
  FUN_00405f54((int)register0x00000010 + -0x18,PTR_DAT_005e53f8,2);
  local_24 = (undefined1 *)0x6dbd8d;
  FUN_004059e8(&local_10);
  local_24 = (undefined1 *)0x6dbd95;
  FUN_00407300(&local_c);
  local_24 = (undefined1 *)0x6dbd9d;
  FUN_004052dc(&local_8);
  return;
}

