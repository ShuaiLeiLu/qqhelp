// rea decompile_all
// name: FUN_00598bc0
// address: 0x598bc0
// body: available
// range: 0x598bc0-0x598e3f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00598bc0(undefined1 *param_1)

{
  *param_1 = 0;
  param_1[1] = 0;
  FUN_00405330(param_1 + 8,&DAT_00598e48);
  param_1[4] = 2;
  param_1[2] = 0x2c;
  param_1[3] = 0x2e;
  param_1[5] = 0x2f;
  FUN_00405330(param_1 + 0xc,s_M_d_yyyy_00598e54);
  FUN_00405330(param_1 + 0x10,s_dddd__MMMM_dd__yyyy_00598e68);
  param_1[6] = 0x3a;
  FUN_00405330(param_1 + 0x14,&DAT_00598e84);
  FUN_00405330(param_1 + 0x18,&DAT_00598e90);
  FUN_00405330(param_1 + 0x20,s_h_mm_ss_AMPM_00598e9c);
  FUN_00405330(param_1 + 0x1c,s_h_mm_AMPM_00598eb4);
  FUN_00405330(param_1 + 0x24,PTR_DAT_0077f480);
  FUN_00405330(param_1 + 0x28,PTR_PTR_0077f484);
  FUN_00405330(param_1 + 0x2c,PTR_PTR_0077f488);
  FUN_00405330(param_1 + 0x30,PTR_PTR_0077f48c);
  FUN_00405330(param_1 + 0x34,PTR_PTR_0077f490);
  FUN_00405330(param_1 + 0x38,PTR_PTR_0077f494);
  FUN_00405330(param_1 + 0x3c,PTR_PTR_0077f498);
  FUN_00405330(param_1 + 0x40,PTR_PTR_0077f49c);
  FUN_00405330(param_1 + 0x44,PTR_PTR_0077f4a0);
  FUN_00405330(param_1 + 0x48,PTR_PTR_0077f4a4);
  FUN_00405330(param_1 + 0x4c,PTR_PTR_0077f4a8);
  FUN_00405330(param_1 + 0x50,PTR_DAT_0077f4ac);
  FUN_00405330(param_1 + 0x54,s_January_00598ec8);
  FUN_00405330(param_1 + 0x58,s_February_00598ed8);
  FUN_00405330(param_1 + 0x5c,s_March_00598eec);
  FUN_00405330(param_1 + 0x60,s_April_00598efc);
  FUN_00405330(param_1 + 100,&PTR_DAT_00598f0c);
  FUN_00405330(param_1 + 0x68,&DAT_00598f18);
  FUN_00405330(param_1 + 0x6c,&DAT_00598f28);
  FUN_00405330(param_1 + 0x70,s_August_00598f38);
  FUN_00405330(param_1 + 0x74,s_September_00598f48);
  FUN_00405330(param_1 + 0x78,s_October_00598f5c);
  FUN_00405330(param_1 + 0x7c,s_November_00598f6c);
  FUN_00405330(param_1 + 0x80,s_December_00598f80);
  FUN_00405330(param_1 + 0x84,PTR_PTR_0077f464);
  FUN_00405330(param_1 + 0x88,PTR_PTR_0077f468);
  FUN_00405330(param_1 + 0x8c,PTR_DAT_0077f46c);
  FUN_00405330(param_1 + 0x90,PTR_PTR_0077f470);
  FUN_00405330(param_1 + 0x94,PTR_PTR_0077f474);
  FUN_00405330(param_1 + 0x98,PTR_PTR_0077f478);
  FUN_00405330(param_1 + 0x9c,PTR_PTR_0077f47c);
  FUN_00405330(param_1 + 0xa0,s_Sunday_00598f94);
  FUN_00405330(param_1 + 0xa4,s_Monday_00598fa4);
  FUN_00405330(param_1 + 0xa8,s_Tuesday_00598fb4);
  FUN_00405330(param_1 + 0xac,s_Wednesday_00598fc4);
  FUN_00405330(param_1 + 0xb0,s_Thursday_00598fd8);
  FUN_00405330(param_1 + 0xb4,s_Friday_00598fec);
  FUN_00405330(param_1 + 0xb8,s_Saturday_00598ffc);
  param_1[7] = 0x2c;
  return;
}

