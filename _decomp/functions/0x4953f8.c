// rea decompile_all
// name: FUN_004953f8
// address: 0x4953f8
// body: available
// range: 0x4953f8-0x4954dd inclusive
// range: 0x4954e5-0x4954e8 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4954a2 (push 0x4954de followed by fs-segment stack chaining); handler 0x4954de lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004953f8(void)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  undefined2 extraout_var;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  int local_c;
  undefined4 local_8;
  
  puStack_10 = (undefined1 *)0x49540c;
  local_c = FUN_00495838(*(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 4));
  puStack_10 = (undefined1 *)0x495417;
  cVar2 = FUN_00460e20(local_c);
  if (((cVar2 != '\0') || (DAT_004954f0 != (*(ushort *)(local_c + 0x1c) & _DAT_004954ec))) ||
     (*(char *)(local_c + 0x289) != '\0')) {
    return;
  }
  if (*(int *)(local_c + 0x248) == 0) {
    puStack_10 = (undefined1 *)0x495466;
    uVar3 = FUN_0040437c(PTR_PTR_00426a34,
                         CONCAT31((int3)(CONCAT22(extraout_var,DAT_004954f0) >> 8),1));
    *(undefined4 *)(local_c + 0x248) = uVar3;
  }
  else {
    puStack_10 = (undefined1 *)0x0;
    puStack_14 = (undefined1 *)0x0;
    uStack_18 = 0x49547a;
    FUN_0042bb4c();
  }
  puStack_10 = (undefined1 *)0x400;
  puStack_14 = (undefined1 *)0x495494;
  local_8 = FUN_0042c764(PTR_PTR_00426e9c,1,*(undefined4 *)(local_c + 0x248));
  puStack_14 = &LAB_004954de;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_0042f928(local_8,*(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 4));
  puVar1 = puStack_10;
  *in_FS_OFFSET = uStack_18;
  puStack_10 = (undefined1 *)0x4954e5;
  puStack_14 = (undefined1 *)0x4954cb;
  FUN_004043ac(local_8,uStack_18,puVar1);
  puStack_14 = (undefined1 *)0x0;
  uStack_18 = 0;
  FUN_0042bae8(*(undefined4 *)(local_c + 0x248));
  return;
}

