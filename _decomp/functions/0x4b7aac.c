// rea decompile_all
// name: FUN_004b7aac
// address: 0x4b7aac
// body: available
// range: 0x4b7aac-0x4b7b23 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


byte FUN_004b7aac(int param_1,int param_2)

{
  char cVar1;
  int iVar2;
  byte bVar3;
  int iVar4;
  
  bVar3 = DAT_004b7b24;
  iVar2 = FUN_0040559c(param_1);
  if (0 < iVar2) {
    iVar4 = 1;
    do {
      cVar1 = *(char *)(param_1 + -1 + iVar4);
      if (cVar1 == '!') {
        bVar3 = bVar3 | 1;
      }
      else if ((cVar1 == '>') && (iVar4 < param_2)) {
        bVar3 = bVar3 & 0xfb;
        if ((iVar4 < 2) || (*(char *)(param_1 + -2 + iVar4) != '<')) {
          bVar3 = bVar3 | 2;
        }
      }
      else if ((cVar1 == '<') && (iVar4 < param_2)) {
        bVar3 = bVar3 & 0xfd | 4;
      }
      iVar4 = iVar4 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  cVar1 = FUN_004b7958(param_1,param_2);
  if (cVar1 == '\x01') {
    bVar3 = bVar3 | 8;
  }
  return bVar3;
}

