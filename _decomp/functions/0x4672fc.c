// rea decompile_all
// name: FUN_004672fc
// address: 0x4672fc
// body: available
// range: 0x4672fc-0x4673a8 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x46730f (push 0x4673a9 followed by fs-segment stack chaining); handler 0x4673a9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004672fc(int param_1)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  undefined4 local_8;
  
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  puStack_14 = &LAB_004673a9;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  uVar2 = FUN_0040437c(PTR_PTR_004260e0,1);
  *(undefined4 *)(param_1 + 0x4c) = uVar2;
  if (((*(int *)(param_1 + 0x30) < 1) || (0x8000 < *(int *)(param_1 + 0x30))) ||
     (*(int *)(param_1 + 0x34) < 1)) {
    FUN_004077e0(PTR_PTR_00786980,&local_8);
    FUN_004124e0(PTR_DAT_00426080,1,local_8);
    FUN_00404c50();
  }
  *(undefined4 *)(param_1 + 0x38) = 4;
  *(undefined1 *)(param_1 + 0x41) = 1;
  FUN_004682b0(param_1,2);
  *(undefined1 *)(param_1 + 0x43) = 0;
  *(undefined4 *)(param_1 + 0x44) = 0x1fffffff;
  *(undefined4 *)(param_1 + 0x48) = 0x1fffffff;
  uVar2 = FUN_0043b30c(PTR_LAB_00434d90,1);
  *(undefined4 *)(param_1 + 0x50) = uVar2;
  FUN_004673c8(param_1);
  puVar1 = puStack_10;
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_004673b0;
  puStack_14 = (undefined1 *)0x4673a8;
  FUN_004052dc(&local_8,uStack_18,puVar1);
  return;
}

