// rea decompile_all
// name: FUN_0062c1d8
// address: 0x62c1d8
// body: available
// range: 0x62c1d8-0x62c2b4 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x0062c23b) */
/* WARNING: Removing unreachable block (ram,0x0062c288) */

void FUN_0062c1d8(byte *param_1,undefined4 *param_2)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  byte *pbVar9;
  byte local_70 [2];
  byte local_6e [32];
  byte local_4e [66];
  
  pbVar9 = local_70;
  for (iVar5 = 8; iVar5 != 0; iVar5 = iVar5 + -1) {
    *(undefined4 *)pbVar9 = *param_2;
    param_2 = param_2 + 1;
    pbVar9 = pbVar9 + 4;
  }
  *(undefined2 *)pbVar9 = *(undefined2 *)param_2;
  FUN_00403aac(local_4e,0x40,0);
  iVar7 = 0;
  uVar2 = FUN_0062d00c(param_1);
  uVar3 = FUN_0062d00c(local_70);
  iVar8 = ((uVar2 & 0xffff) - (uVar3 & 0xffff)) + ((uint)local_70[0] - (uint)*param_1);
  iVar5 = (int)(uint)local_70[0] >> 1;
  if (-1 < iVar5) {
    iVar6 = iVar5 + 1;
    iVar4 = 0;
    pbVar9 = local_6e;
    do {
      bVar1 = *pbVar9;
      if (iVar8 <= iVar4 * 2) {
        local_4e[iVar7] = bVar1 >> 4;
        iVar7 = iVar7 + 1;
      }
      if (iVar8 <= iVar4 * 2 + 1) {
        local_4e[iVar7] = bVar1 & 0xf;
        iVar7 = iVar7 + 1;
      }
      iVar4 = iVar4 + 1;
      pbVar9 = pbVar9 + 1;
      iVar6 = iVar6 + -1;
    } while (iVar6 != 0);
  }
  local_4e[iVar7] = 0;
  iVar7 = 0;
  if (-1 < iVar5) {
    iVar5 = iVar5 + 1;
    param_1 = param_1 + 2;
    do {
      *param_1 = local_4e[iVar7] << 4 | local_4e[iVar7 + 1] & 0xf;
      iVar7 = iVar7 + 2;
      param_1 = param_1 + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  return;
}

