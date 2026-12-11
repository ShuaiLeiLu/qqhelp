// rea decompile_all
// name: FUN_0043bb88
// address: 0x43bb88
// body: available
// range: 0x43bb88-0x43bc0a inclusive
// range: 0x43bc12-0x43bc27 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x43bbcf (push 0x43bc0b followed by fs-segment stack chaining); handler 0x43bc0b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0043bb88(int *param_1)

{
  int iVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  int local_14;
  int local_10;
  undefined4 local_8;
  
  iVar1 = param_1[10];
  if (((*(int *)(iVar1 + 8) == 0) && (*(int *)(iVar1 + 0x14) == 0)) && (*(int *)(iVar1 + 0x6c) != 0)
     ) {
    puStack_18 = (undefined1 *)0x0;
    puStack_1c = (undefined1 *)0x0;
    uStack_20 = 0x43bbb5;
    local_8 = param_1;
    FUN_0042bae8(*(undefined4 *)(iVar1 + 0x6c));
    local_14 = local_8[4];
    local_10 = local_8[5];
    puStack_1c = &LAB_0043bc0b;
    uStack_20 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_20;
    local_8[4] = 0;
    local_8[5] = 0;
    puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
    (**(code **)(*local_8 + 0x54))(local_8,*(undefined4 *)(local_8[10] + 0x6c));
    *in_FS_OFFSET = uStack_20;
    local_8[4] = local_14;
    local_8[5] = local_10;
    return;
  }
  iVar1 = param_1[10];
  if (*(int *)(iVar1 + 8) == 0) {
    *(undefined4 *)(iVar1 + 8) = *(undefined4 *)(iVar1 + 0x14);
  }
  return;
}

