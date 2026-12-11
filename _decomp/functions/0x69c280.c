// rea decompile_all
// name: FUN_0069c280
// address: 0x69c280
// body: available
// range: 0x69c280-0x69c4c0 inclusive
// range: 0x69c4cb-0x69c509 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x69c2a3 (push 0x69c50a followed by fs-segment stack chaining); handler 0x69c50a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x69c2b1 (push 0x69c4c1 followed by fs-segment stack chaining); handler 0x69c4c1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0069c280(void)

{
  undefined1 uVar1;
  undefined4 uVar2;
  int iVar3;
  int *piVar4;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  float10 in_ST1;
  float10 in_ST2;
  int in_stack_00000004;
  undefined1 local_9c [16];
  undefined1 local_8c [16];
  undefined1 local_7c [16];
  undefined1 local_6c [16];
  undefined1 local_5c [16];
  undefined1 local_4c [16];
  undefined1 local_3c [8];
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined1 *local_2c;
  undefined1 *local_28;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined4 uStack_1c;
  undefined4 local_8;
  
  uStack_1c = local_3c + 0x38;
  local_28 = local_3c + 0x38;
  iVar3 = 0x13;
  do {
    local_8 = 0;
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  piVar4 = (int *)(in_stack_00000004 + -8);
  puStack_20 = &LAB_0069c50a;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  local_2c = &LAB_0069c4c1;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  uStack_34 = 0x69c2c7;
  FUN_00640458(*(undefined4 *)(in_stack_00000004 + -4),&PTR_LAB_0069c520,local_3c + 0x24);
  uStack_34 = 0x69c2d2;
  FUN_0041eae4(&local_8,local_3c + 0x24);
  uStack_34 = 0x69c2da;
  iVar3 = FUN_0040559c(local_8);
  if (iVar3 < 8) {
    uStack_34 = 0x69c351;
    FUN_00640458(*(undefined4 *)(in_stack_00000004 + -4),&PTR_LAB_0069c520,local_3c);
    uStack_34 = 0x69c359;
    uVar1 = FUN_0041c184(local_3c);
    *(undefined1 *)(*(int *)(*piVar4 + 0x68) + *(int *)(in_stack_00000004 + -0xc) * 0x48) = uVar1;
  }
  else {
    uStack_34 = 0x69c2f2;
    FUN_00640458(*(undefined4 *)(in_stack_00000004 + -4),&PTR_LAB_0069c520,&local_28);
    uStack_34 = 0x69c2fa;
    iVar3 = FUN_0041c184(&local_28);
    local_2c = (undefined1 *)(iVar3 % 100000);
    *(double *)(*(int *)(*piVar4 + 0x68) + 0x18 + *(int *)(in_stack_00000004 + -0xc) * 0x48) =
         (double)(int)local_2c;
    *(char *)(*(int *)(*piVar4 + 0x68) + *(int *)(in_stack_00000004 + -0xc) * 0x48) =
         (char)(iVar3 / 100000) + -100;
  }
  uStack_34 = 0x69c37d;
  FUN_00640458(*(undefined4 *)(in_stack_00000004 + -4),s_AnimalID_0069c52c,local_4c);
  uStack_34 = 0x69c385;
  iVar3 = FUN_0041c184(local_4c);
  if (100000 < iVar3) {
    *(undefined1 *)(*(int *)(*piVar4 + 0x68) + 0x10 + *(int *)(in_stack_00000004 + -0xc) * 0x48) = 1
    ;
    *(undefined1 *)(*piVar4 + 0xcc) = 1;
    iVar3 = iVar3 + -100000;
  }
  uStack_34 = 0x69c3bf;
  uVar2 = FUN_00698d4c(*(undefined4 *)PTR_DAT_007871f4,iVar3);
  *(undefined4 *)(*(int *)(*piVar4 + 0x68) + 4 + *(int *)(in_stack_00000004 + -0xc) * 0x48) = uVar2;
  uStack_34 = 0x69c3e4;
  FUN_00640458(*(undefined4 *)(in_stack_00000004 + -4),s_NowStatus_0069c540,local_5c);
  uStack_34 = 0x69c3ec;
  uVar1 = FUN_0041c184(local_5c);
  *(undefined1 *)(*(int *)(*piVar4 + 0x68) + 8 + *(int *)(in_stack_00000004 + -0xc) * 0x48) = uVar1;
  uStack_34 = 0x69c411;
  FUN_00640458(*(undefined4 *)(in_stack_00000004 + -4),s_NextStatus_0069c554,local_6c);
  uStack_34 = 0x69c419;
  uVar1 = FUN_0041c184(local_6c);
  *(undefined1 *)(*(int *)(*piVar4 + 0x68) + 9 + *(int *)(in_stack_00000004 + -0xc) * 0x48) = uVar1;
  uStack_34 = 0x69c43e;
  FUN_00640458(*(undefined4 *)(in_stack_00000004 + -4),s_HarvestTime_0069c568,local_7c);
  uStack_34 = 0x69c446;
  FUN_0041dad4(local_7c);
  *(double *)(*(int *)(*piVar4 + 0x68) + 0x20 + *(int *)(in_stack_00000004 + -0xc) * 0x48) =
       (double)in_ST0;
  uStack_34 = 0x69c46f;
  FUN_00640458(*(undefined4 *)(in_stack_00000004 + -4),s_UpdateTime_0069c57c,local_8c);
  uStack_34 = 0x69c47a;
  FUN_0041dad4(local_8c);
  *(double *)(*(int *)(*piVar4 + 0x68) + 0x40 + *(int *)(in_stack_00000004 + -0xc) * 0x48) =
       (double)in_ST1;
  uStack_34 = 0x69c4a3;
  FUN_00640458(*(undefined4 *)(in_stack_00000004 + -4),s_UpdateTime_0069c57c,local_9c);
  uStack_34 = 0x69c4ae;
  FUN_0041dad4(local_9c);
  *(double *)(*piVar4 + 0x98) = (double)in_ST2;
  *in_FS_OFFSET = uStack_30;
  *in_FS_OFFSET = uStack_24;
  uStack_1c = &LAB_0069c511;
  puStack_20 = (undefined1 *)0x69c4ee;
  FUN_00405f54(local_9c,PTR_DAT_00401160,7);
  puStack_20 = (undefined1 *)0x69c501;
  FUN_00405f54(&local_28,PTR_DAT_00401160,2);
  puStack_20 = (undefined1 *)0x69c509;
  FUN_004052dc(&local_8);
  return;
}

