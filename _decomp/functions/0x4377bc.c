// rea decompile_all
// name: FUN_004377bc
// address: 0x4377bc
// body: available
// range: 0x4377bc-0x437810 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004377bc(int param_1,int param_2)

{
  uint uVar1;
  undefined4 uVar2;
  _SYSTEM_INFO local_30;
  int local_c;
  int local_8;
  
  local_c = param_2;
  local_8 = param_1;
  GetSystemInfo(&local_30);
  local_c = local_c + -1;
  if (-1 < local_c) {
    if (local_30.wProcessorLevel == 3) {
      do {
        uVar2 = *(undefined4 *)(local_8 + local_c * 4);
        *(uint *)(local_8 + local_c * 4) =
             CONCAT31((int3)CONCAT31((int3)uVar2,(char)((uint)uVar2 >> 8)),
                      (char)((uint)uVar2 >> 0x10)) & 0xffffff;
        local_c = local_c + -1;
      } while (-1 < local_c);
    }
    else {
      do {
        uVar1 = *(uint *)(local_8 + local_c * 4);
        *(uint *)(local_8 + local_c * 4) =
             ((uVar1 & 0xff0000) >> 8 | (uVar1 & 0xff00) << 8 | uVar1 << 0x18) >> 8;
        local_c = local_c + -1;
      } while (-1 < local_c);
    }
  }
  return;
}

