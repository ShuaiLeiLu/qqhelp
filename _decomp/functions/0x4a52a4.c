// rea decompile_all
// name: FUN_004a52a4
// address: 0x4a52a4
// body: available
// range: 0x4a52a4-0x4a546f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_004a52a4(int param_1,int param_2,int param_3)

{
  uint uVar1;
  undefined4 uVar2;
  int iVar3;
  int local_14;
  uint local_10;
  int local_c;
  int local_8;
  
  local_c = *(int *)(param_2 + 0xc);
  uVar1 = *(uint *)(param_1 + 0x2c);
  if (*(uint *)(param_1 + 0x30) < uVar1) {
    iVar3 = *(int *)(param_1 + 0x28);
  }
  else {
    iVar3 = *(int *)(param_1 + 0x30);
  }
  local_10 = iVar3 - uVar1;
  if (*(uint *)(param_2 + 0x10) < local_10) {
    local_10 = *(uint *)(param_2 + 0x10);
  }
  local_14 = param_3;
  if ((local_10 != 0) && (param_3 == -5)) {
    local_14 = 0;
  }
  *(int *)(param_2 + 0x10) = *(int *)(param_2 + 0x10) - local_10;
  *(int *)(param_2 + 0x14) = *(int *)(param_2 + 0x14) + local_10;
  if (*(int *)(param_1 + 0x34) != 0) {
    uVar2 = (**(code **)(param_1 + 0x34))(*(undefined4 *)(param_1 + 0x38),uVar1,local_10);
    *(undefined4 *)(param_1 + 0x38) = uVar2;
    *(undefined4 *)(param_2 + 0x30) = uVar2;
  }
  FUN_0049c9e4();
  local_c = local_c + local_10;
  local_8 = uVar1 + local_10;
  if (*(int *)(param_1 + 0x28) == local_8) {
    local_8 = *(int *)(param_1 + 0x24);
    if (*(int *)(param_1 + 0x28) == *(int *)(param_1 + 0x30)) {
      *(undefined4 *)(param_1 + 0x30) = *(undefined4 *)(param_1 + 0x24);
    }
    local_10 = *(int *)(param_1 + 0x30) - local_8;
    if (*(uint *)(param_2 + 0x10) < local_10) {
      local_10 = *(uint *)(param_2 + 0x10);
    }
    if ((local_10 != 0) && (local_14 == -5)) {
      local_14 = 0;
    }
    *(int *)(param_2 + 0x10) = *(int *)(param_2 + 0x10) - local_10;
    *(int *)(param_2 + 0x14) = *(int *)(param_2 + 0x14) + local_10;
    if (*(int *)(param_1 + 0x34) != 0) {
      uVar2 = (**(code **)(param_1 + 0x34))(*(undefined4 *)(param_1 + 0x38),local_8,local_10);
      *(undefined4 *)(param_1 + 0x38) = uVar2;
      *(undefined4 *)(param_2 + 0x30) = uVar2;
    }
    FUN_0049c9e4();
    local_c = local_c + local_10;
    local_8 = local_8 + local_10;
  }
  *(int *)(param_2 + 0xc) = local_c;
  *(int *)(param_1 + 0x2c) = local_8;
  return local_14;
}

