// rea decompile_all
// name: FUN_00635568
// address: 0x635568
// body: available
// range: 0x635568-0x6355d1 inclusive
// range: 0x6355d9-0x6355db inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x635598 (push 0x6355d2 followed by fs-segment stack chaining); handler 0x6355d2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00635568(int *param_1)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_14;
  undefined1 *puStack_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = (undefined1 *)0x63557a;
  local_8 = param_1;
  cVar2 = (**(code **)(*param_1 + 0x98))();
  if (cVar2 == '\0') {
    *(undefined1 *)(local_8 + 0xd) = 0;
    puStack_c = (undefined1 *)0x63558d;
    FUN_0042a12c(local_8);
    puStack_10 = &LAB_006355d2;
    uStack_14 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_14;
    puStack_c = (undefined1 *)((int)register0x00000010 + -4);
    (**(code **)(*local_8 + 0x44))();
    (**(code **)(*local_8 + 0x9c))();
    puVar1 = puStack_c;
    *(undefined1 *)((int)local_8 + 0x35) = 1;
    *in_FS_OFFSET = uStack_14;
    puStack_c = (undefined1 *)0x6355d9;
    puStack_10 = (undefined1 *)0x6355ca;
    FUN_0042a1e8(local_8,uStack_14,puVar1);
    *(undefined1 *)(local_8 + 0xd) = 1;
    return;
  }
  return;
}

