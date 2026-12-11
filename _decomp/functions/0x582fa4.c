// rea decompile_all
// name: FUN_00582fa4
// address: 0x582fa4
// body: available
// range: 0x582fa4-0x583030 inclusive
// range: 0x583038-0x58303c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x582fc5 (push 0x583031 followed by fs-segment stack chaining); handler 0x583031 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00582fa4(int param_1,int param_2)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  
  puStack_14 = (undefined1 *)0x582fba;
  FUN_004ae1dc(*(undefined4 *)(param_1 + 0xc));
  puStack_18 = &LAB_00583031;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  if ((*(char *)(param_2 + 0x45) == '\0') &&
     (iVar3 = *(int *)(*(int *)(param_1 + 8) + 8) + -1,
     puStack_14 = (undefined1 *)((int)register0x00000010 + -4),
     puVar1 = (undefined1 *)((int)register0x00000010 + -4), -1 < iVar3)) {
    do {
      puStack_14 = puVar1;
      iVar2 = FUN_00428d5c(*(undefined4 *)(param_1 + 8),iVar3);
      if (*(int *)(iVar2 + 0x30) == *(int *)(param_2 + 0x30)) {
        FUN_00583224(param_1,param_2);
        FUN_00404cfc();
        return;
      }
      iVar3 = iVar3 + -1;
      puVar1 = puStack_14;
    } while (iVar3 != -1);
  }
  FUN_00428de0(*(undefined4 *)(param_1 + 8),0,param_2);
  puVar1 = puStack_14;
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = (undefined1 *)0x583038;
  puStack_18 = (undefined1 *)0x583030;
  FUN_004ae1e8(*(undefined4 *)(param_1 + 0xc),uStack_1c,puVar1);
  return;
}

