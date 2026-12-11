// rea decompile_all
// name: FUN_00685944
// address: 0x685944
// body: available
// range: 0x685944-0x685d64 inclusive
// range: 0x685d6f-0x685d90 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x685966 (push 0x685db3 followed by fs-segment stack chaining); handler 0x685db3 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x685988 (push 0x685d91 followed by fs-segment stack chaining); handler 0x685d91 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x685996 (push 0x685d65 followed by fs-segment stack chaining); handler 0x685d65 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00685944(int param_1)

{
  undefined *puVar1;
  undefined1 *puVar2;
  undefined4 uVar3;
  char cVar4;
  int iVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar7;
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
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  puVar1 = PTR_DAT_0078692c;
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  puStack_30 = &LAB_00685db3;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_38 = (undefined1 *)0x68597d;
  local_8 = param_1;
  FUN_00496674(*(undefined4 *)(*(int *)(param_1 + 0x340) + 0x22c));
  puStack_3c = &LAB_00685d91;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  puStack_48 = &LAB_00685d65;
  uStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_4c;
  puStack_44 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  iVar5 = FUN_00406858(*(undefined4 *)(*(int *)puVar1 + 0x13c));
  (**(code **)(**(int **)(local_8 + 0x340) + 0xd8))();
  if (-1 < iVar5 + -1) {
    iVar6 = 0;
    local_c = iVar5;
    do {
      FUN_0047a738(*(undefined4 *)PTR_DAT_007870d0);
      (**(code **)(**(int **)(local_8 + 0x340) + 0xd4))
                (*(int **)(local_8 + 0x340),0,*(int *)(*(int *)puVar1 + 0x13c) + iVar6 * 8);
      iVar5 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x340) + 0x22c),iVar6);
      (**(code **)(**(int **)(iVar5 + 8) + 0x38))
                (*(int **)(iVar5 + 8),
                 *(undefined4 *)(*(int *)(*(int *)(*(int *)puVar1 + 0x13c) + iVar6 * 8) + 0x10));
      cVar4 = FUN_006c29c4(*(undefined4 *)PTR_DAT_00787630,
                           **(undefined4 **)(*(int *)(*(int *)puVar1 + 0x13c) + iVar6 * 8));
      if ((cVar4 == '\0') &&
         (*(char *)(*(int *)(*(int *)(*(int *)puVar1 + 0x13c) + iVar6 * 8) + 0x27) == '\0')) {
        iVar5 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x340) + 0x22c),iVar6);
        (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),0);
      }
      else {
        iVar5 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x340) + 0x22c),iVar6);
        (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),&DAT_00685dcc);
      }
      cVar4 = FUN_006c2864(*(undefined4 *)PTR_DAT_00787630,
                           **(undefined4 **)(*(int *)(*(int *)puVar1 + 0x13c) + iVar6 * 8));
      uVar7 = cVar4 == '\0';
      if ((bool)uVar7) {
        iVar5 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x340) + 0x22c),iVar6);
        uVar7 = 1;
        (**(code **)(**(int **)(iVar5 + 8) + 0x38))();
      }
      else {
        iVar5 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x340) + 0x22c),iVar6);
        (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),&DAT_00685dcc);
      }
      FUN_004056e8(*(undefined4 *)(*(int *)(*(int *)(*(int *)puVar1 + 0x13c) + iVar6 * 8) + 0x148),
                   &LAB_00685dd8);
      if ((bool)uVar7) {
        iVar5 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x340) + 0x22c),iVar6);
        (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),0);
      }
      else {
        iVar5 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x340) + 0x22c),iVar6);
        (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),&DAT_00685dcc);
      }
      FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)(*(int *)puVar1 + 0x13c) + iVar6 * 8) + 0x14),
                   &local_10);
      uVar3 = local_10;
      iVar5 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x340) + 0x22c),iVar6);
      (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),uVar3);
      FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)(*(int *)puVar1 + 0x13c) + iVar6 * 8) + 0x150),
                   &local_14);
      uVar3 = local_14;
      iVar5 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x340) + 0x22c),iVar6);
      (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),uVar3);
      FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)(*(int *)puVar1 + 0x13c) + iVar6 * 8) + 0x54),
                   &local_18);
      uVar3 = local_18;
      iVar5 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x340) + 0x22c),iVar6);
      (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),uVar3);
      FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)puVar1 + 0x13c) + 4 + iVar6 * 8),&local_1c);
      uVar3 = local_1c;
      iVar5 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x340) + 0x22c),iVar6);
      (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),uVar3);
      if (*(char *)(*(int *)(*(int *)(*(int *)puVar1 + 0x13c) + iVar6 * 8) + 0x1d) == '\0') {
        iVar5 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x340) + 0x22c),iVar6);
        (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),0);
      }
      else {
        iVar5 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x340) + 0x22c),iVar6);
        (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),&DAT_00685dcc);
      }
      if (*(char *)(*(int *)(*(int *)(*(int *)puVar1 + 0x13c) + iVar6 * 8) + 0x1c) == '\0') {
        iVar5 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x340) + 0x22c),iVar6);
        (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),0);
      }
      else {
        iVar5 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x340) + 0x22c),iVar6);
        (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),&DAT_00685dcc);
      }
      if (*(char *)(*(int *)(*(int *)(*(int *)puVar1 + 0x13c) + iVar6 * 8) + 0x24) == '\0') {
        iVar5 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x340) + 0x22c),iVar6);
        (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),0);
      }
      else {
        iVar5 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x340) + 0x22c),iVar6);
        (**(code **)(**(int **)(iVar5 + 8) + 0x38))(*(int **)(iVar5 + 8),&DAT_00685dcc);
      }
      iVar6 = iVar6 + 1;
      local_c = local_c + -1;
    } while (local_c != 0);
  }
  FUN_006e60a0(PTR_DAT_006cc700,*(undefined4 *)(local_8 + 0x340),0);
  puVar2 = puStack_38;
  *in_FS_OFFSET = uStack_4c;
  *in_FS_OFFSET = uStack_40;
  puStack_38 = &LAB_00685d98;
  puStack_3c = (undefined1 *)0x685d90;
  FUN_00496850(*(undefined4 *)(*(int *)(local_8 + 0x340) + 0x22c),uStack_40,puVar2);
  return;
}

