// rea decompile_all
// name: FUN_006823b4
// address: 0x6823b4
// body: available
// range: 0x6823b4-0x6824ff inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6823d0 (push 0x682531 followed by fs-segment stack chaining); handler 0x682531 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6823de (push 0x682511 followed by fs-segment stack chaining); handler 0x682511 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x682422 (push 0x682500 followed by fs-segment stack chaining); handler 0x682500 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006823b4(int param_1)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  puStack_20 = &LAB_00682531;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puStack_2c = &LAB_00682511;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_34 = (undefined1 *)0x6823e9;
  local_8 = param_1;
  iVar2 = FUN_00668b9c(param_1);
  if (iVar2 == 0) {
    puStack_34 = (undefined1 *)0x6823f5;
    FUN_00668e40(local_8);
  }
  *(undefined4 *)(*(int *)(local_8 + 0x9f8) + 0xc) = 0;
  puStack_34 = (undefined1 *)0x682417;
  FUN_0042a12c(*(undefined4 *)(*(int *)(local_8 + 0x9dc) + 0x23c));
  puStack_38 = &LAB_00682500;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(**(int **)(local_8 + 0x9dc) + 0xd8))();
  iVar2 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_0078692c + 0xa4));
  if (-1 < iVar2 + -1) {
    iVar3 = 0;
    do {
      FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)PTR_DAT_0078692c + 0xa4) + iVar3 * 0x68),
                   &local_c);
      FUN_004055a4(&local_c,&LAB_00682548);
      (**(code **)(**(int **)(local_8 + 0x9dc) + 0xd4))
                (*(int **)(local_8 + 0x9dc),local_c,
                 *(int *)(*(int *)PTR_DAT_0078692c + 0xa4) + iVar3 * 0x68);
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  iVar2 = (**(code **)(**(int **)(*(int *)(local_8 + 0x9dc) + 0x23c) + 0x14))();
  if (0 < iVar2) {
    (**(code **)(**(int **)(local_8 + 0x9dc) + 0xd0))(*(int **)(local_8 + 0x9dc),0);
    FUN_00680b70(local_8,*(undefined4 *)(local_8 + 0x9dc));
  }
  puVar1 = puStack_34;
  *in_FS_OFFSET = uStack_3c;
  puStack_34 = &LAB_00682507;
  puStack_38 = (undefined1 *)0x6824ff;
  FUN_0042a1e8(*(undefined4 *)(*(int *)(local_8 + 0x9dc) + 0x23c),uStack_3c,puVar1);
  return;
}

