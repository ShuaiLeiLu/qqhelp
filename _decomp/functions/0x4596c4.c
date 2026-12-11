// rea decompile_all
// name: FUN_004596c4
// address: 0x4596c4
// body: available
// range: 0x4596c4-0x45976b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004596c4(int *param_1,byte param_2)

{
  byte bVar1;
  
  bVar1 = *(byte *)((int)param_1 + 0x5b);
  if (param_2 != bVar1) {
    *(byte *)((int)param_1 + 0x5b) = param_2;
    FUN_00459504(param_1,(&DAT_00776d48)[param_2]);
    if (((*(byte *)(param_1 + 7) & 1) == 0) &&
       (((((*(byte *)(param_1 + 7) & 0x10) == 0 || (param_1[0xc] != 0)) && (param_2 != 6)) &&
        (bVar1 != 6)))) {
      if (((((byte)(bVar1 - 1) < 2 == (byte)(param_2 - 3) < 2) && (bVar1 != 0)) && (bVar1 != 5)) &&
         ((param_2 != 0 && (param_2 != 5)))) {
        (**(code **)(*param_1 + 0x84))
                  (param_1,param_1[0x10],param_1[0x11],param_1[0x12],param_1[0x13]);
      }
      else {
        FUN_004045b4(param_1);
      }
    }
  }
  FUN_004045b4(param_1);
  return;
}

