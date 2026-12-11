// rea decompile_all
// name: FUN_005f51d0
// address: 0x5f51d0
// body: available
// range: 0x5f51d0-0x5f5347 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005f51d0(int param_1,int param_2,int param_3,undefined1 *param_4,byte *param_5,int param_6,
                 int param_7)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int local_240 [128];
  byte *local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  undefined1 *local_24;
  uint local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  int local_8;
  
  local_10 = param_3;
  local_c = param_2;
  local_8 = param_1;
  local_1c = 0x7f;
  piVar3 = local_240;
  do {
    *piVar3 = 0x7fffffff;
    piVar3 = piVar3 + 1;
    local_1c = local_1c + -1;
  } while (-1 < local_1c);
  local_1c = 0;
  local_40 = param_5;
  if (0 < param_6) {
    do {
      local_20 = (uint)*local_40;
      piVar3 = *(int **)(local_8 + 0x88);
      iVar1 = local_c - (uint)*(byte *)(*piVar3 + local_20);
      iVar5 = local_10 - (uint)*(byte *)(piVar3[1] + local_20);
      iVar4 = iVar5 * 3;
      iVar2 = param_7 - (uint)*(byte *)(piVar3[2] + local_20);
      iVar6 = iVar2 * 2;
      local_28 = iVar1 * iVar1 + iVar4 * iVar4 + iVar6 * iVar6;
      local_38 = iVar5 * 0x48 + 0x90;
      local_3c = iVar2 * 0x40 + 0x100;
      piVar3 = local_240;
      local_24 = param_4;
      local_30 = iVar1 * 0x10 + 0x40;
      local_14 = 3;
      do {
        local_2c = local_28;
        local_34 = local_38;
        local_18 = 7;
        do {
          iVar1 = 3;
          iVar4 = local_3c;
          iVar6 = local_2c;
          do {
            if (iVar6 < *piVar3) {
              *piVar3 = iVar6;
              *local_24 = (undefined1)local_20;
            }
            iVar6 = iVar6 + iVar4;
            iVar4 = iVar4 + 0x200;
            piVar3 = piVar3 + 1;
            local_24 = local_24 + 1;
            iVar1 = iVar1 + -1;
          } while (-1 < iVar1);
          local_2c = local_2c + local_34;
          local_34 = local_34 + 0x120;
          local_18 = local_18 + -1;
        } while (-1 < local_18);
        local_28 = local_28 + local_30;
        local_30 = local_30 + 0x80;
        local_14 = local_14 + -1;
      } while (-1 < local_14);
      local_1c = local_1c + 1;
      local_40 = local_40 + 1;
    } while (local_1c < param_6);
  }
  return;
}

