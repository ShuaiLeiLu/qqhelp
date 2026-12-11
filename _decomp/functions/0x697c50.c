// rea decompile_all
// name: FUN_00697c50
// address: 0x697c50
// body: available
// range: 0x697c50-0x697e61 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x697c6e (push 0x697eb5 followed by fs-segment stack chaining); handler 0x697eb5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x697c81 (push 0x697e73 followed by fs-segment stack chaining); handler 0x697e73 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x697c9e (push 0x697e62 followed by fs-segment stack chaining); handler 0x697e62 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00697c50(void)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  undefined4 unaff_EBX;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *local_38;
  undefined4 local_34;
  undefined1 *local_30;
  undefined1 *local_2c;
  undefined4 local_28;
  undefined1 *local_24;
  undefined4 local_20;
  undefined4 local_10;
  int *local_c;
  undefined4 local_8;
  
  local_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 6;
  do {
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_24 = &LAB_00697eb5;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_8 = 0;
  local_30 = &LAB_00697e73;
  local_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_34;
  local_38 = (undefined1 *)0x697c90;
  local_c = (int *)FUN_0040437c(PTR_PTR_00426744,1);
  puStack_3c = &LAB_00697e62;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  local_38 = (undefined1 *)((int)register0x00000010 + -4);
  uVar2 = FUN_0058f038(*(undefined4 *)(in_stack_00000004 + -4));
  piVar3 = (int *)FUN_00589780(uVar2,s_animals_00697ed0);
  uVar2 = (**(code **)(*piVar3 + 0x38))(piVar3,*(undefined4 *)(in_stack_00000004 + -8));
  uVar2 = FUN_00589780(uVar2,s_nextTime_00697ee0);
  uVar2 = FUN_00589434(uVar2,s_value_00697ef4);
  FUN_00589674(uVar2,(int)register0x00000010 + -0x14);
  FUN_00405564(&local_10,unaff_EBX);
  FUN_0042b0d4(local_c,local_10);
  (**(code **)(*local_c + 0xc))(local_c,5,(int)register0x00000010 + -0x18);
  local_8 = FUN_0040d214(unaff_ESI);
  (**(code **)(*local_c + 0xc))(local_c,3,(int)register0x00000010 + -0x1c);
  iVar4 = FUN_0040d214(unaff_EDI);
  (**(code **)(*local_c + 0xc))(local_c,4,&local_20);
  iVar5 = FUN_0040d214(local_20);
  *(int *)(in_stack_00000004 + -0xc) = iVar4 + iVar5;
  if (*(int *)(in_stack_00000004 + -0xc) < 1) {
    *(undefined4 *)
     (*(int *)(*(int *)(in_stack_00000004 + -0x10) + 4) + 0x40 +
     *(int *)(in_stack_00000004 + -8) * 0x90) = 0;
  }
  else {
    (**(code **)(*local_c + 0xc))(local_c,2,&local_24);
    local_28 = FUN_0040d214(local_24);
    uVar2 = FUN_0043d9a8();
    *(undefined4 *)
     (*(int *)(*(int *)(in_stack_00000004 + -0x10) + 4) + 0x40 +
     *(int *)(in_stack_00000004 + -8) * 0x90) = uVar2;
  }
  (**(code **)(*local_c + 0xc))(local_c,0,&local_2c);
  iVar4 = FUN_0040d214(local_2c);
  (**(code **)(*local_c + 0xc))(local_c,1,&local_30);
  iVar5 = FUN_0040d214(local_30);
  *(int *)(*(int *)(*(int *)(in_stack_00000004 + -0x10) + 4) + 0x3c +
          *(int *)(in_stack_00000004 + -8) * 0x90) = iVar4 + iVar5;
  (**(code **)(*local_c + 0xc))(local_c,3,&local_34);
  iVar4 = FUN_0040d214(local_34);
  (**(code **)(*local_c + 0xc))(local_c,4,&local_38);
  iVar5 = FUN_0040d214(local_38);
  puVar1 = local_38;
  *(int *)(*(int *)(*(int *)(in_stack_00000004 + -0x10) + 4) + 0x38 +
          *(int *)(in_stack_00000004 + -8) * 0x90) = iVar4 + iVar5;
  *in_FS_OFFSET = uStack_40;
  local_38 = &LAB_00697e69;
  puStack_3c = (undefined1 *)0x697e61;
  FUN_004043ac(local_c,uStack_40,puVar1);
  return;
}

