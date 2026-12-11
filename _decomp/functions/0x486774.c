// rea decompile_all
// name: FUN_00486774
// address: 0x486774
// body: available
// range: 0x486774-0x4867df inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined1 FUN_00486774(int param_1)

{
  byte bVar1;
  char cVar2;
  
  if (*(char *)(param_1 + 0x221) != '\0') {
    bVar1 = *(byte *)(param_1 + 0x221);
    if ((bVar1 == 1) || (bVar1 == 4)) {
      cVar2 = '\x01';
    }
    else {
      cVar2 = '\0';
    }
    if (cVar2 == *(char *)(param_1 + 0x210)) {
      if ((bVar1 == 2) || (bVar1 == 5)) {
        cVar2 = '\x01';
      }
      else {
        cVar2 = '\0';
      }
      if (((cVar2 == *(char *)(param_1 + 0x211)) &&
          (*(int *)(&DAT_0077718c + (bVar1 & 0x7f) * 4) == *(int *)(param_1 + 0x214))) &&
         (*(char *)(param_1 + 0x22d) == '\0')) goto LAB_004867d9;
    }
    *(undefined1 *)(param_1 + 0x221) = 0;
  }
LAB_004867d9:
  return *(undefined1 *)(param_1 + 0x221);
}

