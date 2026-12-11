// rea decompile_all
// name: FUN_006da348
// address: 0x6da348
// body: available
// range: 0x6da348-0x6da52b inclusive
// range: 0x6da543-0x6da558 inclusive
// range: 0x6da563-0x6da5a3 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6da370 (push 0x6da5a4 followed by fs-segment stack chaining); handler 0x6da5a4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6da37e (push 0x6da559 followed by fs-segment stack chaining); handler 0x6da559 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6da411 (push 0x6da52c followed by fs-segment stack chaining); handler 0x6da52c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006da348(undefined4 param_1,undefined4 param_2)

{
  int *piVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  int *local_34;
  int *local_30;
  int *local_2c;
  int *local_28;
  int *local_24;
  int *local_20;
  undefined1 *local_1c;
  int iVar5;
  int *local_c;
  undefined4 local_8;
  
  iVar4 = 6;
  do {
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  local_1c = (undefined1 *)0x6da365;
  local_8 = param_2;
  FUN_0040578c(param_2);
  local_20 = &DAT_006da5a4;
  local_24 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_2c = &DAT_006da559;
  local_30 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_30;
  local_34 = (int *)0x6da38c;
  local_28 = (int *)((int)register0x00000010 + -4);
  local_1c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00405b74(&local_1c,local_8);
  local_34 = (int *)0x6da397;
  FUN_005e5b04(local_1c,&local_c);
  if (DAT_0078db5c == 0) {
    local_34 = (int *)0x6da3ac;
    DAT_0078db5c = FUN_0040437c(PTR_PTR_004260e0,1);
  }
  if (local_c != (int *)0x0) {
    local_34 = (int *)0x6da3c4;
    iVar4 = (**(code **)(*local_c + 0x5c))(local_c,u_hive_006da5b8);
    if (iVar4 != 0) {
      local_34 = (int *)0x6da3e2;
      iVar4 = (**(code **)(*local_c + 0x5c))(local_c,u_hive_006da5b8);
      iVar4 = *(int *)(iVar4 + 8);
      if (-1 < iVar4 + -1) {
        iVar5 = 0;
        do {
          local_34 = (int *)0x6da403;
          puVar2 = (undefined4 *)FUN_00402ee0(0x18);
          puStack_38 = &LAB_006da52c;
          uStack_3c = *in_FS_OFFSET;
          *in_FS_OFFSET = &uStack_3c;
          local_34 = (int *)((int)register0x00000010 + -4);
          uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_hive_006da5b8);
          FUN_005ecadc(uVar3,iVar5,&local_20);
          uVar3 = (**(code **)(*local_20 + 0x34))(local_20,&DAT_006da5c8);
          *puVar2 = uVar3;
          uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_hive_006da5b8);
          FUN_005ecadc(uVar3,iVar5,&local_24);
          uVar3 = (**(code **)(*local_24 + 0x34))(local_24,u_coupon_006da5d4);
          puVar2[2] = uVar3;
          uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_hive_006da5b8);
          FUN_005ecadc(uVar3,iVar5,&local_28);
          uVar3 = (**(code **)(*local_28 + 0x34))(local_28,u_money_006da5e8);
          puVar2[3] = uVar3;
          uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_hive_006da5b8);
          FUN_005ecadc(uVar3,iVar5,&local_2c);
          uVar3 = (**(code **)(*local_2c + 0x34))(local_2c,u_level_006da5f8);
          puVar2[1] = uVar3;
          uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_hive_006da5b8);
          FUN_005ecadc(uVar3,iVar5,&local_30);
          uVar3 = (**(code **)(*local_30 + 0x34))(local_30,u_resttime_006da608);
          puVar2[4] = uVar3;
          uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_hive_006da5b8);
          FUN_005ecadc(uVar3,iVar5,&local_34);
          uVar3 = (**(code **)(*local_34 + 0x34))(local_34,u_worktime_006da620);
          puVar2[5] = uVar3;
          FUN_00428b94(DAT_0078db5c,puVar2);
          *in_FS_OFFSET = uStack_3c;
          iVar5 = iVar5 + 1;
          iVar4 = iVar4 + -1;
        } while (iVar4 != 0);
      }
      piVar1 = local_28;
      *in_FS_OFFSET = local_30;
      local_28 = (int *)0x6da56b;
      FUN_00407300(&local_c,local_30,piVar1);
      goto LAB_006da56b;
    }
  }
  *in_FS_OFFSET = local_30;
LAB_006da56b:
  *in_FS_OFFSET = local_24;
  local_1c = &LAB_006da5ab;
  local_20 = (int *)0x6da58b;
  FUN_00405f54(&local_34,PTR_DAT_005e53f8,6);
  local_20 = (int *)0x6da593;
  FUN_004059e8(&local_1c);
  local_20 = (int *)0x6da59b;
  FUN_00407300(&local_c);
  local_20 = (int *)0x6da5a3;
  FUN_004052dc(&local_8);
  return;
}

