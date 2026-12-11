// rea decompile_all
// name: FUN_00458b1c
// address: 0x458b1c
// body: available
// range: 0x458b1c-0x458b8e inclusive
// range: 0x458bac-0x458bcb inclusive
// range: 0x458bd3-0x458bd6 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x458b3a (push 0x458bcc followed by fs-segment stack chaining); handler 0x458bcc lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x458b78 (push 0x458ba5 followed by fs-segment stack chaining); handler 0x458ba5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00458b1c(void)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)0x458b2c;
  local_c = FUN_0042922c(DAT_0078aedc);
  puStack_1c = &LAB_00458bcc;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  if (-1 < *(int *)(local_c + 8) + -1) {
    local_8 = 0;
    puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
    local_10 = *(int *)(local_c + 8);
    do {
      puStack_24 = (undefined1 *)0x458b5e;
      local_14 = FUN_00428d5c(local_c,local_8);
      puStack_24 = (undefined1 *)0x458b69;
      cVar2 = FUN_00436d48(local_14);
      if (cVar2 != '\0') {
        puStack_28 = &LAB_00458ba5;
        uStack_2c = *in_FS_OFFSET;
        *in_FS_OFFSET = &uStack_2c;
        puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
        FUN_00458d58(local_14);
        FUN_00404cfc();
        puStack_24 = (undefined1 *)0x458b8d;
        FUN_00404cfc();
        return;
      }
      local_8 = local_8 + 1;
      local_10 = local_10 + -1;
    } while (local_10 != 0);
  }
  puVar1 = puStack_18;
  *in_FS_OFFSET = uStack_20;
  puStack_18 = (undefined1 *)0x458bd3;
  puStack_1c = (undefined1 *)0x458bcb;
  FUN_00429290(DAT_0078aedc,uStack_20,puVar1);
  return;
}

