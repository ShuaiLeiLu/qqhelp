// rea decompile_all
// name: FUN_004a0b8c
// address: 0x4a0b8c
// body: available
// range: 0x4a0b8c-0x4a0d0e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a0b8c(int param_1,int param_2,int param_3)

{
  short *psVar1;
  ushort uVar2;
  uint uVar3;
  int local_20;
  uint local_1c;
  uint local_14;
  int local_10;
  int local_c;
  int local_8;
  ushort *local_4;
  
  local_1c = 0xffffffff;
  uVar2 = *(ushort *)(param_2 + 2);
  local_10 = 0;
  local_c = 7;
  local_8 = 4;
  if (uVar2 == 0) {
    local_c = 0x8a;
    local_8 = 3;
  }
  *(undefined2 *)(param_2 + 6 + param_3 * 4) = 0xffff;
  local_20 = 0;
  local_4 = (ushort *)(param_2 + 6);
  local_14 = (uint)uVar2;
  if (-1 < param_3) {
    do {
      uVar3 = (uint)*local_4;
      local_10 = local_10 + 1;
      if ((local_c <= local_10) || (local_14 != uVar3)) {
        if (local_10 < local_8) {
          psVar1 = (short *)(param_1 + 0xa6e + local_14 * 4);
          *psVar1 = *psVar1 + (short)local_10;
        }
        else if (local_14 == 0) {
          if (local_10 < 0xb) {
            *(short *)(param_1 + 0xab2) = *(short *)(param_1 + 0xab2) + 1;
          }
          else {
            *(short *)(param_1 + 0xab6) = *(short *)(param_1 + 0xab6) + 1;
          }
        }
        else {
          if (local_14 != local_1c) {
            psVar1 = (short *)(param_1 + 0xa6e + local_14 * 4);
            *psVar1 = *psVar1 + 1;
          }
          *(short *)(param_1 + 0xaae) = *(short *)(param_1 + 0xaae) + 1;
        }
        local_10 = 0;
        local_1c = local_14;
        if (uVar3 == 0) {
          local_c = 0x8a;
          local_8 = 3;
        }
        else if (local_14 == uVar3) {
          local_c = 6;
          local_8 = 3;
        }
        else {
          local_c = 7;
          local_8 = 4;
        }
      }
      local_20 = local_20 + 1;
      local_4 = local_4 + 2;
      local_14 = uVar3;
    } while (local_20 <= param_3);
  }
  return;
}

