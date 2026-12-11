// rea decompile_all
// name: FUN_004a079c
// address: 0x4a079c
// body: available
// range: 0x4a079c-0x4a085e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a079c(int param_1,int param_2,short *param_3)

{
  short sVar1;
  ushort uVar2;
  uint uVar3;
  short local_3c;
  int local_38;
  int local_34;
  short *local_2c;
  short *local_28;
  ushort *local_24;
  short asStack_20 [16];
  
  local_28 = asStack_20;
  local_3c = 0;
  local_38 = 1;
  local_2c = param_3;
  do {
    local_28 = local_28 + 1;
    local_3c = (*local_2c + local_3c) * 2;
    *local_28 = local_3c;
    local_38 = local_38 + 1;
    local_2c = local_2c + 1;
  } while (local_38 < 0x10);
  local_34 = 0;
  local_24 = (ushort *)(param_1 + 2);
  if (-1 < param_2) {
    do {
      uVar3 = (uint)*local_24;
      if (uVar3 != 0) {
        sVar1 = asStack_20[uVar3];
        asStack_20[uVar3] = asStack_20[uVar3] + 1;
        uVar2 = FUN_004a2c20(sVar1,uVar3);
        local_24[-1] = uVar2;
      }
      local_34 = local_34 + 1;
      local_24 = local_24 + 2;
    } while (local_34 <= param_2);
  }
  return;
}

