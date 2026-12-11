// rea decompile_all
// name: FUN_00468568
// address: 0x468568
// body: available
// range: 0x468568-0x4687b1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4685ae (push 0x4687ec followed by fs-segment stack chaining); handler 0x4687ec lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4685ed (push 0x4687cf followed by fs-segment stack chaining); handler 0x4687cf lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x468687 (push 0x4687b2 followed by fs-segment stack chaining); handler 0x4687b2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00468568(int param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined1 *puVar6;
  undefined4 uStack_74;
  undefined1 *puStack_70;
  undefined1 *puStack_6c;
  undefined4 uStack_68;
  undefined1 *puStack_64;
  undefined1 *puStack_60;
  undefined4 uStack_5c;
  undefined1 *puStack_58;
  undefined1 *puStack_54;
  undefined1 local_44 [16];
  undefined1 local_34 [16];
  int local_24;
  int local_20;
  int local_1c;
  int *local_18;
  int *local_14;
  int *local_10;
  int *local_c;
  undefined4 local_8;
  
  puStack_54 = (undefined1 *)0x468585;
  local_8 = param_1;
  FUN_0042bcf4(param_2,&local_1c,4);
  puStack_54 = (undefined1 *)0x468594;
  FUN_0042bcf4(param_2,&local_20,4);
  puStack_54 = (undefined1 *)0x4685a0;
  local_c = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
  puStack_58 = &LAB_004687ec;
  uStack_5c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_5c;
  puStack_60 = (undefined1 *)0x4685b8;
  puStack_54 = local_34 + 0x30;
  iVar1 = FUN_0042bac8(param_2);
  puStack_60 = (undefined1 *)0x4685c4;
  (**(code **)(*local_c + 0x54))(local_c,param_2);
  puStack_64 = (undefined1 *)(local_1c + iVar1);
  puStack_60 = (undefined1 *)((int)puStack_64 >> 0x1f);
  uStack_68 = 0x4685d3;
  FUN_0042bae8(param_2);
  puStack_60 = (undefined1 *)0x4685df;
  local_14 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
  puStack_64 = &LAB_004687cf;
  uStack_68 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_68;
  puStack_6c = (undefined1 *)0x4685fa;
  puStack_60 = local_34 + 0x30;
  (**(code **)(*local_14 + 0x54))(local_14,param_2);
  puStack_6c = (undefined1 *)0x468606;
  local_10 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
  puStack_6c = (undefined1 *)0x468617;
  (**(code **)(*local_10 + 0x40))(local_10,*(undefined4 *)(local_8 + 0x34));
  puStack_6c = (undefined1 *)0x468625;
  (**(code **)(*local_10 + 0x34))(local_10,*(undefined4 *)(local_8 + 0x30));
  puStack_6c = (undefined1 *)0x468631;
  local_18 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
  puStack_6c = (undefined1 *)0x46863e;
  FUN_0043c798(local_18,1);
  puStack_6c = (undefined1 *)0x46864c;
  (**(code **)(*local_18 + 0x40))(local_18,*(undefined4 *)(local_8 + 0x34));
  puStack_6c = (undefined1 *)0x46865a;
  (**(code **)(*local_18 + 0x34))(local_18,*(undefined4 *)(local_8 + 0x30));
  puStack_6c = *(undefined1 **)(local_8 + 0x30);
  puStack_70 = local_34;
  uStack_74 = 0x468674;
  FUN_0042742c(0,0,*(undefined4 *)(local_8 + 0x34));
  puStack_6c = (undefined1 *)0x46867c;
  FUN_00468bbc(local_8);
  puStack_70 = &LAB_004687b2;
  uStack_74 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_74;
  puStack_6c = local_34 + 0x30;
  iVar1 = (**(code **)(*local_c + 0x20))();
  iVar1 = iVar1 / *(int *)(local_8 + 0x30);
  if (-1 < iVar1 + -1) {
    iVar5 = 0;
    local_24 = iVar1;
    do {
      if (local_20 == 0) break;
      iVar1 = (**(code **)(*local_c + 0x2c))();
      iVar1 = iVar1 / *(int *)(local_8 + 0x34);
      if (-1 < iVar1 + -1) {
        iVar4 = 0;
        do {
          if (local_20 == 0) break;
          FUN_00427454(*(int *)(local_8 + 0x34) * iVar4,*(int *)(local_8 + 0x30) * iVar5,
                       *(undefined4 *)(local_8 + 0x34),local_44,*(undefined4 *)(local_8 + 0x30));
          puVar6 = local_44;
          uVar2 = FUN_0043b8dc(local_c);
          uVar3 = FUN_0043b8dc(local_10);
          FUN_0043679c(uVar3,local_34,uVar2,puVar6);
          FUN_00427454(*(int *)(local_8 + 0x34) * iVar4,*(int *)(local_8 + 0x30) * iVar5,
                       *(undefined4 *)(local_8 + 0x34),local_44,*(undefined4 *)(local_8 + 0x30));
          puVar6 = local_44;
          uVar2 = FUN_0043b8dc(local_14);
          uVar3 = FUN_0043b8dc(local_18);
          FUN_0043679c(uVar3,local_34,uVar2,puVar6);
          FUN_004676c4(local_8,local_10,local_18);
          local_20 = local_20 + -1;
          iVar4 = iVar4 + 1;
          iVar1 = iVar1 + -1;
        } while (iVar1 != 0);
      }
      iVar5 = iVar5 + 1;
      local_24 = local_24 + -1;
    } while (local_24 != 0);
  }
  puVar6 = puStack_6c;
  *in_FS_OFFSET = uStack_74;
  puStack_6c = &LAB_004687b9;
  puStack_70 = (undefined1 *)0x4687a1;
  FUN_004043ac(local_10,uStack_74,puVar6);
  puStack_70 = (undefined1 *)0x4687a9;
  FUN_004043ac(local_18);
  puStack_70 = (undefined1 *)0x4687b1;
  FUN_00468bc0(local_8);
  return;
}

