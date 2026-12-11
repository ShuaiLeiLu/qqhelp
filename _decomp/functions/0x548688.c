// rea decompile_all
// name: FUN_00548688
// address: 0x548688
// body: available
// range: 0x548688-0x54872e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5486a8 (push 0x54872f followed by fs-segment stack chaining); handler 0x54872f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00548688(void)

{
  int iVar1;
  undefined1 *puVar2;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined1 local_24 [4];
  undefined1 local_20 [4];
  undefined1 local_1c;
  undefined1 local_1b;
  undefined1 local_5;
  
  puStack_2c = (undefined1 *)0x54869d;
  FUN_00405e38(local_24,PTR_DAT_004d4a90);
  puStack_30 = &LAB_0054872f;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  local_5 = 1;
  local_1c = 1;
  local_1b = 1;
  iVar1 = *(int *)(*(int *)(in_stack_00000004 + -4) + 0x14);
  puStack_2c = local_20 + 0x1c;
  if (*(short *)(iVar1 + 0x62) != 0) {
    puStack_2c = local_20 + 0x1c;
    (**(code **)(iVar1 + 0x60))
              (*(undefined4 *)(iVar1 + 100),*(undefined4 *)(in_stack_00000004 + -8),&local_5,
               local_20);
  }
  iVar1 = *(int *)(*(int *)(in_stack_00000004 + -4) + 0x14);
  if (*(short *)(iVar1 + 0xa2) != 0) {
    (**(code **)(iVar1 + 0xa0))
              (*(undefined4 *)(iVar1 + 0xa4),*(undefined4 *)(in_stack_00000004 + -8),&local_5,
               local_24);
  }
  puVar2 = puStack_2c;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_00548736;
  puStack_30 = (undefined1 *)0x54872e;
  FUN_00405f08(local_24,PTR_DAT_004d4a90,puVar2);
  return;
}

