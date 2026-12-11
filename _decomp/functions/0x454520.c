// rea decompile_all
// name: FUN_00454520
// address: 0x454520
// body: available
// range: 0x454520-0x454595 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x454542 (push 0x454596 followed by fs-segment stack chaining); handler 0x454596 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00454520(int param_1,char param_2,undefined4 param_3,int param_4)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined1 local_1c [12];
  char local_10;
  undefined1 local_9;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)0x454537;
  local_8 = param_3;
  FUN_0040578c(param_3);
  puStack_2c = &LAB_00454596;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  local_9 = 1;
  puStack_28 = local_1c + 0x18;
  FUN_00454504(local_1c);
  if ((local_10 != '\0') && (param_2 == *(char *)(param_1 + 0x10))) {
    if (param_2 == '\0') {
      local_9 = param_4 != *(int *)(param_1 + 0x18);
    }
    else if (param_2 == '\x01') {
      iVar2 = FUN_0040c8b0(local_8,*(undefined4 *)(param_1 + 0x14));
      local_9 = iVar2 != 0;
    }
  }
  puVar1 = puStack_28;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_0045459d;
  puStack_2c = (undefined1 *)0x454595;
  FUN_004052dc(&local_8,uStack_30,puVar1);
  return;
}

