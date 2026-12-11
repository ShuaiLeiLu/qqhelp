// rea decompile_all
// name: FUN_0052ced0
// address: 0x52ced0
// body: available
// range: 0x52ced0-0x52cf7f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x52cee4 (push 0x52cf80 followed by fs-segment stack chaining); handler 0x52cf80 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0052ced0(int param_1)

{
  int iVar1;
  undefined1 *puVar2;
  char cVar3;
  undefined4 uVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  puStack_18 = &LAB_0052cf80;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  uVar4 = FUN_0052be88();
  FUN_00435f1c(*(undefined4 *)(*(int *)(param_1 + 0x70) + 0x1c),uVar4);
  iVar1 = *(int *)(param_1 + 0x70);
  if (*(char *)(iVar1 + 0xe) == '\0') {
    uVar4 = FUN_00436020(*(undefined4 *)(iVar1 + 4));
    FUN_0043602c(*(undefined4 *)(iVar1 + 0x1c),uVar4);
  }
  cVar3 = FUN_0052d574(*(undefined4 *)(param_1 + 0x70),1);
  if (cVar3 == '\0') {
    iVar1 = *(int *)(param_1 + 0x70);
    FUN_00435f70(*(undefined4 *)(iVar1 + 4),&local_8);
    FUN_00435f88(*(undefined4 *)(iVar1 + 0x1c),local_8);
  }
  iVar1 = *(int *)(param_1 + 0x70);
  if (*(char *)(iVar1 + 0xd) == '\0') {
    uVar4 = FUN_00435f40(*(undefined4 *)(iVar1 + 4));
    FUN_00435f48(*(undefined4 *)(iVar1 + 0x1c),uVar4);
  }
  else {
    uVar4 = FUN_0052bec0();
    FUN_00435f48(*(undefined4 *)(iVar1 + 0x1c),uVar4);
  }
  puVar2 = puStack_14;
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_0052cf87;
  puStack_18 = (undefined1 *)0x52cf7f;
  FUN_004052dc(&local_8,uStack_1c,puVar2);
  return;
}

