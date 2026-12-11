// rea decompile_all
// name: FUN_00653ed4
// address: 0x653ed4
// body: available
// range: 0x653ed4-0x653f45 inclusive
// range: 0x653f58-0x653f7a inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x653efc (push 0x653f46 followed by fs-segment stack chaining); handler 0x653f46 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00653ed4(void)

{
  int iVar1;
  undefined4 extraout_EDX;
  undefined4 uVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  
  puStack_1c = (undefined1 *)0x653ee2;
  iVar1 = FUN_0040478c();
  uVar2 = extraout_EDX;
  if (*(char *)(iVar1 + 0x24) != '\0') {
    puStack_20 = &LAB_00653f46;
    uStack_24 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_24;
    puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
    (**(code **)(**(int **)(iVar1 + 0x18) + 0x1e8))
              (*(int **)(iVar1 + 0x18),*(undefined4 *)(iVar1 + 0x14),iVar1 + 0x28);
    FUN_0063b530(*(undefined4 *)(iVar1 + 0x14),1);
    (**(code **)(**(int **)(iVar1 + 0x18) + 0xac))
              (*(int **)(iVar1 + 0x18),0,*(undefined4 *)(iVar1 + 0x14));
    *in_FS_OFFSET = uStack_24;
    uVar2 = uStack_24;
  }
  puStack_1c = (undefined1 *)0x653f66;
  FUN_0042c280(iVar1,CONCAT31((int3)((uint)uVar2 >> 8),(char)extraout_EDX) & 0xfffffffc);
  if ('\0' < (char)extraout_EDX) {
    puStack_1c = (undefined1 *)0x653f74;
    FUN_00404774(iVar1);
  }
  return;
}

