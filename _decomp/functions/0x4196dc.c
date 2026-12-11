// rea decompile_all
// name: FUN_004196dc
// address: 0x4196dc
// body: available
// range: 0x4196dc-0x419755 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004196dc(int param_1,int param_2,int param_3)

{
  undefined1 in_XMM0 [16];
  undefined1 in_XMM1 [16];
  undefined1 in_XMM2 [16];
  undefined1 in_XMM3 [16];
  undefined1 in_XMM4 [16];
  undefined1 in_XMM5 [16];
  undefined1 in_XMM6 [16];
  undefined1 in_XMM7 [16];
  
  do {
    in_XMM0 = lddqu(in_XMM0,*(undefined1 (*) [16])(param_3 + param_1));
    in_XMM1 = lddqu(in_XMM1,*(undefined1 (*) [16])(param_3 + 0x10 + param_1));
    in_XMM2 = lddqu(in_XMM2,*(undefined1 (*) [16])(param_3 + 0x20 + param_1));
    in_XMM3 = lddqu(in_XMM3,*(undefined1 (*) [16])(param_3 + 0x30 + param_1));
    *(undefined1 (*) [16])(param_3 + param_2) = in_XMM0;
    *(undefined1 (*) [16])(param_3 + 0x10 + param_2) = in_XMM1;
    *(undefined1 (*) [16])(param_3 + 0x20 + param_2) = in_XMM2;
    *(undefined1 (*) [16])(param_3 + 0x30 + param_2) = in_XMM3;
    in_XMM4 = lddqu(in_XMM4,*(undefined1 (*) [16])(param_3 + 0x40 + param_1));
    in_XMM5 = lddqu(in_XMM5,*(undefined1 (*) [16])(param_3 + 0x50 + param_1));
    in_XMM6 = lddqu(in_XMM6,*(undefined1 (*) [16])(param_3 + 0x60 + param_1));
    in_XMM7 = lddqu(in_XMM7,*(undefined1 (*) [16])(param_3 + 0x70 + param_1));
    *(undefined1 (*) [16])(param_3 + 0x40 + param_2) = in_XMM4;
    *(undefined1 (*) [16])(param_3 + 0x50 + param_2) = in_XMM5;
    *(undefined1 (*) [16])(param_3 + 0x60 + param_2) = in_XMM6;
    *(undefined1 (*) [16])(param_3 + 0x70 + param_2) = in_XMM7;
    param_3 = param_3 + 0x80;
  } while (param_3 < 0);
  return;
}

