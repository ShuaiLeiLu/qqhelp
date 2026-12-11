// rea decompile_all
// name: FUN_00559bb0
// address: 0x559bb0
// body: available
// range: 0x559bb0-0x559c46 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00559bb0(void)

{
  HIMAGELIST himl;
  COLORREF clrBk;
  SHFILEINFOA local_160;
  
  FUN_00403aac(&local_160,0x160,0);
  DAT_0077af00 = SHGetFileInfoA(&DAT_00559c48,0,&local_160,0x160,0x4001);
  if ((DAT_0077af00 != 0) && (DAT_0077af04 == 0)) {
    DAT_0077af04 = FUN_004d2fc8(PTR_PTR_004d274c,1,0);
    FUN_0046754c(DAT_0077af04,DAT_0077af00);
    *(undefined1 *)(DAT_0077af04 + 0x42) = 1;
    FUN_004d46a8(DAT_0077af04,1);
    clrBk = 0xffffffff;
    himl = (HIMAGELIST)FUN_00467588(DAT_0077af04);
    ImageList_SetBkColor(himl,clrBk);
  }
  return;
}

