// rea decompile_all
// name: FUN_0064f44c
// address: 0x64f44c
// body: available
// range: 0x64f44c-0x64f592 inclusive
// range: 0x64f5a8-0x64f5bd inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64f465 (push 0x64f5be followed by fs-segment stack chaining); handler 0x64f5be lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64f483 (push 0x64f593 followed by fs-segment stack chaining); handler 0x64f593 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x0064f50d) */
/* WARNING: Removing unreachable block (ram,0x0064f52f) */
/* WARNING: Removing unreachable block (ram,0x0064f559) */
/* WARNING: Removing unreachable block (ram,0x0064f573) */

void FUN_0064f44c(void)

{
  undefined1 *puVar1;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  puStack_30 = &LAB_0064f5be;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  if (0 < *(int *)(*(int *)(in_stack_00000004 + -4) + 100)) {
    puStack_3c = &LAB_0064f593;
    uStack_40 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_40;
    puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0041b448(&local_14);
    (**(code **)(**(int **)(*(int *)(in_stack_00000004 + -4) + 0x178) + 0x38))();
    FUN_00407410();
    (**(code **)(**(int **)(*(int *)(in_stack_00000004 + -4) + 0x178) + 0x3c))();
    FUN_00407410();
    (**(code **)(**(int **)(*(int *)(in_stack_00000004 + -4) + 0x178) + 0x50))();
    FUN_00407410();
    (**(code **)(**(int **)(*(int *)(in_stack_00000004 + -4) + 0x178) + 0x34))();
    FUN_00407410();
    *in_FS_OFFSET = uStack_40;
    puVar1 = puStack_2c;
  }
  puStack_2c = puVar1;
  puVar1 = puStack_2c;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_0064f5c5;
  puStack_30 = (undefined1 *)0x64f5bd;
  FUN_0041b448(&local_14,uStack_34,puVar1);
  return;
}

