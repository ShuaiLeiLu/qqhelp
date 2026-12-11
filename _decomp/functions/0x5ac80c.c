// rea decompile_all
// name: FUN_005ac80c
// address: 0x5ac80c
// body: available
// range: 0x5ac80c-0x5ac9f7 inclusive
// range: 0x5aca23-0x5aca3a inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5ac833 (push 0x5aca88 followed by fs-segment stack chaining); handler 0x5aca88 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5ac852 (push 0x5aca58 followed by fs-segment stack chaining); handler 0x5aca58 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5ac88e (push 0x5aca3b followed by fs-segment stack chaining); handler 0x5aca3b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5ac9a2 (push 0x5ac9f8 followed by fs-segment stack chaining); handler 0x5ac9f8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005ac80c(int param_1,int *param_2,undefined4 param_3,undefined2 param_4)

{
  char cVar1;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar2;
  undefined4 uStack_6c;
  undefined1 *puStack_68;
  undefined1 *puStack_64;
  undefined4 uStack_60;
  undefined1 *puStack_5c;
  undefined4 uStack_58;
  undefined4 uStack_54;
  undefined1 *puStack_50;
  undefined1 *puStack_4c;
  undefined4 uStack_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  int *local_c;
  undefined4 local_8;
  
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (undefined1 *)0x0;
  local_c = (int *)0x0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  local_20 = 0;
  puStack_38 = &LAB_005aca88;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  puStack_40 = (undefined1 *)0x5ac844;
  local_c = (int *)FUN_005a3ee8(PTR_PTR_005ab094,1,0);
  puStack_44 = &LAB_005aca58;
  uStack_48 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_48;
  puStack_4c = (undefined1 *)0x8;
  puStack_50 = (undefined1 *)0x5ac86a;
  puStack_40 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00406a34(&local_8,PTR_DAT_005952f4,1);
  puStack_4c = (undefined1 *)0x5ac879;
  (**(code **)(*param_2 + 0xe8))(param_2,0);
  puStack_4c = (undefined1 *)0x5ac883;
  (**(code **)(*local_c + 0x50))(local_c,param_2);
  puStack_50 = &LAB_005aca3b;
  uStack_54 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_54;
  uStack_58 = 0x5ac8a2;
  puStack_4c = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(*local_c + 0x90))(local_c,*(undefined4 *)(param_1 + 0x88));
  uStack_58 = 0x5ac8b4;
  (**(code **)(*local_c + 0x94))(local_c,CONCAT22(extraout_var_00,*(undefined2 *)(param_1 + 0x90)));
  uStack_58 = 0x5ac8bf;
  (**(code **)(*local_c + 0x9c))();
  uStack_58 = 0x5ac8cb;
  (**(code **)(*param_2 + 0xe8))(param_2,param_1);
  uStack_58 = CONCAT22(extraout_var,param_4);
  puStack_5c = (undefined1 *)0x2;
  uStack_60 = 0x5ac8dd;
  FUN_005ac020(param_1,param_2,param_3);
  uStack_60 = 0;
  puStack_64 = (undefined1 *)0x5ac8f1;
  (**(code **)(*param_2 + 0xb0))(param_2,&local_8,2);
  cVar1 = local_8[1];
  if (cVar1 != 'Z') {
    if (cVar1 == '[') {
      puStack_64 = (undefined1 *)0x5ac91a;
      FUN_004077e0(PTR_PTR_00786e40,&local_10);
      puStack_64 = (undefined1 *)0x5ac929;
      FUN_00594e4c(PTR_PTR_005a706c,1,local_10);
      puStack_64 = (undefined1 *)0x5ac92e;
      FUN_00404c50();
    }
    else if (cVar1 == '\\') {
      puStack_64 = (undefined1 *)0x5ac93d;
      FUN_004077e0(PTR_PTR_007867b8,&local_14);
      puStack_64 = (undefined1 *)0x5ac94c;
      FUN_00594e4c(PTR_PTR_005a70d4,1,local_14);
      puStack_64 = (undefined1 *)0x5ac951;
      FUN_00404c50();
    }
    else if (cVar1 == ']') {
      puStack_64 = (undefined1 *)0x5ac960;
      FUN_004077e0(PTR_PTR_00787108,&local_18);
      puStack_64 = (undefined1 *)0x5ac96f;
      FUN_00594e4c(PTR_PTR_005a7140,1,local_18);
      puStack_64 = (undefined1 *)0x5ac974;
      FUN_00404c50();
    }
    else {
      puStack_64 = (undefined1 *)0x5ac983;
      FUN_004077e0(PTR_PTR_00787104,&local_1c);
      puStack_64 = (undefined1 *)0x5ac992;
      FUN_00594e4c(PTR_PTR_005a71ac,1,local_1c);
      puStack_64 = (undefined1 *)0x5ac997;
      FUN_00404c50();
    }
  }
  puStack_68 = &LAB_005ac9f8;
  uStack_6c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_6c;
  puStack_64 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(*param_2 + 0xb0))(param_2,&local_8,6);
  uVar2 = 0;
  FUN_00599a34(local_8,2,&local_20,0);
  FUN_005a4e38(param_2[0x36],local_20,CONCAT11(*local_8,local_8[1]),uVar2);
  *in_FS_OFFSET = 0;
  *in_FS_OFFSET = puStack_64;
  puStack_5c = &LAB_005aca42;
  uStack_60 = 0x5aca3a;
  (**(code **)(*local_c + 0x50))(local_c,0);
  return;
}

