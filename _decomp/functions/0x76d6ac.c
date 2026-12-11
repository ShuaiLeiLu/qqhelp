// rea decompile_all
// name: FUN_0076d6ac
// address: 0x76d6ac
// body: available
// range: 0x76d6ac-0x76da73 inclusive
// range: 0x76da7e-0x76dab4 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x76d6dc (push 0x76db56 followed by fs-segment stack chaining); handler 0x76db56 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x76d6ea (push 0x76dac6 followed by fs-segment stack chaining); handler 0x76dac6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x76d955 (push 0x76dab5 followed by fs-segment stack chaining); handler 0x76dab5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x76d981 (push 0x76da74 followed by fs-segment stack chaining); handler 0x76da74 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0076d6ac(int param_1,int param_2)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  int *local_ac;
  undefined4 local_a8;
  undefined4 local_a4 [2];
  undefined4 local_9c;
  undefined4 local_98;
  int *local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined1 local_88;
  undefined4 *local_84;
  undefined1 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined1 local_74 [8];
  undefined4 local_6c;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined1 *local_44;
  undefined1 *puStack_40;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined4 *puStack_34;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *local_1c;
  
  iVar3 = 0x17;
  do {
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  local_1c = (undefined1 *)0x76d6d1;
  FUN_00405e38(local_74,PTR_DAT_006eb710);
  puStack_20 = &LAB_0076db56;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puStack_2c = &LAB_0076dac6;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  if ((param_2 == *(int *)PTR_DAT_0078692c) && (*(int *)(*(int *)PTR_DAT_0078692c + 0x25c) != 0)) {
    puStack_34 = (undefined4 *)0x76d723;
    puStack_28 = local_74 + 0x70;
    local_1c = local_74 + 0x70;
    FUN_0040d0a8(*(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x25c),&local_78);
    puStack_34 = (undefined4 *)0x76d734;
    FUN_0045a1e0(*(undefined4 *)(param_1 + 0x6bc),local_78);
    puStack_34 = &local_7c;
    local_8c = *(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x260);
    local_88 = 0;
    local_84 = *(undefined4 **)(*(int *)PTR_DAT_0078692c + 0x264);
    local_80 = 0;
    puStack_38 = (undefined1 *)0x76d77b;
    FUN_0040e878(s__d__d_0076db6c,&local_8c,1);
    puStack_34 = (undefined4 *)0x76d78c;
    FUN_0045a1e0(*(undefined4 *)(param_1 + 0x6b0),local_7c);
    puStack_34 = &local_90;
    local_8c = *(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x278);
    local_88 = 0;
    puStack_38 = (undefined1 *)0x76d7c5;
    FUN_0040d0a8(*(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x25c),&local_9c);
    puStack_38 = (undefined1 *)0x76d7d6;
    FUN_00405b74(&local_98,local_9c);
    puStack_38 = (undefined1 *)0x76d7ee;
    (**(code **)(**(int **)PTR_DAT_00786460 + 0x24))(*(int **)PTR_DAT_00786460,local_98,&local_94);
    puStack_38 = (undefined1 *)0x76d7fe;
    local_a4[0] = (**(code **)(*local_94 + 0x34))(local_94,u_friendTimes_0076db78);
    local_84 = local_a4;
    local_80 = 0x10;
    puStack_38 = (undefined1 *)0x76d82c;
    FUN_0040e878(s__d__d_0076db6c,&local_8c,1);
    puStack_34 = (undefined4 *)0x76d840;
    FUN_0045a1e0(*(undefined4 *)(param_1 + 0x6dc),local_90);
    puStack_34 = &local_a8;
    local_8c = *(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x27c);
    local_88 = 0;
    puStack_38 = (undefined1 *)0x76d879;
    FUN_0040d0a8(*(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x25c),&local_b4);
    puStack_38 = (undefined1 *)0x76d88a;
    FUN_00405b74(&local_b0,local_b4);
    puStack_38 = (undefined1 *)0x76d8a2;
    (**(code **)(**(int **)PTR_DAT_00786460 + 0x24))(*(int **)PTR_DAT_00786460,local_b0,&local_ac);
    puStack_38 = (undefined1 *)0x76d8b2;
    local_a4[0] = (**(code **)(*local_ac + 0x34))(local_ac,u_strangerTimes_0076db94);
    local_84 = local_a4;
    local_80 = 0x10;
    puStack_38 = (undefined1 *)0x76d8e0;
    FUN_0040e878(s__d__d_0076db6c,&local_8c,1);
    puStack_34 = (undefined4 *)0x76d8f4;
    FUN_0045a1e0(*(undefined4 *)(param_1 + 0x6e0),local_a8);
  }
  else {
    puStack_34 = (undefined4 *)0x76d906;
    puStack_28 = local_74 + 0x70;
    local_1c = local_74 + 0x70;
    FUN_0045a1e0(*(undefined4 *)(param_1 + 0x6bc),0);
    puStack_34 = (undefined4 *)0x76d916;
    FUN_0045a1e0(*(undefined4 *)(param_1 + 0x6b0),0);
    puStack_34 = (undefined4 *)0x76d926;
    FUN_0045a1e0(*(undefined4 *)(param_1 + 0x6dc),0);
    puStack_34 = (undefined4 *)0x76d936;
    FUN_0045a1e0(*(undefined4 *)(param_1 + 0x6e0),0);
  }
  puStack_34 = (undefined4 *)0x76d94a;
  FUN_00496674(*(undefined4 *)(*(int *)(param_1 + 0x6c0) + 0x22c));
  puStack_38 = &LAB_0076dab5;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  puStack_40 = (undefined1 *)0x76d969;
  puStack_34 = (undefined4 *)(local_74 + 0x70);
  (**(code **)(**(int **)(param_1 + 0x6c0) + 0xd8))();
  if (param_2 == *(int *)PTR_DAT_0078692c) {
    local_44 = &LAB_0076da74;
    uStack_48 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_48;
    uStack_4c = 0x76d996;
    puStack_40 = local_74 + 0x70;
    iVar3 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_0078692c + 600));
    if (-1 < iVar3 + -1) {
      iVar4 = 0;
      do {
        uStack_4c = 0x76d9b8;
        iVar2 = FUN_004964f8(*(undefined4 *)(*(int *)(param_1 + 0x6c0) + 0x22c));
        uStack_4c = 0x76d9d5;
        FUN_00496048(iVar2,*(int *)(*(int *)PTR_DAT_0078692c + 600) + iVar4 * 0x68);
        uStack_4c = 0x76d9e3;
        FUN_0040d0a8(iVar4 + 1,&local_b8);
        uStack_4c = 0x76d9f0;
        FUN_00495f98(iVar2,local_b8);
        uStack_4c = 0x76da12;
        FUN_0040616c(local_74,*(int *)(*(int *)PTR_DAT_0078692c + 600) + iVar4 * 0x68,
                     PTR_DAT_006eb710);
        uStack_4c = 0x76da20;
        FUN_0040d0a8(local_6c,&local_bc);
        uStack_4c = 0x76da2e;
        (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),local_bc);
        if ((char)local_44 == '\0') {
          uStack_4c = 0x76da4e;
          (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),local_1c);
        }
        else {
          uStack_4c = 0x76da41;
          (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),&LAB_0076dbb8);
        }
        uStack_4c = 0x76da58;
        (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),0);
        uStack_4c = 0x76da62;
        (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),0);
        iVar4 = iVar4 + 1;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
    }
    *in_FS_OFFSET = uStack_48;
  }
  puStack_40 = (undefined1 *)0x76da93;
  FUN_006e60a0(PTR_DAT_006cc700,*(undefined4 *)(param_1 + 0x6c0),1);
  puVar1 = puStack_34;
  *in_FS_OFFSET = uStack_3c;
  puStack_34 = (undefined4 *)&LAB_0076dabc;
  puStack_38 = (undefined1 *)0x76dab4;
  FUN_00496850(*(undefined4 *)(*(int *)(param_1 + 0x6c0) + 0x22c),uStack_3c,puVar1);
  return;
}

