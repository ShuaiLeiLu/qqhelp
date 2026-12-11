// rea decompile_all
// name: FUN_005f4250
// address: 0x5f4250
// body: available
// range: 0x5f4250-0x5f435b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005f4250(int param_1,int *param_2,undefined4 *param_3,int param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  char *pcVar9;
  byte *pbVar10;
  int iVar11;
  int *local_38;
  int *local_34;
  undefined4 *local_28;
  int local_20;
  int local_1c;
  
  iVar2 = *(int *)(param_1 + 0x1cc);
  iVar3 = *(int *)(param_1 + 0x78);
  iVar4 = *(int *)(param_1 + 0x70);
  local_20 = 0;
  local_38 = param_2;
  local_28 = param_3;
  if (0 < param_4) {
    do {
      FUN_005fac4c(*local_28,iVar4);
      iVar5 = *(int *)(iVar2 + 0x30);
      local_1c = 0;
      local_34 = (int *)(iVar2 + 0x34);
      if (0 < iVar3) {
        do {
          pcVar9 = (char *)*local_28;
          pbVar10 = (byte *)(*local_38 + local_1c);
          iVar6 = *(int *)(*(int *)(iVar2 + 0x18) + local_1c * 4);
          iVar7 = *local_34;
          uVar8 = 0;
          for (iVar11 = iVar4; iVar11 != 0; iVar11 = iVar11 + -1) {
            iVar1 = uVar8 * 4;
            uVar8 = uVar8 + 1 & 0xf;
            *pcVar9 = *pcVar9 + *(char *)(iVar6 + (uint)*pbVar10 +
                                         *(int *)(iVar7 + iVar5 * 0x40 + iVar1));
            pcVar9 = pcVar9 + 1;
            pbVar10 = pbVar10 + iVar3;
          }
          local_1c = local_1c + 1;
          local_34 = local_34 + 1;
        } while (local_1c < iVar3);
      }
      *(uint *)(iVar2 + 0x30) = iVar5 + 1U & 0xf;
      local_20 = local_20 + 1;
      local_38 = local_38 + 1;
      local_28 = local_28 + 1;
    } while (local_20 < param_4);
  }
  return;
}

