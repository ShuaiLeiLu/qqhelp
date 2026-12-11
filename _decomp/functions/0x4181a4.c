// rea decompile_all
// name: FUN_004181a4
// address: 0x4181a4
// body: available
// range: 0x4181a4-0x41824f inclusive
// range: 0x41825a-0x418260 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4181c9 (push 0x418250 followed by fs-segment stack chaining); handler 0x418250 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004181a4(void)

{
  uint uVar1;
  char cVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  uint local_14 [4];
  
  puStack_24 = (undefined1 *)0x4181be;
  FUN_00403aac(&DAT_0078ab1c,0x18,0);
  puStack_28 = &LAB_00418250;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puStack_24 = (undefined1 *)(local_14 + 4);
  cVar2 = FUN_00417a54();
  if (cVar2 == '\0') {
    cVar2 = FUN_00417a6c();
    if (cVar2 != '\0') {
      _DAT_0078ab30 = _DAT_0078ab30 | 1;
    }
  }
  else {
    FUN_00417aa4(0,local_14);
    uVar1 = local_14[0];
    FUN_00417ac0();
    if (uVar1 != 0) {
      FUN_00417b48();
    }
    if (1 < uVar1) {
      FUN_00417cd4();
    }
    FUN_00417aa4(0x80000000,local_14);
    if (0x80000000 < local_14[0]) {
      FUN_00417c74();
    }
    if ((_DAT_0078ab30 & 0x80) != 0) {
      FUN_00418158();
    }
    if (0x80000005 < local_14[0]) {
      FUN_004180cc();
    }
  }
  *in_FS_OFFSET = uStack_2c;
  return;
}

