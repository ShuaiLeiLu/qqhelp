// rea decompile_all
// name: FUN_004b3908
// address: 0x4b3908
// body: available
// range: 0x4b3908-0x4b397a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004b3908(void)

{
  HMODULE hModule;
  
  hModule = GetModuleHandleA(s_ole32_dll_004b397c);
  if (hModule != (HMODULE)0x0) {
    DAT_0077a8a8 = GetProcAddress(hModule,s_CoCreateInstanceEx_004b3988);
    DAT_0077a8ac = GetProcAddress(hModule,s_CoInitializeEx_004b399c);
    _DAT_0077a8b0 = GetProcAddress(hModule,s_CoAddRefServerProcess_004b39ac);
    _DAT_0077a8b4 = GetProcAddress(hModule,s_CoReleaseServerProcess_004b39c4);
    _DAT_0077a8b8 = GetProcAddress(hModule,s_CoResumeClassObjects_004b39dc);
    _DAT_0077a8bc = GetProcAddress(hModule,s_CoSuspendClassObjects_004b39f4);
  }
  return;
}

