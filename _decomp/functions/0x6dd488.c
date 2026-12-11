// rea decompile_all
// name: FUN_006dd488
// address: 0x6dd488
// body: available
// range: 0x6dd488-0x6dd620 inclusive
// range: 0x6dd639-0x6dd752 inclusive
// range: 0x6dd76b-0x6dd780 inclusive
// range: 0x6dd78b-0x6dd7a5 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6dd4a7 (push 0x6dd7a6 followed by fs-segment stack chaining); handler 0x6dd7a6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6dd4b5 (push 0x6dd781 followed by fs-segment stack chaining); handler 0x6dd781 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6dd522 (push 0x6dd621 followed by fs-segment stack chaining); handler 0x6dd621 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6dd691 (push 0x6dd753 followed by fs-segment stack chaining); handler 0x6dd753 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006dd488(void)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  undefined4 uVar3;
  int *piVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  local_1c = 0;
  local_18 = 0;
  local_14 = 0;
  puStack_30 = &LAB_006dd7a6;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_3c = &LAB_006dd781;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  puVar2 = (undefined1 *)((int)register0x00000010 + -4);
  if (*(int *)PTR_DAT_007864a4 == 0) {
    puStack_44 = (undefined1 *)0x6dd4ce;
    uVar3 = FUN_0040437c(PTR_PTR_004260e0,1);
    *(undefined4 *)PTR_DAT_007864a4 = uVar3;
    puVar1 = puStack_38;
    puVar2 = puStack_2c;
  }
  puStack_2c = puVar2;
  puStack_38 = puVar1;
  puStack_44 = (undefined1 *)0x6dd4e1;
  uVar3 = FUN_0058f038(*(undefined4 *)(in_stack_00000004 + -4));
  puStack_44 = (undefined1 *)0x6dd4eb;
  piVar4 = (int *)FUN_00589780(uVar3,s_flopCards_006dd7bc);
  puStack_44 = (undefined1 *)0x6dd4f0;
  iVar5 = (**(code **)(*piVar4 + 0x34))();
  if (-1 < iVar5 + -1) {
    local_c = 0;
    local_10 = iVar5;
    do {
      puStack_44 = (undefined1 *)0x6dd514;
      local_8 = (undefined4 *)FUN_0040637c(0x10,PTR_DAT_00699e08);
      puStack_48 = &LAB_006dd621;
      uStack_4c = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_4c;
      puStack_44 = (undefined1 *)((int)register0x00000010 + -4);
      uVar3 = FUN_0058f038(*(undefined4 *)(in_stack_00000004 + -4));
      piVar4 = (int *)FUN_00589780(uVar3,s_flopCards_006dd7bc);
      uVar3 = (**(code **)(*piVar4 + 0x38))(piVar4,local_c);
      piVar4 = (int *)FUN_00589434(uVar3,&PTR_DAT_006dd7d0);
      uVar3 = (**(code **)(*piVar4 + 0x100))();
      *local_8 = uVar3;
      uVar3 = FUN_0058f038(*(undefined4 *)(in_stack_00000004 + -4));
      piVar4 = (int *)FUN_00589780(uVar3,s_flopCards_006dd7bc);
      uVar3 = (**(code **)(*piVar4 + 0x38))(piVar4,local_c);
      uVar3 = FUN_00589434(uVar3,&DAT_006dd7dc);
      FUN_00589674(uVar3,&local_14);
      FUN_00405564(local_8 + 1,local_14);
      uVar3 = FUN_0058f038(*(undefined4 *)(in_stack_00000004 + -4));
      piVar4 = (int *)FUN_00589780(uVar3,s_flopCards_006dd7bc);
      uVar3 = (**(code **)(*piVar4 + 0x38))(piVar4,local_c);
      piVar4 = (int *)FUN_00589434(uVar3,&DAT_006dd7ec);
      uVar3 = (**(code **)(*piVar4 + 0x100))();
      local_8[2] = uVar3;
      uVar3 = FUN_0058f038(*(undefined4 *)(in_stack_00000004 + -4));
      piVar4 = (int *)FUN_00589780(uVar3,s_flopCards_006dd7bc);
      uVar3 = (**(code **)(*piVar4 + 0x38))(piVar4,local_c);
      uVar3 = FUN_00589434(uVar3,&DAT_006dd7f8);
      FUN_00589674(uVar3,&local_18);
      FUN_00405564(local_8 + 3,local_18);
      FUN_00428b94(*(undefined4 *)PTR_DAT_007864a4,local_8);
      *in_FS_OFFSET = uStack_4c;
      local_c = local_c + 1;
      local_10 = local_10 + -1;
    } while (local_10 != 0);
  }
  puStack_44 = (undefined1 *)0x6dd650;
  uVar3 = FUN_0058f038(*(undefined4 *)(in_stack_00000004 + -4));
  puStack_44 = (undefined1 *)0x6dd65a;
  piVar4 = (int *)FUN_00589780(uVar3,s_flopGifts_006dd804);
  puStack_44 = (undefined1 *)0x6dd65f;
  iVar5 = (**(code **)(*piVar4 + 0x34))();
  if (-1 < iVar5 + -1) {
    local_c = 0;
    local_10 = iVar5;
    do {
      puStack_44 = (undefined1 *)0x6dd683;
      local_8 = (undefined4 *)FUN_0040637c(0x10,PTR_DAT_00699e08);
      puStack_48 = &LAB_006dd753;
      uStack_4c = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_4c;
      puStack_44 = (undefined1 *)((int)register0x00000010 + -4);
      uVar3 = FUN_0058f038(*(undefined4 *)(in_stack_00000004 + -4));
      piVar4 = (int *)FUN_00589780(uVar3,s_flopGifts_006dd804);
      uVar3 = (**(code **)(*piVar4 + 0x38))(piVar4,local_c);
      piVar4 = (int *)FUN_00589434(uVar3,&DAT_006dd818);
      uVar3 = (**(code **)(*piVar4 + 0x100))();
      *local_8 = uVar3;
      uVar3 = FUN_0058f038(*(undefined4 *)(in_stack_00000004 + -4));
      piVar4 = (int *)FUN_00589780(uVar3,s_flopGifts_006dd804);
      uVar3 = (**(code **)(*piVar4 + 0x38))(piVar4,local_c);
      uVar3 = FUN_00589434(uVar3,&DAT_006dd7dc);
      FUN_00589674(uVar3,&local_1c);
      FUN_00405564(local_8 + 1,local_1c);
      uVar3 = FUN_0058f038(*(undefined4 *)(in_stack_00000004 + -4));
      piVar4 = (int *)FUN_00589780(uVar3,s_flopGifts_006dd804);
      uVar3 = (**(code **)(*piVar4 + 0x38))(piVar4,local_c);
      piVar4 = (int *)FUN_00589434(uVar3,&DAT_006dd7ec);
      uVar3 = (**(code **)(*piVar4 + 0x100))();
      local_8[2] = uVar3;
      FUN_00428b94(*(undefined4 *)PTR_DAT_007864a4,local_8);
      *in_FS_OFFSET = uStack_4c;
      local_c = local_c + 1;
      local_10 = local_10 + -1;
    } while (local_10 != 0);
  }
  puVar1 = puStack_2c;
  *in_FS_OFFSET = uStack_40;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_006dd7ad;
  puStack_30 = (undefined1 *)0x6dd7a5;
  FUN_00405a00(&local_1c,3,puVar1);
  return;
}

