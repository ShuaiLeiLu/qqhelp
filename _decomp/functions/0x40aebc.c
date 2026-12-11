// rea decompile_all
// name: FUN_0040aebc
// address: 0x40aebc
// body: available
// range: 0x40aebc-0x40afab inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0040aebc(void)

{
  undefined *puVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 *local_24;
  undefined4 *local_18;
  
  local_24 = DAT_007887d4;
  while ((undefined4 **)local_24 != &DAT_007887d0) {
    puVar2 = (undefined4 *)local_24[1];
    VirtualFree(local_24,0,0x8000);
    local_24 = puVar2;
  }
  iVar3 = 0x38;
  puVar1 = &DAT_007750f8;
  do {
    *(undefined **)(puVar1 + 0xc) = puVar1;
    *(undefined **)(puVar1 + 8) = puVar1;
    *(undefined4 *)(puVar1 + 0x10) = 1;
    *(undefined4 *)(puVar1 + 0x14) = 0;
    puVar1 = puVar1 + 0x20;
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  DAT_007887d0 = &DAT_007887d0;
  DAT_007887d4 = &DAT_007887d0;
  iVar3 = 0x400;
  puVar2 = &DAT_00788870;
  do {
    *puVar2 = puVar2;
    puVar2[1] = puVar2;
    puVar2 = puVar2 + 2;
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  _DAT_007887ec = 0;
  FUN_00403aac(&DAT_007887f0,0x80,0);
  DAT_007887e8 = 0;
  local_18 = DAT_0078a878;
  while ((undefined4 **)local_18 != &DAT_0078a874) {
    puVar2 = (undefined4 *)local_18[1];
    VirtualFree(local_18,0,0x8000);
    local_18 = puVar2;
  }
  DAT_0078a874 = &DAT_0078a874;
  DAT_0078a878 = &DAT_0078a874;
  return;
}

