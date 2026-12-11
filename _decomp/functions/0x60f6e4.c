// rea decompile_all
// name: FUN_0060f6e4
// address: 0x60f6e4
// body: available
// range: 0x60f6e4-0x60f7a1 inclusive
// range: 0x60f7a9-0x60f7ae inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x60f712 (push 0x60f7a2 followed by fs-segment stack chaining); handler 0x60f7a2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0060f6e4(int param_1)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined2 local_16;
  int local_14;
  int local_c;
  undefined4 local_8;
  
  if (*(int *)(param_1 + 0x10) == 0) {
    return;
  }
  puStack_24 = (undefined1 *)0x60f704;
  local_8 = (int *)FUN_0040437c(PTR_PTR_00426a34,1);
  puStack_28 = &LAB_0060f7a2;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  iVar2 = *(int *)(param_1 + 0x14) + 0xe + *(int *)(param_1 + 0x18);
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(*local_8 + 4))(local_8,iVar2);
  FUN_00403aac(&local_16,0xe,0);
  local_16 = 0x4d42;
  local_c = *(int *)(param_1 + 0x14) + 0xe;
  local_14 = iVar2;
  (**(code **)(*local_8 + 0x10))(local_8,&local_16,0xe);
  (**(code **)(*local_8 + 0x10))
            (local_8,*(undefined4 *)(param_1 + 0xc),*(undefined4 *)(param_1 + 0x14));
  (**(code **)(*local_8 + 0x10))
            (local_8,*(undefined4 *)(param_1 + 0x10),*(undefined4 *)(param_1 + 0x18));
  FUN_0042bae8(local_8);
  (**(code **)(**(int **)(param_1 + 4) + 0x54))(*(int **)(param_1 + 4),local_8);
  puVar1 = puStack_24;
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = (undefined1 *)0x60f7a9;
  puStack_28 = (undefined1 *)0x60f7a1;
  FUN_004043ac(local_8,uStack_2c,puVar1);
  return;
}

