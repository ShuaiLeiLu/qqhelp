// rea decompile_all
// name: FUN_00458bd8
// address: 0x458bd8
// body: available
// range: 0x458bd8-0x458c4d inclusive
// range: 0x458c55-0x458c75 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x458bf6 (push 0x458c76 followed by fs-segment stack chaining); handler 0x458c76 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x458c2d (push 0x458c4e followed by fs-segment stack chaining); handler 0x458c4e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00458bd8(void)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)0x458be8;
  local_c = FUN_0042922c(DAT_0078aedc);
  puStack_18 = &LAB_00458c76;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  iVar3 = *(int *)(local_c + 8) + -1;
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  if (-1 < iVar3) {
    puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
    local_8 = iVar3;
    do {
      puStack_20 = (undefined1 *)0x458c13;
      local_10 = FUN_00428d5c(local_c,local_8);
      puStack_20 = (undefined1 *)0x458c1e;
      cVar2 = FUN_00436d48(local_10);
      if (cVar2 != '\0') {
        puStack_24 = &LAB_00458c4e;
        uStack_28 = *in_FS_OFFSET;
        *in_FS_OFFSET = &uStack_28;
        puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
        FUN_00458d58(local_10);
        puVar1 = puStack_20;
        *in_FS_OFFSET = uStack_28;
        puStack_20 = (undefined1 *)0x458c55;
        puStack_24 = (undefined1 *)0x458c4d;
        FUN_00436da4(local_10,uStack_28,puVar1);
        return;
      }
      local_8 = local_8 + -1;
    } while (local_8 != -1);
  }
  puVar1 = puStack_14;
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_00458c7d;
  puStack_18 = (undefined1 *)0x458c75;
  FUN_00429290(DAT_0078aedc,uStack_1c,puVar1);
  return;
}

