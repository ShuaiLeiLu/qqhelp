// rea decompile_all
// name: FUN_0049dcc4
// address: 0x49dcc4
// body: available
// range: 0x49dcc4-0x49dd9e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0049dcc4(int param_1)

{
  *(int *)(param_1 + 0x2e) = *(int *)(param_1 + 0x1e) * 2;
  *(undefined2 *)(*(int *)(param_1 + 0x36) + -2 + *(int *)(param_1 + 0x3e) * 2) = 0;
  FUN_0049c9cc();
  *(uint *)(param_1 + 0x72) =
       (uint)*(ushort *)
              (s_deflate_1_0_4_Copyright_1995_199_0077734b + *(int *)(param_1 + 0x76) * 0xc + 0x38);
  *(uint *)(param_1 + 0x7e) =
       (uint)*(ushort *)
              (s_deflate_1_0_4_Copyright_1995_199_0077734b + *(int *)(param_1 + 0x76) * 0xc + 0x36);
  *(uint *)(param_1 + 0x82) = (uint)*(ushort *)(&DAT_00777385 + *(int *)(param_1 + 0x76) * 0xc);
  *(uint *)(param_1 + 0x6e) = (uint)*(ushort *)(&DAT_00777387 + *(int *)(param_1 + 0x76) * 0xc);
  *(undefined4 *)(param_1 + 0x5e) = 0;
  *(undefined4 *)(param_1 + 0x4e) = 0;
  *(undefined4 *)(param_1 + 0x66) = 0;
  *(undefined4 *)(param_1 + 0x6a) = 2;
  *(undefined4 *)(param_1 + 0x52) = 2;
  *(undefined4 *)(param_1 + 0x5a) = 0;
  *(undefined4 *)(param_1 + 0x3a) = 0;
  return;
}

