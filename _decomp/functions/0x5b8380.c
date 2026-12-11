// rea decompile_all
// name: FUN_005b8380
// address: 0x5b8380
// body: available
// range: 0x5b8380-0x5b84ae inclusive
// range: 0x5b84c1-0x5b84e3 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5b83a7 (push 0x5b84e4 followed by fs-segment stack chaining); handler 0x5b84e4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5b83c5 (push 0x5b84af followed by fs-segment stack chaining); handler 0x5b84af lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005b8380(undefined4 param_1)

{
  undefined1 *puVar1;
  int iVar2;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 uVar3;
  undefined2 extraout_var_01;
  undefined2 extraout_var_02;
  undefined2 extraout_var_03;
  undefined2 uVar4;
  undefined2 extraout_var_04;
  undefined2 extraout_var_05;
  int iVar5;
  int *in_FS_OFFSET;
  float10 in_ST0;
  float10 in_ST1;
  float10 in_ST2;
  int iStack_68;
  int iStack_60;
  undefined1 *puStack_5c;
  undefined1 *puStack_58;
  undefined1 *puStack_54;
  undefined1 *puStack_50;
  undefined1 *puStack_4c;
  undefined4 local_34;
  undefined4 local_30;
  double local_2c;
  undefined4 local_24;
  char local_20;
  char local_1f;
  char local_1e;
  char local_1d;
  undefined2 local_1c;
  undefined2 local_18;
  undefined2 local_14;
  undefined2 local_10;
  undefined2 local_c;
  undefined2 local_8;
  undefined1 auStack_6 [2];
  
  local_34 = 0;
  local_30 = 0;
  puStack_4c = (undefined1 *)0x5b839c;
  local_24 = param_1;
  FUN_0040578c(param_1);
  puStack_50 = &LAB_005b84e4;
  puStack_54 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_54;
  local_1d = '\0';
  local_1e = '\0';
  local_1f = '\0';
  local_20 = '\0';
  puStack_5c = &LAB_005b84af;
  iStack_60 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_60;
  iVar5 = 0;
  puStack_58 = auStack_6 + 2;
  puStack_4c = auStack_6 + 2;
  do {
    iStack_68 = 0x5b83dc;
    iVar2 = FUN_005bee04(s_________________<_>_____________005b8500,local_24,0xffffffff,iVar5 + 1);
    uVar3 = 0;
    uVar4 = extraout_var_02;
    if (iVar2 == 0) {
LAB_005b8439:
      if ((((local_1e == '\0') || (local_1f == '\0')) || (local_20 == '\0')) || (local_1d == '\0'))
      {
        FUN_004124e0(PTR_DAT_0040ba38,1,s_Invalid_Cookie_Date_format_005b852c);
        FUN_00404c50();
        uVar4 = extraout_var_03;
        uVar3 = extraout_var_00;
      }
      FUN_0040fd98(CONCAT22(uVar3,local_1c),local_18,CONCAT22(uVar4,local_14));
      FUN_0040fbf0(CONCAT22(extraout_var_01,local_8),CONCAT22(extraout_var_05,local_c),
                   CONCAT22(extraout_var_04,local_10),0);
      local_2c = (double)(in_ST1 + (float10)(double)in_ST0);
      FUN_00599480();
      puVar1 = puStack_54;
      local_2c = (double)in_ST2;
      *in_FS_OFFSET = iStack_68;
      *in_FS_OFFSET = (int)puStack_5c;
      puStack_54 = &LAB_005b84eb;
      puStack_58 = (undefined1 *)0x5b84db;
      FUN_00405300(&local_34,2,puVar1);
      puStack_58 = (undefined1 *)0x5b84e3;
      FUN_004052dc(&local_24);
      return;
    }
    iStack_68 = iVar2 + 1;
    iVar5 = FUN_005bed58(s_________________<_>_____________005b8500,local_24,0xffffffff);
    if (iVar5 == 0) {
      uVar4 = (short)((uint)(auStack_6 + 2) >> 0x10);
      FUN_004057fc(local_24,iVar2,0x7fffffff,&local_30);
      FUN_005b82ec(local_30);
      uVar3 = extraout_var;
      goto LAB_005b8439;
    }
    FUN_004057fc(local_24,iVar2,iVar5 - iVar2,&local_34);
    FUN_005b82ec(local_34);
  } while( true );
}

