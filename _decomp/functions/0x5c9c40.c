// rea decompile_all
// name: FUN_005c9c40
// address: 0x5c9c40
// body: available
// range: 0x5c9c40-0x5c9d63 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005c9c40(int param_1,int param_2)

{
  char cVar1;
  
  cVar1 = FUN_00404544(param_2,PTR_PTR_005c8d3c);
  if (cVar1 == '\0') {
    FUN_00429560(param_1,param_2);
    return;
  }
  (**(code **)(**(int **)(param_2 + 0xc) + 8))
            (*(int **)(param_2 + 0xc),*(undefined4 *)(param_1 + 0xc));
  (**(code **)(**(int **)(param_2 + 0x54) + 8))
            (*(int **)(param_2 + 0x54),*(undefined4 *)(param_1 + 0x54));
  FUN_00405330(param_2 + 8,*(undefined4 *)(param_1 + 8));
  FUN_00405330(param_2 + 0x10,*(undefined4 *)(param_1 + 0x10));
  FUN_00405330(param_2 + 0x14,*(undefined4 *)(param_1 + 0x14));
  FUN_00405330(param_2 + 0x18,*(undefined4 *)(param_1 + 0x18));
  FUN_00405330(param_2 + 0x1c,*(undefined4 *)(param_1 + 0x1c));
  FUN_00405330(param_2 + 0x20,*(undefined4 *)(param_1 + 0x20));
  FUN_00405330(param_2 + 0x4c,*(undefined4 *)(param_1 + 0x4c));
  FUN_00405330(param_2 + 0x50,*(undefined4 *)(param_1 + 0x50));
  *(undefined4 *)(param_2 + 0x28) = *(undefined4 *)(param_1 + 0x28);
  *(undefined4 *)(param_2 + 0x2c) = *(undefined4 *)(param_1 + 0x2c);
  *(undefined4 *)(param_2 + 0x30) = *(undefined4 *)(param_1 + 0x30);
  *(undefined4 *)(param_2 + 0x34) = *(undefined4 *)(param_1 + 0x34);
  *(undefined4 *)(param_2 + 0x38) = *(undefined4 *)(param_1 + 0x38);
  *(undefined4 *)(param_2 + 0x3c) = *(undefined4 *)(param_1 + 0x3c);
  *(undefined4 *)(param_2 + 0x40) = *(undefined4 *)(param_1 + 0x40);
  *(undefined4 *)(param_2 + 0x44) = *(undefined4 *)(param_1 + 0x44);
  FUN_00405330(param_2 + 0x48,*(undefined4 *)(param_1 + 0x48));
  *(undefined4 *)(param_2 + 0x58) = *(undefined4 *)(param_1 + 0x58);
  *(undefined4 *)(param_2 + 0x5c) = *(undefined4 *)(param_1 + 0x5c);
  FUN_00405330(param_2 + 0x68,*(undefined4 *)(param_1 + 0x68));
  *(undefined4 *)(param_2 + 0x60) = *(undefined4 *)(param_1 + 0x60);
  *(undefined4 *)(param_2 + 100) = *(undefined4 *)(param_1 + 100);
  *(undefined4 *)(param_2 + 0x70) = *(undefined4 *)(param_1 + 0x70);
  *(undefined4 *)(param_2 + 0x74) = *(undefined4 *)(param_1 + 0x74);
  FUN_00405330(param_2 + 0x78,*(undefined4 *)(param_1 + 0x78));
  *(undefined1 *)(param_2 + 0x7c) = *(undefined1 *)(param_1 + 0x7c);
  FUN_00405330(param_2 + 0x80,*(undefined4 *)(param_1 + 0x80));
  return;
}

