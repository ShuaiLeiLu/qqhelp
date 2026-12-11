// rea decompile_all
// name: FUN_00517188
// address: 0x517188
// body: available
// range: 0x517188-0x5172ac inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00517188(undefined4 param_1,int *param_2,int param_3,int param_4)

{
  uint uVar1;
  int iVar2;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  int local_8;
  
  local_18 = *param_2;
  local_14 = param_2[1];
  local_10 = param_2[2];
  local_c = param_2[3];
  uVar1 = FUN_0055aa54(&local_18,0);
  iVar2 = (int)uVar1 >> 1;
  if (iVar2 < 0) {
    iVar2 = iVar2 + (uint)((uVar1 & 1) != 0);
  }
  uVar1 = FUN_0055aa68(&local_18,0);
  local_8 = (int)uVar1 >> 1;
  if (local_8 < 0) {
    local_8 = local_8 + (uint)((uVar1 & 1) != 0);
  }
  local_10 = local_10 + -1;
  local_c = local_c + -1;
  if (0 < iVar2) {
    do {
      if (param_4 != 0x1fffffff) {
        FUN_00436e64(param_1,iVar2 * 2 + local_18,local_14,param_4);
        FUN_00436e64(param_1,iVar2 * 2 + local_18,local_c,param_4);
      }
      if (param_3 != 0x1fffffff) {
        FUN_00436e64(param_1,iVar2 * 2 + local_18 + -1,local_14,param_3);
        FUN_00436e64(param_1,iVar2 * 2 + local_18 + -1,local_c,param_3);
      }
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  iVar2 = local_8;
  if (0 < local_8) {
    do {
      if (param_4 != 0x1fffffff) {
        FUN_00436e64(param_1,local_18,iVar2 * 2 + local_14,param_4);
        FUN_00436e64(param_1,local_10,iVar2 * 2 + local_14,param_4);
      }
      if (param_3 != 0x1fffffff) {
        FUN_00436e64(param_1,local_18,iVar2 * 2 + local_14 + -1,param_3);
        FUN_00436e64(param_1,local_10,iVar2 * 2 + local_14 + -1,param_3);
      }
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  return;
}

