// rea decompile_all
// name: FUN_0048fbec
// address: 0x48fbec
// body: available
// range: 0x48fbec-0x48fc68 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x48fc08 (push 0x48fc69 followed by fs-segment stack chaining); handler 0x48fc69 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0048fbec(int param_1,char param_2)

{
  undefined1 *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_c;
  undefined1 local_5;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  puStack_1c = &LAB_0048fc69;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  local_5 = param_2 != *(char *)(param_1 + 0x218);
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  if ((bool)local_5) {
    puVar1 = (undefined1 *)((int)register0x00000010 + -4);
    if ((param_2 == '\0') &&
       ((*(char *)(param_1 + 0x226) == '\x02' ||
        (puVar1 = (undefined1 *)((int)register0x00000010 + -4), *(char *)(param_1 + 0x226) == '\x03'
        )))) {
      FUN_004077e0(PTR_PTR_0078737c,&local_c);
      FUN_0048f1e0(local_c);
      puVar1 = puStack_18;
    }
    puStack_18 = puVar1;
    *(char *)(param_1 + 0x218) = param_2;
    puVar1 = puStack_18;
    if (param_2 == '\0') {
      *(undefined1 *)(param_1 + 0x224) = 0;
    }
  }
  puStack_18 = puVar1;
  puVar1 = puStack_18;
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_0048fc70;
  puStack_1c = (undefined1 *)0x48fc68;
  FUN_004052dc(&local_c,uStack_20,puVar1);
  return;
}

