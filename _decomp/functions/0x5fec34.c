// rea decompile_all
// name: FUN_005fec34
// address: 0x5fec34
// body: available
// range: 0x5fec34-0x5fedc3 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005fec34(int param_1,int param_2,undefined4 *param_3,int *param_4)

{
  byte *pbVar1;
  byte *pbVar2;
  byte bVar3;
  undefined1 *puVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  byte *pbVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  undefined4 *local_38;
  int *local_34;
  int local_c;
  
  iVar10 = *(int *)(param_2 + 0x1c) * 8;
  FUN_005fe628(param_3 + -1,*(int *)(param_1 + 0xe8) + 2,*(undefined4 *)(param_1 + 0x1c),iVar10);
  iVar8 = *(int *)(param_1 + 0xbc) * -0x200 + 0x10000;
  iVar5 = *(int *)(param_1 + 0xbc) * 0x40;
  local_34 = param_4;
  local_38 = param_3;
  for (local_c = 0; local_c < *(int *)(param_2 + 0xc); local_c = local_c + 1) {
    puVar4 = (undefined1 *)*local_34;
    uVar6 = (uint)*(byte *)*local_38;
    pbVar9 = (byte *)*local_38 + 1;
    pbVar1 = (byte *)local_38[1] + 1;
    pbVar2 = (byte *)local_38[-1] + 1;
    iVar11 = (uint)*(byte *)local_38[-1] + (uint)*(byte *)local_38[1] + uVar6;
    iVar12 = (uint)*pbVar2 + (uint)*pbVar1 + (uint)*pbVar9;
    *puVar4 = (char)(uVar6 * iVar8 + ((iVar11 * 2 - uVar6) + iVar12) * iVar5 + 0x8000 >> 0x10);
    for (iVar7 = iVar10 + -2; puVar4 = puVar4 + 1, iVar7 != 0; iVar7 = iVar7 + -1) {
      bVar3 = *pbVar9;
      pbVar9 = pbVar9 + 1;
      pbVar2 = pbVar2 + 1;
      pbVar1 = pbVar1 + 1;
      iVar13 = (uint)*pbVar2 + (uint)*pbVar1 + (uint)*pbVar9;
      *puVar4 = (char)((uint)bVar3 * iVar8 + ((iVar12 - (uint)bVar3) + iVar11 + iVar13) * iVar5 +
                       0x8000 >> 0x10);
      iVar11 = iVar12;
      iVar12 = iVar13;
    }
    *puVar4 = (char)((uint)*pbVar9 * iVar8 + ((iVar12 * 2 - (uint)*pbVar9) + iVar11) * iVar5 +
                     0x8000 >> 0x10);
    local_38 = local_38 + 1;
    local_34 = local_34 + 1;
  }
  return;
}

