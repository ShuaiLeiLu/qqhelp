// rea decompile_all
// name: FUN_00689128
// address: 0x689128
// body: available
// range: 0x689128-0x6892f6 inclusive
// range: 0x689301-0x689322 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x68914d (push 0x68934d followed by fs-segment stack chaining); handler 0x68934d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x68916f (push 0x689323 followed by fs-segment stack chaining); handler 0x689323 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x68917d (push 0x6892f7 followed by fs-segment stack chaining); handler 0x6892f7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00689128(int param_1)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_54;
  undefined1 *puStack_50;
  undefined1 *puStack_4c;
  undefined4 uStack_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  int local_18;
  int local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  local_24 = 0;
  local_20 = 0;
  local_1c = 0;
  local_10 = 0;
  puStack_38 = &LAB_0068934d;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  puStack_40 = (undefined1 *)0x689164;
  local_8 = param_1;
  FUN_00496674(*(undefined4 *)(*(int *)(param_1 + 0x36c) + 0x22c));
  puStack_44 = &LAB_00689323;
  uStack_48 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_48;
  puStack_50 = &LAB_006892f7;
  uStack_54 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_54;
  puStack_4c = (undefined1 *)((int)register0x00000010 + -4);
  puStack_40 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(**(int **)(local_8 + 0x36c) + 0xd8))();
  iVar2 = FUN_00406858(*(undefined4 *)PTR_DAT_007873e0);
  if (-1 < iVar2 + -1) {
    iVar4 = 0;
    local_14 = iVar2;
    do {
      FUN_0047a738(*(undefined4 *)PTR_DAT_007870d0);
      local_c = FUN_004964f8(*(undefined4 *)(*(int *)(local_8 + 0x36c) + 0x22c));
      FUN_00496048(local_c,*(int *)PTR_DAT_007873e0 + iVar4 * 0x18);
      FUN_00495f98(local_c,*(undefined4 *)(*(int *)PTR_DAT_007873e0 + 4 + iVar4 * 0x18));
      FUN_0040d0a8(*(undefined4 *)(*(int *)PTR_DAT_007873e0 + 8 + iVar4 * 0x18),&local_1c);
      (**(code **)(**(int **)(local_c + 8) + 0x38))(*(int **)(local_c + 8),local_1c);
      FUN_0040d0a8(*(undefined4 *)(*(int *)PTR_DAT_007873e0 + 0x10 + iVar4 * 0x18),&local_20);
      (**(code **)(**(int **)(local_c + 8) + 0x38))(*(int **)(local_c + 8),local_20);
      FUN_004052dc(&local_10);
      iVar2 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_007873e0 + 0x14 + iVar4 * 0x18));
      if (-1 < iVar2 + -1) {
        iVar3 = 0;
        local_18 = iVar2;
        do {
          if ((iVar3 == 0) &&
             (iVar2 = **(int **)(*(int *)PTR_DAT_007873e0 + 0x14 + iVar4 * 0x18), -1 < iVar2 + -1))
          {
            do {
              FUN_004055a4(&local_10,&DAT_00689364);
              iVar2 = iVar2 + -1;
            } while (iVar2 != 0);
          }
          FUN_0040d0a8(*(undefined4 *)
                        (*(int *)(*(int *)PTR_DAT_007873e0 + 0x14 + iVar4 * 0x18) + iVar3 * 4),
                       &local_24);
          FUN_0040565c(&local_10,3);
          iVar3 = iVar3 + 1;
          local_18 = local_18 + -1;
        } while (local_18 != 0);
      }
      (**(code **)(**(int **)(local_c + 8) + 0x38))(*(int **)(local_c + 8),local_10);
      iVar4 = iVar4 + 1;
      local_14 = local_14 + -1;
    } while (local_14 != 0);
  }
  FUN_006e60a0(PTR_DAT_006cc700,*(undefined4 *)(local_8 + 0x36c),0);
  puVar1 = puStack_40;
  *in_FS_OFFSET = uStack_54;
  *in_FS_OFFSET = uStack_48;
  puStack_40 = &LAB_0068932a;
  puStack_44 = (undefined1 *)0x689322;
  FUN_00496850(*(undefined4 *)(*(int *)(local_8 + 0x36c) + 0x22c),uStack_48,puVar1);
  return;
}

