// rea decompile_all
// name: FUN_004096d8
// address: 0x4096d8
// body: available
// range: 0x4096d8-0x4096e1 inclusive
// range: 0x4096e4-0x409711 inclusive
// range: 0x409714-0x409741 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004096d8(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 *puVar3;
  uint uVar4;
  
  iVar2 = DAT_007887e4;
  if (DAT_007887e8 == 0) {
    return;
  }
  if ((*(byte *)(DAT_007887e4 + -4) & 1) == 0) {
    *(uint *)(DAT_007887e4 + -4) = *(uint *)(DAT_007887e4 + -4) | 8;
    puVar3 = (undefined4 *)(iVar2 - DAT_007887e8);
    uVar4 = DAT_007887e8;
  }
  else {
    uVar4 = *(uint *)(DAT_007887e4 + -4) & 0xfffffff0;
    if (0xb2f < uVar4) {
      FUN_00409638();
      uVar4 = *(uint *)(DAT_007887e4 + -4) & 0xfffffff0;
    }
    puVar3 = (undefined4 *)(DAT_007887e4 - DAT_007887e8);
    uVar4 = uVar4 + DAT_007887e8;
  }
  puVar3[-1] = uVar4 + 3;
  *(uint *)((uVar4 - 8) + (int)puVar3) = uVar4;
  if (uVar4 < 0xb30) {
    return;
  }
  uVar4 = uVar4 - 0xb30 >> 8;
  uVar4 = (uVar4 - 0x3ff & -(uint)(uVar4 < 0x3ff)) + 0x3ff;
  puVar1 = (undefined4 *)(&DAT_00788874)[uVar4 * 2];
  *puVar3 = &DAT_00788870 + uVar4 * 2;
  puVar3[1] = puVar1;
  *puVar1 = puVar3;
  (&DAT_00788874)[uVar4 * 2] = puVar3;
  if (puVar1 == &DAT_00788870 + uVar4 * 2) {
    (&DAT_007887f0)[(uVar4 & 0x1fffffff) >> 5 & 0xff] =
         (&DAT_007887f0)[(uVar4 & 0x1fffffff) >> 5 & 0xff] | 1 << ((byte)uVar4 & 0x1f);
    _DAT_007887ec = _DAT_007887ec | 1 << ((byte)(uVar4 * 8 >> 8) & 0x1f);
    return;
  }
  return;
}

