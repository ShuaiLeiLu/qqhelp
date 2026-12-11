// rea decompile_all
// name: FUN_006865e4
// address: 0x6865e4
// body: available
// range: 0x6865e4-0x686770 inclusive
// range: 0x68677b-0x68679c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x686603 (push 0x6867bf followed by fs-segment stack chaining); handler 0x6867bf lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x68663b (push 0x68679d followed by fs-segment stack chaining); handler 0x68679d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x686649 (push 0x686771 followed by fs-segment stack chaining); handler 0x686771 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006865e4(int param_1)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = 0;
  local_10 = 0;
  puStack_28 = &LAB_006867bf;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  iVar5 = 0;
  puStack_30 = (undefined1 *)0x68661a;
  local_8 = param_1;
  iVar3 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x63c));
  puStack_30 = (undefined1 *)0x686630;
  FUN_00496674(*(undefined4 *)(*(int *)(local_8 + 0x328) + 0x22c));
  puStack_34 = &LAB_0068679d;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  puStack_40 = &LAB_00686771;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(**(int **)(local_8 + 0x328) + 0xd8))();
  if (-1 < iVar3 + -1) {
    iVar4 = 0;
    local_c = iVar3;
    do {
      FUN_0047a738(*(undefined4 *)PTR_DAT_007870d0);
      FUN_0040d0a8(iVar4 + 1,&local_10);
      (**(code **)(**(int **)(local_8 + 0x328) + 0xd4))
                (*(int **)(local_8 + 0x328),local_10,
                 *(int *)(*(int *)PTR_DAT_0078692c + 0x63c) + iVar4 * 8);
      iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x328) + 0x22c),iVar5);
      (**(code **)(**(int **)(iVar3 + 8) + 0x38))
                (*(int **)(iVar3 + 8),
                 *(undefined4 *)
                  (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x63c) + iVar4 * 8) + 4));
      FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x63c) + 4 + iVar4 * 8),
                   &local_14);
      uVar2 = local_14;
      iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x328) + 0x22c),iVar5);
      (**(code **)(**(int **)(iVar3 + 8) + 0x38))(*(int **)(iVar3 + 8),uVar2);
      iVar3 = FUN_00496590(*(undefined4 *)(*(int *)(local_8 + 0x328) + 0x22c),iVar5);
      (**(code **)(**(int **)(iVar3 + 8) + 0x38))
                (*(int **)(iVar3 + 8),
                 *(undefined4 *)
                  (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x63c) + iVar4 * 8) + 0xc));
      iVar5 = iVar5 + 1;
      iVar4 = iVar4 + 1;
      local_c = local_c + -1;
    } while (local_c != 0);
  }
  FUN_006e60a0(PTR_DAT_006cc700,*(undefined4 *)(local_8 + 0x328),0);
  puVar1 = puStack_30;
  *in_FS_OFFSET = uStack_44;
  *in_FS_OFFSET = uStack_38;
  puStack_30 = &LAB_006867a4;
  puStack_34 = (undefined1 *)0x68679c;
  FUN_00496850(*(undefined4 *)(*(int *)(local_8 + 0x328) + 0x22c),uStack_38,puVar1);
  return;
}

