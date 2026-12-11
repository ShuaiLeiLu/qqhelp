// rea decompile_all
// name: FUN_00692c68
// address: 0x692c68
// body: available
// range: 0x692c68-0x692de7 inclusive
// range: 0x692df2-0x692e13 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x692c82 (push 0x692e36 followed by fs-segment stack chaining); handler 0x692e36 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x692ca4 (push 0x692e14 followed by fs-segment stack chaining); handler 0x692e14 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x692cb2 (push 0x692de8 followed by fs-segment stack chaining); handler 0x692de8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00692c68(int param_1)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  local_10 = 0;
  puStack_24 = &LAB_00692e36;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  puStack_2c = (undefined1 *)0x692c99;
  local_8 = param_1;
  FUN_00496674(*(undefined4 *)(*(int *)(param_1 + 0x310) + 0x22c));
  puStack_30 = &LAB_00692e14;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_3c = &LAB_00692de8;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(**(int **)(local_8 + 0x310) + 0xd8))();
  iVar3 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_00786c48 + 0x1c8));
  if (-1 < iVar3 + -1) {
    iVar5 = 0;
    do {
      FUN_0047a738(*(undefined4 *)PTR_DAT_007870d0);
      FUN_0040d0a8(iVar5 + 1,&local_c);
      (**(code **)(**(int **)(local_8 + 0x310) + 0xd4))
                (*(int **)(local_8 + 0x310),local_c,
                 *(int *)(*(int *)PTR_DAT_00786c48 + 0x1c8) + iVar5 * 8);
      iVar4 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x310) + 0x22c),iVar5);
      (**(code **)(**(int **)(iVar4 + 8) + 0x38))
                (*(int **)(iVar4 + 8),
                 *(undefined4 *)
                  (*(int *)(*(int *)(*(int *)PTR_DAT_00786c48 + 0x1c8) + iVar5 * 8) + 4));
      FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)PTR_DAT_00786c48 + 0x1c8) + 4 + iVar5 * 8),
                   &local_10);
      uVar2 = local_10;
      iVar4 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x310) + 0x22c),iVar5);
      (**(code **)(**(int **)(iVar4 + 8) + 0x38))(*(int **)(iVar4 + 8),uVar2);
      iVar4 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x310) + 0x22c),iVar5);
      (**(code **)(**(int **)(iVar4 + 8) + 0x38))
                (*(int **)(iVar4 + 8),
                 *(undefined4 *)
                  (*(int *)(*(int *)(*(int *)PTR_DAT_00786c48 + 0x1c8) + iVar5 * 8) + 0xc));
      iVar5 = iVar5 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  FUN_006e60a0(PTR_DAT_006cc700,*(undefined4 *)(local_8 + 0x310),0);
  puVar1 = puStack_2c;
  *in_FS_OFFSET = uStack_40;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_00692e1b;
  puStack_30 = (undefined1 *)0x692e13;
  FUN_00496850(*(undefined4 *)(*(int *)(local_8 + 0x310) + 0x22c),uStack_34,puVar1);
  return;
}

