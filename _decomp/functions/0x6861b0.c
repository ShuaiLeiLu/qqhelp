// rea decompile_all
// name: FUN_006861b0
// address: 0x6861b0
// body: available
// range: 0x6861b0-0x686335 inclusive
// range: 0x686340-0x686361 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6861cc (push 0x686384 followed by fs-segment stack chaining); handler 0x686384 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6861ee (push 0x686362 followed by fs-segment stack chaining); handler 0x686362 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6861fc (push 0x686336 followed by fs-segment stack chaining); handler 0x686336 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006861b0(int param_1)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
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
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  puStack_30 = &LAB_00686384;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_38 = (undefined1 *)0x6861e3;
  local_8 = param_1;
  FUN_00496674(*(undefined4 *)(*(int *)(param_1 + 0x314) + 0x22c));
  puStack_3c = &LAB_00686362;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  puStack_48 = &LAB_00686336;
  uStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_4c;
  puStack_44 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(**(int **)(local_8 + 0x314) + 0xd8))();
  iVar2 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x640));
  if (-1 < iVar2 + -1) {
    iVar3 = 0;
    local_c = iVar2;
    do {
      FUN_0047a738(*(undefined4 *)PTR_DAT_007870d0);
      iVar2 = FUN_004964f8(*(undefined4 *)(*(int *)(local_8 + 0x314) + 0x22c));
      FUN_00496048(iVar2,*(int *)(*(int *)PTR_DAT_0078692c + 0x640) + iVar3 * 0xc);
      FUN_0040d0a8(iVar3 + 1,&local_10);
      FUN_00495f98(iVar2,local_10);
      (**(code **)(**(int **)(iVar2 + 8) + 0x38))
                (*(int **)(iVar2 + 8),
                 *(undefined4 *)
                  (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x640) + iVar3 * 0xc) + 4));
      FUN_0040d0a8(*(undefined4 *)
                    (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x640) + iVar3 * 0xc) + 8),
                   &local_14);
      (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),local_14);
      FUN_0040d0a8(*(undefined4 *)
                    (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x640) + iVar3 * 0xc) + 0x60),
                   &local_18);
      (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),local_18);
      FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x640) + 8 + iVar3 * 0xc),
                   &local_1c);
      (**(code **)(**(int **)(iVar2 + 8) + 0x38))(*(int **)(iVar2 + 8),local_1c);
      iVar3 = iVar3 + 1;
      local_c = local_c + -1;
    } while (local_c != 0);
  }
  FUN_006e60a0(PTR_DAT_006cc700,*(undefined4 *)(local_8 + 0x314),0);
  puVar1 = puStack_38;
  *in_FS_OFFSET = uStack_4c;
  *in_FS_OFFSET = uStack_40;
  puStack_38 = &LAB_00686369;
  puStack_3c = (undefined1 *)0x686361;
  FUN_00496850(*(undefined4 *)(*(int *)(local_8 + 0x314) + 0x22c),uStack_40,puVar1);
  return;
}

