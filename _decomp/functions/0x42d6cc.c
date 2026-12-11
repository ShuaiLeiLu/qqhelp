// rea decompile_all
// name: FUN_0042d6cc
// address: 0x42d6cc
// body: available
// range: 0x42d6cc-0x42d785 inclusive
// range: 0x42d79d-0x42d7b1 inclusive
// range: 0x42d7d5-0x42d7d9 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x42d6dd (push 0x42d7b2 followed by fs-segment stack chaining); handler 0x42d7b2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x42d762 (push 0x42d786 followed by fs-segment stack chaining); handler 0x42d786 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0042d6cc(void)

{
  ushort *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined4 uStack_14;
  
  uStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_18 = &LAB_0042d7b2;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  puStack_20 = (undefined1 *)0x42d6f1;
  iVar2 = FUN_0042f254(*(undefined4 *)(in_stack_00000004 + -8),
                       *(undefined4 *)(in_stack_00000004 + -0x18));
  *(undefined4 *)(in_stack_00000004 + -0x14) = 0;
  if (*(short *)(*(int *)(in_stack_00000004 + -8) + 0x6a) != 0) {
    puStack_20 = (undefined1 *)(in_stack_00000004 + -0x14);
    puStack_24 = (undefined1 *)0x42d723;
    (**(code **)(*(int *)(in_stack_00000004 + -8) + 0x68))
              (*(undefined4 *)(*(int *)(in_stack_00000004 + -8) + 0x6c),
               *(undefined4 *)(in_stack_00000004 + -8),iVar2);
  }
  if (*(int *)(in_stack_00000004 + -0x14) == 0) {
    puStack_20 = (undefined1 *)0x42d731;
    uVar3 = (**(code **)(iVar2 + -0xc))();
    *(undefined4 *)(in_stack_00000004 + -0x14) = uVar3;
    if ((*(byte *)(in_stack_00000004 + -9) & 4) != 0) {
      puVar1 = (ushort *)(*(int *)(in_stack_00000004 + -0x14) + 0x1c);
      *puVar1 = *puVar1 | 1;
      puVar1 = (ushort *)(*(int *)(in_stack_00000004 + -0x14) + 0x1c);
      *puVar1 = *puVar1 | 0x200;
    }
    puStack_24 = &LAB_0042d786;
    uStack_28 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_28;
    puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
    (**(code **)(**(int **)(in_stack_00000004 + -0x14) + 0x2c))
              (*(int **)(in_stack_00000004 + -0x14),0xffffffff,
               *(undefined4 *)(*(int *)(in_stack_00000004 + -8) + 0x28));
    *in_FS_OFFSET = uStack_28;
  }
  puVar1 = (ushort *)(*(int *)(in_stack_00000004 + -0x14) + 0x1c);
  *puVar1 = *puVar1 | 1;
  *in_FS_OFFSET = uStack_1c;
  return;
}

