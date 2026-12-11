// rea decompile_all
// name: FUN_0040186c
// address: 0x40186c
// body: available
// range: 0x40186c-0x401931 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0040186c(uint param_1,int param_2,uint *param_3)

{
  undefined4 *puVar1;
  uint uVar2;
  BOOL BVar3;
  undefined4 *local_28;
  uint local_20;
  uint local_1c;
  
  local_20 = 0xffffffff;
  local_1c = 0;
  local_28 = DAT_007885ec;
  while ((undefined4 **)local_28 != &DAT_007885ec) {
    puVar1 = (undefined4 *)*local_28;
    uVar2 = local_28[2];
    if ((param_1 <= uVar2) && (uVar2 + local_28[3] <= param_2 + param_1)) {
      if (uVar2 < local_20) {
        local_20 = uVar2;
      }
      if (local_1c < (uint)(local_28[2] + local_28[3])) {
        local_1c = local_28[2] + local_28[3];
      }
      BVar3 = VirtualFree((LPVOID)local_28[2],0,0x8000);
      if (BVar3 == 0) {
        DAT_007885c8 = 1;
      }
      FUN_00401610(local_28);
    }
    local_28 = puVar1;
  }
  *param_3 = 0;
  if (local_1c != 0) {
    *param_3 = local_20;
    param_3[1] = local_1c - local_20;
  }
  return;
}

