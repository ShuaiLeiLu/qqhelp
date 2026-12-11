// rea decompile_all
// name: FUN_006dc3d0
// address: 0x6dc3d0
// body: available
// range: 0x6dc3d0-0x6dc533 inclusive
// range: 0x6dc54b-0x6dc560 inclusive
// range: 0x6dc56b-0x6dc5ab inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6dc3f9 (push 0x6dc5ac followed by fs-segment stack chaining); handler 0x6dc5ac lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6dc407 (push 0x6dc561 followed by fs-segment stack chaining); handler 0x6dc561 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6dc49a (push 0x6dc534 followed by fs-segment stack chaining); handler 0x6dc534 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006dc3d0(undefined4 param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  int *local_28;
  int *local_24;
  undefined4 local_20;
  int local_10;
  int *local_c;
  undefined4 local_8;
  
  iVar4 = 4;
  do {
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  local_20 = (int *)0x6dc3ee;
  local_8 = param_2;
  FUN_0040578c(param_2);
  local_24 = (int *)&LAB_006dc5ac;
  local_28 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  puStack_30 = &LAB_006dc561;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_38 = (undefined1 *)0x6dc415;
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_20 = (int *)((int)register0x00000010 + -4);
  FUN_00405b74((int)register0x00000010 + -0x1c,local_8);
  puStack_38 = (undefined1 *)0x6dc420;
  FUN_005e5b04(unaff_EDI,&local_c);
  if (DAT_0078db60 == 0) {
    puStack_38 = (undefined1 *)0x6dc435;
    DAT_0078db60 = FUN_0040437c(PTR_PTR_004260e0,1);
  }
  if (local_c != (int *)0x0) {
    puStack_38 = (undefined1 *)0x6dc44d;
    iVar4 = (**(code **)(*local_c + 0x5c))(local_c,u_beeConfig_006dc5c0);
    if (iVar4 != 0) {
      puStack_38 = (undefined1 *)0x6dc46b;
      iVar4 = (**(code **)(*local_c + 0x5c))(local_c,u_beeConfig_006dc5c0);
      iVar4 = *(int *)(iVar4 + 8);
      if (-1 < iVar4 + -1) {
        local_10 = 0;
        do {
          puStack_38 = (undefined1 *)0x6dc48c;
          puVar2 = (undefined4 *)FUN_00402ee0(0xc);
          puStack_3c = &LAB_006dc534;
          uStack_40 = *in_FS_OFFSET;
          *in_FS_OFFSET = &uStack_40;
          puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
          uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_beeConfig_006dc5c0);
          FUN_005ecadc(uVar3,local_10,&local_20);
          uVar3 = (**(code **)(*local_20 + 0x34))(local_20,&DAT_006dc5d8);
          *puVar2 = uVar3;
          uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_beeConfig_006dc5c0);
          FUN_005ecadc(uVar3,local_10,&local_24);
          uVar3 = (**(code **)(*local_24 + 0x34))(local_24,u_honey_006dc5e4);
          puVar2[2] = uVar3;
          uVar3 = (**(code **)(*local_c + 0x5c))(local_c,u_beeConfig_006dc5c0);
          FUN_005ecadc(uVar3,local_10,&local_28);
          uVar3 = (**(code **)(*local_28 + 0x34))(local_28,u_level_006dc5f4);
          puVar2[1] = uVar3;
          FUN_00428b94(DAT_0078db60,puVar2);
          *in_FS_OFFSET = uStack_40;
          local_10 = local_10 + 1;
          iVar4 = iVar4 + -1;
        } while (iVar4 != 0);
      }
      puVar1 = puStack_2c;
      *in_FS_OFFSET = uStack_34;
      puStack_2c = (undefined1 *)0x6dc573;
      FUN_00407300(&local_c,uStack_34,puVar1);
      goto LAB_006dc573;
    }
  }
  *in_FS_OFFSET = uStack_34;
LAB_006dc573:
  *in_FS_OFFSET = local_28;
  local_20 = (int *)&LAB_006dc5b3;
  local_24 = (int *)0x6dc593;
  FUN_00405f54(&local_28,PTR_DAT_005e53f8,3);
  local_24 = (int *)0x6dc59b;
  FUN_004059e8((int)register0x00000010 + -0x1c);
  local_24 = (int *)0x6dc5a3;
  FUN_00407300(&local_c);
  local_24 = (int *)0x6dc5ab;
  FUN_004052dc(&local_8);
  return;
}

