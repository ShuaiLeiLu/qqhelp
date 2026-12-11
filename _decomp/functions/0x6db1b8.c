// rea decompile_all
// name: FUN_006db1b8
// address: 0x6db1b8
// body: available
// range: 0x6db1b8-0x6db2dd inclusive
// range: 0x6db2e8-0x6db2fd inclusive
// range: 0x6db308-0x6db358 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6db1e1 (push 0x6db359 followed by fs-segment stack chaining); handler 0x6db359 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6db1ef (push 0x6db2fe followed by fs-segment stack chaining); handler 0x6db2fe lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6db275 (push 0x6db2de followed by fs-segment stack chaining); handler 0x6db2de lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006db1b8(undefined4 param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  int *piVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 extraout_EDX;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  int *local_28;
  undefined1 *local_24;
  undefined4 local_20;
  int local_10;
  int *local_c;
  undefined4 local_8;
  
  iVar4 = 4;
  do {
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  local_20 = (int *)0x6db1d6;
  local_8 = param_2;
  FUN_0040578c(param_2);
  local_24 = &LAB_006db359;
  local_28 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  puStack_30 = &LAB_006db2fe;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_38 = (undefined1 *)0x6db1fd;
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_20 = (int *)((int)register0x00000010 + -4);
  FUN_00405b74((int)register0x00000010 + -0x18,local_8);
  puStack_38 = (undefined1 *)0x6db208;
  FUN_005e5b04(unaff_ESI,&local_c);
  puStack_38 = (undefined1 *)0x6db215;
  FUN_005e5b04(&DAT_006db36c,(int)register0x00000010 + -0x1c);
  puStack_38 = (undefined1 *)0x6db222;
  FUN_00407318(&DAT_0078db58,unaff_EDI);
  if (local_c != (int *)0x0) {
    puStack_38 = (undefined1 *)0x6db235;
    iVar4 = (**(code **)(*local_c + 0x5c))(local_c,u_orderLevelCfg_006db378);
    if (iVar4 != 0) {
      puStack_38 = (undefined1 *)0x6db253;
      iVar4 = (**(code **)(*local_c + 0x5c))(local_c,u_orderLevelCfg_006db378);
      iVar4 = *(int *)(iVar4 + 8);
      if (-1 < iVar4 + -1) {
        local_10 = 0;
        do {
          puStack_3c = &LAB_006db2de;
          uStack_40 = *in_FS_OFFSET;
          *in_FS_OFFSET = &uStack_40;
          puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
          uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_orderLevelCfg_006db378);
          FUN_005ecadc(uVar3,local_10,&local_20);
          uVar3 = (**(code **)(*local_20 + 0x34))(local_20,&DAT_006db398);
          uVar3 = (**(code **)(*local_c + 0x5c))
                            (local_c,u_orderLevelCfg_006db378,*local_c,uVar3,extraout_EDX);
          FUN_005ecadc(uVar3,local_10,&local_28);
          (**(code **)(*local_28 + 0x4c))(local_28,u_level_006db3a4,&local_24);
          (**(code **)(*DAT_0078db58 + 0x38))(DAT_0078db58,local_24);
          *in_FS_OFFSET = uStack_40;
          local_10 = local_10 + 1;
          iVar4 = iVar4 + -1;
        } while (iVar4 != 0);
      }
      puVar1 = puStack_2c;
      *in_FS_OFFSET = uStack_34;
      puStack_2c = (undefined1 *)0x6db310;
      FUN_00407300(&local_c,uStack_34,puVar1);
      goto LAB_006db310;
    }
  }
  *in_FS_OFFSET = uStack_34;
LAB_006db310:
  piVar2 = local_20;
  *in_FS_OFFSET = local_28;
  local_20 = (int *)&LAB_006db360;
  local_24 = (undefined1 *)0x6db325;
  FUN_00407300(&local_28,local_28,piVar2);
  local_24 = (undefined1 *)0x6db32d;
  FUN_004059e8(&local_24);
  local_24 = (undefined1 *)0x6db340;
  FUN_00405f54(&local_20,PTR_DAT_005e53f8,2);
  local_24 = (undefined1 *)0x6db348;
  FUN_004059e8((int)register0x00000010 + -0x18);
  local_24 = (undefined1 *)0x6db350;
  FUN_00407300(&local_c);
  local_24 = (undefined1 *)0x6db358;
  FUN_004052dc(&local_8);
  return;
}

