// rea decompile_all
// name: FUN_00573508
// address: 0x573508
// body: available
// range: 0x573508-0x5735f9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00573508(int param_1,int *param_2,int param_3,int *param_4,uint param_5,int param_6)

{
  int *piVar1;
  byte bVar2;
  int aiStack_17f0 [1524];
  int local_14;
  int local_10;
  int local_c;
  int local_8;
  
  bVar2 = 0;
  local_14 = *param_2;
  local_10 = param_2[1];
  local_c = param_2[2];
  local_8 = param_2[3];
  if (param_3 != 0x1fffffff) {
    FUN_0043624c(*(undefined4 *)(param_1 + 0x10),param_3);
    if ((param_5 & 1) != 0) {
      FUN_004369e4(param_1,local_14,local_10);
      FUN_00436984(param_1,local_14,local_8);
    }
    if ((param_5 & 2) != 0) {
      FUN_004369e4(param_1,local_14,local_10);
      FUN_00436984(param_1,local_c,local_10);
    }
  }
  if (param_6 != 0x1fffffff) {
    FUN_0043624c(*(undefined4 *)(param_1 + 0x10),param_6);
    if ((param_5 & 4) != 0) {
      FUN_004369e4(param_1,local_c + -1,local_10);
      FUN_00436984(param_1,local_c + -1,local_8);
    }
    if ((param_5 & 8) != 0) {
      FUN_004369e4(param_1,local_14,local_8 + -1);
      FUN_00436984(param_1,local_c,local_8 + -1);
    }
  }
  if ((param_5 & 1) != 0) {
    local_14 = local_14 + 1;
  }
  if ((param_5 & 2) != 0) {
    local_10 = local_10 + 1;
  }
  if ((param_5 & 4) != 0) {
    local_c = local_c + -1;
  }
  if ((param_5 & 8) != 0) {
    local_8 = local_8 + -1;
  }
  piVar1 = param_4 + (uint)bVar2 * -2 + 1;
  *param_4 = local_14;
  *piVar1 = aiStack_17f0[(uint)bVar2 * -2 + 0x5f8];
  piVar1[(uint)bVar2 * -2 + 1] = aiStack_17f0[(uint)bVar2 * -2 + (uint)bVar2 * -2 + 0x5f9];
  (piVar1 + (uint)bVar2 * -2 + 1)[(uint)bVar2 * -2 + 1] =
       (aiStack_17f0 + (uint)bVar2 * -2 + (uint)bVar2 * -2 + 0x5f9)[(uint)bVar2 * -2 + 1];
  return;
}

