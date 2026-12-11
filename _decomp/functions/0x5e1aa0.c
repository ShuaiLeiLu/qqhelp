// rea decompile_all
// name: FUN_005e1aa0
// address: 0x5e1aa0
// body: available
// range: 0x5e1aa0-0x5e1c4a inclusive
// range: 0x5e1ca5-0x5e1cbf inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e1ab7 (push 0x5e1cf0 followed by fs-segment stack chaining); handler 0x5e1cf0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e1b19 (push 0x5e1cc0 followed by fs-segment stack chaining); handler 0x5e1cc0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e1b27 (push 0x5e1c4b followed by fs-segment stack chaining); handler 0x5e1c4b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005e1aa0(void)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int *in_FS_OFFSET;
  int in_stack_00000004;
  int iStack_60;
  undefined1 *puStack_5c;
  int iStack_58;
  undefined1 *puStack_54;
  undefined1 *puStack_50;
  int iStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined *puStack_40;
  undefined4 uStack_3c;
  undefined4 *puStack_38;
  undefined *puStack_34;
  undefined4 *puStack_30;
  int iStack_2c;
  undefined1 *puStack_28;
  int iStack_24;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  iStack_24 = (int)register0x00000010 + -4;
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  puStack_28 = &LAB_005e1cf0;
  iStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_2c;
  puStack_30 = &local_8;
  puStack_34 = &DAT_005e1d08;
  puStack_38 = &local_10;
  uStack_3c = 0x5e1adc;
  FUN_005be668(*(undefined4 *)(*(int *)(in_stack_00000004 + -8) + 0x4c),s_boundary_005e1d14,3);
  uStack_3c = local_10;
  puStack_40 = &DAT_005e1d08;
  uStack_44 = 0x5e1af1;
  FUN_0040565c(&local_c,3);
  uStack_44 = 0x5e1afd;
  FUN_005996b8(local_c,0,0);
  uStack_44 = 0;
  uStack_48 = 0;
  iStack_4c = 0x5e1b0e;
  (**(code **)(**(int **)(in_stack_00000004 + -4) + 0x34))(*(int **)(in_stack_00000004 + -4),0);
  puStack_50 = &LAB_005e1cc0;
  puStack_54 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_54;
  puStack_5c = &LAB_005e1c4b;
  iStack_60 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_60;
  iStack_58 = (int)register0x00000010 + -4;
  iStack_4c = (int)register0x00000010 + -4;
  while( true ) {
    iVar2 = FUN_005a60d8(*(undefined4 *)(*(int *)(*(int *)(in_stack_00000004 + -4) + 0x90) + 0x98),
                         local_8,0);
    if (iVar2 != -1) break;
    iVar2 = FUN_00406858(local_8);
    iVar2 = *(int *)(*(int *)(*(int *)(*(int *)(in_stack_00000004 + -4) + 0x90) + 0x98) + 0x20) -
            (iVar2 + -1);
    if (0 < iVar2) {
      iVar3 = iVar2 >> 0x1f;
      if (*(int *)(in_stack_00000004 + -0x10) == 0) {
        FUN_005a9578(*(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0x90),iVar3,iVar2,iVar2,
                     iVar3);
      }
      else {
        piVar1 = *(int **)(*(int *)(in_stack_00000004 + -4) + 0x90);
        (**(code **)(*piVar1 + 0xbc))
                  (piVar1,*(undefined4 *)(in_stack_00000004 + -0x10),0,iVar2,iVar3);
      }
    }
    piVar1 = *(int **)(*(int *)(in_stack_00000004 + -4) + 0x90);
    (**(code **)(*piVar1 + 0x78))(piVar1,0);
    piVar1 = *(int **)(*(int *)(in_stack_00000004 + -4) + 0x90);
    (**(code **)(*piVar1 + 0x74))(piVar1,1,1);
  }
  iVar3 = FUN_00406858(local_8);
  iVar3 = iVar3 + iVar2;
  if (*(int *)(in_stack_00000004 + -0x10) == 0) {
    FUN_005a9578(*(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0x90));
  }
  else {
    piVar1 = *(int **)(*(int *)(in_stack_00000004 + -4) + 0x90);
    (**(code **)(*piVar1 + 0xbc))
              (piVar1,*(undefined4 *)(in_stack_00000004 + -0x10),0,iVar3,iVar3 >> 0x1f);
  }
  FUN_005e47e0(*(undefined4 *)(in_stack_00000004 + -4),&local_14);
  *in_FS_OFFSET = iVar3;
  *in_FS_OFFSET = (int)puStack_5c;
  puStack_54 = &LAB_005e1cc7;
  iStack_58 = 0x5e1cbf;
  (**(code **)(**(int **)(in_stack_00000004 + -4) + 0x3c))(*(int **)(in_stack_00000004 + -4),0);
  return;
}

