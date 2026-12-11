// rea decompile_all
// name: FUN_0061dfb4
// address: 0x61dfb4
// body: available
// range: 0x61dfb4-0x61e024 inclusive
// range: 0x61e04b-0x61e069 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x61e001 (push 0x61e025 followed by fs-segment stack chaining); handler 0x61e025 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0061dfb4(int param_1)

{
  undefined1 *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  
  puStack_18 = (undefined1 *)0x61dfc6;
  FUN_0061e3a4(param_1);
  puStack_18 = (undefined1 *)0x61dfce;
  FUN_0061e430(param_1);
  puStack_18 = (undefined1 *)0x61dfd6;
  FUN_0061e594(param_1);
  if (*(int *)(param_1 + 0x3c) != 0) {
    puStack_18 = (undefined1 *)0x61dfe7;
    FUN_0061dc24(param_1);
  }
  puStack_18 = (undefined1 *)0x0;
  puStack_1c = (undefined1 *)0x0;
  uStack_20 = 0x61dff6;
  FUN_0042bb4c(*(undefined4 *)(param_1 + 0x1c));
  puStack_1c = &LAB_0061e025;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_005e055c(*(undefined4 *)(param_1 + 0x10),*(undefined4 *)(param_1 + 0x38),
               *(undefined4 *)(param_1 + 0x1c));
  puVar1 = puStack_18;
  *in_FS_OFFSET = uStack_20;
  if (*(int *)(param_1 + 0x3c) != 0) {
    puStack_18 = (undefined1 *)0x61e05c;
    FUN_0061de00(param_1,uStack_20,puVar1);
  }
  puStack_18 = (undefined1 *)0x61e064;
  FUN_0061e1e8(param_1);
  return;
}

