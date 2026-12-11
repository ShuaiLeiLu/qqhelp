// rea decompile_all
// name: FUN_004353b4
// address: 0x4353b4
// body: available
// range: 0x4353b4-0x435450 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4353d9 (push 0x435451 followed by fs-segment stack chaining); handler 0x435451 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004353b4(void)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_8;
  
  local_8 = 0;
  puStack_18 = (undefined1 *)0x4353cb;
  iVar1 = FUN_0042922c(DAT_0078aca0);
  puStack_1c = &LAB_00435451;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  while (local_8 < *(int *)(iVar1 + 8)) {
    uVar2 = FUN_00428d5c(iVar1,local_8);
    FUN_004369bc(uVar2);
    local_8 = local_8 + 1;
    FUN_00436ef0(uVar2);
  }
  FUN_00435338(DAT_0078ac98);
  FUN_00435338(DAT_0078ac9c);
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_00435458;
  if (-1 < local_8 + -1) {
    iVar3 = 0;
    do {
      puStack_1c = (undefined1 *)0x43543d;
      FUN_00428d5c(iVar1,iVar3);
      puStack_1c = (undefined1 *)0x435442;
      FUN_00436da4();
      iVar3 = iVar3 + 1;
      local_8 = local_8 + -1;
    } while (local_8 != 0);
  }
  puStack_1c = (undefined1 *)0x435450;
  FUN_00429290(DAT_0078aca0);
  return;
}

